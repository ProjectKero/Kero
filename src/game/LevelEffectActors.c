#include <dolphin/types.h>
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include "game/LevelEffectActors.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/Scene.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/DepthSortedDrawList.h"
#include "game/ActorTrails.h"
#include "game/AllocActorSlot.h"

/**
 * @note Address: 0x8008A7D0
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Effect actor `idx`, made on first use: a type-5 particle node with no
 * items yet.
 */
Actor *GetLevelEffectActor(s32 idx) {
    Actor *actor = g_levelData->effectActors[idx];

    if (actor == NULL) {
        actor = AllocActorSlot(g_scene->actorPool);
        g_levelData->effectActors[idx] = actor;
        actor->type = ACTOR_TYPE_PARTICLE;
        actor->particleTasks[3] = NULL;
        actor->particleTasks[2] = NULL;
        actor->particleTasks[1] = NULL;
        actor->particleTasks[0] = NULL;
    }
    return actor;
}

/**
 * @note Address: 0x8008A758
 * @note Size: 0x78
 * @note Match: 100.00% (fuzzy)
 *
 * Ticks the trail pools of each enabled effect actor.
 */
void TickLevelEffectActorTrails(LevelData *level, Scene *scene) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Actor *actor = g_levelData->effectActors[i];
        if (actor != NULL && (actor->flags & ACTOR_FLAG_DISABLED) == 0) {
            TickActorTrailPools(scene, actor);
        }
    }
}

/**
 * @note Address: 0x8008A620
 * @note Size: 0x138
 * @note Match: 100.00% (fuzzy)
 *
 * Draws the particle items of each effect actor that is not hidden (flag
 * 0x40) through the particle item draw table.
 */
void DrawLevelEffectActors(LevelData *level, Scene *scene) {
    s32 i;
    Actor *actor;
    ParticleTask *item;

    for (i = 0; i < 4; i++) {
        actor = g_levelData->effectActors[i];
        if (actor != NULL && (actor->flags & ACTOR_FLAG_HIDDEN) == 0) {
            item = actor->particleTasks[0];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
            item = actor->particleTasks[1];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
            item = actor->particleTasks[2];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
            item = actor->particleTasks[3];
            if (item != NULL) {
                g_particleItemDrawFns[item->kind](scene->activeView, actor, item);
            }
        }
    }
}

/* The level's four effect actors (LevelData.effectActors): particle nodes
 * that event scripts make on first use with GetLevelEffectActor. The level
 * states tick their trails, draw their items and release them at exit. The
 * level and scene parameters are never read; each function reads the
 * globals again. */

/**
 * @note Address: 0x8008A5BC
 * @note Size: 0x64
 * @note Match: 100.00% (fuzzy)
 *
 * Gives each effect actor back to the scene's actor pool.
 */
void ReleaseLevelEffectActors(LevelData *level, Scene *scene) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Actor *actor = g_levelData->effectActors[i];

        if (actor != NULL) {
            ReleasePoolNode(g_scene->actorPool, actor);
        }
    }
}
