#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/PoolNodeList.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/fn_8004A284.h"

extern u8 lbl_80168800[];
extern const f32 lbl_8029D470; /* 0.0f */
extern const f32 lbl_8029D474; /* 0.03f */
extern const f32 lbl_8029D478; /* 0.2f */

/**
 * @note Address: 0x8004A284
 * @note Size: 0x148
 * @note Match: NonMatching
 *
 * A tick callback of a timed effect actor (`tick`'s +4 is the frame time):
 * counts its timer (extraData+0x24) down and releases it at 0. Otherwise by
 * its mode byte (+0x1C): 0 eases the actor's scale (+0x68, copied to +0x6C
 * and +0x70) toward extraData+0x28; 1 turns its three basis rows through
 * the matrix lbl_80168800; 2 sets extraData+0x20 to the timer over 0.2.
 * Always returns 0. Real struct names past the offsets used here are
 * unconfirmed - kept as raw offset casts.
 *
 * NonMatching: instruction scheduling only (load order of the eased scale
 * and one reload of +0x68 before the +0x70 store).
 */
s32 fn_8004A284(ActorTick *tick, Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;
    f32 timer;
    Vec turned;

    *(f32 *) (extra + 0x24) = *(f32 *) (extra + 0x24) - tick->dt;
    timer = *(f32 *) (extra + 0x24);
    if (timer <= lbl_8029D470) {
        ReleasePoolNode(g_scene->actorPool, actor);
    } else {
        switch (extra[0x1C]) {
        case 0: {
            f32 target = *(f32 *) (extra + 0x28);
            f32 scale = actor->scale.x;

            actor->scale.x = lbl_8029D474 * (target - scale) + scale;
            actor->scale.y = actor->scale.x;
            actor->scale.z = actor->scale.x;
            break;
        }
        case 1:
            RotatePoint(&turned, &actor->rot[0], lbl_80168800);
            actor->rot[0] = turned;
            RotatePoint(&turned, &actor->rot[1], lbl_80168800);
            actor->rot[1] = turned;
            RotatePoint(&turned, &actor->rot[2], lbl_80168800);
            actor->rot[2] = turned;
            break;
        case 2:
            *(f32 *) (extra + 0x20) = timer / lbl_8029D478;
            break;
        }
    }
    return 0;
}
