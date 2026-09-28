#include <dolphin/types.h>
#include "game/ModelAsset.h"
#include "game/DvdAssetPaths.h"
#include "game/StateAssetTable.h"
#include "game/SelectScreenState.h"
#include "game/MainLoop.h"
#include "game/Scene.h"
#include "game/DvdReadMode.h"
#include <dolphin/mtx.h>
#include <string.h>
#include "game/WorldHubState.h"
#include "game/LevelTransitionParams.h"
#include "game/ResetScene.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ResourceSlotTable.h"
#include "doom/z_zone.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/GetTextureCacheSlot.h"
#include "game/BuildRotationMatrices.h"
#include "game/fn_800AD458.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/FadeState.h"
#include "game/AmbientSoundChannel.h"
#include "game/SetBgmVolume.h"
#include "game/SetSeVolume.h"
#include "game/GameSystem.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/PadTriggerPopup.h"
#include "game/SaveSlotState.h"
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/game.h"
#include "game/Message.h"
#include "game/fn_800ABFE0.h"
#include "game/GetNodePrimitiveTextureId.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/ResolvedCourseHandle.h"
#include "game/RenderSlotExtraData.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/RenderPipelineState.h"
#include "game/DolphinRuntimeState.h"
#include "game/CharacterSelectState.h"
#include "game/Actor.h"

extern const f32 lbl_8029D390; /* 0.0 */
extern const f32 lbl_8029D384; /* 1.0 */
extern const f32 lbl_8029D3AC; /* pi: the first model's Y rotation, carousel slot 0's angle */
extern const f32 lbl_8029D3A0; /* 0.1 */
extern const f32 lbl_8029D3DC; /* 255.0 */
extern const f32 lbl_8029D3E4; /* 20.0 */
extern const f32 lbl_8029D380; /* 1.5 */
extern const f32 lbl_8029D400; /* 0.01 */
extern const f32 lbl_8029D3E0; /* 2.5 */
extern const f32 lbl_8029D3F8; /* 1.2 */
extern const f32 lbl_8029D3FC; /* -4.5 */

/**
 * @note Address: 0x80047010
 * @note Size: 0x688
 * @note Match: 99.72% (fuzzy)
 *
 * GAME_STATE_WORLD_HUB (3)'s init. Allocates and zeroes the WorldHubState,
 * resets the scene and font atlases, preloads the state's asset table
 * (fn_800AD458), then spawns the hub's model nodes:
 *
 * 1) g_courseSelectModels[0] at the origin, turned pi around Y
 *    (RotYToMtx44), kept in state->field0x1C and render slot 0x18F.
 * 2) One node per g_resolvedCourseHandle.templates entry, placed and
 *    turned by its template (subtype, flags, event index, render slot,
 *    position, Y angle).
 *
 * It then fades in render slot 1's texture, caches render slot 0x1D's
 * texture slot, unpacks the map-select asset into 5 of the 6 texCache
 * entries (texCache[1] is left alone), places the camera, shows every FUV
 * object the save slot has switched on (the same per-object rule as
 * ToggleFuvObject), and starts the fade-in.
 *
 * NonMatching: register numbering only (the FUV loop's counter and table
 * cursor swap r26/r27; the fade tail's temporaries differ).
 */
