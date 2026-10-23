/* The world hub (GAME_STATE_WORLD_HUB, state 3): one translation unit from
 * 0x80043D4C to 0x8004769C with its own .data and .sdata2. Retail generates
 * it deferred, so the functions below run from the highest address down. */
#include <dolphin/types.h>
#include <string.h>
#include <dolphin/pad.h>
#include <stdlib.h>
#include <dolphin/mtx.h>

#include "game/BitArray.h"
#include "game/TextureCatalog.h"
#include "game/LocalizedText.h"
#include "game/WorldHubState.h"
#include "game/WorldHub.h"
#include "game/SelectScreenState.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/SaveSlotState.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemList.h"
#include "game/InitDrawItemRecord.h"
#include "game/DolphinRuntimeState.h"
#include "game/SceneCamera.h"
#include "game/SceneViewCameras.h"
#include "game/ActorTreeOps.h"
#include "game/GroundHeightProbes.h"
#include "game/SceneLight.h"
#include "game/TrigPoly.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/CatmullRomSpline.h"
#include "game/ClearDepthSortedDrawList.h"
#include "game/DrawDepthSortedDrawList.h"
#include "game/CameraMatrices.h"
#include "game/Vec3Math.h"
#include "game/MtxRowConcat.h"
#include "game/UnitAxes.h"
#include "game/PsVec.h"
#include "game/AlignedMtx44.h"
#include "game/fabsf.h"
#include "game/DrawQuad.h"
#include "game/Font.h"
#include "game/ResourceSlotTable.h"
#include "game/FrontEnd.h"
#include "game/TextWindow.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/PlayUISound.h"
#include "game/macros.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/LevelTransitionParams.h"
#include "game/GameState.h"
#include "game/Movie.h"
#include "game/DestroyTextWindow.h"
#include "thp/THPPlayer.h"
#include "game/CreateTextWindow.h"
#include "game/SetTextWindowBuffer.h"
#include "game/AmbientSoundChannel.h"
#include "game/RenderSlotPose.h"
#include "game/GameSystem.h"
#include "game/PollPads.h"
#include "game/WidgetRecords.h"
#include "game/WidgetRecord.h"
#include "game/QuatSlerp.h"
#include "game/PlaySfxAtVolume.h"
#include "game/QuatMath.h"
#include "game/QuatToMtx44.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/AlignedQuaternion.h"
#include "game/FadeState.h"
#include "game/ActorWalker.h"
#include "game/KeroVM.h"
#include "game/ResolvedCourseHandle.h"
#include "game/ActorSlots.h"
#include "game/RenderSlotExtraData.h"
#include "game/main.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/ChampionDraw.h"
#include "game/StopAmbientTrack.h"
#include "doom/z_zone.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/SetTaskManagerSlot.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/SetBgmVolume.h"
#include "game/SetSeVolume.h"
#include "game/TextureCacheFade.h"
#include "game/MathConstants.h"
#include "dolphin/gx/GXEnum.h"
#include "game/ShapeRecord.h"
#include "musyx/musyx.h"


#define WORLD_HUB_PLANET_SLOT 5
#define WORLD_HUB_WORLD_COUNT 5
#include "game/TextLinePair.h"
#include "game/GetSoundMode.h"
#include "game/ActorShape.h"


SelectScreenState g_selectScreenState;


extern u8 g_fuvConflicts[][4];


Vec g_worldHubCameraRestPos = {0.0f, 1.2f, -4.5f};

Vec g_worldHubCameraTiltPos = {1.65f, 1.69f, -0.39f};

static WorldHubSubstepFn sWorldHubSubsteps[12] = {
    UpdateCourseSelectIdle,
    UpdateCourseSelectHintMenu,
    UpdateCourseSelectHintSubmenu,
    UpdateCourseSelectHintCategoryBrowser,
    UpdateCourseSelectTransitionOut,
    UpdateCourseSelectPlanetTilt,
    UpdateCourseSelectPlanetTilt,
    UpdateCourseSelectSelection,
    HoldWorldHubPhase,
    UpdateWorldHubMovie,
    StartChampionCourse,
    UpdateWorldHubUnlockNotices,
};

f32 g_worldHubCarouselAngles[6] = {
    PI_F, DEG_TO_RAD(108.0f), DEG_TO_RAD(36.0f), -DEG_TO_RAD(36.0f), -DEG_TO_RAD(108.0f), -PI_F,
};

/* PAD_BUTTON_A, Y, B, X, then the D-pad right, left, down, up; no reader
 * found. */
u16 g_worldHubButtonOrder[8] = {
    0x0100, 0x0800, 0x0200, 0x0400, 0x0002, 0x0001, 0x0004, 0x0008,
};

/* pi/12, -pi/6, pi/12, -pi/9, pi/9; also read by DrawPlanetSelectScene. */
f32 g_worldHubPlanetTilts[5] = {
    DEG_TO_RAD(15.0f), -DEG_TO_RAD(30.0f), DEG_TO_RAD(15.0f), -0.34906587f, 0.34906587f,
};

TexturedRect g_worldHubCourseListPromptRect = {0x51, 0x3B, 0xB5, 0x5B, 0x0000, 0x3000, 0x3200, 0x4000};

TexturedRect g_worldHubCourseListRects[5] = {
    {0x177, 0x30, 0x277, 0x60, 0x0000, 0x1800, 0x2000, 0x2400},
    {0x13E, 0x0E, 0x18E, 0x56, 0x0000, 0x2400, 0x0A00, 0x3600},
    {0x185, 0x31, 0x1BD, 0x61, 0x0000, 0x0000, 0x0700, 0x0C00},
    {0x185, 0x31, 0x1BD, 0x61, 0x0000, 0x0C00, 0x0700, 0x1800},
    {0x149, 0x31, 0x179, 0x69, 0x0A00, 0x2400, 0x1000, 0x3200},
};

/* Phase 5's scrolling background tile. */
static TexturedRect sScrollTileRect = {0, 0, 0x80, 0x80, 0x0000, 0x0000, 0x4000, 0x4000};

/* Six float-positioned rects (x, y, w, h as f32, then u0, v0, u1, v1);
 * no reader found. */
u32 g_worldHubUnusedFloatRects[36] = {
    0x00000000, 0x00000000, 0x42800000, 0x42400000, 0x00000000, 0x10001800,
    0x00000000, 0x00000000, 0x41000000, 0x42400000, 0x10000000, 0x12001800,
    0x00000000, 0x00000000, 0x41C00000, 0x42400000, 0x12000000, 0x18001800,
    0x00000000, 0x00000000, 0x42800000, 0x42400000, 0x18000000, 0x28001800,
    0x00000000, 0x00000000, 0x41000000, 0x42400000, 0x28000000, 0x2A001800,
    0x00000000, 0x00000000, 0x41C00000, 0x42400000, 0x2A000000, 0x30001800,
};

/* Phase 8's panel ([0]) and its 8 glyphs, indexed by digitGlyphIndices. */
static TexturedRect sGlyphRects[9] = {
    {0x137, 0x119, 0x247, 0x151, 0x0A00, 0x0000, 0x2C00, 0x1C00},
    {0x143, 0x121, 0x16B, 0x149, 0x2C00, 0x0000, 0x3100, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x3600, 0x0000, 0x3B00, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x3100, 0x0000, 0x3600, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x3B00, 0x0000, 0x4000, 0x1400},
    {0x143, 0x121, 0x16B, 0x149, 0x0A00, 0x1C00, 0x0F00, 0x3000},
    {0x143, 0x121, 0x16B, 0x149, 0x0F00, 0x1C00, 0x1400, 0x3000},
    {0x143, 0x121, 0x16B, 0x149, 0x1900, 0x1C00, 0x1E00, 0x3000},
    {0x143, 0x121, 0x16B, 0x149, 0x1400, 0x1C00, 0x1900, 0x3000},
};

/* Five more TexturedRects, then a zero word; no reader found. */
u32 g_worldHubUnusedRects[21] = {
    0x00000000, 0x00300060, 0x00000000, 0x06003000,
    0x00300000, 0x01380060, 0x06000000, 0x07003000,
    0x01380000, 0x01500060, 0x07000000, 0x0A003000,
    0x003B002F, 0x005B004F, 0x1E001C00, 0x22002C00,
    0x00AD002F, 0x00CD004F, 0x1E001C00, 0x22002C00,
    0x00000000,
};

 /* -1.0 */

#pragma force_active on

#pragma force_active reset

#pragma inline_depth(5)

