#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/InitRumbleChannelPattern.h"

/**
 * @note Address: 0x8013F764
 * @note Size: 0x54
 * @note Match: 76.86% (fuzzy)
 *
 * Sibling of game/InitSmoothedRumbleValue.c: initializes channel `b` of the 4-entry
 * `a` array (each entry 0x24 bytes, `a`+b*0x24+4 is the entry's own
 * base) to a hardcoded waveform pattern (waveform-index field at +0x0
 * bits 1-7 set to 1, i.e. table slot 0 - see game/fn_8013F894.c's own
 * doc comment for the table), clears the "active" bit, zeroes +0x2,
 * and stores `c`/`d`/`e`/`f` into the rate-up/rate-down/max/min fields
 * (+0x14/+0x18/+0x20/+0x1C), with `f` also duplicated into the current
 * level field +0x10 (matches ground-truth disasm: f4 is stored to both
 * +0x1c and +0x10). Called from game/UpdateChampionSwingPhase.c, game/UpdateHoleCompletionMovementState.c,
 * game/UpdateYWindowMovementState.c, game/UpdateYBlendMovementState.c, game/UpdateCorridorFollowMovementState.c,
 * game/DispatchAttractModeAimReaction.c - see game/InitRumbleChannelPattern.h's own doc comment for
 * known bugs in several of those callers' local externs, not yet swept.
 *
 * NonMatching, 18 real diffs - the "TRUE 100%" claim here was never
 * actually rawdiff-verified and was false; corrected 2026-09-10 after a
 * report.json audit found the whole fn_8013F7xx-fn_8013FBxx cluster
 * (7 siblings, all from the same unverified m2c_sweep batch) carrying
 * the same false claim - see InitSmoothedRumbleValue.c's own comment for the first
 * instance found. Control flow/field offsets believed correct (not
 * independently re-derived this pass); real residual not yet
 * characterized.
 */
void InitRumbleChannelPattern(void *a, s32 b, f32 c, f32 d, f32 e, f32 f) {
    void *elem;
    u8 flags;

    if (a) {
        elem = (u8 *) a + b * 0x24 + 4;
        flags = M2C_FIELD(elem, u8 *, 0) & 1;
        M2C_FIELD(elem, u8 *, 0) = flags | 2;
        flags = M2C_FIELD(elem, u8 *, 0) & 0xFE;
        M2C_FIELD(elem, u8 *, 0) = flags;
        M2C_FIELD(elem, s8 *, 2) = 0;
        M2C_FIELD(elem, f32 *, 0x14) = c;
        M2C_FIELD(elem, f32 *, 0x18) = d;
        M2C_FIELD(elem, f32 *, 0x20) = e;
        M2C_FIELD(elem, f32 *, 0x1C) = f;
        M2C_FIELD(elem, f32 *, 0x10) = f;
        M2C_FIELD(elem, s8 *, 3) = 0;
    }
}
