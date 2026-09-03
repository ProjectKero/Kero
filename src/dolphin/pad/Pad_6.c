#include <dolphin/types.h>
#include <dolphin/pad.h>

typedef struct PADClampRegion {
    u8 minTrigger;
    u8 maxTrigger;
    s8 minStick;
    s8 maxStick;
    s8 xyStick;
    s8 minSubstick;
    s8 maxSubstick;
    s8 xySubstick;
    s8 radStick;
    s8 radSubstick;
} PADClampRegion;

/* real SDK constant table, byte-verified against pikmin2's real
 * Padclamp.c ClampRegion (exact SDK build match, see
 * kero_pikmin2_sdk_match memory) - raw bytes at this address are
 * 1E B4 0F 48 28 0F 3B 1F 38 2C, matching {30,180,15,72,40,15,59,31,56,44}
 * field-for-field. */
static const PADClampRegion ClampRegion = {
    30, 180,
    15, 72, 40,
    15, 59, 31,
    56, 44,
};

/**
 * TRUE 100% (raw_bytes_match, 0/50 diffs) - direct port of pikmin2's real
 * Padclamp.c ClampStick, the classic elliptical dead-zone stick clamp
 * (sign-extract, per-axis dead-zone subtract, then cross-multiply scale
 * toward the xy/max ellipse). Was 96.4%/56 raw diffs despite being a
 * verbatim logic port - the previous "Matching" status on this file was
 * WRONG (raw_bytes_match had never actually been checked; see
 * kero_agent_false_matching_claims_incident memory). Root cause: pikmin2's
 * real source declares every local `int`, not `s32` - this project's
 * `s32`-everywhere convention flipped MWCC's -O4 register allocation
 * throughout the whole function (kero_mwcc_typedef_register_alloc memory
 * class); switching x/y/signX/signY/d back to `int` to match pikmin2's
 * literal source closed every diff.
 */
static void ClampStick(s8 *px, s8 *py, s8 max, s8 xy, s8 min) {
    int x = *px;
    int y = *py;
    int signX;
    int signY;
    int d;

    if (0 <= x) {
        signX = 1;
    } else {
        signX = -1;
        x = -x;
    }

    if (0 <= y) {
        signY = 1;
    } else {
        signY = -1;
        y = -y;
    }

    if (x <= min) {
        x = 0;
    } else {
        x -= min;
    }
    if (y <= min) {
        y = 0;
    } else {
        y -= min;
    }

    if (x == 0 && y == 0) {
        *px = *py = 0;
        return;
    }

    if (xy * y <= xy * x) {
        d = xy * x + (max - xy) * y;
        if (xy * max < d) {
            x = (s8) (xy * max * x / d);
            y = (s8) (xy * max * y / d);
        }
    } else {
        d = xy * y + (max - xy) * x;
        if (xy * max < d) {
            x = (s8) (xy * max * x / d);
            y = (s8) (xy * max * y / d);
        }
    }

    *px = (s8) (signX * x);
    *py = (s8) (signY * y);
}

/**
 * Direct port of pikmin2's real Padclamp.c ClampTrigger - matches its own
 * `inline` declaration.
 */
static inline void ClampTrigger(u8 *trigger, u8 min, u8 max) {
    if (*trigger <= min) {
        *trigger = 0;
    } else {
        if (max < *trigger) {
            *trigger = max;
        }
        *trigger -= min;
    }
}

/**
 * True 100% - direct port of pikmin2's real Padclamp.c PADClamp (verbatim
 * structural match, confirmed via m2c before writing).
 */
void PADClamp(PADStatus *status) {
    s32 i;

    for (i = 0; i < PAD_CHANMAX; i++, status++) {
        if (status->err != PAD_ERR_NONE) {
            continue;
        }

        ClampStick(&status->stickX, &status->stickY, ClampRegion.maxStick, ClampRegion.xyStick, ClampRegion.minStick);
        ClampStick(&status->substickX, &status->substickY, ClampRegion.maxSubstick, ClampRegion.xySubstick, ClampRegion.minSubstick);
        ClampTrigger(&status->triggerLeft, ClampRegion.minTrigger, ClampRegion.maxTrigger);
        ClampTrigger(&status->triggerRight, ClampRegion.minTrigger, ClampRegion.maxTrigger);
    }
}
