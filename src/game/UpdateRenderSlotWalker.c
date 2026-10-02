#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/ModelAnimMarkerTimes.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/Scene.h"
#include "game/SceneLight.h"
#include "game/SettleYOnGround.h"
#include "game/UpdateRenderSlotWalker.h"
#include "game/fabsf.h"
#include "game/fn_80069084.h"

extern const f32 lbl_8029CA80;
extern const f32 lbl_8029CA84;
extern const f32 lbl_8029CA88;
extern const f32 lbl_8029CA8C;
extern const f32 lbl_8029CA90;
extern const f32 lbl_8029CA94;
extern const f32 lbl_8029CA98;

/**
 * @note Address: 0x8001071C
 * @note Size: 0x470
 * @note Match: 95.57% (fuzzy)
 *
 * The per-frame step of a render-slot character that walks (UpdateRenderSlotNode
 * subtypes 1 and 14), by the pose in its extra data. Pose 0 swaps between the
 * standing and walking animations as `walkRequest` comes and goes (the walking
 * one sped up by it) and moves the actor along its facing by the root bone's
 * forward motion, settled on the ground. Poses 1 and 6 only advance the
 * animation. Pose 3 is a light-dimming pose: at its start the scene's first two
 * lights fade out (unless the actor is subtype 14), a sound and a puff are
 * made at the first marker, and at the second the lights are restored and fade
 * back in. Any other pose holds the animation at its end. Poses 3 and the
 * others play `markerSfx` once the animation reaches `markerTime`.
 *
 * NonMatching: the walking step keeps the forward distance in a float register
 * across the ground settle in retail.
 */
void UpdateRenderSlotWalker(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
    switch (extra->pose) {
    case 0: {
        RenderSlotExtraData *actorExtra = actor->extraData;

        switch (actorExtra->animIndex) {
        case 0:
            if (extra->walkRequest > lbl_8029CA84) {
                SwitchAnimChannel(actor, 1);
                ((RenderSlotExtraData *) actor->extraData)->pendingAnim = -1;
                extra->animSpeed = lbl_8029CA8C * extra->walkRequest + lbl_8029CA88;
            } else {
                extra->animSpeed = lbl_8029CA88;
            }
            break;
        case 1:
            if (lbl_8029CA84 == extra->walkRequest) {
                actorExtra->pendingAnim = 0;
                extra->animSpeed = lbl_8029CA88;
            } else {
                extra->animSpeed = lbl_8029CA8C * extra->walkRequest + lbl_8029CA88;
            }
            break;
        }
        AdvanceAnimTimerAndEvaluate(actor, dt);
        {
            f32 forward = extra->rootDelta.y;

            if (fabsf(forward) > lbl_8029CA80) {
                Vec moved;

                ScaleAddVec(&moved, &actor->rot[2], forward, &actor->pos);
                SettleYOnGround(actor, &moved);
                actor->pos = moved;
            }
        }
        break;
    }
    case 1:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case 3: {
        SceneLightTable *lights = g_scene->lights;

        if (extra->flags & RENDER_SLOT_POSE_SET) {
            extra->flags = (extra->flags & ~0x830) | RENDER_SLOT_ANIM_HOLD;
            if (actor->subtype != 14) {
                StartSceneLightFade(lights, 1, lbl_8029CA88, lbl_8029CA84, lbl_8029CA88);
                StartSceneLightFade(lights, 2, lbl_8029CA88, lbl_8029CA84, lbl_8029CA88);
            }
        }
        if (!(extra->flags & 0x20) && extra->animTime >= g_modelAnimMarkerTimes[extra->modelKind].marker[4]) {
            if (actor->subtype != 14) {
                fn_80069084(&actor->pos, lbl_8029CA90);
                PlaySfxAtPositionB(0x16A, &actor->pos, lbl_8029CA94);
            }
            extra->flags |= 0x20;
        }
        if (!(extra->flags & 0x10) && extra->animTime >= g_modelAnimMarkerTimes[extra->modelKind].marker[1]) {
            Vec toward;
            Vec *playerPos = &g_levelData->players[g_levelData->activePlayer].field0x24->pos;

            ComputeNormalizedDelta(&toward, playerPos, &g_scene->activeView->camera.eye);
            toward.y = toward.y + lbl_8029CA8C;
            ScaleAddVec(&toward, &toward, lbl_8029CA8C, playerPos);
            extra->flags |= 0x10;
            if (actor->subtype != 14) {
                RestoreSceneLightColor(lights, 1);
                RestoreSceneLightColor(lights, 2);
                StartSceneLightFade(lights, 1, lbl_8029CA84, lbl_8029CA88, lbl_8029CA98);
                StartSceneLightFade(lights, 2, lbl_8029CA84, lbl_8029CA88, lbl_8029CA98);
            }
        }
        AdvanceAnimTimerAndEvaluate(actor, dt);
        if (actor->subtype != 14 && extra->markerSfx != 0xFFFF && extra->animTime >= extra->markerTime) {
            if (extra->modelKind == 0xF || extra->modelKind == 0x10) {
                PlaySfxAtPositionA(extra->markerSfx, &actor->pos, 0x78, lbl_8029CA94);
            } else {
                PlaySfxAtPositionB(extra->markerSfx, &actor->pos, lbl_8029CA94);
            }
            extra->markerSfx = 0xFFFF;
        }
        break;
    }
    case 6:
        AdvanceAnimTimerAndEvaluate(actor, dt);
        break;
    case 2:
    case 4:
    case 5:
        extra->flags |= RENDER_SLOT_ANIM_HOLD;
        AdvanceAnimTimerAndEvaluate(actor, dt);
        if (actor->subtype != 14 && extra->markerSfx != 0xFFFF && extra->animTime >= extra->markerTime) {
            if (extra->modelKind == 0xF || extra->modelKind == 0x10) {
                PlaySfxAtPositionA(extra->markerSfx, &actor->pos, 0x78, lbl_8029CA94);
            } else {
                PlaySfxAtPositionB(extra->markerSfx, &actor->pos, lbl_8029CA94);
            }
            extra->markerSfx = 0xFFFF;
        }
        break;
    }
}