void InitWorldHubState(void) {
    Scene *scene = g_scene;
    WorldHubState *state;
    s32 i;
    s32 sizeOut;
    AlignedMtx44 firstMtx;
    AlignedMtx44 rotMtx;
    u8 *asset;
    CourseTemplateEntry *tmpl;

    ResetScene(scene);
    SetTaskManagerSlot(0, GetResourceSlot(1));
    ResetFontAtlases();
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    g_selectScreenState.courseSelect = Z_Malloc(sizeof(WorldHubState));
    state = g_selectScreenState.courseSelect;
    memset(state, 0, sizeof(WorldHubState));
    state->phase = 0;
    SetDvdReadMode(1);

    fn_800AD458(scene, g_stateAssetTable, FALSE, NULL);

    if ((state->field0x1C = fn_800ABFE0(scene, &g_courseSelectModels[0].msfPath, g_courseSelectModels[0].name)) != NULL) {
        CollisionNode *node = state->field0x1C;

        g_renderSlotHandleTable[0x18F] = (s32) node;
        node->pos.x = lbl_8029D390;
        node->pos.y = lbl_8029D390;
        node->pos.z = lbl_8029D390;

        RotYToMtx44(firstMtx.m, lbl_8029D3AC);
        node->basisRow0.x = firstMtx.m[0][0];
        node->basisRow0.y = firstMtx.m[0][1];
        node->basisRow0.z = firstMtx.m[0][2];
        node->basisRow1.x = firstMtx.m[1][0];
        node->basisRow1.y = firstMtx.m[1][1];
        node->basisRow1.z = firstMtx.m[1][2];
        node->basisRow2.x = firstMtx.m[2][0];
        node->basisRow2.y = firstMtx.m[2][1];
        node->basisRow2.z = firstMtx.m[2][2];

        node->flags |= COLLISION_NODE_FLAG_ROTATED;
        node->unk17 = 8;
        ((RenderSlotExtraData *) node->extraData)->scale = lbl_8029D3E4;
        ((RenderSlotExtraData *) node->extraData)->modelScale = g_courseSelectModels[0].scale;
        ((RenderSlotExtraData *) node->extraData)->height = node->extentMax.y - node->extentMin.y;

        SnapActorToGroundHeight(node);
        SetAnimChannelNodeFlag((Actor *) node, 0, FALSE);
        state->planetActorCount = 1;
    }

    for (i = 0, tmpl = g_resolvedCourseHandle.templates; i < g_resolvedCourseHandle.courseCount; i++, tmpl++) {
        CollisionNode *node;

        state->planetActors[i] = node = fn_800ABFE0(scene, &g_courseSelectModels[tmpl->kind].msfPath, g_courseSelectModels[tmpl->kind].name);
        if (node != NULL) {
            node->unk17 = tmpl->actorField0x17;
            node->flags |= tmpl->actorFlags;
            node->eventIndex = tmpl->actorField0x18;
            if (node->eventIndex >= 0) {
                node->flags |= COLLISION_NODE_FLAG_HAS_EVENT;
            }
            if (tmpl->packedSlot != 0) {
                node->renderSlot = tmpl->packedSlot;
                if (tmpl->packedSlot <= 0x280) {
                    g_renderSlotHandleTable[tmpl->packedSlot - 1] = (s32) node;
                }
            }

            ((RenderSlotExtraData *) node->extraData)->scale = lbl_8029D384;
            ((RenderSlotExtraData *) node->extraData)->modelKind = tmpl->kind;
            ((RenderSlotExtraData *) node->extraData)->modelScale = g_courseSelectModels[tmpl->kind].scale;
            ((RenderSlotExtraData *) node->extraData)->height = node->extentMax.y - node->extentMin.y;

            RotYToMtx44(rotMtx.m, tmpl->yRotation);
            node->basisRow0.x = rotMtx.m[0][0];
            node->basisRow0.y = rotMtx.m[0][1];
            node->basisRow0.z = rotMtx.m[0][2];
            node->basisRow1.x = rotMtx.m[1][0];
            node->basisRow1.y = rotMtx.m[1][1];
            node->basisRow1.z = rotMtx.m[1][2];
            node->basisRow2.x = rotMtx.m[2][0];
            node->basisRow2.y = rotMtx.m[2][1];
            node->basisRow2.z = rotMtx.m[2][2];

            node->pos.x = tmpl->x;
            node->pos.y = tmpl->y;
            node->pos.z = tmpl->z;

            SnapActorToGroundHeight(node);
            state->planetActorCount++;
        }
    }

    /* The texture cache slot layout is not typed yet: +0x14 is a blend
     * level, +0x3/+0xF colour bytes, +0x1C flags, +0x20 a sub-record. */
    if ((CollisionNode *) g_renderSlotHandleTable[1] != NULL) {
        s32 tex = GetNodePrimitiveTextureId((CollisionNode *) g_renderSlotHandleTable[1], 0);

        if (tex >= 0) {
            DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, tex);
            s8 shade;

            slot->transparency = lbl_8029D3A0;
            shade = lbl_8029D3DC * (lbl_8029D384 - slot->transparency);
            slot->defaultChanColor.rgba.a = shade;
            slot->color0C.rgba.a = shade;
            slot->unk1C |= 0x10;
            slot->items->unk4 = 3;
        }
    }
    if ((CollisionNode *) g_renderSlotHandleTable[0x1D] != NULL) {
        s32 tex = GetNodePrimitiveTextureId((CollisionNode *) g_renderSlotHandleTable[0x1D], 0);

        if (tex >= 0) {
            DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, tex);

            state->msgTexCacheSlot = slot;
            state->field0x1BC = slot->items->unk8;
        }
    }

    /* The asset starts with a table of section offsets; section N runs up
     * to section N+1. */
    g_activeCourse = NULL;
    asset = LoadDvdAssetEntry(&g_mapSelCatPath, &sizeOut);
    if (asset != NULL) {
        s32 *offsets = (s32 *) asset;

        FlushTextureCacheEntry(&state->texCache[0], asset + offsets[1], offsets[2] - offsets[1], 0x530);
        FlushTextureCacheEntry(&state->texCache[2], asset + offsets[3], offsets[4] - offsets[3], 0x530);
        FlushTextureCacheEntry(&state->texCache[3], asset + offsets[4], offsets[5] - offsets[4], 0x530);
        FlushTextureCacheEntry(&state->texCache[4], asset + offsets[5], offsets[6] - offsets[5], 0x530);
        FlushTextureCacheEntry(&state->texCache[5], asset + offsets[6], offsets[7] - offsets[6], 0x530);
    }
    state->dvdAssetEntry = asset;
    SetSyncDvdRead();

    scene->activeView->status = 5;
    SetVec3(&scene->activeView->camera.eye.x, lbl_8029D390, lbl_8029D3F8, lbl_8029D3FC);
    SetupVec3AddPairedSingle(scene->activeView, state->field0x1C, lbl_8029D390, lbl_8029D384, lbl_8029D390);
    SetupWorldHubScene(state, scene);

    for (i = 0; i < FUV_OBJECT_COUNT; i++) {
        CollisionNode *obj = (CollisionNode *) g_renderSlotHandleTable[FUV_OBJECT_SLOT_BASE + i];

        if (g_currentSaveSlot->fuvObjectsShown & ((u64) 1 << i)) {
            if (i >= 0x1A && i < 0x1D) {
                s32 tex = GetNodePrimitiveTextureId((CollisionNode *) g_renderSlotHandleTable[0x4C], i - 0x1A);

                if (tex >= 0 && state->msgTexCacheSlot != NULL) {
                    state->msgTexCacheSlot->items->unk8 =
                        GetTextureCacheSlot(g_renderState.texBindingCache, tex)->items->unk8;
                }
            } else if (obj != NULL) {
                obj->flags &= ~FUV_OBJECT_HIDDEN;
            }
        }
    }

    scene->skyDome->depthTest = TRUE;
    g_levelTransitionParams.mode0 = -1;
    g_levelTransitionParams.mode1 = -1;
    g_levelTransitionParams.flags = 0;

    if (!IsResourceSlotLoaded(8)) {
        LoadResourceSlot(8);
    }

    SetBgmVolume(g_currentSaveSlot->bgmVolume);
    SetSeVolume(g_currentSaveSlot->seVolume);

    AttachMessageTextureCacheEntry(&g_fadeState, GetResourceSlot(5));
    InitFadeState(&g_fadeState, 1, lbl_8029D380, lbl_8029D400, lbl_8029D390, lbl_8029D3E0);
    SetFadeStateEasing(&g_fadeState, 1);
    g_frameTimeNeedsReset = 1;
    g_fadeState.flags |= 1;
    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
}
