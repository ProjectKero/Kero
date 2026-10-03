#include <dolphin/types.h>
#include "game/SpawnGlowRingNode.h"
#include "game/AllocActor.h"
#include "game/AllocTask.h"
#include "game/ParticleTask.h"
#include "game/TickFadeOutCountdown.h"


/**
 * @note Address: 0x800698DC
 * @note Size: 0x98
 * @note Match: 100% (fuzzy)
 *
 * Builds the level's glow-ring node (LevelData.glowRingNode): a particle
 * node whose one item is a paused task drawn by DrawGlowRings (draw kind
 * 0xB), with TickFadeOutCountdown running its timer down. ShowGlowRingsAt
 * places and starts it.
 */
Actor *SpawnGlowRingNode(void) {
    Actor *node = AllocActor(5, 0, -1);

    if (node != NULL) {
        ParticleTask *task = AllocTask(0x40, 0, TickFadeOutCountdown, 0, 0x70);

        if (task != NULL) {
            task->bounds = node;
            task->flags = PARTICLE_TASK_PAUSED;
            task->liveCount = 0;
            task->field0C = 0xB;
        }
        node->particleItems[0] = (struct ParticleItem *) task;
        node->flags &= ~(ACTOR_FLAG_DISABLED | 0x40);
    }
    return node;
}
