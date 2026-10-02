#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8006E1CC.h"

extern u8 lbl_80263DA8[0x10];

/**
 * @note Address: 0x8006E1CC
 * @note Size: 0xBC
 * @note Match: 98.62% (fuzzy)
 *
 * Called as `fn_8006E1CC(0, 1, ctx)` right after `AccumulateLevelTickAndCStickDelta(0, 1, ctx)`
 * from all 3 mode-specific per-frame updates (LevelStateUpdate.c/
 * LevelStateUpdateStrokePlay.c/LevelStateUpdateAttractMode.c) - `a` is
 * always literal 0 at every call site and genuinely unused by this body
 * (confirmed via disasm: r3 is never read, only clobbered as scratch).
 *
 * No-ops unless `ctx` is non-NULL and `lbl_80263DA8[0]` (the same "active"
 * flag game/fn_8006DEA4.c's own draw call and game/GetLevelTickDelta.c's own
 * getter both gate on) is set. Adds `b` into `lbl_80263DA8`'s own +0x4
 * running accumulator, then - only once (`lbl_80263DA8[2]` is a
 * "latched" guard, never reset here) - either:
 *   - if the active player's own `(ctx + player*0xA0)+0x91` byte is
 *     negative: latches `lbl_80263DA8[2]=1` and snapshots +0x8 from that
 *     same player's +0x93 byte scaled by 0x5A/100 (a real `/100`, not a
 *     guessed magic-multiply reproduction - the disasm's `mulhw`+`srawi`+
 *     sign-adjust is the standard MWCC signed-divide-by-100 idiom for a
 *     plain source-level `/ 100`);
 *   - else (that byte non-negative, used as a player index into
 *     `g_levelData`'s own +0x2BC per-player pointer array - the same
 *     array LevelStateUpdateStrokePlay.c's own `*(PadSlot **)(ctx+0x2BC) =
 *     g_padStatus` writes player 0's slot of): if that player's pointer is
 *     non-NULL and its own +0x4 bit 0x100 is set, latches
 *     `lbl_80263DA8[2]=1` and snapshots +0x8 from the just-updated
 *     accumulator instead.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_8006DEA4_text.s) - every field offset/branch
 * polarity/the divide-by-100 idiom all verified instruction-by-instruction.
 * NonMatching, 98.62% fuzzy match (report.json) after 3 real fixes found via
 * direct disasm diffing: (1) the signed `/100` division needs the division
 * itself done in plain (signed) int before the final cast to u32 for
 * storage - casting to u32 BEFORE dividing flips MWCC to an unsigned
 * mulhwu/srwi idiom instead of retail's real signed mulhw/srawi/sign-adjust
 * one; (2) the `lbl_80263DA8` pointer must be materialized AFTER the first
 * `ctx == NULL` early-return (not hoisted above it), matching retail's own
 * instruction scheduling; (3) both early-return conditionals are 2
 * SEPARATE `if`s, not `&&`/`||`-combined (branch-duplication-adjacent
 * pattern - see project convention). The per-player pad table is indexed
 * from a base with its offset added, `((void **) (levelData + 0x2BC))[idx]`.
 * Remaining gap is a register tie-break (retail allocates r7/r6 for the
 * p-pointer/accumulator pair where this compiles to r6/r7).
 */
void fn_8006E1CC(s32 a, s32 b, void *ctx) {
    u8 *c = (u8 *) ctx;
    u8 *player;
    u32 accum;
    u8 *p;
    s8 idx;
    void *rec;

    if (c == NULL) {
        return;
    }
    p = lbl_80263DA8;
    if (p[0] == 0) {
        return;
    }
    accum = *(u32 *) (p + 4) + b;
    *(u32 *) (p + 4) = accum;

    player = c + (c[0xE] * 0xA0);
    idx = (s8) player[0x91];
    if (idx < 0) {
        if (p[2] == 0) {
            p[2] = 1;
            *(u32 *) (p + 8) = (u32) ((player[0x93] * 0x5A) / 100);
        }
    } else {
        rec = ((void **) ((u8 *) g_levelData + 0x2BC))[idx];
        if (rec != NULL && p[2] == 0 && (*(u32 *) ((u8 *) rec + 4) & 0x100)) {
            *(u32 *) (p + 8) = accum;
            p[2] = 1;
        }
    }
}
