#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/MTRandom.h"
#include "game/PickStrokePlayKinds.h"

/**
 * @note Address: 0x800905C0
 * @note Size: 0x200
 *
 * Stroke play's scene-load callback (passed to fn_800AD458 by its level
 * state). The same code as attract mode's PickAttractModeKinds
 * (game/AttractMode.c): picks the kind/sub-kind pair at
 * `g_levelData+0x2CE`/`+0x2CF` from the transition params' mode0/mode1
 * when either is set (filling in the other so the two differ), otherwise
 * two distinct random values 0-2. Then sets flags 0x20000040 on render slot
 * 3 + sub-kind and on every slot 0-2 other than the sub-kind's.
 */
void PickStrokePlayKinds(void) {
    u8 *level = (u8 *) g_levelData;
    s32 i;

    if (g_levelTransitionParams.mode1 >= 0 || g_levelTransitionParams.mode0 >= 0) {
        if (g_levelTransitionParams.mode1 >= 0) {
            level[0x2CF] = g_levelTransitionParams.mode1;
        } else {
            level[0x2CF] = (g_levelTransitionParams.mode0 + 1) % 3;
        }
        if (g_levelTransitionParams.mode0 >= 0) {
            level[0x2CE] = g_levelTransitionParams.mode0;
        } else {
            level[0x2CE] = (g_levelTransitionParams.mode1 + 1) % 3;
        }
        if (level[0x2CF] == level[0x2CE]) {
            level[0x2CE] = (level[0x2CF] + 1) % 3;
        }
    } else {
        level[0x2CE] = MTRandomSmall() % 3;
        do {
            level[0x2CF] = MTRandomSmall() % 3;
        } while (level[0x2CE] == level[0x2CF]);
    }

    ((Actor *) g_renderSlotHandleTable[3 + level[0x2CF]])->flags |= 0x20000000 | 0x40;
    for (i = 0; i < 3; i++) {
        if (level[0x2CF] != i) {
            ((Actor *) g_renderSlotHandleTable[i])->flags |= 0x20000000 | 0x40;
        }
    }
}
