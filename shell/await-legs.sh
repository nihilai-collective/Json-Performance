#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Nihilai Collective Corp
# https://github.com/nihilai-collective/json-performance
# shell/await-legs.sh

set -eo pipefail
source "$(dirname "$0")/common.sh"

declare -A BASES=()
while IFS=$'\t' read -r name base; do
  BASES["$name"]=$base
done < <(jq -r '.[] | [.name, .branch_base] | @tsv' "$LEGS_FILE")
declare -A IDLE_POLLS=()
declare -A LAST_ATTEMPT=()
START=$(date -u -d '-10 minutes' +%Y-%m-%dT%H:%M:%SZ)

while true; do
  pending=0
  runs=$(gh_retry list_leg_runs "$START") || { sleep 60; continue; }
  for leg in "${!BASES[@]}"; do
    if [ -n "$(git ls-remote --heads "https://x-access-token:${GH_TOKEN}@github.com/${GITHUB_REPOSITORY}.git" "refs/heads/${BASES[$leg]}-${GITHUB_RUN_ID}-*")" ]; then
      continue
    fi
    pending=1
    legRuns=$(echo "$runs" | filter_leg_runs "$GITHUB_RUN_ID" "$leg")
    seen=$(echo "$legRuns" | latest_attempt)
    [ "$seen" -gt "${LAST_ATTEMPT[$leg]:-0}" ] && LAST_ATTEMPT[$leg]=$seen
    active=$(echo "$legRuns" | jq '[.[] | select(.status != "completed")] | length')
    if [ "$active" != "0" ]; then
      IDLE_POLLS[$leg]=0
      continue
    fi
    IDLE_POLLS[$leg]=$(( ${IDLE_POLLS[$leg]:-0} + 1 ))
    [ "${IDLE_POLLS[$leg]}" -lt "$IDLE_POLL_LIMIT" ] && continue
    next=$(( ${LAST_ATTEMPT[$leg]:-0} + 2 ))
    if [ "$next" -gt "$MAX_ATTEMPTS" ]; then
      echo "$leg has no queued or running attempt, no temp branch and no attempts left, so its retry chain has ended." >&2
      exit 1
    fi
    echo "$leg has no queued or running attempt and no temp branch, so GitHub lost attempt $(( next - 1 )). Dispatching attempt $next."
    if bash "$(dirname "$0")/dispatch-leg.sh" "$leg" "$next" "$GITHUB_RUN_ID" "$GITHUB_SHA"; then
      LAST_ATTEMPT[$leg]=$(( next - 1 ))
    fi
    IDLE_POLLS[$leg]=0
  done
  [ "$pending" = "0" ] && break
  sleep 60
done
