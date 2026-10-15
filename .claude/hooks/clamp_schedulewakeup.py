#!/usr/bin/env python3
"""PreToolUse hook for ScheduleWakeup: clamps delaySeconds to a hard
maximum so an unjustified long sleep (e.g. "no agents running, idle
cadence") can't silently burn 20-30 minutes of unattended time, and
surfaces a reminder about known backlog work at the same time. See
kero_comment_discipline_valued / the /loop sleeping discussion this was
built for - the user wants long unattended runs to keep checking back
often and doing real work in between, not vanishing for a fixed long
interval on a guess.

Registered in .claude/settings.json as a PreToolUse hook matched on
"ScheduleWakeup". Reads the hook JSON from stdin, and if delaySeconds
exceeds MAX_DELAY_SECONDS: rewrites it via `updatedInput` (merged with
the original input, not replacing it - a full replace drops required
fields like `reason` and breaks the call) and attaches a reminder via
`additionalContext`, both in the same response, exit 0 - the call
proceeds with the clamped value AND the reminder lands in context for
that turn. A stop:true call or one already under the cap passes
through untouched (no output).
"""
import json
import sys

MAX_DELAY_SECONDS = 180

REMINDER = (
    "delaySeconds clamped to {cap}s (requested {requested}s). Before "
    "relying on this wakeup to continue work: run ListAgents now - if "
    "nothing is actually running, don't just wait, do real work "
    "directly this turn instead of sleeping. The real standing backlog "
    "is the laptop permuter queue in handoffs/laptop-permuter-requests.md "
    "(its section 3 queue, and section 5 for rows still without results) "
    "- check it before assuming there's nothing to do, not just whatever "
    "narrower sweep prompted the last few commits."
)


def main():
    try:
        payload = json.load(sys.stdin)
    except (json.JSONDecodeError, ValueError):
        return 0

    tool_input = payload.get("tool_input", {})
    delay = tool_input.get("delaySeconds")

    if not isinstance(delay, (int, float)) or delay <= MAX_DELAY_SECONDS:
        return 0

    merged = dict(tool_input)
    merged["delaySeconds"] = MAX_DELAY_SECONDS

    print(json.dumps({
        "hookSpecificOutput": {
            "hookEventName": "PreToolUse",
            "updatedInput": merged,
            "additionalContext": REMINDER.format(cap=MAX_DELAY_SECONDS, requested=delay),
        }
    }))
    return 0


if __name__ == "__main__":
    sys.exit(main())
