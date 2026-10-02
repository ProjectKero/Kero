#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/CallPerEligiblePlayerSlot.h"
#include "game/TickActorTrailPools.h"

/**
 * @note Address: 0x8008A758
 * @note Size: 0x78
 * @note Match: 100.00% (fuzzy)
 *
 * Called from LevelStateUpdate.c right alongside its own sibling
 * DrawPlayerParticleItems (same `g_levelData+0x2A8` 4-slot per-player pointer array
 * loop shape). `ctx` is unused. `scene` is really a pointer value
 * (forwarded as-is to TickActorTrailPools), but kept as the existing `s32` per
 * project convention - see DrawPlayerParticleItems's own identical
 * note on why (the scattered `g_scene` extern is `s32` project-wide).
 *
 * For each of the 4 player slots, if non-NULL and that player's own +0x10
 * bit 0x20000000 is CLEAR, calls `TickActorTrailPools(scene, player)`; the player
 * pointer is still in r4 from the flag check, so retail passes it without
 * an instruction.
 */
void CallPerEligiblePlayerSlot(void *ctx, s32 scene) {
    s32 i;

    for (i = 0; i < 4; i++) {
        void *player = *(void **) ((u8 *) g_levelData + i * 4 + 0x2A8);
        if (player != NULL && (*(u32 *) ((u8 *) player + 0x10) & 0x20000000) == 0) {
            TickActorTrailPools((Scene *) scene, (Actor *) player);
        }
    }
}
