#include <dolphin/types.h>

/**
 * @note Address: 0x80032D40
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Appends one keyframe to an actor's keyframe-timer sub-object at
 * arg0's own +0x74 - the same object StepTextureKeyframeMotion receives as its own
 * `arg1` and reads via `ctx = arg1+0x10`, and that
 * ResetActorSubStateAt0x10 resets before this function is first
 * called for a given actor. Unlike the geographically adjacent
 * fn_80032AC0/StepTextureKeyframeMotion/fn_80032DE4, this is not itself a case handler
 * of the UpdateMotionNode opcode dispatcher - its sole caller is a loop in
 * fn_8004CF58 that runs once per newly-spawned actor, walking a
 * `g_motionTrailBuffer` global table and calling
 * `fn_80032D40(newActor, entry->dataPtr, entry->duration)` once per
 * entry.
 *
 * Stores `arg1` into a per-actor pointer array at +0x34 indexed by a
 * running "entries added so far" counter at +0x51 (reset to 0 by
 * ResetActorSubStateAt0x10, incremented here every call - distinct
 * from StepTextureKeyframeMotion's own `keyCount` at +0x2c). Builds StepTextureKeyframeMotion's
 * cumulative-duration table one entry at a time: the first call writes
 * `farg0` directly to +0x18 (thresholds[1] - thresholds[0] at +0x14
 * stays implicitly 0); every later call instead adds `farg0` onto the
 * previous entry's cumulative total.
 */
typedef struct fn_80032D40_Sub {
    u8 pad18[0x18];
    f32 thresholds1[1]; /* +0x18, aliases StepTextureKeyframeMotion's thresholds[i+1], indexed */
    u8 pad1c[0x18];
    void *entries[1]; /* +0x34, indexed */
} fn_80032D40_Sub;

void fn_80032D40(void *arg0, void *arg1, f32 farg0) {
    u8 *sub = *(u8 **) ((u8 *) arg0 + 0x74);
    fn_80032D40_Sub *subS = (fn_80032D40_Sub *) sub;
    u8 count;

    subS->entries[sub[0x51]] = arg1;

    count = sub[0x51];
    if (count == 0) {
        subS->thresholds1[count] = farg0;
    } else {
        *(f32 *) (sub + 0x18 + count * 4) = *(f32 *) (sub + 0x14 + count * 4) + farg0;
    }

    sub[0x51] = sub[0x51] + 1;
}
