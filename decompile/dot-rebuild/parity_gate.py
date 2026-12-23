#!/usr/bin/env python3
"""Report the Build 84 parity checklist; never claims to run the cited checks."""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
from pathlib import Path
import math
import re
from collections import Counter

ROOT = Path(__file__).resolve().parent
GATES = ("critical_clear", "windows", "episodes", "same_commit")
WINDOWS_CASES = {"V01", "V03", "V05", "V06", "A03", "A04", "A05", "A06", "P04"}
STATES = {"pass", "partial", "fail", "unverified"}


def parse_report(checklist, report):
    ids = list(checklist)
    if len(ids) != 48 or len(set(ids)) != len(ids):
        raise ValueError("the v1 checklist must contain 48 distinct IDs")
    if not isinstance(report, dict) or not re.fullmatch(r"[a-f0-9]{40}", str(report.get("revision"))):
        raise ValueError("revision must be one full Git commit SHA (local edits do not count)")
    rows = report.get("rows", {})
    gates = report.get("gates", {})
    if not isinstance(rows, dict) or set(rows).difference(ids):
        raise ValueError("unrecognized checklist case")
    if not isinstance(gates, dict) or set(gates).difference(GATES):
        raise ValueError("unrecognized additional release gate")

    def evidence(row, key):
        return isinstance(row.get(key), str) and bool(row[key].strip())

    outcomes = {}
    for case in ids:
        row = rows.get(case, {"state": "unverified"})
        if not isinstance(row, dict) or row.get("state") not in STATES:
            raise ValueError(f"{case}: invalid state")
        state = row["state"]
        if state == "pass":
            for key in ("original", "test", *(("windows",) if case in WINDOWS_CASES else ())):
                if not evidence(row, key):
                    raise ValueError(f"{case}: pass requires {key} evidence")
        outcomes[case] = state
    engine = [case for case in ids if not case.startswith("E")]
    episode = [case for case in ids if case.startswith("E")]
    needed = {"windows": WINDOWS_CASES, "episodes": set(episode)}
    blockers = []
    for key in GATES:
        gate = gates.get(key, {})
        if not isinstance(gate, dict) or (key in gates and not isinstance(gate.get("met"), bool)):
            raise ValueError(f"{key}: met must be true or false")
        if gate.get("met"):
            if not evidence(gate, "evidence"):
                raise ValueError(f"{key}: a closed gate requires evidence")
            if any(outcomes[case] != "pass" for case in needed.get(key, ())):
                raise ValueError(f"{key}: mandatory scenarios cannot be bypassed")
        else:
            blockers.append(key)
    counts = dict(Counter(outcomes.values()))
    passed = counts.get("pass", 0)
    threshold = math.ceil(95 * len(ids) / 100)
    return {
        "revision": report["revision"], "passed": passed, "total": len(ids),
        "percent": round(100 * passed / len(ids), 2), "threshold": threshold,
        "engine": {"passed": sum(outcomes[c] == "pass" for c in engine), "total": len(engine)},
        "episodes": {"passed": sum(outcomes[c] == "pass" for c in episode), "total": len(episode)},
        "states": counts, "open_gates": blockers, "eligible": passed >= threshold and not blockers,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path)
    parser.add_argument("--assert-ready", action="store_true", help="exit 1 unless score and all gates pass")
    args = parser.parse_args()
    try:
        checklist = ROOT / "PARITY_CHECKLIST.tsv"
        with checklist.open(encoding="utf-8", newline="") as file:
            ids = [row["id"] for row in csv.DictReader(file, delimiter="\t")]
        report = json.loads(args.report.read_text(encoding="utf-8"))
        if not isinstance(report, dict) or report.get("checklist_sha256") != hashlib.sha256(checklist.read_bytes().replace(b"\r\n", b"\n")).hexdigest():
            raise ValueError("report checklist hash does not match; review before rescoring")
        result = parse_report(ids, report)
    except (OSError, ValueError, KeyError) as err:
        parser.exit(2, f"{err}\n")
    print(json.dumps(result, indent=2))
    return int(args.assert_ready and not result["eligible"])


if __name__ == "__main__":
    raise SystemExit(main())
