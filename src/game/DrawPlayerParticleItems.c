#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/DrawPlayerParticleItems.h"
#include "game/ReleasePlayerParticleItems.h"
#include "game/Scene.h"
#include "game/PoolNodeList.h"
#include "game/DepthSortedDrawList.h"

/* Real .sbss global holding a pointer to the level data blob - same
 * symbol game/ReleasePlayerParticleItems.c's own real callers (game/ChampionLevelState.c/
 * game/LevelStateExitAttractMode.c/game/StrokePlayLevelState.c) already
 * pass in as `ctx`, but this function's own real body independently
 * re-reads it via its own sda21 slot rather than through the incoming
 * parameter (confirmed via ground-truth disasm - `ctx` is provably dead,
 * overwritten before ever being read). */

/**
 * @note Address: 0x8008A5BC
 * @note Size: 0x64
 * @note Match: 100.00% (fuzzy)
 *
 * Releases up to 4 pool nodes cached in `g_levelData`'s own +0x2A8..
 * +0x2B4 word array - the SAME per-player pointer array this file's
 * own DrawPlayerParticleItems reads (confirmed sibling): each
 * non-NULL entry goes back to the scene's actor pool.
 * Neither of this function's own 2 formal parameters is actually read
 * (both `ctx`/`scene` are dead - confirmed via ground-truth
 * disasm, the body independently re-reads g_levelData/g_scene
 * via their own sda21 slots) - kept per the header's own already-
 * established signature, matching all 3 real callers' deliberate
 * (if unread) argument setup. Was previously unclaimed, address-
 * contiguous right before this file's own DrawPlayerParticleItems.
 */
void ReleasePlayerParticleItems(void *ctx, s32 scene) {
    s32 i;

    for (i = 0; i < 4; i++) {
        void *node = *(void **) ((u8 *) g_levelData + 0x2A8 + i * 4);

        if (node != NULL) {
            ReleasePoolNode(g_scene->actorPool, node);
        }
    }
}

/**
 * @note Address: 0x8008A620
 * @note Size: 0x138
 *
 * For each of the 4 player slots in `g_levelData`'s +0x2A8 pointer array,
 * skips a NULL player or one with flags bit 0x40 set, then draws each
 * of the player node's 4 particle items that is present through
 * the particle item draw table, `lbl_8024FC50[item->kind](view,
 * player, item)`. `ctx` is never read.
 */
void DrawPlayerParticleItems(void *ctx, Scene *scene) {
    s32 i;
    Actor *player;
    ParticleItem *item;

    for (i = 0; i < 4; i++) {
        player = *(Actor **) ((u8 *) g_levelData + 0x2A8 + i * 4);
        if (player != NULL && (player->flags & 0x40) == 0) {
            item = player->particleItems[0];
            if (item != NULL) {
                lbl_8024FC50[item->kind](scene->activeView, player, item);
            }
            item = player->particleItems[1];
            if (item != NULL) {
                lbl_8024FC50[item->kind](scene->activeView, player, item);
            }
            item = player->particleItems[2];
            if (item != NULL) {
                lbl_8024FC50[item->kind](scene->activeView, player, item);
            }
            item = player->particleItems[3];
            if (item != NULL) {
                lbl_8024FC50[item->kind](scene->activeView, player, item);
            }
        }
    }
}
