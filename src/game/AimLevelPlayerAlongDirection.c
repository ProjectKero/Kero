#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/GameState.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/Vec3NormalizeH.h"
#include "game/AimLevelPlayerAlongDirection.h"

/**
 * @note Address: 0x8000942C
 * @note Size: 0x238
 * @note Match: 98.75% (fuzzy)
 *
 * Aims the actor of the level's current player along the direction at ctx+0x24: it becomes its
 * third basis row, the first is that crossed with the second and the second
 * the third crossed with the first (both normalized). Places the aim's child
 * actors (with the player's own value unless flag 1 of the level's flags is
 * set), then, by the scene view's camera mode: 1 puts the eye goal on the
 * aim line as far back from the actor as the eye is now, and marks the view
 * (+0x2F1 bit 2); 2 and 3 do the same to the view's second goal, restoring
 * its Y. Real struct names are unconfirmed.
 *
 * NonMatching: register numbering only (retail uses f29-f31 for the cross
 * product temporaries and the eye distance in a different order).
 */
void AimLevelPlayerAlongDirection(void *level, void *ctx) {
    SceneView *view = g_scene->activeView;
    u8 *player = (u8 *) level + ((u8 *) level)[0xE] * 0xA0 + 0x14;
    Actor *actor = *(Actor **) (player + 0x10);
    Vec deltaEye;
    Vec deltaGoal;
    f32 savedY;
    f32 distance;

    actor->rot[2] = *(Vec *) ((u8 *) ctx + 0x24);
    CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
    NormalizeVec3(&actor->rot[0]);
    CrossVec(&actor->rot[2], &actor->rot[0], &actor->rot[1]);
    NormalizeVec3(&actor->rot[1]);
    if (!(*(u32 *) ((u8 *) level + 4) & 1)) {
        PlaceAimTurnChildActors(player, actor, *(void **) (player + 0x14));
    } else {
        PlaceAimTurnChildActors(player, actor, NULL);
    }
    switch (view->status) {
    case 3:
        savedY = view->unk350.y;
        view->unk350.y = actor->pos.y;
        SubVec(&deltaGoal, &view->unk350, &actor->pos);
        distance = -ComputeDistance3D(&deltaGoal.x);
        ScaleAddVec(&view->unk350, &actor->rot[2], distance, &actor->pos);
        view->unk350.y = savedY;
        break;
    case 2:
        break;
    case 1:
        SubVec(&deltaEye, &view->camera.eye, &actor->pos);
        distance = -ComputeDistance3D(&deltaEye.x);
        ScaleAddVec(&view->eyeGoal, &actor->rot[2], distance, &actor->pos);
        view->eyeGoal.y = view->camera.eye.y;
        view->unk2F1 |= 2;
        break;
    }
}
