#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActivateSceneView.h"
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/CharacterSelectState.h"
#include "game/ClearStreamBuffer.h"
#include "game/DrawRenderTree.h"
#include "game/DrawCharacterSelectScene.h"
#include "game/HermiteBasis.h"
#include "game/MathConstants.h"
#include "game/MtxRowConcat.h"
#include "game/NormalizeVec3Into.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneLight.h"
#include "game/SceneViewHelpers.h"
#include "game/SetChannelMtx.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8012DD0C.h"

#define CHARACTER_SELECT_PLANET_SLOT 5
#define CHARACTER_SELECT_PLANET_COUNT 5

extern Actor *g_actorTable[];
extern f32 g_worldHubPlanetTilts[5];

/* Scales planet `index` up by its selection highlight. */
static inline void GrowPlanet(CharacterSelectState *state, s32 index) {
    Actor *planet = g_actorTable[CHARACTER_SELECT_PLANET_SLOT + index];
    f32 scale;

    planet->flags |= 0x10000000;
    scale = 0.5f * GetHermiteWeight01(state->slots[index].highlight) + 1.0f;
    planet->scale.z = scale;
    planet->scale.y = scale;
    planet->scale.x = scale;
}

/**
 * @note Address: 0x80083E94
 * @note Size: 0x3CC
 *
 * Draws this screen's 3D scene through scene view 1, DrawWorldHubScene's
 * twin (the two screens share their planet carousel): the selected planet
 * and the one being moved to are grown by their highlight, the background
 * model (render slot 10) is drawn without fog and the centre model (slot 2)
 * in fog, then each planet's spin advances and its rotation is rebuilt,
 * tilted by g_worldHubPlanetTilts about the axis perpendicular to its
 * position. Unlike the world hub's, the centre model does not spin here.
 *
 * NonMatching first cut.
 */
void DrawCharacterSelectScene(CharacterSelectState *state, Scene *scene, f32 dt) {
    SceneView *view;
    s32 current;
    s32 i;
    Actor *slot;
    Vec axis;
    Vec dir;
    AlignedMtx44 rot;
    AlignedMtx44 tilt;

    view = ActivateSceneView(scene, 1);

    current = state->selectedIndex;
    GrowPlanet(state, current);
    if (current != state->targetIndex) {
        GrowPlanet(state, state->targetIndex);
    }

    SetChannelMtx(2, view->projMtx);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    UpdateSceneViewPlanes(view);
    SetSceneLightEnabled(scene->lights, 0, FALSE);
    SetSceneLightEnabled(scene->lights, 3, TRUE);
    SubmitSceneLights(scene->lights, view);
    scene->activeView->drawStream = scene->streamBuffer;
    ClearStreamBuffer(scene->streamBuffer);
    SetRenderOption(RENDER_OPTION_0x8B, 0);

    if ((slot = g_actorTable[10]) != NULL) {
        Actor *next = slot->next;

        slot->next = NULL;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
        slot->flags &= ~0x40;
        DrawRenderTree(scene, g_actorTable[10]);
        slot->next = next;
        slot->flags |= 0x40;
    }

    if ((slot = g_actorTable[2]) != NULL) {
        slot->flags &= ~0x40;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        SetRenderOption(RENDER_OPTION_FOG_START_Z, 0x42200000); /* 40.0f */
        SetRenderOption(RENDER_OPTION_FOG_END_Z, 0x428C0000);   /* 70.0f */
        SetRenderOption(RENDER_OPTION_FOG_COLOR, 0);
        SetRenderOption(RENDER_OPTION_FOG_TYPE, 2);
        DrawRenderTree(scene, slot);
        fn_8012DD0C(view, scene->streamBuffer);
        slot->flags |= 0x40;
    }

    SetSceneLightEnabled(scene->lights, 0, TRUE);
    SetSceneLightEnabled(scene->lights, 3, FALSE);

    for (i = 0; i < CHARACTER_SELECT_PLANET_COUNT; i++) {
        if ((slot = g_actorTable[CHARACTER_SELECT_PLANET_SLOT + i]) != NULL) {
            state->slots[i].spinAngle = dt * state->slots[i].spinSpeed + state->slots[i].spinAngle;
            if (state->slots[i].spinAngle > (2.0f * PI_F)) {
                state->slots[i].spinAngle -= (2.0f * PI_F);
            } else if (state->slots[i].spinAngle < -(2.0f * PI_F)) {
                state->slots[i].spinAngle += (2.0f * PI_F);
            }
            RotYToMtx44(rot.m, state->slots[i].spinAngle);
            NormalizeVec3Into(&dir, &slot->pos);
            CrossVec(&g_unitAxes[1], &dir, &axis);
            NormalizeVec3(&axis);
            AxisAngleToMtx44(tilt.m, &axis, g_worldHubPlanetTilts[i]);
            ConcatMtx44(rot.m, rot.m, tilt.m);
            slot->basisRow0 = *(Vec *) rot.m[0];
            slot->basisRow1 = *(Vec *) rot.m[1];
            slot->basisRow2 = *(Vec *) rot.m[2];
        }
    }
}
