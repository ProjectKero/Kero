#!/usr/bin/env python3
"""PreToolUse hook for ScheduleWakeup: clamps delaySeconds to a hard
maximum so an unjustified long sleep (e.g. "no agents running, idle
cadence") can't silently burn 20-30 minutes of unattended time. See
kero_comment_discipline_valued / the /loop sleeping discussion this was
built for - the user wants long unattended runs to keep checking back
often, not vanish for a fixed long interval on a guess.

Registered in .claude/settings.json as a PreToolUse hook matched on
"ScheduleWakeup". Reads the hook JSON from stdin, and if delaySeconds
exceeds MAX_DELAY_SECONDS, rewrites it via `updatedInput` (silent
clamp, call still proceeds) rather than blocking - a stop:true call or
one already under the cap passes through untouched.
"""
import json
import sys

MAX_DELAY_SECONDS = 180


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
        }
    }))
    return 0


if __name__ == "__main__":
    sys.exit(main())
