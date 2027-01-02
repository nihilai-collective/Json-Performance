#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Nihilai Collective Corp
# https://github.com/nihilai-collective/json-performance
# shell/relaunch-leg.sh <leg> <attempt> <parent_run_id> <sha>

set -eo pipefail
source "$(dirname "$0")/common.sh"

awaitStatus=$(parent_await_status "$3")
if [ "$awaitStatus" = "completed" ] || [ "$awaitStatus" = "gone" ]; then
  echo "Parent run $3 is no longer awaiting legs, so $1 will not be relaunched."
  exit 0
fi

START=$(gh_retry gh run view "$3" --repo "$GITHUB_REPOSITORY" --json createdAt -q .createdAt)
runs=$(gh_retry list_leg_runs "$START")
newest=$(echo "$runs" | filter_leg_runs "$3" "$1" | latest_attempt)
if [ "$newest" -gt "$2" ]; then
  echo "Attempt $newest of $1 already exists, so attempt $2 will not be relaunched."
  exit 0
fi

bash "$(dirname "$0")/dispatch-leg.sh" "$1" $(( $2 + 1 )) "$3" "$4"
