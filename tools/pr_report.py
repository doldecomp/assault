#!/usr/bin/env python3

###
# Compares two objdiff progress reports and prints a Markdown summary.
# The PR report workflow uses this to comment on pull requests.
#
# Usage:
#   python3 tools/pr_report.py GF7E01 base/report.json head/report.json \
#       --base-sha <sha> --head-sha <sha>
###

import argparse
import json
import os
import re
from typing import Dict, List, NamedTuple, Optional, Tuple

MEASURES = [
    ("Matched code", "matched_code"),
    ("Linked code", "complete_code"),
    ("Matched data", "matched_data"),
    ("Linked data", "complete_data"),
]

# Rows per table, to stay well under GitHub's comment size limit
MAX_ROWS = 50


class Item(NamedTuple):
    unit: str
    kind: str
    name: str
    size: int
    percent: float


def is_code_section(name: str) -> bool:
    # Code sections are already covered by their functions
    return name == ".init" or name.startswith(".text")


def load_items(report: dict) -> Dict[Tuple, Item]:
    # Index functions and data sections by module and address rather than by
    # unit, so items still line up when a split moves them to a different unit.
    items: Dict[Tuple, Item] = {}
    for unit in report.get("units", []):
        module = unit.get("metadata", {}).get("module_name", "")
        for kind, entries in (
            ("function", unit.get("functions", [])),
            ("section", unit.get("sections", [])),
        ):
            for entry in entries:
                if kind == "section" and is_code_section(entry["name"]):
                    continue
                metadata = entry.get("metadata", {})
                address = metadata.get("virtual_address")
                if address is None:
                    key: Tuple = (kind, unit["name"], entry["name"])
                elif kind == "section":
                    key = (kind, module, entry["name"], address)
                else:
                    key = (kind, module, address)
                items[key] = Item(
                    unit=unit["name"],
                    kind=kind,
                    name=metadata.get("demangled_name") or entry["name"],
                    size=int(entry.get("size", 0)),
                    percent=float(entry.get("fuzzy_match_percent", 0.0)),
                )
    return items


def matched_bytes(item: Optional[Item]) -> int:
    if item is None:
        return 0
    return round(item.size * item.percent / 100)


def code(text: str) -> str:
    # Inline code that can't break out of its table cell
    text = re.sub(r"[`\r\n]", " ", text).replace("|", "\\|")
    return f"`{text}`"


def percent(item: Optional[Item]) -> str:
    return "-" if item is None else f"{item.percent:.2f}%"


def measure_lines(base: dict, head: dict) -> List[str]:
    lines = []
    for label, key in MEASURES:
        before = int(base["measures"].get(key, 0))
        after = int(head["measures"].get(key, 0))
        before_pct = float(base["measures"].get(f"{key}_percent", 0.0))
        after_pct = float(head["measures"].get(f"{key}_percent", 0.0))
        if before == after and before_pct == after_pct:
            continue
        up = after > before or (after == before and after_pct > before_pct)
        lines.append(
            f"{'📈' if up else '📉'} **{label}**: {after_pct:.2f}% "
            f"({after_pct - before_pct:+.2f}%, {after - before:+d} bytes)"
        )
    return lines


def item_groups(base: dict, head: dict) -> List[Tuple[str, bool, List[Tuple]]]:
    base_items = load_items(base)
    head_items = load_items(head)
    new, broken, improved, regressed = [], [], [], []
    for key in base_items.keys() | head_items.keys():
        before = base_items.get(key)
        after = head_items.get(key)
        before_pct = before.percent if before else 0.0
        after_pct = after.percent if after else 0.0
        if before_pct == after_pct:
            continue
        row = (after or before, before, after)
        if after_pct >= 100:
            new.append(row)
        elif before_pct >= 100:
            broken.append(row)
        elif after_pct > before_pct:
            improved.append(row)
        else:
            regressed.append(row)

    def plural(n: int, word: str, suffix: str = "s") -> str:
        return f"{n} {word}{'' if n == 1 else suffix}"

    return [
        (f"✅ {plural(len(new), 'new match', 'es')}", False, new),
        (f"💔 {plural(len(broken), 'broken match', 'es')}", True, broken),
        (f"📈 {plural(len(improved), 'improvement')} in unmatched items", False, improved),
        (f"📉 {plural(len(regressed), 'regression')} in unmatched items", True, regressed),
    ]


def table(rows: List[Tuple]) -> List[str]:
    rows.sort(key=lambda r: (r[0].unit, r[0].kind == "section", r[0].name))
    lines = [
        "| Unit | Item | Bytes | Before | After |",
        "| - | - | - | - | - |",
    ]
    for item, before, after in rows[:MAX_ROWS]:
        delta = matched_bytes(after) - matched_bytes(before)
        lines.append(
            f"| {code(item.unit)} | {code(item.name)} | {delta:+d} "
            f"| {percent(before)} | {percent(after)} |"
        )
    if len(rows) > MAX_ROWS:
        lines.append(f"\n...and {len(rows) - MAX_ROWS} more")
    return lines


def report(version: str, base: Optional[dict], head: dict, shas: str) -> str:
    lines = [f"### Report for {version}{shas}", ""]
    if base is None:
        lines.append("No report from the base commit to compare against.")
        return "\n".join(lines) + "\n"

    measures = measure_lines(base, head)
    groups = [g for g in item_groups(base, head) if g[2]]
    if not measures and not groups:
        lines.append("No changes")
        return "\n".join(lines) + "\n"

    if measures:
        lines += [*measures, ""]
    for summary, open_, rows in groups:
        lines += [
            "<details open>" if open_ else "<details>",
            f"<summary>{summary}</summary>",
            "",
            *table(rows),
            "",
            "</details>",
            "",
        ]
    return "\n".join(lines)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("version", help="game version, e.g. GF7E01")
    parser.add_argument("base", help="report.json from the base commit (may be missing)")
    parser.add_argument("head", help="report.json from the PR")
    parser.add_argument("--base-sha", default="")
    parser.add_argument("--head-sha", default="")
    args = parser.parse_args()

    version = re.sub(r"[^A-Za-z0-9_.-]", "", args.version)
    shas = ""
    if args.base_sha and args.head_sha:
        shas = f" ({args.base_sha[:7]} - {args.head_sha[:7]})"

    base = None
    if os.path.exists(args.base):
        with open(args.base, encoding="utf-8") as f:
            base = json.load(f)
    with open(args.head, encoding="utf-8") as f:
        head = json.load(f)

    print(report(version, base, head, shas), end="")


if __name__ == "__main__":
    main()
