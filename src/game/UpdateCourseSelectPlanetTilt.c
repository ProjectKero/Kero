#include <dolphin/types.h>
#include "game/Scene.h"
#include <dolphin/pad.h>
#include "game/WorldHubState.h"
#include "game/GameSystem.h"
#include "game/QuatSlerp.h"
#include "game/HermiteBasis.h"
#include "game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.h"
#include "game/GetTextureCacheSlot.h"
#include "game/MTRandom.h"
#include "game/PlayUISound.h"
#include "game/QuatMath.h"
#include "game/QuatToMtx44.h"
#include "game/LerpVec3.h"
#include "game/RenderSlotPose.h"
#include "game/RenderPipelineState.h"
#include "game/DolphinRuntimeState.h"
#include "game/AlignedQuaternion.h"
#include "game/AlignedVec4.h"
#include "game/CollisionNode.h"

extern const f32 lbl_8029D384; /* the real "orientationBlend reached its target" duration constant - SAME pooled value used as a target/limit in several sibling fields across this cluster */
extern const f32 lbl_8029D390; /* 0.0 */
extern const f32 lbl_8029D39C;
extern const f32 lbl_8029D3AC;
extern const f32 lbl_8029D3C8;
extern const f32 lbl_8029D3D8;
extern const f32 lbl_8029D3DC;

/* Still-unclaimed neighbors - real arities confirmed via this file's own
 * call sites only; none independently decompiled yet. */
/* applies a slerped quaternion to a render-slot/actor rotation field - called here on the SAME +0x44 3x3-submatrix range game/BuildRotationMatrices.c's RotYToMtx44 and game/UpdateCourseSelectSelection.c's own hand-rebuilt cos/sin matrix both already touch, strongly suggesting a real "QuatToMtx44-and-store" helper */

/**
 * @note Address: 0x800459BC
 * @note Size: 0x3E0
 *
 * World hub phases 5 (pick a world: tilt in) and 6 (cancel: tilt back).
 * `orientationBlend` runs 0..1 and, Hermite-eased, slerps the camera
 * basis from cameraFrom to cameraTo and moves the camera eye from its
 * rest to its tilt position.
 *
 * Phase 5, first frame: captures the camera and planet (render slot 2)
 * bases, builds their target rotations (50 degrees and pi about Y),
 * resets the world and course cursors, plays sound 0x4D and poses the
 * hub characters. Then it raises the blend, the planet slerping along
 * with the camera and the world's highlight fading in; once done it
 * plays 0x4F and waits half a second before flagging the posed character (0x40)
 * and returning phase 7 (8 with field0x150 set).
 *
 * Phase 6 clears that flag, plays 0x4E, poses that character 11 and lowers
 * the blend back to 0, then returns phase 0.
 *
 * Past half-way, the texture binding field0x4C fades in.
 *
 * NonMatching: this file is part of the world hub TU, whose pooled
 * .sdata2 constants retail uses as literals (reloaded after calls); as
 * externs they stay in saved registers here, which shifts allocation.
 */
s32 UpdateCourseSelectPlanetTilt(WorldHubState *state, PadSlot *pad, f32 dt) {
    SceneView *view = &g_scene->views[0];
    s32 newPhase = -1;
    AlignedQuaternion quat;
    AlignedVec4 axisAngle;

    if (state->phase == 5) {
        CollisionNode *planet = (CollisionNode *) g_renderSlotHandleTable[2];

        switch (state->phaseEntered) {
        case 0:
            Mtx33ToQuat(&state->cameraFrom, *(Mtx33 *) &view->camera.right);
            axisAngle.v[0] = lbl_8029D390;
            axisAngle.v[1] = lbl_8029D384;
            axisAngle.v[2] = lbl_8029D390;
            axisAngle.v[3] = lbl_8029D39C;
            AxisAngleToQuat(&state->cameraTo, axisAngle.v);
            view->status = 0;
            Mtx33ToQuat(&state->planetFrom, *(Mtx33 *) &planet->basisRow0);
            axisAngle.v[0] = lbl_8029D390;
            axisAngle.v[1] = lbl_8029D384;
            axisAngle.v[2] = lbl_8029D390;
            axisAngle.v[3] = lbl_8029D3AC;
            AxisAngleToQuat(&state->planetTo, axisAngle.v);
            state->currentWorldIndex = 0;
            state->targetWorldIndex = 0;
            state->cursorCourseIndex = 0;
            PlayUISound(0x4D);
            SetRenderSlotPose(state->posed.actor, 0xA);
            fn_800482D4(state->player.actor, 0);
            state->phaseEntered += 1;
            /* fallthrough */
        case 1:
            state->orientationBlend += dt;
            if (state->orientationBlend >= lbl_8029D384) {
                state->orientationBlend = lbl_8029D384;
                state->worldTransitionBlend = lbl_8029D390;
                state->worldSlots[state->currentWorldIndex].highlight = lbl_8029D384;
                state->pulsePhase = lbl_8029D390;
                state->field0x224 = (MTRandomSmall() & 7) + 2;
                ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(0x4F, 0x32);
                state->phaseEntered += 1;
            } else {
                state->worldSlots[state->currentWorldIndex].highlight += dt;
            }
            QuatSlerp(&quat.x, &state->planetFrom.x, &state->planetTo.x, GetHermiteWeight01(state->orientationBlend));
            QuatToMtx33(*(Mtx33 *) &planet->basisRow0, &quat);
            break;

        case 2:
            state->pulsePhase += dt;
            if (state->pulsePhase > lbl_8029D3C8) {
                state->posed.actor->flags |= 0x40;
                newPhase = (state->field0x150 != 0) + 7;
            }
            if (state->field0x224 == 0) {
                state->field0x224 = (MTRandomSmall() & 7) + 2;
            } else {
                state->field0x224 -= 1;
            }
            break;
        }
    } else {
        if (state->phaseEntered == 0) {
            state->posed.actor->flags &= ~0x40;
            PlayUISound(0x4E);
            SetRenderSlotPose(state->posed.actor, 0xB);
            state->phaseEntered = 1;
        }
        state->orientationBlend -= dt;
        if (state->orientationBlend <= lbl_8029D390) {
            state->orientationBlend = lbl_8029D390;
            newPhase = 0;
            view->status = 5;
            state->worldSlots[state->currentWorldIndex].highlight = lbl_8029D390;
        } else {
            state->worldSlots[state->currentWorldIndex].highlight -= dt;
        }
    }

    QuatSlerp(&quat.x, &state->cameraFrom.x, &state->cameraTo.x, GetHermiteWeight01(state->orientationBlend));
    QuatToMtx33(*(Mtx33 *) &view->camera.right, &quat);
    LerpVec3(&view->camera.eye, &g_worldHubCameraRestPos, &g_worldHubCameraTiltPos,
        GetHermiteWeight01(state->orientationBlend));

    if (state->field0x4C >= 0) {
        f32 blend = state->orientationBlend;

        if (blend >= lbl_8029D3C8) {
            DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, state->field0x4C);
            u8 alpha;

            slot->transparency = lbl_8029D3C8 * GetHermiteWeight01(lbl_8029D3D8 * (blend - lbl_8029D3C8)) + lbl_8029D3C8;
            alpha = lbl_8029D3DC * (lbl_8029D384 - slot->transparency);
            slot->defaultChanColor.rgba.a = alpha;
            slot->color0C.rgba.a = alpha;
        }
    }

    return newPhase;
}
