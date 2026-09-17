#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/CallPerEligiblePlayerSlot.h"

extern void fn_8002299C(void *actorManager);

/**
 * @note Address: 0x8008A758
 * @note Size: 0x78
 * @note Match: 99.67%
 *
 * Called from LevelStateUpdate.c right alongside its own sibling
 * DispatchPlayerSubObjectsByKind (same `g_levelData+0x2A8` 4-slot per-player pointer array
 * loop shape). `ctx` is confirmed genuinely unused (never read in the
 * disasm, only `r4`/`actorManager` is saved in the prologue). `actorManager`
 * is really a pointer value (forwarded as-is to fn_8002299C), but kept as
 * the existing `s32` per project convention - see DispatchPlayerSubObjectsByKind's own
 * identical note on why (the scattered `g_actorManager` extern is `s32`
 * project-wide, ~31 call sites, out of scope to retype here).
 *
 * For each of the 4 player slots, if non-NULL and that player's own +0x10
 * bit 0x20000000 is CLEAR, calls `fn_8002299C(actorManager)` (still
 * undecompiled - only a bare 0-arg jump-table placeholder extern exists
 * elsewhere, game/sweep_data/sweep_data_80164714.c, unrelated to this real
 * 1-arg call shape).
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_8008A4F8_text.s) - every field offset/bit
 * mask/loop bound verified. NonMatching, 99.67% fuzzy match (up from 99.5%
 * after this pass). Declaring the return type `s32` (per the project's
 * return-type-register-perturbation lever - no actual `return` statement
 * needed, ABI-safe since every call site discards the result) plus
 * block-scoping `player` to the loop body together shrank the residual
 * from 3 differing words to 2: retail keeps the `g_levelData` base pointer
 * in r3 and the loaded slot pointer in r4 across the `lwzx`; this still
 * reuses one register (r4) for both. A dedicated single-function permuter
 * run (2 back-to-back foreground sessions, ~140k total iterations/~20min,
 * genetic mode, -j 18) plateaued at the same 2-word residual (best score
 * 10 vs base 15, no score-0 candidate found) - tried declaration-order
 * swaps, a named `g_levelData` temp, and `int`/`s32` return-type variants,
 * none closed it further. Not chased further.
 */
s32 CallPerEligiblePlayerSlot(void *ctx, s32 actorManager) {
    s32 i;

    for (i = 0; i < 4; i++) {
        void *player = *(void **) ((u8 *) g_levelData + i * 4 + 0x2A8);
        if (player != NULL && (*(u32 *) ((u8 *) player + 0x10) & 0x20000000) == 0) {
            fn_8002299C((void *) actorManager);
        }
    }
}
