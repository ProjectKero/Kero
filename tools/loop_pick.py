#!/usr/bin/env python
"""Candidate picker for the match-% improvement loop (see GOAL.md).

Reads build/GKREB2/report.json and the session attempt log
loop_attempted.txt (root, gitignored - one function name per line).

    python tools/loop_pick.py            # list unattempted candidates
    python tools/loop_pick.py --top 1    # just the pick to work on
    python tools/loop_pick.py --mark FN  # record FN as attempted (win or loss)
    python tools/loop_pick.py --status   # counts: pool / attempted / remaining

Candidates are functions with 95 <= fuzzy_match_percent < 100, ranked
closest-to-100 first (ties: bigger function first). Once the 95-100 pool
is fully attempted, the pool widens to 90 <= fuzzy < 100 automatically.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
REPORT = os.path.join(ROOT, "build", "GKREB2", "report.json")
LOG = os.path.join(ROOT, "loop_attempted.txt")


def attempted():
    if not os.path.exists(LOG):
        return set()
    with open(LOG, encoding="utf-8") as f:
        return {line.strip() for line in f if line.strip()}


def pool():
    with open(REPORT, encoding="utf-8") as f:
        r = json.load(f)
    out = []
    for u in r["units"]:
        for fn in u.get("functions", []):
            fp = fn.get("fuzzy_match_percent")
            name = fn.get("name")
            if fp is None or not name:
                continue
            if 95.0 <= fp < 100.0:
                out.append((fp, name, u.get("name", "?")))
    out.sort(key=lambda t: (-t[0], t[1]))
    return out


def main(argv):
    if "--mark" in argv:
        fn = argv[argv.index("--mark") + 1]
        done = attempted()
        with open(LOG, "a", encoding="utf-8") as f:
            if fn not in done:
                f.write(fn + "\n")
        print(f"marked {fn} attempted ({len(done) + 1} total this session)")
        return 0
    if "--status" in argv:
        done = attempted()
        p = [c for c in pool() if c[1] not in done]
        print(f"pool(95-100): {len(pool())}  attempted: {len(done)}  remaining: {len(p)}")
        return 0
    top = 0
    if "--top" in argv:
        top = int(argv[argv.index("--top") + 1])
    done = attempted()
    cands = [c for c in pool() if c[1] not in done]
    if not cands:
        # widen to 90-100
        with open(REPORT, encoding="utf-8") as f:
            r = json.load(f)
        for u in r["units"]:
            for fn in u.get("functions", []):
                fp = fn.get("fuzzy_match_percent")
                if fp is not None and 90.0 <= fp < 95.0 and fn["name"] not in done:
                    cands.append((fp, fn["name"], u.get("name", "?")))
        cands.sort(key=lambda t: (-t[0], t[1]))
    if not cands:
        print("NO_CANDIDATES: every 90-100% function has been attempted this session")
        return 1
    for fp, name, unit in (cands[:top] if top else cands):
        print(f"{fp:7.2f}  {name}  ({unit})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
