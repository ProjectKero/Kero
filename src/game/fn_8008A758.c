#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8008A758.h"

extern void fn_8002299C(void *actorManager);

/**
 * @note Address: 0x8008A758
 * @note Size: 0x78
 *
 * Called from LevelStateUpdate.c right alongside its own sibling
 * fn_8008A620 (same `g_levelData+0x2A8` 4-slot per-player pointer array
 * loop shape). `ctx` is confirmed genuinely unused (never read in the
 * disasm, only `r4`/`actorManager` is saved in the prologue). `actorManager`
 * is really a pointer value (forwarded as-is to fn_8002299C), but kept as
 * the existing `s32` per project convention - see fn_8008A620's own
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
 * mask/loop bound verified. NonMatching, 99.5% fuzzy match - the sole
 * residual is `player` landing in r3 here vs retail's r4 (a single
 * register tie-break cascading into 3 words); tried reordering the
 * address-arithmetic and local-declaration order, neither moved it - not
 * chased further.
 */
void fn_8008A758(void *ctx, s32 actorManager) {
    void *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = *(void **) ((u8 *) g_levelData + i * 4 + 0x2A8);
        if (player != NULL && (*(u32 *) ((u8 *) player + 0x10) & 0x20000000) == 0) {
            fn_8002299C((void *) actorManager);
        }
    }
}
