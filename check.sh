#!/usr/bin/env bash
# Goal check for the Kero decomp loop. See GOAL.md.
# Exit 0 = final criteria met (whole game matched + 0 extern disagreements).
# Exit 1 = build OK, work remains. Exit 2 = BROKEN (DOL mismatch / build error).
# Prints "SCORE: <n>" - higher is better.
cd "$(dirname "$0")" || exit 2

if ! ninja build/GKREB2/ok > /tmp/kero_check_ok.log 2>&1; then
    echo "BROKEN: ninja build/GKREB2/ok failed (see /tmp/kero_check_ok.log)"
    echo "SCORE: 0"
    exit 2
fi
ninja build/GKREB2/report.json > /tmp/kero_check_report.log 2>&1 || { echo "BROKEN: report.json"; echo "SCORE: 0"; exit 2; }

# Non-fatal source hygiene: cp1252-era bytes would otherwise surface as a
# UnicodeDecodeError crash inside the list-building tools, not here.
if UTF8=$(python tools/check_utf8.py 2>&1); then
    echo "utf8_audit: $UTF8"
else
    echo "WARNING: non-UTF-8 source(s) found:"
    echo "$UTF8" | sed 's/^/  /'
fi

DIS=$(python tools/scan_scattered_externs.py --disagreements-only 2>/dev/null \
      | sed -n 's/^signature disagreements.*: \([0-9]\+\).*/\1/p')
DIS=${DIS:-999}

# Loop candidate pool status (see GOAL.md / tools/loop_pick.py)
python tools/loop_pick.py --status 2>/dev/null || echo "loop_pool: (report missing)"

python - "$DIS" <<'EOF'
import json, sys
dis = int(sys.argv[1])
m = json.load(open('build/GKREB2/report.json'))['measures']
fuzzy = m.get('fuzzy_match_percent', 0.0)
code = m.get('matched_code_percent', 0.0)
fns = m.get('matched_functions', 0)
tot = m.get('total_functions', 0)
print(f"fuzzy_match_percent: {fuzzy:.4f}")
print(f"matched_code_percent: {code:.4f}")
print(f"matched_functions: {fns}/{tot}")
print(f"extern_signature_disagreements: {dis}")
# 1 point per 0.01% fuzzy, 1 point per 0.01% matched code, -25 per disagreement
score = int(round(fuzzy * 100)) + int(round(code * 100)) - 25 * dis
print(f"SCORE: {score}")
sys.exit(0 if (dis == 0 and code >= 100.0) else 1)
EOF
