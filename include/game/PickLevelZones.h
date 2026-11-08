#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "dolphin/types.h"
/* Picks the start and aim zones of a level from the transition parameters' mode0 and mode1 (a
 * negative mode means "choose one at random") and hides the other zone markers. Champion mode,
 * Stroke Play and Attract Mode each have this as their own function (PickCourseKinds,
 * PickStrokePlayKinds, PickAttractModeKinds). Needs the level, actor-table and random-number
 * headers the including file already has. */
static inline void PickLevelZones(void) {
    LevelData *level = g_levelData;
    s32 i;

    if (g_levelTransitionParams.mode1 >= 0 || g_levelTransitionParams.mode0 >= 0) {
        if (g_levelTransitionParams.mode1 >= 0) {
            level->aimZone = g_levelTransitionParams.mode1;
        } else {
            level->aimZone = (g_levelTransitionParams.mode0 + 1) % 3;
        }
        if (g_levelTransitionParams.mode0 >= 0) {
            level->startZone = g_levelTransitionParams.mode0;
        } else {
            level->startZone = (g_levelTransitionParams.mode1 + 1) % 3;
        }
        if (level->aimZone == level->startZone) {
            level->startZone = (level->aimZone + 1) % 3;
        }
    } else {
        level->startZone = MTRandomSmall() % 3;
        do {
            level->aimZone = MTRandomSmall() % 3;
        } while (level->startZone == level->aimZone);
    }

    (g_actorTable[3 + level->aimZone])->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
    for (i = 0; i < 3; i++) {
        if (level->aimZone != i) {
            (g_actorTable[i])->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        }
    }
}