/* Scales carousel planet `world` up by its selection highlight. */
static inline void GrowPlanet(WorldHubState *state, s32 world) {
    Actor *planet = g_actorTable[WORLD_HUB_PLANET_SLOT + world];
    f32 scale;

    planet->flags |= ACTOR_FLAG_SCALED;
    scale = 0.5f * GetHermiteWeight01(state->worldSlots[world].highlight) + 1.0f;
    planet->scale.z = scale;
    planet->scale.y = scale;
    planet->scale.x = scale;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/* Shows the current world's name in the cursor widget. */
static inline void ShowWorldName(WorldHubState *state) {
    SetWidgetRecordText(state->cursorWidget, g_selectionDescriptions[GetLanguage()][state->currentWorldIndex]);
}

#pragma inline_depth reset

#pragma inline_depth(5)

static Actor *FindPointedModel(Actor *player);

#pragma inline_depth reset

#pragma inline_depth(5)

/* Pad 0 connected, phase 0 and the pause menu up. UpdateWorldHubState
 * only asks while the pause menu is down, so there it is always FALSE. */
static inline BOOL IsWorldHubSubstepHeld(WorldHubState *state) {
    if (state->pads[0] == NULL) {
        return FALSE;
    }
    if (state->phase != 0) {
        return FALSE;
    }
    return state->paused;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/* Draws the eight digit glyphs of phase 8's panel, 42 pixels apart;
 * glyph 0 is a blank. */
static inline void DrawDigitGlyphs(WorldHubState *state) {
    s32 dx;
    s32 i;

    for (i = 0, dx = 0; i < 8; i++, dx += 42) {
        s32 glyph = state->digitGlyphIndices[i];

        if (glyph != 0) {
            DrawQuadOffsetX(&sGlyphRects[glyph], 1, dx);
        }
    }
}

#pragma inline_depth reset

#pragma inline_depth(5)

/* Applies the save slot's pending unlocks (ids from 0x33, until a 0): ids
 * from 0x55 mark a hint seen and, the first time, set that key's progress;
 * the others mark their hint seen and show their FUV object. */
static inline void ApplyPendingUnlocks(WorldHubState *state) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(g_currentSaveSlot->pendingUnlocks); i++) {
        SaveSlotData *slot = g_currentSaveSlot;
        u8 id = slot->pendingUnlocks[i];
        s32 n;
        s64 bit;

        if (id == 0) {
            break;
        }
        n = id - 0x33;
        if (n >= 0x22) {
            bit = (s64) 1 << n;
            if ((slot->hintSeen & bit) == 0) {
                slot->hintSeen |= bit;
                if (g_currentSaveSlot->frogGrowth[n - 0x17] == 0) {
                    g_currentSaveSlot->frogGrowth[n - 0x17] = 1;
                }
            }
        } else {
            bit = (s64) 1 << n;
            slot->hintSeen |= bit;
            g_currentSaveSlot->fuvObjectsShown &= ~bit;
            ToggleFuvObject(state, n);
        }
    }
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80047698
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Model-actor update mode 11 (UpdateModelActor): leaves the actor as it is.
 */
void UpdateIdleModelActor(Actor *actor, RenderSlotExtraData *extra, f32 dt) {
}

#pragma inline_depth reset

#pragma inline_depth(5)

 /* -4.5 */

/* Shows the FUV objects the save slot has unlocked. Objects 0x1A-0x1C are
 * textures copied onto the state's message texture slot. */
static inline void ShowUnlockedFuvObjects(WorldHubState *state) {
    s32 i;

    for (i = 0; i < FUV_OBJECT_COUNT; i++) {
        Actor *obj = g_actorTable[FUV_OBJECT_SLOT_BASE + i];

        if (g_currentSaveSlot->fuvObjectsShown & ((u64) 1 << i)) {
            if (i >= 0x1A && i < 0x1D) {
                s32 tex = GetNodePrimitiveTextureId(g_actorTable[0x4C], i - 0x1A);

                if (tex >= 0 && state->msgTexCacheSlot != NULL) {
                    state->msgTexCacheSlot->items->unk8 =
                        GetTextureCacheSlot(g_renderState.texBindingCache, tex)->items->unk8;
                }
            } else if (obj != NULL) {
                obj->flags &= ~FUV_OBJECT_HIDDEN;
            }
        }
    }
}

/**
 * @note Address: 0x80047010
 * @note Size: 0x688
 * @note Match: 100%
 *
 * GAME_STATE_WORLD_HUB (3)'s init. Allocates and zeroes the WorldHubState,
 * resets the scene and font atlases, preloads the state's asset table
 * (LoadStateScene), then spawns the hub's model nodes:
 *
 * 1) g_courseSelectModels[0] at the origin, turned pi around Y
 *    (RotYToMtx44), kept in state->models[0] and render slot 0x18F.
 * 2) One node per g_resolvedCourseHandle.templates entry, placed and
 *    turned by its template (subtype, flags, event index, render slot,
 *    position, Y angle).
 *
 * It then fades in render slot 1's texture, caches render slot 0x1D's
 * texture slot, unpacks the map-select asset into 5 of the 6 texCache
 * entries (texCache[1] is left alone), places the camera, shows every FUV
 * object the save slot has switched on (the same per-object rule as
 * ToggleFuvObject), and starts the fade-in.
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

    LoadStateScene(scene, g_stateAssetTable, FALSE, NULL);

    if ((state->models[0] = SpawnSceneModel(scene, &g_courseSelectModels[0].msfPath, g_courseSelectModels[0].name)) != NULL) {
        Actor *node = state->models[0];

        g_actorTable[0x18F] = (Actor *) node;
        node->pos.x = 0.0f;
        node->pos.y = 0.0f;
        node->pos.z = 0.0f;

        RotYToMtx44(firstMtx.m, PI_F);
        node->rot[0].x = firstMtx.m[0][0];
        node->rot[0].y = firstMtx.m[0][1];
        node->rot[0].z = firstMtx.m[0][2];
        node->rot[1].x = firstMtx.m[1][0];
        node->rot[1].y = firstMtx.m[1][1];
        node->rot[1].z = firstMtx.m[1][2];
        node->rot[2].x = firstMtx.m[2][0];
        node->rot[2].y = firstMtx.m[2][1];
        node->rot[2].z = firstMtx.m[2][2];

        node->flags |= ACTOR_FLAG_ROTATED;
        node->subtype = 8;
        ((RenderSlotExtraData *) node->extraData)->scale = 2e+01f;
        ((RenderSlotExtraData *) node->extraData)->modelScale = g_courseSelectModels[0].scale;
        ((RenderSlotExtraData *) node->extraData)->height = node->extentMax.y - node->extentMin.y;

        SnapActorToGroundHeight(node);
        SetAnimChannelNodeFlag((Actor *) node, 0, FALSE);
        state->modelCount = 1;
    }

    for (i = 0, tmpl = g_resolvedCourseHandle.templates; i < g_resolvedCourseHandle.courseCount; i++, tmpl++) {
        Actor *node;

        state->models[i + 1] = node = SpawnSceneModel(scene, &g_courseSelectModels[tmpl->kind].msfPath, g_courseSelectModels[tmpl->kind].name);
        if (node != NULL) {
            node->subtype = tmpl->actorField0x17;
            node->flags |= tmpl->actorFlags;
            node->eventIndex = tmpl->actorField0x18;
            if (node->eventIndex >= 0) {
                node->flags |= ACTOR_FLAG_HAS_EVENT;
            }
            if (tmpl->packedSlot != 0) {
                node->renderSlot = tmpl->packedSlot;
                if (tmpl->packedSlot <= 0x280) {
                    SetActorInSlot(tmpl->packedSlot, (Actor *) node);
                }
            }

            ((RenderSlotExtraData *) node->extraData)->scale = 1.0f;
            ((RenderSlotExtraData *) node->extraData)->modelKind = tmpl->kind;
            ((RenderSlotExtraData *) node->extraData)->modelScale = g_courseSelectModels[tmpl->kind].scale;
            ((RenderSlotExtraData *) node->extraData)->height = node->extentMax.y - node->extentMin.y;

            RotYToMtx44(rotMtx.m, tmpl->yRotation);
            node->rot[0].x = rotMtx.m[0][0];
            node->rot[0].y = rotMtx.m[0][1];
            node->rot[0].z = rotMtx.m[0][2];
            node->rot[1].x = rotMtx.m[1][0];
            node->rot[1].y = rotMtx.m[1][1];
            node->rot[1].z = rotMtx.m[1][2];
            node->rot[2].x = rotMtx.m[2][0];
            node->rot[2].y = rotMtx.m[2][1];
            node->rot[2].z = rotMtx.m[2][2];

            node->pos.x = tmpl->x;
            node->pos.y = tmpl->y;
            node->pos.z = tmpl->z;

            SnapActorToGroundHeight(node);
            state->modelCount++;
        }
    }

    /* The texture cache slot layout is not typed yet: +0x14 is a blend
     * level, +0x3/+0xF colour bytes, +0x1C flags, +0x20 a sub-record. */
    if (g_actorTable[1] != NULL) {
        s32 tex = GetNodePrimitiveTextureId(g_actorTable[1], 0);

        if (tex >= 0) {
            DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, tex);
            s8 shade;

            slot->transparency = 0.1f;
            shade = 255.0f * (1.0f - slot->transparency);
            slot->defaultChanColor.rgba.a = shade;
            slot->color0C.rgba.a = shade;
            slot->unk1C |= 0x10;
            slot->items->unk4 = 3;
        }
    }
    if (g_actorTable[0x1D] != NULL) {
        s32 tex = GetNodePrimitiveTextureId(g_actorTable[0x1D], 0);

        if (tex >= 0) {
            DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, tex);

            state->msgTexCacheSlot = slot;
            state->field0x1BC = slot->items->unk8;
        }
    }

    g_activeCourse = NULL;
    asset = LoadDvdAssetEntry(&g_mapSelCatPath, &sizeOut);
    if (asset != NULL) {
        TextureCatalog *catalog = (TextureCatalog *) asset;

        FlushTextureCacheEntry(&state->texCache[0], asset + catalog->offsets[0], catalog->offsets[1] - catalog->offsets[0], 0x530);
        FlushTextureCacheEntry(&state->texCache[2], asset + catalog->offsets[2], catalog->offsets[3] - catalog->offsets[2], 0x530);
        FlushTextureCacheEntry(&state->texCache[3], asset + catalog->offsets[3], catalog->offsets[4] - catalog->offsets[3], 0x530);
        FlushTextureCacheEntry(&state->texCache[4], asset + catalog->offsets[4], catalog->offsets[5] - catalog->offsets[4], 0x530);
        FlushTextureCacheEntry(&state->texCache[5], asset + catalog->offsets[5], catalog->offsets[6] - catalog->offsets[5], 0x530);
    }
    state->dvdAssetEntry = asset;
    SetSyncDvdRead();

    scene->activeView->status = 5;
    SetVec3(&scene->activeView->camera.eye, 0.0f, 1.2f, -4.5f);
    SetSceneViewFollowTarget(scene->activeView, state->models[0], 0.0f, 1.0f, 0.0f);
    SetupWorldHubScene(state, scene);

    ShowUnlockedFuvObjects(state);

    scene->skyDome->depthTest = TRUE;
    g_levelTransitionParams.mode0 = -1;
    g_levelTransitionParams.mode1 = -1;
    g_levelTransitionParams.flags = 0;

    if (!IsResourceSlotLoaded(8)) {
        LoadResourceSlot(8);
    }

    SetBgmVolume(g_currentSaveSlot->bgmVolume);
    SetSeVolume(g_currentSaveSlot->seVolume);

    SetFadeWipeTexture(&g_fadeState, GetResourceSlot(5));
    InitFadeState(&g_fadeState, 1, 1.5f, 0.01f, 0.0f, 2.5f);
    SetFadeStateEasing(&g_fadeState, 1);
    g_fadeState.flags |= 1;
    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    g_frameTimeNeedsReset = 1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80046F3C
 * @note Size: 0xD4
 * @note Match: 100%
 *
 * GAME_STATE_WORLD_HUB (3)'s real teardown: frees 5 heap-allocated
 * per-planet-icon handles (state->iconSlots, offset 0x1FC), then runs
 * the shared help-overlay/DVD-asset/scene teardown.
 */
void ExitWorldHubState(void) {
    s32 i;
    WorldHubState *state = g_selectScreenState.courseSelect;

    SetAmbientSoundChannel(0, 0);
    StopAmbientTrack(3);
    StopAmbientTrack(2);

    for (i = 0; i < 5; i++) {
        if (state->iconSlots[i].handle != NULL) {
            Z_Free(state->iconSlots[i].handle);
        }
        state->iconSlots[i].handle = NULL;
    }

    if (state->helpOverlayHandle != 0) {
        ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
    }
    if (state->dvdAssetEntry != NULL) {
        Z_Free(state->dvdAssetEntry);
        state->dvdAssetEntry = NULL;
    }

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);
    Z_Free(g_selectScreenState.courseSelect);
    g_selectScreenState.courseSelect = NULL;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80046A8C
 * @note Size: 0x4B0
 * @note Match: 100%
 *
 * GAME_STATE_WORLD_HUB (3)'s per-frame update. Advances pulsePhase, then
 * once per elapsed frame refreshes the 4 pads and either runs the current
 * phase's substep (switching phase when it returns a new one, and opening
 * or closing the help overlay) or, while the pause menu is up,
 * UpdateWorldHubPauseMenu instead, then ticks the popups and both fades.
 *
 * The draw pass renders the scene (phase 7 through DrawWorldHubScene) or,
 * in phases 8-10, the movie and its subtitles; then phase 5's scrolling
 * tile, phase 7's course list or phase 8's digit panel; then widgets,
 * popups, the pause boxes (box 0 for a plain pause, box 1 for the quit
 * Yes/No) and both fades.
 */
