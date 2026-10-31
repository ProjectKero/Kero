#include <stddef.h>

#include "game/SpawnGlowRingNode.h"
#include "game/ActorTreeOps.h"
#include "game/ParticleTasks.h"
#include "game/ParticleTask.h"
#include "game/GlowRings.h"
#include "game/Actor.h"


/**
 * @note Address: 0x800698DC
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Builds the level's glow-ring node (LevelData.glowRingNode): a particle
 * node whose one item is a paused task drawn by DrawGlowRings (draw kind
 * 0xB), with TickFadeOutCountdown running its timer down. ShowGlowRingsAt
 * places and starts it.
 */
Actor *SpawnGlowRingNode(void) {
    Actor *node = AllocActor(ACTOR_TYPE_PARTICLE, 0, -1);

    if (node != NULL) {
        ParticleTask *task = AllocTask(0x40, 0, (TaskTickFn) TickFadeOutCountdown, 0, 0x70);

        if (task != NULL) {
            task->bounds = node;
            task->flags = PARTICLE_TASK_PAUSED;
            task->liveCount = 0;
            task->kind = 0xB;
        }
        node->particleTasks[0] = (struct ParticleTask *) task;
        node->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
    }
    return node;
}
