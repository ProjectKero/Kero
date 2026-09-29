#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/TrailPool.h"
#include "game/fn_80136918.h"
#include "game/fn_8002299C.h"

extern const f32 lbl_8029CBC0; /* +FLT_MAX: an empty extent's minimum */
extern const f32 lbl_8029CBC4; /* -FLT_MAX: and its maximum */

/**
 * @note Address: 0x8002299C
 * @note Size: 0x1F0
 * @note Match: 100% (fuzzy)
 *
 * Steps the four trail pools an actor keeps (the table at actor+0x68, see
 * fn_8003B620) by the scene's frame time. The actor's extents (vecA/vecB)
 * start out empty; a pool that has flag 0x20 in its +0x18 is stepped with the
 * extents emptied again, so it can grow them from its particles, and its result
 * is moved by the actor's position and merged with what was there before.
 * Then flags the first type 2 actor in the actor's sibling list, unless it is
 * the scene's own root, with 0x01000000. Returns 0.
 */
s32 fn_8002299C(Scene *scene, Actor *actor) {
    s32 i;
    Actor *sibling;
    Vec oldMin;
    Vec oldMax;

    actor->vecA.x = lbl_8029CBC0;
    actor->vecA.y = lbl_8029CBC0;
    actor->vecA.z = lbl_8029CBC0;
    actor->vecB.x = lbl_8029CBC4;
    actor->vecB.y = lbl_8029CBC4;
    actor->vecB.z = lbl_8029CBC4;
    for (i = 0; i < 4; i++) {
        TrailPool *pool = *(TrailPool **) ((u8 *) actor + i * 4 + 0x68);

        if (pool != NULL) {
            if (pool->unk18 & 0x20) {
                oldMin = actor->vecA;
                oldMax = actor->vecB;
                actor->vecA.x = lbl_8029CBC0;
                actor->vecA.y = lbl_8029CBC0;
                actor->vecA.z = lbl_8029CBC0;
                actor->vecB.x = lbl_8029CBC4;
                actor->vecB.y = lbl_8029CBC4;
                actor->vecB.z = lbl_8029CBC4;
                fn_80136918(pool, scene->frameDt);
                AddVecInPlace(&actor->vecA, &actor->pos);
                AddVecInPlace(&actor->vecB, &actor->pos);
                if (actor->vecA.x > oldMin.x) {
                    actor->vecA.x = oldMin.x;
                }
                if (actor->vecA.y > oldMin.y) {
                    actor->vecA.y = oldMin.y;
                }
                if (actor->vecA.z > oldMin.z) {
                    actor->vecA.z = oldMin.z;
                }
                if (actor->vecB.x < oldMax.x) {
                    actor->vecB.x = oldMax.x;
                }
                if (actor->vecB.y < oldMax.y) {
                    actor->vecB.y = oldMax.y;
                }
                if (actor->vecB.z < oldMax.z) {
                    actor->vecB.z = oldMax.z;
                }
            } else {
                fn_80136918(pool, scene->frameDt);
            }
        }
    }
    for (sibling = (Actor *) actor->next; sibling != NULL; sibling = (Actor *) sibling->next) {
        if (sibling->type == 2) {
            if ((void *) sibling != scene->poolNodeListHead) {
                sibling->flags |= 0x01000000;
            }
            break;
        }
    }
    return 0;
}
