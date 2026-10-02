#include <dolphin/types.h>
#include "game/ActivateSceneView.h"
#include "game/PsVec.h"
#include "game/SceneCamera.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/CopySceneSlotView.h"
#include "game/DolphinRuntimeState.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/Scene.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SharedConstants.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/UnitAxes.h"
#include "game/UpdateStrokePlayCameraPhase.h"

/**
 * @note Address: 0x800901FC
 * @note Size: 0x224
 *
 * `lbl_8016E4BC[6]`, a stroke play phase that frames the active player with
 * a scene view camera: the same code as attract mode's UpdateAttractModeCameraPhase. State 0
 * claims scene view 1, takes the active player's actors off their parents
 * (SetActorReactionKindAndSwitchAnim on each non-NULL one), points the view
 * at the player from the side of `g_actorTable[6]` and moves on to state 2,
 * picking the phase code at `ctx+0x778` by whether round data byte 0xF has
 * reached byte 0xC. State 1 waits for the player's actor to reach its state
 * 8. States 2 and 3 only run the clock at `ctx+0x77C`. Always returns -1.
 */
s32 UpdateStrokePlayCameraPhase(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    void *scene = g_scene;
    u8 state = lv->phaseFrames;

    switch (state) {
    case 0: {
        SceneView *obj;
        Actor *target;

        lv->flags |= 0x10000000 | 0x800;
        lbl_8029C154 = 1;
        CopySceneSlotView(scene, 1, 0);
        obj = ActivateSceneView(scene, 1);
        target = g_actorTable[6];

        if (target != NULL) {
            u8 *rec = ctx + (lv->activePlayer * 0xA0) + 0x14;
            Actor *owner = *(Actor **) (rec + 0x10);
            Actor *partner = *(Actor **) (rec + 0x14);
            Vec delta;

            (*(Actor **) (rec + 4))->flags |= 0x20000000 | 0x40;
            partner->flags |= 0x20000000 | 0x40;
            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 4), 0);
            if (*(Actor **) (rec + 8) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 8), 0);
            }
            if (*(Actor **) (rec + 0xC) != NULL) {
                SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 0xC), 0);
            }

            ComputeNormalizedXZDelta(&delta, &owner->pos, &target->pos);
            ScaleAddVec((Vec *) obj, &delta, lbl_8029E8B0, &target->pos);
            *(f32 *) ((u8 *) obj + 4) = *(f32 *) ((u8 *) obj + 4) + lbl_8029E8B4;
            SetupVec3AddPairedSingle(obj, target, kStateFieldC150Zero, lbl_8029E8B8, kStateFieldC150Zero);
            *(u8 *) ((u8 *) obj + 0x2F0) = 4;
            SetSceneCameraLookAt(&obj->camera, &obj->camera.eye, &obj->lookTarget, &g_unitAxes[1]);
        }

        lv->phaseFrames = 2;
        if (ctx[0xF] >= lv->playerCount) {
            ctx[0x778] = 1;
        } else {
            ctx[0x778] = 2;
        }
        *(f32 *) (ctx + 0x77C) = lbl_8029E8B8;
        break;
    }
    case 1: {
        Actor *frog = lv->players[lv->activePlayer].field0x24;

        if (((u8 *) frog->extraData)[0x7A] == 8) {
            lv->phaseFrames = state + 1;
            ctx[0x778] = 1;
            *(f32 *) (ctx + 0x77C) = kStateFieldC150Zero;
        }
        break;
    }
    case 2:
    case 3:
        *(f32 *) (ctx + 0x77C) = *(f32 *) (ctx + 0x77C) + dt;
        break;
    case 4:
        break;
    }

    return -1;
}
