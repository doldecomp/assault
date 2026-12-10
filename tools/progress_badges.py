#!/usr/bin/env python3

###
# Generates shields.io endpoint badges from an objdiff progress report.
#
# Usage:
#   python3 tools/progress_badges.py build/GF7E01/report.json out/GF7E01
#
# Writes code.json and data.json to the output directory.
# See https://shields.io/badges/endpoint-badge for the format.
###

import argparse
import json
from pathlib import Path

BADGES = [
    ("code", "Code", "matched_code_percent"),
    ("data", "Data", "matched_data_percent"),
]


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("report", type=Path, help="objdiff report.json")
    parser.add_argument("output", type=Path, help="output directory")
    args = parser.parse_args()

    # Zero values are omitted from the report
    measures = json.loads(args.report.read_text())["measures"]

    args.output.mkdir(parents=True, exist_ok=True)
    for name, label, key in BADGES:
        badge = {
            "schemaVersion": 1,
            "label": label,
            "message": f"{measures.get(key, 0.0):.2f}%",
            "color": "blue",
        }
        (args.output / f"{name}.json").write_text(json.dumps(badge) + "\n")


if __name__ == "__main__":
    main()
