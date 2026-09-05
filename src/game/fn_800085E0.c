#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/fn_800A2114.h"
#include "game/fn_800A1E9C.h"

extern f32 lbl_8029C8C8; /* confirmed 0.5f constant, .sdata2:0x8029C8C8 */
extern f32 lbl_8029C8D8; /* confirmed 0.0f constant, .sdata2:0x8029C8D8 - same
                             reset value SetLevelSubState.c's own +0x70C write uses */

/**
 * @note Address: 0x800085E0
 * @note Size: 0x104
 * NonMatching (93.9% fuzzy), 1/260 bytes differ (raw byte comparison
 * against orig/GKREB2/sys/main.dol): the `lwz r9, g_levelData@sda21(r0)` load's
 * own 16-bit SDA displacement is off by 0x10 (retail -0x7c10, ours
 * -0x7c00) - the same already-accepted "our .sbss layout diverges from
 * retail's" class of gap as most other NonMatching landings in this
 * project (see e.g. VIConfigure's own comment), not a logic error.
 *
 * `LevelSubStateFn table[11]` (game/LevelStateUpdate.c's own `table` at
 * `lbl_80164760+0x14`, indexed directly by `g_levelData[0]` - confirmed
 * via a raw DOL byte scan: 0x800085E0's own address appears EXACTLY once
 * anywhere in main.dol, as the LAST of that table's 12 consecutive words,
 * i.e. real sub-state index 11, NOT 4 despite this function's own body
 * passing the literal 4 into `fn_800A2114` below - that 4 is `fn_800A2114`'s
 * unrelated "record type" selector, a numeric coincidence with no
 * connection to the level sub-state enum (state 4's own real handler is
 * `table[4]` = 0x80009F24, a completely different, still-undecompiled
 * function). No direct `bl` caller exists (confirmed via `find_bl_callers`
 * against this address - zero hits) and no `lis`/`addi` address-taken
 * pair either - reached purely through this one data table's indirect
 * `bctrl` dispatch, exactly like sibling sub-state handlers.
 *
 * Two-phase per-frame body, gated by `ctx+2` (the "phase" scratch byte
 * `SetLevelSubState` zeroes on every sub-state transition):
 *
 * Phase 0 (first frame in this sub-state): records the CURRENTLY active
 * player (`g_levelData[0xE]`) as the next entry in `g_levelData`'s
 * finisher-order list at `g_levelData+0x10+g_levelData[0xD]` (confirmed
 * sibling of the "explicit index list at g_levelData+0x10.." already
 * documented in game/LevelStateExit.c), increments that finisher count
 * (`+0xD`), and marks that player's own `PlayerRecord.field0x16` (the
 * "draw other players" visibility flag - see game/GameState.h) so the
 * per-frame draw loop stops rendering them - i.e. this really is "a
 * player just finished, take them off the course and log their finish
 * order." Also writes the literal 4 to `ctx+0x778` - a scratch field
 * game/LevelStateUpdate.c separately documents being read back against
 * the literal 6 while sub-state 6 is active; the relationship (if any)
 * between these two different literal writes to the same shared field is
 * NOT resolved here. Rebuilds record-type 4's ~0x88-byte curve/range
 * descriptor into this level's already-allocated "resolved course handle"
 * (`*(void**)(ctx+0x85F4)`, see game/LevelStateExit.c/AccumulateOptionalFloat.c
 * for that handle's other confirmed uses) via `fn_800A2114`, resets the
 * sub-state's own `+0x70C` float timer to 0.0f (redundant with
 * `SetLevelSubState`'s own reset - kept faithful to real disasm, not an
 * m2c artifact), then advances the phase to 1.
 *
 * Phase 1 (every subsequent frame): accumulates the per-frame delta time
 * (`dt`, this function's real 4th argument - see below) into `+0x70C`
 * until it reaches >= 0.5s (`lbl_8029C8C8`, via the standard
 * `fcmpo`+`cror eq,gt,eq` ">=" idiom), then plays UI sound 0x174 and
 * advances the phase again (past 1, so this branch never re-fires).
 *
 * Every frame regardless of phase: calls `fn_800A1E9C` on that SAME
 * resolved-course handle - the real confirmed list-walker for the
 * `fn_800A2114`/`MaybeAppendCurveSampleRef` descriptor family (see
 * `fn_800A1E9C`'s own header for the full writeup) - and once it reports
 * TRUE, OR-s `0x10000000` into `ctx+4` and returns 0; otherwise returns
 * -1. Per `MaybeUpdateLevelState`'s own dispatch code, a non-negative,
 * different-from-current return value would drive a sub-state
 * transition - but 0 here is LESS than every real state value this
 * table's `ctx[0]==0` branch would ever hold except state 0 itself, and
 * the only other return, -1, is explicitly rejected by that dispatcher's
 * `newState >= 0` check - so in practice this handler's return value
 * never itself drives a transition; the completion signal really lives
 * in the `ctx+4` flag bit, presumably polled by some other still-unfound
 * piece of code (not chased further this pass).
 *
 * Real signature is `LevelSubStateFn` (`s32 (*)(void*, PadSlot*, void*,
 * f32)`, see game/LevelStateUpdate.c) - only `ctx` (arg0/r3) and `dt`
 * (arg3/f1) are ever read; `pad`/`table` are dead, matching this
 * function's own real disasm (only r3 and f1 referenced, r4/r5 never
 * touched) - CONFIRMED not an m2c artifact: real ground-truth disasm
 * reads register f1 with NO preceding `lfs` anywhere in this function,
 * which only makes sense if f1 already holds a real value on entry, i.e.
 * a 4th (float) parameter, per the PPC EABI's independent int/float
 * argument register files.
 *
 * NOT a list-value reader itself - like every other confirmed link in
 * this chain so far, this function only asks fn_800A1E9C a yes/no
 * question about the descriptor's pointer list; see that function's own
 * header for the real per-record field reads (5 signed 16-bit
 * "milestone" halfwords per referenced record, NOT the 44-byte
 * SweepCurveSample's own valueA/valueB/key/flags shape) - still no
 * float/color-ramp/arc-length evidence anywhere in this chain, so the
 * "rainbow ballistic trajectory arc" hypothesis remains unsupported at
 * this level too.
 */
s32 fn_800085E0(void *arg0, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) arg0;

    if (ctx[2] == 0) {
        u8 *ld = (u8 *) g_levelData;

        ld[ld[0xD] + 0x10] = ld[0xE];
        ((PlayerRecord *) ld)[ld[0xE]].field0x16 = 1;
        ld[0xD] = ld[0xD] + 1;
        ctx[0x778] = 4;
        fn_800A2114(*(void **) (ctx + 0x85F4), 4, 0);
        *(f32 *) (ctx + 0x70C) = lbl_8029C8D8;
        ctx[2] = ctx[2] + 1;
    } else if (ctx[2] == 1) {
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029C8C8) {
            MaybePlayUISound(0x174);
            ctx[2] = ctx[2] + 1;
        }
    }

    if (fn_800A1E9C(*(void **) (ctx + 0x85F4)) != 0) {
        *(u32 *) (ctx + 4) |= 0x10000000;
        return 0;
    }
    return -1;
}
