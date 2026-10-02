#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/GameState.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/PointAimAt.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/Vec3NormalizeH.h"
#include "game/ComputeDistanceHelpers.h"

/**
 * @note Address: 0x800065CC
 * @note Size: 0x284
 * @note Match: 96.94% (fuzzy)
 *
 * Points the active player's aim at `target`: the point is kept as
 * `aimPoint` and the flat unit direction to it from `aimFrom` as `aimDir`,
 * which becomes the facing of the active player's frog; the rest of its basis
 * is rebuilt from that (side = up x facing, up = facing x side). Its aim marker
 * parts are put back in place (the marker too unless the aim target is locked,
 * flag 1). The view then follows: in view status 1 the eye goal is put on the
 * line behind the frog at the eye's current distance and the view is flagged
 * 2; in status 3 the arc-chase eye point is kept on that line likewise, with
 * its height left alone. Other statuses are left as they are.
 *
 * NonMatching: register numbering only. Every saved GPR/FPR comes out in the
 * reverse order of retail's (levelData r28, view r29, rec r30, frog r31).
 */
void PointAimAt(Vec *target) {
    LevelData *lv = g_levelData;
    SceneView *view;
    u8 *rec;
    Actor *frog;

    lv->aimPoint = *target;
    ComputeNormalizedXZDelta(&lv->aimDir, &lv->aimFrom, &lv->aimPoint);
    rec = (u8 *) lv + lv->activePlayer * 0xA0 + 0x14;
    view = g_scene->activeView;
    frog = *(Actor **) (rec + 0x10);
    frog->rot[2] = lv->aimDir;
    CrossVec(&frog->rot[1], &frog->rot[2], &frog->rot[0]);
    NormalizeVec3(&frog->rot[0]);
    CrossVec(&frog->rot[2], &frog->rot[0], &frog->rot[1]);
    NormalizeVec3(&frog->rot[1]);
    if (!(lv->flags & 1)) {
        PlaceAimTurnChildActors(rec, frog, *(Actor **) (rec + 0x14));
    } else {
        PlaceAimTurnChildActors(rec, frog, NULL);
    }
    switch (view->status) {
    case 3: {
        f32 keep = view->unk350.y;
        Vec delta;

        view->unk350.y = frog->pos.y;
        SubVec(&delta, &view->unk350, &frog->pos);
        ScaleAddVec(&view->unk350, &frog->rot[2], -ComputeDistance3D(&delta.x), &frog->pos);
        view->unk350.y = keep;
        break;
    }
    case 1: {
        Vec delta;

        SubVec(&delta, &view->camera.eye, &frog->pos);
        ScaleAddVec(&view->eyeGoal, &frog->rot[2], -ComputeDistance3D(&delta.x), &frog->pos);
        view->eyeGoal.y = view->camera.eye.y;
        view->unk2F1 = view->unk2F1 | 2;
        break;
    }
    }
}
