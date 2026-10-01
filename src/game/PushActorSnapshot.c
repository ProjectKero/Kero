#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorSnapshot.h"
#include "game/GameState.h"
#include "game/QuatMath.h"

extern const f32 lbl_8029C8D8; /* 0.0f */
extern const f32 lbl_8029C8DC; /* 1.0f */

/**
 * @note Address: 0x80007420
 * @note Size: 0x144
 * @note Match: 99.44% (fuzzy)
 *
 * Adds the pose of `actor` to the level's snapshot ring buffer
 * (g_levelData+0x7B0, 64 entries, write cursor +0x800, fill count +0x802)
 * when it is the actor the level tracks (+0x294): SaveActorSnapshot's body
 * written into the next entry.
 *
 * NonMatching: register numbering only (the write cursor and the level
 * pointer swap r5/r7/r8).
 */
void PushActorSnapshot(Actor *actor, RenderSlotExtraData *extra) {
    u8 *level = (u8 *) g_levelData;
    ActorSnapshot *ring = *(ActorSnapshot **) (level + 0x7B0);

    if (ring != NULL && *(Actor **) (level + 0x294) == actor) {
        u8 writeIndex = level[0x800];
        Mtx44 m;

        level[0x800] = (writeIndex + 1) & 0x3F;
        ring += writeIndex;
        if (level[0x802] < 0x40) {
            level[0x802]++;
        }
        ring->pose = extra->pose;
        ring->animIndex = extra->animIndex;
        ring->animTime = extra->animTime;
        ring->flags = extra->flags;
        ring->rootPos = extra->rootPos;
        ring->rootDelta = extra->rootDelta;
        ring->pos = actor->pos;
        m[0][0] = actor->rot[0].x;
        m[0][1] = actor->rot[1].x;
        m[0][2] = actor->rot[2].x;
        m[0][3] = lbl_8029C8D8;
        m[1][0] = actor->rot[0].y;
        m[1][1] = actor->rot[1].y;
        m[1][2] = actor->rot[2].y;
        m[1][3] = lbl_8029C8D8;
        m[2][0] = actor->rot[0].z;
        m[2][1] = actor->rot[1].z;
        m[2][2] = actor->rot[2].z;
        m[2][3] = lbl_8029C8D8;
        m[3][0] = lbl_8029C8D8;
        m[3][1] = lbl_8029C8D8;
        m[3][2] = lbl_8029C8D8;
        m[3][3] = lbl_8029C8DC;
        Mtx44ToQuat(&ring->rot, m);
    }
}
