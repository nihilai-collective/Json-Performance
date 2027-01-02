# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Nihilai Collective Corp
# https://github.com/nihilai-collective/json-performance
# MergeHalves.py

import re
import sys
from pathlib import Path

HALVES = ("first", "second")
SECTION_START = "\n----\n### "
TALLY_HEADER = "Library,Wins,Ties,Losses\n"
COMBINED_SUFFIX = " (combined)"
RUN_IDENTITY = re.compile(r"^(?:#CPU: .*|#Compiler: .*|\| (?:Jsonifier|Glaze|simdjson): \[.*|\*Generated with BenchmarkSuite commit: .*)$", re.MULTILINE)

def read_text(path: Path) -> str:
    return path.read_bytes().decode("utf-8").replace("\r\n", "\n")

def split_at(text: str, marker: str, path: Path):
    position = text.find(marker)
    if position < 0:
        sys.exit(f"{path} has no {marker.strip()!r}")
    return text[:position], text[position:]

def warn_on_mismatch(toolchain: str, first: str, second: str):
    for left, right in zip(RUN_IDENTITY.findall(first), RUN_IDENTITY.findall(second)):
        if left != right:
            print(f"::warning::{toolchain} halves differ: {left} vs {right}")

def merge_markdown(toolchain: str, paths) -> str:
    preambles, sections = zip(*(split_at(read_text(path), SECTION_START, path) for path in paths))
    warn_on_mismatch(toolchain, *preambles)
    return preambles[0] + "".join(sections)

def merge_results(toolchain: str, paths) -> str:
    preambles, tables = zip(*(split_at(read_text(path), TALLY_HEADER, path) for path in paths))
    warn_on_mismatch(toolchain, *preambles)
    tallies = {}
    for table in tables:
        for line in table.splitlines()[1:]:
            name, *counts = line.split(",")
            tallies[name] = [left + int(right) for left, right in zip(tallies.get(name, [0, 0, 0]), counts, strict=True)]
    libraries = sorted((name for name in tallies if not name.endswith(COMBINED_SUFFIX)), key=lambda name: (-tallies[name][0], -tallies[name][1], tallies[name][2], name))
    combined = [name for name in tallies if name.endswith(COMBINED_SUFFIX)]
    rows = "".join(f"{name},{','.join(map(str, tallies[name]))}\n" for name in libraries + combined)
    return preambles[0] + TALLY_HEADER + rows

def main():
    root = Path(__file__).resolve().parent
    toolchains = sorted(path.parent for path in root.glob("csv/*/Results.first.csv"))
    if not toolchains:
        sys.exit("No halves found to merge")
    for csv_dir in toolchains:
        toolchain = csv_dir.name
        markdown_paths = [root / f"{toolchain}.{half}.md" for half in HALVES]
        results_paths = [csv_dir / f"Results.{half}.csv" for half in HALVES]
        markdown = merge_markdown(toolchain, markdown_paths)
        results = merge_results(toolchain, results_paths)
        (root / f"{toolchain}.md").write_bytes(markdown.encode("utf-8"))
        (csv_dir / "Results.csv").write_bytes(results.encode("utf-8"))
        for path in markdown_paths + results_paths:
            path.unlink()
        print(f"Merged both halves of {toolchain}")

if __name__ == "__main__":
    main()