void UpdateWorldHubState(s32 elapsedFrames) {
    s32 tick;
    WorldHubState *state = g_selectScreenState.courseSelect;
    Scene *scene = g_scene;
    f32 frameDt = 1.0f / 30.0f;

    state->pulsePhase += elapsedFrames * frameDt;
    if (state->pulsePhase > (12.0f * PI_F)) {
        state->pulsePhase -= (12.0f * PI_F);
    }

    for (tick = 0; tick < elapsedFrames; tick++) {
        PollPads(state->pads, tick);

        if (state->paused == 0) {
            if (!IsWorldHubSubstepHeld(state)) {
                s32 newPhase = sWorldHubSubsteps[state->phase](state, state->pads[0], frameDt);

                if (newPhase >= 0 && newPhase != state->phase) {
                    state->prevPhase = state->phase;
                    state->phase = newPhase;
                    state->phaseStep = 0;
                    state->helpOverlayWanted = 0;
                }

                if (state->helpOverlayWanted != 0) {
                    if (state->helpOverlayHandle == 0) {
                        state->helpOverlayHandle = (u32) SetupHelpPopupWidget(3, -1, &state->texCache[2]);
                    }
                } else if (state->helpOverlayHandle != 0) {
                    ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
                    state->helpOverlayHandle = 0;
                }

                TickChampionSceneFrame(scene, frameDt);
                UpdateActiveWidgetRecords(state->pads[0]->trg, frameDt);
            }
        } else {
            UpdateWorldHubPauseMenu(state, state->pads[0], frameDt);
        }

        UpdateActivePadTriggerPopupRecords(frameDt, state->pads[0]->trg);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, frameDt);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, frameDt);
        }
    }

    if (!g_frameUpdateSuspended) {
        ResetRenderState();

        if (state->phase != 9 && state->phase != 8 && state->phase != 10) {
            if (state->phase == 7) {
                DrawWorldHubScene(state, scene, elapsedFrames * frameDt);
            } else {
                f32 plane[4];

                ActivateSceneView(scene, 0);
                plane[0] = 0.0f;
                plane[1] = -1.0f;
                plane[2] = 0.0f;
                plane[3] = 0.0f;
                DrawReflectedSceneFrame(scene, plane);
                DrawChampionSceneFrame(scene);
            }
            SetScreenRenderState();
        } else {
            SetScreenRenderState();
            SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
            if (state->movie != NULL) {
                DrawMovieFrame(state->movie);
            }
            if (state->textWindow != NULL) {
                DrawTextWindow(state->textWindow);
            }
        }

        switch (state->phase) {
        case 5:
            if (state->phaseStep == 2 && state->field0x224 != 0) {
                BindTexture(state->texCache[5].boundIndex);
                ClearVtxDesc(0);
                SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
                FlushChannelState();
                DrawTiledScrollBackground(&sScrollTileRect, 1, MTRandomSmall() & 0x7F, 0x80, 0x80);
            }
            break;
        case 7:
            if (state->field0x150 == 0) {
                DrawWorldHubCourseList(state);
            }
            break;
        case 8:
            switch (state->phaseStep) {
            case 3:
            case 4:
            case 5:
            case 6:
                BindTexture(state->texCache[4].boundIndex);
                FlushChannelState();
                DrawQuad(&sGlyphRects[0], 1);
                DrawDigitGlyphs(state);
                break;
            }
            break;
        }

        DrawActiveWidgetRecords();
        DrawActivePadTriggerPopupRecords();

        if (state->paused != 0) {
            if (state->pauseMenuStep == 0) {
                DrawIndexedLevelBox(0, -1);
            }
            if (state->pauseMenuStep > 2) {
                DrawIndexedLevelBox(1, -1);
            }
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();

        if (state->phase == 9) {
            MovieDrawDone(state->movie);
        }
    }
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x800467F4
 * @note Size: 0x298
 * @note Match: 100%
 *
 * Steers the hub player with the stick (SteerActorWithStick) and runs
 * its idle timer. The stick counts past a deadzone of 4 per axis. `state`
 * is passed but unused.
 *
 * With the stick or any button in use: phase 0 moves to 1 once the stick
 * is past the deadzone, at normal animation speed; phase 4 (the idle
 * pose) ends the pose, or once it has ended goes back to 0; phase 5 waits
 * for the pose's closing animation. Phases 4 and 5 ignore the stick and
 * play at speed 2.5. The timer restarts.
 *
 * Idle: phase 0 waits `threshold`, then starts the idle pose
 * (SetHubCharacterPose pose 1, phase 4) for 10-15 seconds; phase 4 then closes
 * it (phase 5). Phases 1 and 5 wait until the player is back in pose 0
 * playing animation 0, then re-arm a 7.5-22.5 second wait.
 */
void UpdateCourseSelectPickerHighlight(WorldHubState *state, WorldHubIdleTimer *player, SceneView *view, PadSlot *pad,
                                       f32 dt) {
    s32 stickX;
    s32 stickY;
    RenderSlotExtraData *extra = player->actor->extraData;

    if ((stickX = abs(pad->prevStickX) - 4) < 0) {
        stickX = 0;
    }
    if ((stickY = abs(pad->prevStickY) - 4) < 0) {
        stickY = 0;
    }
    if (stickX > 0 || stickY > 0) {
        if (pad->prevStickX < 0) {
            stickX = -stickX;
        }
        if (pad->prevStickY < 0) {
            stickY = -stickY;
        }
    } else {
        stickY = 0;
        stickX = 0;
    }

    if (stickX > 0 || stickY > 0 || pad->held != 0) {
        switch (player->phase) {
        case 0:
            if (stickX > 0 || stickY > 0) {
                player->phase = 1;
            }
            extra->animSpeed = 1.0f;
            break;
        case 1:
            break;
        case 4:
            if (extra->pose == 0) {
                player->phase = 0;
            } else {
                SetHubCharacterPose(player->actor, 0);
                extra->animSpeed = 2.5f;
            }
            stickY = 0;
            stickX = 0;
            break;
        case 5:
            stickY = 0;
            stickX = 0;
            extra->animSpeed = 2.5f;
            break;
        }
        player->timer = 0.0f;
    } else {
        switch (player->phase) {
        case 0:
            player->timer += dt;
            if (player->timer >= player->threshold) {
                player->phase = 4;
                SetHubCharacterPose(player->actor, 1);
                player->timer = 0.0f;
                player->threshold = (1e+01f * MTRandomFloat()) + 5.0f;
            }
            break;
        case 4:
            player->timer += dt;
            if (player->timer >= player->threshold) {
                SetHubCharacterPose(player->actor, 0);
                player->phase = 5;
                break;
            }
            /* fallthrough */
        case 5:
        case 1:
            if (extra->pose == 0 && extra->animIndex == 0) {
                player->timer = 0.0f;
                player->threshold = (15.0f * MTRandomFloat()) + 7.5f;
                player->phase = 0;
                extra->animSpeed = 1.0f;
            }
            break;
        }
    }

    SteerActorWithStick((Actor *) player->actor, stickX, stickY, view);
}

#pragma inline_depth reset

#pragma inline_depth(5)

/* The posed hub model's idle cycle: it waits out its threshold, plays a
 * random pose 6-9, and once that ends waits a new random 10-20 seconds. */
static inline void StepPosedModelIdle(WorldHubState *state, f32 dt) {
    RenderSlotExtraData *pose = state->posed.actor->extraData;

    switch (state->posed.phase) {
    case 0:
        state->posed.timer += dt;
        if (state->posed.timer >= state->posed.threshold) {
            state->posed.phase = 2;
            SetActorPose(state->posed.actor, (MTRandomSmall() & 3) + 6);
        }
        break;
    case 1:
        break;
    case 2:
        if (pose->pose == 0 && pose->pendingAnim == -1) {
            state->posed.timer = 0.0f;
            state->posed.threshold = (1e+01f * MTRandomFloat()) + 1e+01f;
            state->posed.phase = 0;
            pose->pendingAnim = 0;
        }
        break;
    }
}

/**
 * @note Address: 0x800464E8
 * @note Size: 0x30C
 * @note Match: 100%
 *
 * World hub phase 0, walking around. The first frame sets up the three
 * idle timers (player: models[0], spare: models[1], posed: models[2]).
 *
 * While event 0x4D4 runs, the player only stands (a centred stick).
 * With a Bottle Cap, unlock or clip notice pending (and no transition),
 * returns phase 11 to show it.
 *
 * Otherwise the player walks and idles (UpdateCourseSelectPickerHighlight)
 * and the posed character plays a random idle pose (6-9) every 10-20
 * seconds. A starts the event of the model the player points at, and
 * ends both characters' idle poses.
 *
 */
s32 UpdateCourseSelectIdle(WorldHubState *state, PadSlot *pad, f32 dt) {
    Scene *scene = g_scene;
    SceneView *view;

    if (state->phaseStep == 0) {
        state->posed.timer = 0.0f;
        state->spare.timer = 0.0f;
        state->player.timer = 0.0f;
        state->posed.phase = 0;
        state->spare.phase = 0;
        state->player.phase = 0;
        state->player.threshold = 2e+01f;
        state->posed.threshold = 15.0f;
        state->spare.threshold = 1e+01f;
        state->player.actor = (Actor *) state->models[0];
        state->spare.actor = (Actor *) state->models[1];
        state->posed.actor = (Actor *) state->models[2];
        state->phaseStep += 1;
    }

    view = scene->activeView;
    if (scene->vm->widgetActive != 0) {
        SteerActorWithStick(state->models[0], 0, 0, view);
        return -1;
    }

    if (!(g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING) &&
        (g_currentSaveSlot->bottleCapNotice != 0 || g_currentSaveSlot->unlocksNotice != 0 ||
         g_currentSaveSlot->clipNotice != 0)) {
        return 0xB;
    }

    UpdateCourseSelectPickerHighlight(state, &state->player, view, pad, dt);

    StepPosedModelIdle(state, dt);

    if (pad->trg & PAD_BUTTON_A) {
        Actor *pointed = FindPointedModel((Actor *) state->player.actor);

        if (pointed != NULL && (pointed->flags & ACTOR_FLAG_HAS_EVENT)) {
            StartKeroEvent(g_scene->vm, pointed->eventIndex, NULL, 0);
        }
        if (state->player.phase != 0) {
            SetHubCharacterPose(state->player.actor, 0);
            state->player.timer = 0.0f;
        }
        if (state->posed.phase != 0) {
            SetActorPose(state->posed.actor, 0);
            state->posed.timer = 0.0f;
        }
    }

    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x800463D4
 * @note Size: 0x114
 * @note Match: 100%
 *
 * World hub phase 1, the hint menu: the first frame opens help popup
 * kind 7 (four lines) with pad repeat. Every frame the player stands
 * still. Once a line is chosen the popup closes and the pad lock is
 * released: line 3 opens phase 2 (UpdateCourseSelectHintSubmenu), line 4
 * phase 3 (UpdateCourseSelectHintCategoryBrowser), and any other line
 * returns to phase 0, first starting the course's hazard sound event
 * with the chosen line.
 */
s32 UpdateCourseSelectHintMenu(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 result;
    SceneView *view = g_scene->activeView;

    if (state->phaseStep == 0) {
        state->activePopupWidget = SetupHelpPopupWidget(7, 0, GetResourceSlot(9));
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        state->phaseStep = 1;
    }

    SteerActorWithStick(state->models[0], 0, 0, view);

    if (GetPadTriggerPopupResult(state->activePopupWidget, &result) != 0) {
        ReleasePadTriggerPopupRecord(state->activePopupWidget);
        state->activePopupWidget = NULL;
        ClearPadSlotFlags(1);

        switch (result) {
        default: {
            s16 hazardSoundSlot = g_resolvedCourseHandle.hazardSoundSlot;
            if (hazardSoundSlot != 0) {
                StartKeroEvent(g_scene->vm, hazardSoundSlot, NULL, result);
            }
            return 0;
        }
        case 3:
            return 2;
        case 4:
            return 3;
        }
    }
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x800462B0
 * @note Size: 0x124
 * @note Match: 100%
 *
 * GAME_STATE_WORLD_HUB (3)'s substep-2 handler (phase 2).
 * Near-identical shape to this file's own sibling
 * UpdateCourseSelectHintMenu (substep 1), reached from THAT
 * substep's own "line 3" choice. One-time phase-entry setup opens a 3-line
 * hint/message box widget via `SetupHelpPopupWidget(8, 0,
 * GetResourceSlot(9))` (kind 8: see game/SetupHelpPopupWidget.c's own
 * kind switch - box position (0xAC,0xA4), 3-line per-language `g_helpPopupTexts6`
 * hint table).
 *
 * On completion: line 0 -> substep 0 (idle/browse), first notifying
 * `StartKeroEvent(g_scene->0x44, hazardSoundSlot, NULL, 3)` IF
 * `g_resolvedCourseHandle`'s own `hazardSoundSlot` field
 * (include/game/ResolvedCourseHandle.h) is nonzero (here `d`=3 is a REAL
 * confirmed literal argument, unlike the sibling substep's own
 * coincidentally-live case - see that file's comment); line 1 -> sets
 * `state->pendingTransitionKind = 4` and advances to substep 4
 * (UpdateCourseSelectTransitionOut); any other line -> stays in
 * this same hint-menu family at substep 1.
 *
 * `g_resolvedCourseHandle` is declared here as its real `u8[0x3C0]` array type (see
 * WorldHubStateInit's own extern comment), not a bare `void
 * *g_resolvedCourseHandle;` scalar - a scalar declaration is SDA-eligible and makes
 * MWCC address `&g_resolvedCourseHandle` via `li r3, g_resolvedCourseHandle@sda21` instead of
 * retail's real `lis`/`addi` full-address pair.
 */
s32 UpdateCourseSelectHintSubmenu(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 result;
    SceneView *view = g_scene->activeView;

    if (state->phaseStep == 0) {
        state->activePopupWidget = SetupHelpPopupWidget(8, 0, GetResourceSlot(9));
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        state->phaseStep = 1;
    }

    SteerActorWithStick(state->models[0], 0, 0, view);

    if (GetPadTriggerPopupResult(state->activePopupWidget, &result) != 0) {
        ReleasePadTriggerPopupRecord(state->activePopupWidget);
        state->activePopupWidget = NULL;
        ClearPadSlotFlags(1);

        switch (result) {
        case 0: {
            s16 hazardSoundSlot = g_resolvedCourseHandle.hazardSoundSlot;
            if (hazardSoundSlot != 0) {
                StartKeroEvent(g_scene->vm, hazardSoundSlot, NULL, 3);
            }
            return 0;
        }
        case 1:
            state->pendingTransitionKind = 4;
            return 4;
        default:
            return 1;
        }
    }
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80046140
 * @note Size: 0x170
 * @note Match: 100%
 *
 * GAME_STATE_WORLD_HUB (3)'s substep-3 handler (phase 3) -
 * was fn_80046140. Reached from UpdateCourseSelectHintMenu's
 * (substep 1) own "line 2" choice; the 3rd and deepest tier of this
 * hint-menu family. Has its OWN internal `phaseStep` sub-state machine
 * (0/1/2, distinct from the substep-index itself):
 *
 * - 0: opens a 4-line "category" hint widget via
 *   `SetupHelpPopupWidget(9, 0, GetResourceSlot(9))` (kind 9: see
 *   game/SetupHelpPopupWidget.c's own kind switch - box (0x9C,0x98), `g_helpPopupStyleTexts`
 *   table, plus its own per-category "already seen" bit tests) into
 *   `state->activePopupWidget`; advances its own sub-state to 1.
 * - 1: polls that widget. Once a category line is chosen: if the result
 *   is negative, closes the widget and returns to substep 1 (back up a
 *   level in the hint menu). Otherwise opens a SECOND, detail-list widget
 *   via `SetupHelpPopupWidget(10 + category, 0, GetResourceSlot(9))` - kinds 10-13 are
 *   game/SetupHelpPopupWidget.c's own confirmed per-bit-range savedata "hints
 *   seen" scan/list displays, one per category - clears bit 0x4000 of
 *   that new widget's own +0x28 flags halfword (real per-bit meaning
 *   unconfirmed), and advances its own sub-state to 2.
 * - 2: polls the detail widget. Once finished: a result of exactly -1
 *   closes it and resets the sub-state to 0 (back to the category list);
 *   any other result instead toggles that FUV object via
 *   ToggleFuvObject and clears bit 0x8000 of the widget's own +0x28
 *   flags halfword, staying on the detail widget.
 *
 * Every frame (regardless of sub-state), keeps the player standing
 * (SteerActorWithStick with a centred stick), as its two sibling phases do.
 */
s32 UpdateCourseSelectHintCategoryBrowser(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 result;
    SceneView *view = g_scene->activeView;

    SteerActorWithStick(state->models[0], 0, 0, view);

    switch (state->phaseStep) {
    case 0:
        state->activePopupWidget = SetupHelpPopupWidget(9, 0, GetResourceSlot(9));
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        state->phaseStep = 1;
        break;

    case 1:
        if (GetPadTriggerPopupResult(state->activePopupWidget, &result) != 0) {
            ReleasePadTriggerPopupRecord(state->activePopupWidget);
            if (result < 0) {
                state->activePopupWidget = NULL;
                ClearPadSlotFlags(1);
                return 1;
            }
            state->activePopupWidget = SetupHelpPopupWidget(result + 0xA, 0, GetResourceSlot(9));
            state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED;
            state->phaseStep = 2;
        }
        break;

    case 2:
        if (GetPadTriggerPopupResult(state->activePopupWidget, &result) != 0) {
            if (result == -1) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                state->phaseStep = 0;
            } else {
                ToggleFuvObject(state, result);
                state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_ANSWERED;
            }
        }
        break;
    }
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80045F50
 * @note Size: 0x1F0
 * @note Match: 100%
 *
 * Toggles FUV object `id` in the save slot's shown-objects mask. Objects
 * 0x1A-0x1C are textures swapped onto the state's cached message texture
 * slot; every other object is a render slot (from
 * g_actorTable[0x32]) whose hidden flag follows its bit.
 * Switching an object on also switches off every object its
 * g_fuvConflicts entry lists.
 */
void ToggleFuvObject(WorldHubState *state, s32 id) {
    u64 bit = (u64) 1 << id;
    Actor *obj;
    s32 i;
    u8 *conflicts;

    g_currentSaveSlot->fuvObjectsShown ^= bit;
    obj = g_actorTable[FUV_OBJECT_SLOT_BASE + id];
    if (g_currentSaveSlot->fuvObjectsShown & bit) {
        if (id >= 0x1A && id < 0x1D) {
            s32 tex = GetNodePrimitiveTextureId(g_actorTable[0x4C], id - 0x1A);

            if (tex >= 0 && state->msgTexCacheSlot != NULL) {
                state->msgTexCacheSlot->items->unk8 =
                    GetTextureCacheSlot(g_renderState.texBindingCache, tex)->items->unk8;
            }
        } else if (obj != NULL) {
            obj->flags &= ~FUV_OBJECT_HIDDEN;
        }
        conflicts = g_fuvConflicts[id];
        for (i = 0; i < 4; i++) {
            s32 slot = conflicts[i];

            if (slot > 0) {
                if (id < 0x1A || id >= 0x1D) {
                    Actor *other = ActorInSlot(slot);

                    if (other != NULL) {
                        other->flags |= FUV_OBJECT_HIDDEN;
                    }
                }
                g_currentSaveSlot->fuvObjectsShown &= ~((u64) 1 << (slot - 1 - FUV_OBJECT_SLOT_BASE));
            }
        }
    } else if (id >= 0x1A && id < 0x1D) {
        if (state->msgTexCacheSlot != NULL) {
            state->msgTexCacheSlot->items->unk8 = state->field0x1BC;
        }
    } else if (obj != NULL) {
        obj->flags |= FUV_OBJECT_HIDDEN;
    }
}

#pragma inline_depth reset

#pragma inline_depth(5)

 /* fade target constant, real value TBD - passed to InitFadeState */

/**
 * @note Address: 0x80045E18
 * @note Size: 0x138
 * @note Match: 100%
 *
 * GAME_STATE_WORLD_HUB (3)'s substep-4 handler (phase 4) -
 * was fn_80045E18. THE REAL TRANSITION-OUT STEP for this screen's own
 * hint-menu family (UpdateCourseSelectHintMenu and its 2
 * siblings): one-time phase-entry setup starts the shared fade-state struct
 * (`g_fadeState`, same global PlanetSelectState/UpdateFrontEndState/etc
 * all share) via `InitFadeState(g_fadeState, 2, ...)` then
 * `SetFadeStateEasing(g_fadeState, 1)`.
 *
 * Every frame, polls the fade-state struct's own progress (`+4 >= +8`, the same
 * "fade reached its target" test the other fade-consumers use)
 * and, once true, reads `state->pendingTransitionKind` to pick the real
 * destination game state (value 3 is a genuine no-op here: the entire
 * dispatch below is skipped that frame, real retail dead-looking but
 * reproduced as-is): 0 -> GAME_STATE_NOW_LOADING, 1 -> GAME_STATE_SAVE_SLOT_SELECT,
 * 2 -> GAME_STATE_SAVE_SCREEN, 5 -> GAME_STATE_BOTTLE_CAP, any other value
 * (including the one CONFIRMED caller, 4) -> GAME_STATE_FRONT_END -
 * each sets `g_nextGameStateIndex` and ORs `g_gameStateFlags`'s real 0x1000
 * "transition pending" bit (see include/game/GameState.h's own writeup).
 * `state->pendingTransitionKind` is only ever confirmed SET to 4 within
 * this hint-menu cluster (by UpdateCourseSelectHintSubmenu's
 * own "line 1" choice, which not coincidentally also picks substep 4 as
 * the next phase) - the other real values (0/1/2/5) must come from
 * whichever caller/trigger enters this flow in the first place, not found
 * in substeps 0-6 (unconfirmed).
 *
 * This substep never returns a new phase index (always -1) - the actual
 * screen change happens through the g_nextGameStateIndex/g_gameStateFlags
 * mechanism MainLoop itself consumes, same as every other GAME_STATE_*'s
 * own exit path.
 *
 * `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;`
 * is read/written BEFORE `g_nextGameStateIndex = X;` in every case -
 * retail's real source order is flags-then-index, not index-then-flags.
 * `state->pendingTransitionKind` value 4 is its own explicit `case 4:`,
 * not a `default:` catch-all (values >5 fall out of the switch doing
 * nothing, matching retail's real `bge <exit>` after the `case 5` test,
 * which a true `default:` label could never produce); the outer `!= 3`
 * guard is folded into the switch itself as an empty `case 3: break;`
 * to reproduce retail's exact balanced binary comparison-tree shape.
 * The twice-used `0.0f` argument is hoisted into an explicit
 * `f32 zero` local declared BEFORE `state->phaseStep = 1` to
 * reproduce retail's real early `lfs` scheduling for it.
 */
s32 UpdateCourseSelectTransitionOut(WorldHubState *state, PadSlot *pad, f32 dt) {
    if (state->phaseStep == 0) {
        f32 zero = 0.0f;
        state->phaseStep = 1;
        InitFadeState(&g_fadeState, 2, 1.5f, zero, zero, 2.5f);
        SetFadeStateEasing(&g_fadeState, 1);
    }

    if (g_fadeState.elapsed >= g_fadeState.duration) {
        switch (state->pendingTransitionKind) {
        case 3:
            break;
        case 0:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_NOW_LOADING; /* real literal 1 */
            break;
        case 1:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            break;
        case 2:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SCREEN;
            break;
        case 4:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_FRONT_END;
            break;
        case 5:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_BOTTLE_CAP;
            break;
        }
    }
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80045D9C
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * The real external trigger for WorldHubState entering its own
 * onboarding/hint flow - WorldHubState's own `pendingTransitionKind`
 * (+0x3) is read by `UpdateCourseSelectTransitionOut` (substep 4) to
 * pick which real GAME_STATE to transition to once fading out finishes.
 * Sets `g_levelTransitionParams[1] = 0xFF` unconditionally; if `kind` is
 * 0, stores `ctxOrId + 8` into `g_pendingStageIndex` and clears
 * `g_currentSaveSlot`'s own +0x41 byte; if `kind` is 3, forces a
 * transition to GAME_STATE index 10 via `g_nextGameStateIndex`/
 * `g_gameStateFlags`'s own GAME_STATE_FLAG_TRANSITION_PENDING bit (the
 * same "RequestXxxTransition" mechanism documented at
 * `g_gameStateFlags`'s own declaration). Either way, latches
 * WorldHubState's own `pendingTransitionKind` to `kind`, `prevPhase`
 * to the current `phase`, `phase` to 4, and resets `phaseStep` to 0 -
 * genuinely entering the hint flow. Real struct/field names for
 * `g_pendingStageIndex`, `g_currentSaveSlot`'s own +0x41 byte, and this
 * function's own 2nd parameter meaning are unconfirmed. Called from
 * `OpRequestCourseSelectTransitionOut` (KeroNatives_80027300,
 * 0x80027378) as a 2-value forwarder reached through
 * `g_keroNatives`'s own actor-init dispatch - `kind`/`ctxOrId`
 * come straight from that dispatcher's own stack, so which real
 * `kind` values (0-5) get passed in practice is still unconfirmed.
 */
void RequestCourseSelectTransitionOut(s32 kind, s32 ctxOrId) {
    g_levelTransitionParams.courseIndex = 0xFF;
    if (kind == 0) {
        g_pendingStageIndex = (ctxOrId + 8);
        *((u8 *) g_currentSaveSlot + 0x41) = 0;
    } else if (kind == 3) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_SAVE_SCREEN;
    }
    g_selectScreenState.courseSelect->pendingTransitionKind = kind;
    g_selectScreenState.courseSelect->prevPhase = g_selectScreenState.courseSelect->phase;
    g_selectScreenState.courseSelect->phase = 4;
    g_selectScreenState.courseSelect->phaseStep = 0;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/* Still-unclaimed neighbors - real arities confirmed via this file's own
 * call sites only; none independently decompiled yet. */
/* applies a slerped quaternion to a render-slot/actor rotation field - called here on the SAME +0x44 3x3-submatrix range BuildRotationMatrices's RotYToMtx44 and UpdateCourseSelectSelection's own hand-rebuilt cos/sin matrix both already touch, strongly suggesting a real "QuatToMtx44-and-store" helper */

/**
 * @note Address: 0x800459BC
 * @note Size: 0x3E0
 * @note Match: 100%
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
 */
s32 UpdateCourseSelectPlanetTilt(WorldHubState *state, PadSlot *pad, f32 dt) {
    SceneView *view = &g_scene->views[0];
    s32 newPhase = -1;
    AlignedQuaternion quat;
    AlignedAxisAngle axisAngle;

    if (state->phase == 5) {
        Actor *planet = g_actorTable[2];

        switch (state->phaseStep) {
        case 0:
            Mtx33ToQuat(&state->cameraFrom, *(Mtx33 *) &view->camera.right);
            axisAngle.axis.x = 0.0f;
            axisAngle.axis.y = 1.0f;
            axisAngle.axis.z = 0.0f;
            axisAngle.angle = DEG_TO_RAD(50.0f);
            AxisAngleToQuat(&state->cameraTo, &axisAngle);
            view->status = 0;
            Mtx33ToQuat(&state->planetFrom, *(Mtx33 *) &planet->rot[0]);
            axisAngle.axis.x = 0.0f;
            axisAngle.axis.y = 1.0f;
            axisAngle.axis.z = 0.0f;
            axisAngle.angle = PI_F;
            AxisAngleToQuat(&state->planetTo, &axisAngle);
            state->currentWorldIndex = 0;
            state->targetWorldIndex = 0;
            state->cursorCourseIndex = 0;
            PlayUISound(0x4D);
            SetActorPose(state->posed.actor, 0xA);
            SetHubCharacterPose(state->player.actor, 0);
            state->phaseStep += 1;
            /* fallthrough */
        case 1:
            state->orientationBlend += dt;
            if (state->orientationBlend >= 1.0f) {
                state->orientationBlend = 1.0f;
                state->worldTransitionBlend = 0.0f;
                state->worldSlots[state->currentWorldIndex].highlight = 1.0f;
                state->pulsePhase = 0.0f;
                state->field0x224 = (MTRandomSmall() & 7) + 2;
                PlaySfxAtVolume(0x4F, 0x32);
                state->phaseStep += 1;
            } else {
                state->worldSlots[state->currentWorldIndex].highlight += dt;
            }
            QuatSlerp(&quat, &state->planetFrom, &state->planetTo, GetHermiteWeight01(state->orientationBlend));
            QuatToMtx33(*(Mtx33 *) &planet->rot[0], &quat);
            break;

        case 2:
            state->pulsePhase += dt;
            if (state->pulsePhase > 0.5f) {
                s32 next = (state->field0x150 != 0) + 7;

                state->posed.actor->flags |= 0x40;
                newPhase = next;
            }
            if (state->field0x224 == 0) {
                state->field0x224 = (MTRandomSmall() & 7) + 2;
            } else {
                state->field0x224 -= 1;
            }
            break;
        }
    } else {
        if (state->phaseStep == 0) {
            state->posed.actor->flags &= ~0x40;
            PlayUISound(0x4E);
            SetActorPose(state->posed.actor, 0xB);
            state->phaseStep = 1;
        }
        state->orientationBlend -= dt;
        if (state->orientationBlend <= 0.0f) {
            state->orientationBlend = 0.0f;
            newPhase = 0;
            view->status = 5;
            state->worldSlots[state->currentWorldIndex].highlight = 0.0f;
        } else {
            state->worldSlots[state->currentWorldIndex].highlight -= dt;
        }
    }

    QuatSlerp(&quat, &state->cameraFrom, &state->cameraTo, GetHermiteWeight01(state->orientationBlend));
    QuatToMtx33(*(Mtx33 *) &view->camera.right, &quat);
    LerpVec3(&view->camera.eye, &g_worldHubCameraRestPos, &g_worldHubCameraTiltPos,
        GetHermiteWeight01(state->orientationBlend));

    if (state->field0x4C >= 0) {
        f32 blend = state->orientationBlend;

        if (blend >= 0.5f) {
            DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, state->field0x4C);
            u8 alpha;

            slot->transparency = 0.5f * GetHermiteWeight01(2.0f * (blend - 0.5f)) + 0.5f;
            alpha = 255.0f * (1.0f - slot->transparency);
            slot->defaultChanColor.rgba.a = alpha;
            slot->color0C.rgba.a = alpha;
        }
    }

    return newPhase;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x8004588C
 * @note Size: 0x130
 * @note Match: 100%
 *
 * Turns the planet carousel (render slot 2's node) `blend` of the way
 * from world `from` to world `to`, eased: the node faces
 * (sin a, 0, cos a) for an angle between the two worlds'
 * g_worldHubCarouselAngles, taking the short way between the last world
 * (4) and the first (slot 5 repeats world 0 a full turn on).
 */
void RotateWorldCarousel(s32 from, s32 to, f32 blend) {
    Actor *planet = g_actorTable[2];
    f32 fromAngle;
    f32 toAngle;
    f32 sinAngle;
    f32 cosAngle;

    if (from == 0 && to == 4) {
        from = 5;
    }
    if (from == 4 && to == 0) {
        to = 5;
    }
    blend = fabsf(blend);
    fromAngle = g_worldHubCarouselAngles[from];
    toAngle = g_worldHubCarouselAngles[to];
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    SinCosPoly(&sinAngle, &cosAngle, (toAngle - fromAngle) * GetHermiteWeight01(blend) + fromAngle);
    planet->rot[2].x = sinAngle;
    planet->rot[2].y = 0.0f;
    planet->rot[2].z = cosAngle;
    CrossVec(&planet->rot[1], &planet->rot[2], &planet->rot[0]);
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x800451D4
 * @note Size: 0x6B8
 * @note Match: 100%
 *
 * World hub phase 7, picking a world and course. The first frame opens
 * the name widget. Holding X only raises the help overlay.
 *
 * While the carousel turns (target != current world) it advances
 * worldTransitionBlend by dt in the turn's direction; at +-1 the target
 * becomes current and its name is shown, otherwise the two worlds'
 * highlights cross-fade.
 *
 * Otherwise: B returns to phase 6 (sound 0x17B); on a world with
 * courses, A picks the cursor's course (sound 0x179, phase 10) and
 * up/down move the cursor, wrapping; left/right start turning to the
 * next/previous world (wrapping over five), which also refreshes the
 * widget. Moves play 0x177.
 */
s32 UpdateCourseSelectSelection(WorldHubState *state, PadSlot *pad, f32 dt) {
    WorldHubWorld *world;
    s32 sound;

    if (state->phaseStep == 0) {
        state->cursorWidget = AllocWidgetRecord(0x40, 0x140, 0xE, 5);
        if (state->cursorWidget != NULL) {
            state->cursorWidget->flags &= ~0x2000;
            state->cursorWidget->flags |= 0x8C20;
            SetWidgetTextOrigin(state->cursorWidget, 8, 8);
            state->cursorWidget->color = 0xFFFFFFFF;
            SetWidgetRecordCellSize(state->cursorWidget, 0x12, 0x18);
            ShowWorldName(state);
        }
        state->phaseStep = 1;
    }

    if (pad->held & PAD_BUTTON_X) {
        state->helpOverlayWanted = 1;
        return -1;
    }
    state->helpOverlayWanted = 0;

    if (state->currentWorldIndex != state->targetWorldIndex) {
        if (state->worldTransitionBlend > 0.0f) {
            state->worldTransitionBlend += dt;
            RotateWorldCarousel(state->currentWorldIndex, state->targetWorldIndex, state->worldTransitionBlend);
            if (state->worldTransitionBlend >= 1.0f) {
                state->worldSlots[state->currentWorldIndex].highlight = 0.0f;
                state->worldSlots[state->targetWorldIndex].highlight = 1.0f;
                state->currentWorldIndex = state->targetWorldIndex;
                state->worldTransitionBlend = 0.0f;
                ShowWorldName(state);
            } else {
                state->worldSlots[state->currentWorldIndex].highlight -= dt;
                state->worldSlots[state->targetWorldIndex].highlight += dt;
            }
        } else if (state->worldTransitionBlend < 0.0f) {
            state->worldTransitionBlend -= dt;
            RotateWorldCarousel(state->currentWorldIndex, state->targetWorldIndex, state->worldTransitionBlend);
            if (state->worldTransitionBlend <= -1.0f) {
                state->worldSlots[state->currentWorldIndex].highlight = 0.0f;
                state->worldSlots[state->targetWorldIndex].highlight = 1.0f;
                state->currentWorldIndex = state->targetWorldIndex;
                state->worldTransitionBlend = 0.0f;
                ShowWorldName(state);
            } else {
                state->worldSlots[state->currentWorldIndex].highlight -= dt;
                state->worldSlots[state->targetWorldIndex].highlight += dt;
            }
        }
    } else {
    world = &state->worldSlots[state->targetWorldIndex];
    sound = -1;
    if (pad->trg & PAD_BUTTON_B) {
        PlayUISound(0x17B);
        if (state->cursorWidget != NULL) {
            CloseWidgetRecord(state->cursorWidget);
            state->cursorWidget = NULL;
        }
        return 6;
    }
    if (world->courseCount != 0) {
        if (pad->trg & PAD_BUTTON_A) {
            if (state->cursorWidget != NULL) {
                CloseWidgetRecord(state->cursorWidget);
                state->cursorWidget = NULL;
            }
            PlayUISound(0x179);
            state->field0x14D = world->courses[state->cursorCourseIndex].characterId;
            state->field0x14E = world->courses[state->cursorCourseIndex].courseIndex;
            state->field0x14F = 0;
            return 10;
        }
        if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
            if (--state->cursorCourseIndex < 0) {
                state->cursorCourseIndex = world->courseCount - 1;
            }
            sound = 0x177;
        }
        if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
            if (++state->cursorCourseIndex >= world->courseCount) {
                state->cursorCourseIndex = 0;
            }
            sound = 0x177;
        }
    }
    if (pad->held & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
        state->worldTransitionBlend += dt;
        state->targetWorldIndex = state->currentWorldIndex + 1;
        if (state->targetWorldIndex >= 5) {
            state->targetWorldIndex = 0;
        }
    } else if (pad->held & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
        state->worldTransitionBlend -= dt;
        state->targetWorldIndex = state->currentWorldIndex - 1;
        if (state->targetWorldIndex < 0) {
            state->targetWorldIndex = 4;
        }
    }
    if (state->currentWorldIndex != state->targetWorldIndex) {
        ClearWidgetRecordText(state->cursorWidget);
        sound = 0x177;
    }
    if (sound >= 0) {
        PlayUISound(sound);
    }
    }
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x800451CC
 * @note Size: 0x8
 * @note Match: 100%
 *
 * World hub phase 8: stays in phase 8 (something else moves the hub on).
 */
s32 HoldWorldHubPhase(WorldHubState *state, PadSlot *pad, f32 dt) {
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80044F3C
 * @note Size: 0x290
 * @note Match: 99.76% (fuzzy) 8 (objcmp) 8 (rawdiff) equivalent
 *
 * World hub phase 10: starts the Champion mode course picked on the hub.
 * The first time through (field0x14F clear) it makes the course active:
 * g_worldHubCourses[field0x14E], or for -1 a generated course of four
 * random holes on the planet the carousel faces. If the course has a
 * rival intro cutscene it plays that first (phase 9 comes back here with
 * field0x14F set); otherwise, or once it is over, it sets up the course's
 * first hole and leaves for the level.
 *
 * NonMatching: register numbering only.
 */
s32 StartChampionCourse(WorldHubState *state, PadSlot *pad, f32 dt) {
    if (state->field0x14F == 0) {
        if (state->field0x14E == -1) {
            WorldHubCourse *course = &g_generatedCourse;
            s32 i;
            s32 usedMask;

            course->characterId = state->field0x14D;
            course->introMovie = -1;
            course->requiredProgress = 0;
            course->world = state->targetWorldIndex;
            course->number = 0;
            for (i = usedMask = 0; i < 4; i++) {
                s32 draw;
                s32 bit;

                do {
                    draw = MTRandomSmall() & 3;
                    bit = 1 << draw;
                } while (usedMask & bit);
                usedMask |= bit;
                course->holes[i].stage = draw + state->targetWorldIndex * 4 + 8;
                course->holes[i].mode = MTRandomSmall() % 6;
            }
            g_activeCourse = course;
        } else {
            g_activeCourse = &g_worldHubCourses[state->field0x14E];
        }
        {
            s8 movie = g_activeCourse->introMovie;

            if (movie != -1) {
                PlayWorldHubMovie(movie);
                return -1;
            }
        }
    }
    memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
    g_currentSaveSlot->courseHole = 0;
    g_pendingStageIndex = g_activeCourse->holes[0].stage;
    SetupChampionCourseHole(g_activeCourse, 0, 0);
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_NOW_LOADING;
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80044B74
 * @note Size: 0x3C8
 * @note Match: 100%
 *
 * World hub phase 11, entered from the idle phase while the save slot has
 * a notice pending: shows the "New BottleCap!" popup for
 * `bottleCapNotice`, the same popup for `unlocksNotice` and then applies
 * `pendingUnlocks`, and "Got a new clip!" for `clipNotice`, one popup at a
 * time; confirming one clears its flag. Returns to the idle phase once
 * none is left.
 */
s32 UpdateWorldHubUnlockNotices(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 result;

    switch (state->phaseStep) {
    case 0:
        if (g_currentSaveSlot->bottleCapNotice != 0) {
            state->phaseStep = 1;
        } else if (g_currentSaveSlot->unlocksNotice != 0) {
            state->phaseStep = 2;
        } else if (g_currentSaveSlot->clipNotice != 0) {
            state->phaseStep = 3;
        } else {
            return 0;
        }
        break;
    case 1:
        if (state->activePopupWidget == NULL) {
            state->activePopupWidget = SetupHelpPopupWidget(14, 0, GetResourceSlot(9));
            PlayUISound(0x182);
            state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED;
        } else if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            if (result == 0) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                PlayUISound(0x181);
                state->activePopupWidget = NULL;
                g_currentSaveSlot->bottleCapNotice = 0;
                if (g_currentSaveSlot->unlocksNotice != 0) {
                    state->phaseStep = 2;
                } else {
                    return 0;
                }
            } else {
                state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_ANSWERED;
            }
        }
        break;
    case 2:
        if (state->activePopupWidget == NULL) {
            state->activePopupWidget = SetupHelpPopupWidget(15, 0, GetResourceSlot(9));
            PlayUISound(0x182);
            state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED;
        } else if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            if (result == 0) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                PlayUISound(0x181);
                state->activePopupWidget = NULL;
                g_currentSaveSlot->unlocksNotice = 0;
                ApplyPendingUnlocks(state);
                memset(g_currentSaveSlot->pendingUnlocks, 0, sizeof(g_currentSaveSlot->pendingUnlocks));
                if (g_currentSaveSlot->clipNotice != 0) {
                    state->phaseStep = 3;
                } else {
                    return 0;
                }
            } else {
                state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_ANSWERED;
            }
        }
        break;
    case 3:
        if (state->activePopupWidget == NULL) {
            state->activePopupWidget = SetupHelpPopupWidget(16, 0, GetResourceSlot(9));
            PlayUISound(0x182);
            state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED;
        } else if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            if (result == 0) {
                ReleasePadTriggerPopupRecord(state->activePopupWidget);
                PlayUISound(0x181);
                state->activePopupWidget = NULL;
                g_currentSaveSlot->clipNotice = 0;
                return 0;
            }
            state->activePopupWidget->flags &= ~PAD_TRIGGER_POPUP_ANSWERED;
        }
        break;
    }
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x8004484C
 * @note Size: 0x328
 * @note Match: 99.90% (fuzzy) 2 (objcmp) 2 (rawdiff)
 *
 * Draws the displayed world's course list (switching to the target world
 * halfway through a carousel turn), slid in from the right as the planet
 * tilt finishes: each row with its rival's icon and name, a mark on
 * courses the save slot hasn't cleared yet, and the cursor on
 * cursorCourseIndex; then the prompt frame.
 *
 * NonMatching: register numbering only (world and the row loops' counters).
 * Not equivalent: in the else branch retail copies the rects[3] pointer into
 * r3 before slideX into r5; ours copies them the other way round. All 120
 * declaration orders, an inverted if, `character -= 9`, a `u` local and a
 * rect-pointer local do not change it.
 */
void DrawWorldHubCourseList(WorldHubState *state) {
    s32 y;
    s32 i;
    s32 slideX;
    WorldHubWorld *world;
    f32 blend;

    slideX = 322.0f * (1.0f - GetHermiteWeight01(state->orientationBlend));
    world = &state->worldSlots[state->currentWorldIndex];
    if (0.0f != (blend = state->worldTransitionBlend)) {
        f32 progress = fabsf(blend);

        if (progress >= 0.5f) {
            progress = 1.0f - progress;
            world = &state->worldSlots[state->targetWorldIndex];
            state->cursorCourseIndex = 0;
        }
        slideX = 322.0f * GetHermiteWeight01(2.0f * progress);
    }

    if (world->courseCount != 0) {
        BindTexture(state->texCache[0].boundIndex);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();

        for (i = 0; i < world->courseCount; i++) {
            s32 character = world->courses[i].characterId;

            y = i * 0x38;

            DrawQuadOffsetXY(&g_worldHubCourseListRects[0], 1, slideX, y);
            if (character > 1 &&
                !BIT_ARRAY_TEST(g_currentSaveSlot->clearedCourses, world->courses[i].courseIndex)) {
                DrawQuadOffsetXY(&g_worldHubCourseListRects[1], 1, slideX, y);
            }
            if (character < 9) {
                DrawQuadOffsetXYU(&g_worldHubCourseListRects[2], 1, slideX, y, (s16) ((character * 0xE0000) / 512));
            } else {
                DrawQuadOffsetXYU(&g_worldHubCourseListRects[3], 1, slideX, y, (s16) (((character - 9) * 0xE0000) / 512));
            }
        }
        if (world->courseCount != 0) {
            DrawQuadOffsetXY(&g_worldHubCourseListRects[4], 1, slideX, state->cursorCourseIndex * 0x38);
        }

        SetFontAtlas(0);
        for (i = 0; i < world->courseCount; i++) {
            DrawTextLine(slideX + 0x1BF, i * 0x38 + 0x3E, 0x12, ((char **) g_characterNameTable[GetLanguage()])[world->courses[i].characterId], -1);
        }
    }

    LoadResourceSlot(9);
    BindTexture(GetResourceSlotBinding(9));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&g_worldHubCourseListPromptRect, 100);
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x8004443C
 * @note Size: 0x410
 * @note Match: 99.60% (fuzzy) 18 (objcmp) 18 (rawdiff) equivalent
 *
 * Draws the world hub's 3D scene through scene view 1, lit by scene light
 * 3 instead of light 0: the displayed planet (and the one the carousel is
 * turning to) grown by its selection highlight, the background model
 * (render slot 10) without fog, then the spinning centre model (render
 * slot 2) in fog. Afterwards advances each planet's spin and rebuilds its
 * rotation, tilted by g_worldHubPlanetTilts about the axis perpendicular
 * to its position.
 *
 * NonMatching: register numbering only (the centre model and loop
 * counter swap r25/r26, the planet-table bases r27/r31).
 *
 * Tried without gain: the same tie in both units' inlined `GrowPlanet`:
 * retail colors the hoisted `&g_actorTable[5]` base first (r28), the
 * caller's index next (r27) and the planet pointer last (r26); ours planet,
 * base, index. In PlanetSelect nothing moves it: `scale` declared first, a
 * named `planets` base in either order, `planet` assigned after its
 * declaration, the index as `s8`, a caller local for the target index (all
 * 18); the planet through a pointer-returning inline helper, with or
 * without the named base (18); passing the planet in, dropping the local,
 * or a named slot index (209-220). Fixing one unit's GrowPlanet should
 * carry to the other.
 */
void DrawWorldHubScene(WorldHubState *state, Scene *scene, f32 dt) {
    SceneView *view;
    s32 current;
    s32 i;
    Actor *slot;
    Vec axis;
    Vec dir;
    AlignedMtx44 spin;
    AlignedMtx44 rot;
    AlignedMtx44 tilt;

    view = ActivateSceneView(scene, 1);

    current = state->currentWorldIndex;
    GrowPlanet(state, current);
    /* i holds the target world until the loop below reuses it. */
    i = state->targetWorldIndex;
    if (current != i) {
        GrowPlanet(state, i);
    }

    SetChannelMtx(2, view->projMtx);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    SetChannelMtx(1, view->viewMtx);
    UpdateSceneViewPlanes(view);
    SetSceneLightEnabled(scene->lights, 0, FALSE);
    SetSceneLightEnabled(scene->lights, 3, TRUE);
    SubmitSceneLights(scene->lights, view);
    scene->activeView->drawStream = scene->drawStream;
    ClearDepthSortedDrawList(scene->drawStream);
    SetRenderOption(RENDER_OPTION_0x8B, 0);

    if ((slot = g_actorTable[10]) != NULL) {
        Actor *next = slot->next;

        slot->next = NULL;
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
        slot->flags &= ~ACTOR_FLAG_HIDDEN;
        DrawRenderTree(scene, g_actorTable[10]);
        slot->next = next;
        slot->flags |= ACTOR_FLAG_HIDDEN;
    }

    if ((slot = g_actorTable[2]) != NULL) {
        slot->flags &= ~ACTOR_FLAG_HIDDEN;
        if (state->phase < 5) {
            RotZXYToMtx44(spin.m, state->spinRate.x * dt, state->spinRate.y * dt, state->spinRate.z * dt);
            RotateCollisionTree(slot, spin.m, FALSE);
        }
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, TRUE);
        SetRenderOption(RENDER_OPTION_FOG_START_Z, 0x42200000); /* 40.0f */
        SetRenderOption(RENDER_OPTION_FOG_END_Z, 0x428C0000);   /* 70.0f */
        SetRenderOption(RENDER_OPTION_FOG_COLOR, 0);
        SetRenderOption(RENDER_OPTION_FOG_TYPE, 2);
        DrawRenderTree(scene, slot);
        DrawDepthSortedDrawList(view, scene->drawStream);
        slot->flags |= ACTOR_FLAG_HIDDEN;
    }

    SetSceneLightEnabled(scene->lights, 0, TRUE);
    SetSceneLightEnabled(scene->lights, 3, FALSE);

    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        if ((slot = g_actorTable[WORLD_HUB_PLANET_SLOT + i]) != NULL) {
            state->worldSlots[i].spinAngle = dt * state->worldSlots[i].spinSpeed + state->worldSlots[i].spinAngle;
            if (state->worldSlots[i].spinAngle > (2.0f * PI_F)) {
                state->worldSlots[i].spinAngle -= (2.0f * PI_F);
            } else if (state->worldSlots[i].spinAngle < -(2.0f * PI_F)) {
                state->worldSlots[i].spinAngle += (2.0f * PI_F);
            }
            RotYToMtx44(rot.m, state->worldSlots[i].spinAngle);
            NormalizeVec3Into(&dir, &slot->pos);
            CrossVec(&g_unitAxes[1], &dir, &axis);
            NormalizeVec3(&axis);
            AxisAngleToMtx44(tilt.m, &axis, g_worldHubPlanetTilts[i]);
            ConcatMtx44(rot.m, rot.m, tilt.m);
            slot->rot[0] = *(Vec *) rot.m[0];
            slot->rot[1] = *(Vec *) rot.m[1];
            slot->rot[2] = *(Vec *) rot.m[2];
        }
    }

    ActivateSceneView(scene, 0);
}

#pragma inline_depth reset

#pragma inline_depth(5)

/* Activates scene view slot 1; SetupWorldHubScene reaches it through an inline. */
static inline SceneView *ActivateSceneViewSlot1(Scene *scene) {
    return ActivateSceneView(scene, 1);
}

/**
 * @note Address: 0x80043F9C
 * @note Size: 0x4A0
 * @note Match: 100%
 *
 * Sets up the world hub's 3D scene: scene view 1 as a 512x512 camera
 * looking at the carousel, a camera light, the five planets spaced 72
 * degrees apart on a circle of radius 15, random spins for the centre
 * model (render slot 2) and each planet, and each world's course list:
 * every course the save slot's progress has reached, plus two fixed rows
 * for every world that has one (or is in the save slot's own world mask).
 *
 * NonMatching: register numbering only (the scene view and the planet
 * loop's counters), plus the cast's int-to-float bias constant,
 * which retail takes from the TU's pool (@912).
 */
void SetupWorldHubScene(WorldHubState *state, Scene *scene) {
    SceneView *view;
    Actor *slot;
    SceneLight *light;
    WorldHubCourse *course;
    WorldHubWorld *world;
    f32 sinAngle;
    f32 cosAngle;
    s32 i;

    if ((slot = g_actorTable[2]) != NULL) {
        slot->flags |= ACTOR_FLAG_HIDDEN;
        slot->type = ACTOR_TYPE_COLLISION_STOP;
    }
    if ((slot = g_actorTable[9]) != NULL) {
        Actor *source = g_actorTable[19];

        slot->pos = source->pos;
        source->pos.x = 0.0f;
        source->pos.y = 0.0f;
        source->pos.z = 0.0f;
        FlagParentGroup(slot);
    }

    state->overrideTextureId = -1;
    view = ActivateSceneViewSlot1(scene);
    memset(view, 0, sizeof(SceneView));
    SetSceneViewViewport(DEG_TO_RAD(50.0f), view, 0x200, 0x200, 0x100, 0x100);
    SetSceneViewDepthRange(0.1f, 2e+02f, view, 0, 0xFFFFFF);
    ResetSceneViewCameraAxes(view);
    SetVecXYZ(&view->camera.eye.x, 0.0f, 0.0f, -4e+01f);
    UpdateSceneViewProjection(view);
    BuildCameraViewMtx(&view->camera, view->viewMtx);
    ResetSceneViewOrbit(view);

    if (state->overrideTextureId != -1 && (slot = g_actorTable[3]) != NULL) {
        DrawItemList *binding = GetTextureCacheSlot(
            g_renderState.texBindingCache, GetActorShape(slot)->firstPrimitive.textureId);

        binding->items->unk8 = g_selectScreenState.courseSelect->overrideTextureId;
    }

    if ((light = AddSceneLight(scene->lights)) != NULL) {
        light->desc.type = LIGHT_CAMERA;
        light->desc.unk0C = 0x3F3F47;
        *(u32 *) &light->desc.color = 0xFFFFFF00;
        light->desc.flags &= ~SCENE_LIGHT_ENABLED;
    }

    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        if ((slot = g_actorTable[WORLD_HUB_PLANET_SLOT + i]) != NULL) {
            SinCosPoly(&sinAngle, &cosAngle, (PI_F * (i * 72)) / 1.8e+02f);
            slot->pos.x = 15.0f * sinAngle;
            slot->pos.z = 15.0f * cosAngle;
            slot->pos.y = 0.0f;
            slot->flags |= ACTOR_FLAG_ROTATED;
        }
    }

    if ((slot = g_actorTable[4]) != NULL) {
        state->field0x4C = GetNodePrimitiveTextureId(slot, 0);
    }

    state->spinRate.x = (PI_F * (5.0f * MTRandomFloat())) / 1.8e+02f;
    state->spinRate.y = (PI_F * (5.0f * MTRandomFloat())) / 1.8e+02f;
    state->spinRate.z = (PI_F * (5.0f * MTRandomFloat())) / 1.8e+02f;

    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        world = &state->worldSlots[i];
        world->spinAngle = (PI_F / 2.0f) * MTRandomFloat();
        world->spinSpeed = DEG_TO_RAD(30.0f) * MTRandomFloat() - DEG_TO_RAD(15.0f);
        world->highlight = 0.0f;
        world->courseCount = 0;
    }

    state->worldMask = 0;
    course = g_worldHubCourses;
    for (i = 0; i < WORLD_HUB_COURSE_COUNT; i++, course++) {
        if (course->requiredProgress > g_currentSaveSlot->progress) {
            break;
        }
        state->worldMask |= 1 << course->world;
        {
            WorldHubWorld *listed = &state->worldSlots[course->world];

            if (listed->courseCount < 7) {
                listed->courses[listed->courseCount].characterId = course->characterId;
                listed->courses[listed->courseCount].courseIndex = i;
                listed->courseCount++;
            }
        }
    }

    state->worldMask |= g_currentSaveSlot->worldMask;
    for (i = 0; i < WORLD_HUB_WORLD_COUNT; i++) {
        if (state->worldMask & (1 << i)) {
            world = &state->worldSlots[i];
            world->courses[world->courseCount].characterId = 1;
            world->courses[world->courseCount].courseIndex = -1;
            world->courses[world->courseCount + 1].characterId = 0;
            world->courses[world->courseCount + 1].courseIndex = -1;
            world->courseCount += 2;
        }
    }
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80043EB4
 * @note Size: 0xE8
 * @note Match: 100%
 *
 * World hub phase 9, entered by PlayWorldHubMovie: plays movie
 * `movieIndex` (one of Champion mode's cutscenes, started by the hub's
 * event scripts) with its subtitles. When it stops playing, or START is
 * pressed on a movie already watched, closes it, frees the subtitles,
 * marks the movie watched in the save slot and returns to the phase the
 * hub came from.
 */
s32 UpdateWorldHubMovie(WorldHubState *state, PadSlot *pad, f32 dt) {
    UpdateMovieState(state->movie, dt);
    if (state->textWindow != NULL) {
        UpdateTextWindowScript(state->textWindow, state->movie);
    }
    if (((g_padStatus->trg & PAD_BUTTON_START) && (g_currentSaveSlot->moviesSeen & (1 << state->movieIndex))) ||
        GetMovieState(state->movie) != MOVIE_PLAYING) {
        CloseMovie(state->movie);
        DestroyMovie(state->movie);
        if (state->textWindow != NULL) {
            DestroyTextWindow(state->textWindow);
            state->textWindow = NULL;
        }
        g_currentSaveSlot->moviesSeen |= 1 << state->movieIndex;
        state->field0x14F = 1;
        state->movie = NULL;
        return state->prevPhase;
    }
    return -1;
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80043D68
 * @note Size: 0x14C
 * @note Match: 100%
 *
 * Plays movie `movieIndex` (with its subtitles) on the world hub, which
 * enters phase 9 to show it; does nothing if that movie slot is empty or
 * the movie can't be opened. Reached from the actor-event opcode
 * OpPlayWorldHubMovie.
 */
void PlayWorldHubMovie(s32 movieIndex) {
    WorldHubState *state = g_selectScreenState.courseSelect;
    char **path;
    Movie *movie;
    TextWindowState *textWindow;

    state->movie = NULL;
    path = &g_moviePaths[movieIndex];
    state->textWindow = NULL;
    if (*path != NULL && (movie = CreateMovie()) != NULL) {
        SetAmbientSoundChannel(0, 0);
        SetMovieDrawRect(movie, 0, 0, 640, 480);
        if (OpenMovie(movie, path, FALSE, FALSE)) {
            THPPlayerSetVolume(movie->player, 100, 0);
            PlayMovie(movie);
            textWindow = CreateTextWindow(movieIndex, GetLanguage(), 0x18B, 0x280, 0x1A4, 0x280);
            state->textWindow = textWindow;
            if (textWindow != NULL) {
                SetTextWindowBuffer(state->textWindow, 1);
            }
            state->movieIndex = movieIndex;
            state->movie = movie;
            state->prevPhase = state->phase;
            state->phase = 9;
            state->phaseStep = 0;
            SetHubCharacterPose(state->player.actor, 0);
            SetActorPose(state->posed.actor, 0);
            return;
        }
        DestroyMovie(movie);
    }
}

#pragma inline_depth reset

#pragma inline_depth(5)

/**
 * @note Address: 0x80043D4C
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Returns g_selectScreenState's own +0x1C field if g_selectScreenState is non-NULL, else
 * NULL. Sole caller is CheckObjectTrigger (ObjectTriggerCheck),
 * which uses the result as a target object pointer when g_gameStateIndex is
 * GAME_STATE_WORLD_HUB (3).
 */
void *GetWorldHubPlayer(void) {
    if (g_selectScreenState.courseSelect != NULL) {
        return g_selectScreenState.courseSelect->models[0];
    }
    return NULL;
}

#pragma inline_depth reset

/**
 * @note Address: 0x80043A74
 * @note Size: 0x2D8
 * @note Match: 100%
 *
 * The world hub's pause menu, run instead of the phase handlers while
 * `state->paused` is set. Step 0 is the plain pause screen, which START
 * closes. Otherwise it opens a CONTINUE/QUIT popup; QUIT asks Yes/No, and
 * Yes quits to the front end. Every other answer closes the menu.
 */
void UpdateWorldHubPauseMenu(WorldHubState *state, PadSlot *pad, f32 dt) {
    s32 language = GetLanguage();
    s32 result;

    if (state->pauseMenuStep == 0) {
        if (pad->trg & PAD_BUTTON_START) {
            state->paused = FALSE;
            StartChampionFade();
        }
    } else if (state->pauseMenuStep == 1) {
        state->activePopupWidget = AllocPadTriggerPopupRecord();
        if (state->activePopupWidget != NULL) {
            AddPadTriggerPopupItem(state->activePopupWidget, 0, g_pauseMenuPrompts[language].line0, PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED);
            AddPadTriggerPopupItem(state->activePopupWidget, 1, g_pauseMenuPrompts[language].line1, 0);
        }
        SetPadTriggerPopupPos(state->activePopupWidget, 0xE0, 0xC4, 1);
        SetPadTriggerPopupSlidePos(state->activePopupWidget, 0xE0, 0xC4, 1);
        state->activePopupWidget->flags = (state->activePopupWidget->flags & ~0x4005);
        InitPadTriggerPopupRecord(state->activePopupWidget, PopupItemListCallback, PAD_TRIGGER_POPUP_CALL_DRAW, 0);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);
        state->activePopupWidget->flags |= 5;
        state->pauseMenuStep++;
    } else if (state->pauseMenuStep == 2) {
        if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            ReleasePadTriggerPopupRecord(state->activePopupWidget);
            state->activePopupWidget = NULL;
            if (result == 1) {
                state->activePopupWidget = AllocPadTriggerPopupRecord();
                if (state->activePopupWidget != NULL) {
                    AddPadTriggerPopupItem(state->activePopupWidget, 0, g_confirmPrompts[language].line0, 0);
                    AddPadTriggerPopupItem(state->activePopupWidget, 1, g_confirmPrompts[language].line1, PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED);
                }
                SetPadTriggerPopupPos(state->activePopupWidget, 0xE0, 0xC4, 1);
                SetPadTriggerPopupSlidePos(state->activePopupWidget, 0xE0, 0xC4, 1);
                state->activePopupWidget->flags = (state->activePopupWidget->flags & ~0x4005);
                InitPadTriggerPopupRecord(state->activePopupWidget, PopupItemListCallback, PAD_TRIGGER_POPUP_CALL_DRAW, 0);
                state->activePopupWidget->flags |= 5;
                state->pauseMenuStep++;
            } else {
                state->paused = FALSE;
                StartChampionFade();
            }
        }
    } else if (state->pauseMenuStep == 3) {
        if (GetPadTriggerPopupResult(state->activePopupWidget, &result)) {
            ReleasePadTriggerPopupRecord(state->activePopupWidget);
            state->activePopupWidget = NULL;
            ClearPadSlotFlags(1);
            if (result == 0) {
                OnLevelMessageClosed(0);
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_FRONT_END;
            } else {
                state->paused = FALSE;
                StartChampionFade();
            }
        }
    }

    if (!state->paused) {
        OnLevelMessageClosed(0);
    }
}

/* The model (other than the player) the player is pointing at: within
 * 1.5 on the ground and within 30 degrees of the player's facing. A plain
 * static at the end of the file, as retail's pool shows (its 1.5f is the
 * unit's first constant): compiled first, then inlined into
 * UpdateCourseSelectIdle; the linker strips the unused copy. */
static Actor *FindPointedModel(Actor *player) {
    s32 i;
    Actor *model;

    for (i = 0; i < g_selectScreenState.courseSelect->modelCount; i++) {
        Vec toModel;

        model = g_selectScreenState.courseSelect->models[i];

        if (model != NULL && model != player && !(model->flags & ACTOR_FLAG_DISABLED)) {
            SubVecXZ(&toModel, &model->pos, &player->pos);
            if (NormalizeVec3(&toModel) <= 1.5f && DotVec(&toModel, &player->rot[2]) > 0.8660254f) {
                return model;
            }
        }
    }
    return NULL;
}

/**
 * @note Match: not in retail (the linker strips it)
 *
 * Never called. Compiled second (the file compiles bottom-up), after
 * PoolHubFirst: creates the 0.0f and -1.0f pool entries next, ahead of
 * FindPointedModel's 0.8660254f, the order retail's .sdata2 shows.
 */
static f32 PoolHubSigns(s32 n) {
    if (n == 0) {
        return 0.0f;
    }
    return -1.0f;
}

/**
 * @note Match: not in retail (the linker strips it)
 *
 * Never called. The last function in the file, so compiled first: creates
 * the unit's first pool entries in retail's .sdata2 order: FindPointedModel's
 * 1.5f, then 1.0f and the int-to-float conversion constant. The
 * conversion constant comes after a function's float literals, so 0.0f and
 * -1.0f go in PoolHubSigns.
 */
static f32 PoolHubFirst(s32 n) {
    if (n == 0) {
        return 1.5f;
    }
    if (n == 1) {
        return 1.0f;
    }
    return n;
}
