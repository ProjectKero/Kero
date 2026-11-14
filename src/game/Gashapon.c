#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>

#include "game/PortHooks.h"
#include "game/main.h"
#include "game/Gashapon.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/Quads.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/Font.h"
#include "game/SaveSlotSelect.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/FadeState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/AlignedMtx44.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PollPads.h"
#include "game/CameraMatrices.h"
#include "game/Mtx44Mtx33Convert.h"
#include "game/Mtx44.h"
#include "game/SoundPlayback.h"
#include "game/ShapeSkinning.h"
#include "game/SaveSlotState.h"
#include "game/FrogKind.h"
#include "game/KeroNatives.h"
#include "game/GetOwnedItemCount.h"
#include "game/ActorPool.h"
#include "game/CatalogDisplay.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/AssetTables.h"
#include "game/StreamBuffer.h"
#include "game/TexCacheEntries.h"
#include "game/SceneViewCameras.h"
#include "game/SceneCamera.h"
#include "game/Color4f.h"
#include "game/DrawItemList.h"
#include "game/ShapeRecord.h"
#include "musyx/musyx.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/ActorShape.h"
#include "game/SfxIds.h"
#include "game/ModelExtraData.h"
#include "game/MathConstants.h"
#include "game/ModelAnim.h"
#include <dolphin/pad.h>

/* The Gashapon screen (GAME_STATE_GASHAPON): the 0x788C-byte blob g_gashaponState points
 * to. Only the fields the update steps touch are named. */
typedef struct GashaponState {
    PadSlot *pads[4];   /* 0x00: the four controller ports, refreshed every step */
    u8 phase;           /* 0x10: GASHAPON_PHASE_* */
    u8 capsuleShown;    /* 0x11: the prize capsule is out and drawn */
    u8 prize;           /* 0x12: the prize index the machine picked, 0-19 */
    Actor *machine;     /* 0x14: the gashapon machine; its extra data counts the animation */
    f32 popupX;         /* 0x18: where the prize popup is drawn */
    f32 popupY;         /* 0x1C */
    f32 popupZ;         /* 0x20: set with popupX/Y but never read; probably the popup's depth */
    f32 popupScale;     /* 0x24 */
    f32 capsuleSpeed;   /* 0x28: the capsule fall speed, per step */
    f32 popupGoalX;     /* 0x2C: where the popup settles */
    f32 popupGoalY;     /* 0x30 */
    u8 pad34[4];
    f32 scroll;         /* 0x38: how far the background has scrolled */
    f32 timer;          /* 0x3C: seconds left in a timed phase */
    u8 pad40[0x400 - 0x40];
    CatalogDisplay catalog; /* 0x400 */
} GashaponState;

#define GASHAPON_PHASE_LEAVE 0      /* going back to the hub */
#define GASHAPON_PHASE_IDLE 1       /* waiting for A */
#define GASHAPON_PHASE_TILT 2       /* the machine is tilting with the stick: only its tilt animation and sound; the prize does not depend on it */
#define GASHAPON_PHASE_NO_MONEY 3   /* not enough money */
#define GASHAPON_PHASE_FULL 4       /* the prize has no room left */
#define GASHAPON_PHASE_PAY 5        /* the coin goes in */
#define GASHAPON_PHASE_TURN 6       /* the crank turns */
#define GASHAPON_PHASE_DROP 7       /* waiting out the crank */
#define GASHAPON_PHASE_FALL 8       /* the capsule falls to the machine floor */
#define GASHAPON_PHASE_BOUNCE 9     /* it bounces out of the machine */
#define GASHAPON_PHASE_OPEN 10      /* it spins up to the popup */
#define GASHAPON_PHASE_PRIZE 11     /* the popup is shown */

/* NULL outside the Gashapon screen. */
GashaponState *g_gashaponState;

TexturedRect g_gashaponPanelRects[6] = {
    { 0, 0, 248, 184, 8192, 0, 16128, 5888 },
    { 0, 0, 160, 40, 0, 7936, 5120, 9216 },
    { 0, 0, 120, 40, 5120, 7936, 8960, 9216 },
    { 0, 0, 160, 40, 8960, 7936, 14080, 9216 },
    { 0, 0, 200, 64, 8192, 5888, 14592, 7936 },
    { 0, 0, 256, 248, 0, 0, 8192, 7936 },
};

TexturedRect g_gashaponRects[19] = {
    { 0, 0, 240, 176, 7936, 0, 15616, 5632 },
    { 0, 0, 152, 32, 7936, 5632, 12800, 6656 },
    { 0, 0, 112, 32, 12800, 5632, 16384, 6656 },
    { 0, 0, 152, 32, 7936, 6656, 12800, 7680 },
    { 0, 0, 192, 56, 0, 7680, 6144, 9472 },
    { 0, 0, 16, 24, 6144, 7680, 6656, 8448 },
    { 0, 0, 16, 24, 6656, 7680, 7168, 8448 },
    { 0, 0, 16, 24, 7168, 7680, 7680, 8448 },
    { 0, 0, 16, 24, 7680, 7680, 8192, 8448 },
    { 0, 0, 16, 24, 8192, 7680, 8704, 8448 },
    { 0, 0, 16, 24, 8704, 7680, 9216, 8448 },
    { 0, 0, 16, 24, 9216, 7680, 9728, 8448 },
    { 0, 0, 16, 24, 9728, 7680, 10240, 8448 },
    { 0, 0, 16, 24, 10240, 7680, 10752, 8448 },
    { 0, 0, 16, 24, 10752, 7680, 11264, 8448 },
    { 0, 0, 16, 24, 11264, 7680, 11776, 8448 },
    { 0, 0, 16, 24, 11776, 7680, 12288, 8448 },
    { 0, 0, 248, 240, 0, 0, 7936, 7680 },
    { 0, 0, 128, 64, 12032, 7936, 16128, 9984 },
};

TexturedRect g_gashaponPrizeRects[20] = {
    { 0, 0, 48, 48, 0, 0, 1536, 6144 },
    { 0, 0, 48, 48, 1536, 0, 3072, 6144 },
    { 0, 0, 48, 48, 3072, 0, 4608, 6144 },
    { 0, 0, 48, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 48, 48, 6144, 0, 7680, 6144 },
    { 0, 0, 48, 48, 7680, 0, 9216, 6144 },
    { 0, 0, 48, 48, 9216, 0, 10752, 6144 },
    { 0, 0, 48, 48, 10752, 0, 12288, 6144 },
    { 0, 0, 48, 48, 12288, 0, 13824, 6144 },
    { 0, 0, 48, 48, 0, 6144, 1536, 12288 },
    { 0, 0, 48, 48, 1536, 6144, 3072, 12288 },
    { 0, 0, 48, 48, 3072, 6144, 4608, 12288 },
    { 0, 0, 48, 48, 4608, 6144, 6144, 12288 },
    { 0, 0, 48, 48, 6144, 6144, 7680, 12288 },
    { 0, 0, 48, 48, 7680, 6144, 9216, 12288 },
    { 0, 0, 48, 48, 9216, 6144, 10752, 12288 },
    { 0, 0, 48, 48, 10752, 6144, 12288, 12288 },
    { 0, 0, 48, 48, 12288, 6144, 13824, 12288 },
    { 0, 0, 48, 48, 13824, 0, 15360, 6144 },
    { 0, 0, 48, 48, 13824, 6144, 15360, 12288 },
};

TexturedRect g_gashaponDimRect = { 152, 294, 488, 366, 0, 0, 10752, 9216 };

/* True once the machine animation has finished (the top bit of the first word
 * of the machine extra data). */
#define GASHAPON_ANIM_DONE(state) (*(u32 *) (state)->machine->extraData & MODEL_ANIM_DONE)

/* The rare prizes (the smallest group), rolled again until one that can be given comes up:
 * the two key items (18 and 19) only while not already owned and not
 * already one of the player's frog presets. */
static inline u8 PickRareGashaponPrize(SaveSlotData *save) {
    u16 roll;

    for (;;) {
        roll = MTRandom();
        if (roll < 0x3333) {
            return 3;
        }
        if (roll < 0x6666) {
            return 14;
        }
        if (roll < 0x999A) {
            return 5;
        }
        if (roll < 0xCCCD) {
            if (save->frogGrowth[FROG_KIND_SEBASTIAN] == FROG_GROWTH_NONE && save->partyFrogs[0] != 2 && save->partyFrogs[1] != 2 && save->partyFrogs[2] != 2) {
                return 18;
            }
        } else if (save->frogGrowth[FROG_KIND_SLUGGER] == FROG_GROWTH_NONE && save->partyFrogs[0] != 3 && save->partyFrogs[1] != 3 && save->partyFrogs[2] != 3) {
            return 19;
        }
    }
}

/* The uncommon prizes, eleven roughly equal slices of the roll. */
static inline u8 PickUncommonGashaponPrize(void) {
    u16 roll = MTRandom();

    if (roll < 0x1746) {
        return 4;
    }
    if (roll < 0x2E8C) {
        return 6;
    }
    if (roll < 0x45D1) {
        return 7;
    }
    if (roll < 0x5D17) {
        return 8;
    }
    if (roll < 0x745D) {
        return 9;
    }
    if (roll < 0x8BA3) {
        return 11;
    }
    if (roll < 0xA2E9) {
        return 12;
    }
    if (roll < 0xBA2F) {
        return 13;
    }
    if (roll < 0xD174) {
        return 15;
    }
    if (roll < 0xE8BA) {
        return 10;
    }
    return 16;
}

/* The common prizes (the largest group), a third of the roll each. */
static inline u8 PickCommonGashaponPrize(void) {
    u16 roll = MTRandom();

    if (roll < 0x5555) {
        return 0;
    }
    if (roll < 0xAAAB) {
        return 1;
    }
    return 2;
}

/**
 * @note Address: 0x80073070
 * @note Size: 0x4C0
 *
 * Picks the prize (0-19) a gashapon capsule holds. A first roll chooses the
 * kind: the rare prizes (5%, 10%, then 15% of the rolls), the uncommon ones
 * (20%, 55%, 60%) or the common ones (the rest), as the save's `progress`
 * grows (below 6, below 12, then beyond).
 */
u8 PickGashaponPrize(SaveSlotData *save) {
    u16 roll = MTRandom();

    if (save->progress < 6) {
        if (roll < 0xCCD) {
            return PickRareGashaponPrize(save);
        }
        if (roll < 0x4000) {
            return PickUncommonGashaponPrize();
        }
    } else if (save->progress < 12) {
        if (roll < 0x199A) {
            return PickRareGashaponPrize(save);
        }
        if (roll < 0xA666) {
            return PickUncommonGashaponPrize();
        }
    } else {
        if (roll < 0x2666) {
            return PickRareGashaponPrize(save);
        }
        if (roll < 0xC000) {
            return PickUncommonGashaponPrize();
        }
    }
    return PickCommonGashaponPrize();
}

/**
 * @note Address: 0x80072D7C
 * @note Size: 0x2F4
 *
 * GAME_STATE_GASHAPON (8)'s `init` handler - see game/GameStates.c's
 * dispatch table. Allocates the Gashapon state's 0x788C-byte heap block
 * (`Z_Malloc`, zeroed, stored to `g_gashaponState`), then runs the same
 * per-level-entry setup as the other Init*State functions (`ResetScene`,
 * `ResetFontAtlases`, `SetDvdReadMode(1)` - see InitVsArenaState/
 * InitVsSetupState), then `LoadStateScene(g_scene, &g_stateAssetTable[3],
 * 0, 0)` - the same "populate scene from template list" helper
 * InitPicwickState and InitShopState call with their own index.
 *
 * `state->0x14` ("child", see ExitGashaponState) is set from
 * `SpawnSceneModel(g_scene, &g_gashpongMsfPath, &kGashaponStateRodata[0x2C])`;
 * when non-NULL, clears bits 0x68000040 of its flags, places it at
 * x -0.25, z 0.31 turned 10 degrees about Y, and ORs 0xC0000000 into
 * the flags its extra data starts with.
 *
 * Lays out the state's catalog display in mode 3; ExitGashaponState
 * releases it.
 *
 * Then, only when `g_actorTable[0]` (a render-slot handle) is set, binds
 * that slot's own texture-cache entry via `GetTextureCacheSlot` (base
 * = `g_renderState`'s own +0x1168 field, index = the texture id of the
 * render slot's shape's first primitive - the same lookup
 * DrawHolePreviewModeSelector's own `EnableBlendingB`/`BindTexture`
 * pair and this cluster's own UpdateGashaponState use) and writes a
 * computed fade-progress byte (`(255.0f * (1.0f -
 * cacheSlot->0x14))`, stored to both +3 and +0xF) plus an OR-mask on the
 * slot's own +0x1C halfword and a byte write through its own +0x20
 * pointer field.
 *
 * Sets `state->0x10 = 1` (the "purchase result" code UpdateGashaponState
 * switches on - 1, no result yet) and `state->0x38` (the scrolling
 * background's pitch accumulator). ORs 0x18000040 into the flags of
 * g_actorTable[0x13], a different render slot from the one bound above.
 *
 * The remainder initializes the scene's active view (the one
 * `OpSetCameraMode` writes): clears its status byte, sets the camera eye
 * with SetVec3 (x is the same 0.0f stored to `state->0x38`) and the field
 * of view, calls UpdateSceneViewProjection, then resets the camera basis
 * to identity.
 *
 * Finishes with `SetSyncDvdRead()`, a fade from opaque to transparent
 * black on g_screenFadeOverlay (colors from `kGashaponStateRodata`), clears `g_fadeState[0]`, and finally
 * `SetAmbientSoundChannel(0, 5)`.
 */
void InitGashaponState(void) {
    Vec zero = {0.0f, 0.0f, 0.0f}; /* unused */
    Scene *scene = g_scene;
    GashaponState *state;
    Actor *child;
    SceneView *view;
    f32 scrollPitch;

    state = Z_Malloc(sizeof(*state));
    g_gashaponState = state;
    memset(state, 0, sizeof(*state));

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[3], FALSE, NULL);

    state->machine = SpawnSceneModel(g_scene, &g_gashpongMsfPath, "gashapong");
    child = state->machine;
    if (child != NULL) {
        u32 mask = child->flags;
        u32 *animFlags = child->extraData;
        f32 cos10 = COS_10_DEG; /* turned 10 degrees about Y */

        mask &= 0x97FFFFBF;
        child->flags = mask;
        child->pos.x = -0.25f;
        child->pos.z = 0.31f;
        child->rot[0].x = cos10;
        child->rot[0].z = SIN_10_DEG;
        child->rot[2].x = -SIN_10_DEG;
        child->rot[2].z = cos10;
        *animFlags |= 0xC0000000;
    }

    InitCatalogDisplay(scene, &state->catalog, 3);
    ConfigurePadRepeatState(1, 0xF, 8, 4);

    if (g_actorTable[0] != 0) {
        Actor *slotRec = g_actorTable[0];
        u16 idx = slotRec->shapeIndex;
        void *base = g_renderState.texBindingCache;
        ShapeRecord *shape = scene->shapeTable->entries[idx].shape;
        u16 texId = shape->firstPrimitive.textureId;
        void *cacheSlot = GetTextureCacheSlot(base, texId);
        f32 progress = 0.1f;
        s8 fadeByte;

        ((DrawItemList *) cacheSlot)->transparency = progress;
        fadeByte = (255.0f * (1.0f - ((DrawItemList *) cacheSlot)->transparency));
        ((DrawItemList *) cacheSlot)->defaultChanColor.rgba.a = fadeByte;
        ((DrawItemList *) cacheSlot)->color0C.rgba.a = fadeByte;
        ((DrawItemList *) cacheSlot)->flags |= DRAW_ITEM_LIST_FLAG_BLEND;
        ((DrawItemList *) cacheSlot)->items->alphaPreset = 3;
    }

    state->phase = GASHAPON_PHASE_IDLE;
    scrollPitch = 0.0f;
    state->scroll = scrollPitch;

    g_actorTable[0x13]->flags |= ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_HIDDEN;

    state->popupX = 320.0f;
    state->popupY = 160.0f;
    state->popupZ = 0.2f;
    state->popupScale = 1.0f;

    view = scene->activeView;
    view->status = SCENE_VIEW_IDLE;
    SetVec3(&view->camera.eye, scrollPitch, 0.5f, -1.4f);
    view->fovY = DEG_TO_RAD(55.0f);
    UpdateSceneViewProjection(view);
    {
        f32 v088 = 1.0f;
        f32 v034 = 0.0f;

        view->camera.right.x = v088;
        view->camera.right.y = v034;
        view->camera.right.z = v034;
        view->camera.up.x = v034;
        view->camera.up.y = v088;
        view->camera.up.z = v034;
        view->camera.forward.x = v034;
        view->camera.forward.y = v034;
        view->camera.forward.z = v088;
    }

    SetSyncDvdRead();

    {
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    SetAmbientSoundChannel(0, 5);
}

/**
 * @note Address: 0x80072D08
 * @note Size: 0x74
 *
 * GAME_STATE_GASHAPON (8)'s real exit handler: mutes the ambient sound
 * channel, clears pad slot 1's own flags, releases the state's own
 * machine model (if any) via ReleaseActor, releases its catalog
 * display, resets the scene, frees the
 * whole state blob via Z_Free, and clears the state pointer.
 */
void ExitGashaponState(void) {
    void *child;

    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1);
    child = g_gashaponState->machine;
    if (child != NULL) {
        ReleaseActor(g_scene->actorPool, child);
    }
    ReleaseCatalogDisplay(g_scene, &g_gashaponState->catalog);
    ResetScene(g_scene);
    FREE(g_gashaponState);
}

/**
 * @note Address: 0x80072974
 * @note Size: 0x39C
 *
 * Draws the Gashapon prize popup scaled by the state float at +0x24 and
 * centred on (+0x18, +0x1C): a backdrop quad, a panel quad and the prize
 * picture (g_gashaponPrizeRects entry for the prize in byte +0x12), then, through a
 * channel matrix carrying the same scale and position, the prize name and
 * its description. The channel matrix goes back to a unit scale at the end.
 */
void DrawGashaponPrizePopup(GashaponState *state) {
    AlignedMtx44 mtx;
    f32 scale;
    f32 posY;
    f32 posX;
    Actor *slotActor;

    slotActor = g_actorTable[5];
    BindActorShapeQuads(slotActor);
    scale = state->popupScale;
    posY = state->popupY;
    posX = state->popupX;
    DrawQuadAtCorners(&g_gashaponPanelRects[5], 1, (-128.0f * scale + posX), (-124.0f * scale + posY),
                      (128.0f * scale + posX), (124.0f * scale + posY));

    slotActor = g_actorTable[4];
    BindActorShapeQuads(slotActor);
    posY = state->popupY;
    posX = state->popupX;
    scale = state->popupScale;
    DrawQuadAtCorners(&g_gashaponRects[0x11], 1, (-124.0f * scale + (s32) posX), (-120.0f * scale + (s32) posY),
                      (124.0f * scale + posX), (120.0f * scale + posY));

    slotActor = g_actorTable[7];
    BindActorShapeQuads(slotActor);
    posY = state->popupY;
    posX = state->popupX;
    scale = state->popupScale;
    DrawQuadAtCorners(&g_gashaponPrizeRects[state->prize], 1, (-24.0f * scale + (s32) posX),
                      (-74.0f * scale + (s32) posY), (24.0f * scale + posX),
                      (-26.0f * scale + posY));

    Mtx44Identity(mtx.m);
    mtx.m[0][0] = mtx.m[1][1] = state->popupScale;
    mtx.m[3][0] = state->popupX;
    mtx.m[3][1] = state->popupY;
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    SetFontAtlas(0);
    DrawMultilineText(-0x5B, -0x11, 0x12, 0x18, 0, g_activeStockedItemTable[state->prize].name, 0xE758A5FF);
    DrawMultilineText(-0x4A, 0xB, 0x12, 0x18, 2, g_activeStockedItemTable[state->prize].desc, 0x7DFCFF);
    mtx.m[1][1] = 1.0f;
    mtx.m[0][0] = 1.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][0] = 0.0f;
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
}

/**
 * @note Address: 0x80072690
 * @note Size: 0x2E4
 *
 * Draws the Gashapon panel twice, once with the texture of the actor in
 * g_actorTable[5] and once with the one in [4]; the second pass skips the
 * lever quad when the purchase result (`state` byte 0x10) is 3 and draws it
 * tinted instead. Then the player coin total, capped at 999999, goes in one
 * digit at a time from the right.
 */
void DrawGashaponPanelAndCoins(GashaponState *state) {
    s32 i;
    s32 coins;
    s32 x;
    s32 digits;

    BindActorShapeQuads(g_actorTable[5]);
    DrawQuadOffsetXY(&g_gashaponPanelRects[0], 1, 0x176, 0x1F);
    if (state->phase != GASHAPON_PHASE_NO_MONEY) {
        DrawQuadOffsetXY(&g_gashaponPanelRects[1], 1, 0x1B7, 0xEA);
    }
    DrawQuadOffsetXY(&g_gashaponPanelRects[2], 1, 0x1E1, 0x114);
    DrawQuadOffsetXY(&g_gashaponPanelRects[3], 1, 0x1B7, 0x13A);
    DrawQuadOffsetXY(&g_gashaponPanelRects[4], 1, 0x198, 0x16E);

    BindActorShapeQuads(g_actorTable[4]);
    DrawQuadOffsetXY(&g_gashaponRects[0], 1, 0x176, 0x1F);
    if (state->phase != GASHAPON_PHASE_NO_MONEY) {
        DrawQuadOffsetXY(&g_gashaponRects[1], 1, 0x1B9, 0xEC);
    }
    DrawQuadOffsetXY(&g_gashaponRects[2], 1, 0x1E1, 0x114);
    DrawQuadOffsetXY(&g_gashaponRects[3], 1, 0x1B9, 0x13C);
    DrawQuadOffsetXY(&g_gashaponRects[4], 1, 0x197, 0x16E);
    if (state->phase == GASHAPON_PHASE_NO_MONEY) {
        SetColoredTexturedQuadState(1);
        DrawColoredQuadOffset(&g_gashaponRects[1], 1, 0xFFFFFF7F, 0x1B9, 0xEC);
    }
    SetTexturedQuadState(1);

    coins = g_currentSaveSlot->money;
    if (coins > 1000000) {
        coins = 999999;
    }
    if (coins < 10) {
        digits = 1;
    } else if (coins < 100) {
        digits = 2;
    } else if (coins < 1000) {
        digits = 3;
    } else if (coins < 10000) {
        digits = 4;
    } else if (coins < 100000) {
        digits = 5;
    } else {
        digits = 6;
    }
    x = 0x228;
    for (i = 0; i < digits; i++) {
        DrawQuadOffsetXY(&g_gashaponRects[coins % 10 + 5], 1, x, 0x181);
        coins /= 10;
        x -= 12;
    }
}

/**
 * @note Address: 0x80071E98
 * @note Size: 0x7F8
 *
 * The Gashapon screen update, run `frames` times. Each step refreshes the four
 * pads and runs the machine for the current phase: wait for A (B leaves, and
 * with less than 2000 money it is refused), tilt the machine with the stick,
 * take the money, turn the crank, drop a random capsule from the machine and
 * bounce it out and up to the prize popup, which then eases to its corner
 * until A is pressed. Every step also scrolls the background and advances the
 * machine animation, the scene and the screen fade by 1/30 s.
 */
void RunGashaponFrames(GashaponState *state, s32 frames) {
    f32 one = 1.0f;
    f32 scrollStep = 0.0078125f;
    SaveSlotData *save = g_currentSaveSlot;
    s32 step;

    for (step = 0; step < frames; step++) {
        PollPads(state->pads, step);

        switch (state->phase) {
        case GASHAPON_PHASE_IDLE: {
            PadSlot *pad = state->pads[0];

            if (pad->trg & PAD_BUTTON_B) {
                PlayUISound(SFX_MENU_CANCEL);
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                state->phase = GASHAPON_PHASE_LEAVE;
            } else if (g_currentSaveSlot->money < 0x7D0U) {
                state->phase = GASHAPON_PHASE_NO_MONEY;
            } else if (pad->trg & PAD_BUTTON_A) {
                PlayUISound(SFX_COIN);
                state->phase = GASHAPON_PHASE_PAY;
            } else if (pad->prevSubstickX < -PAD_STICK_THRESHOLD || pad->prevSubstickX > PAD_STICK_THRESHOLD || pad->prevSubstickY < -PAD_STICK_THRESHOLD || pad->prevSubstickY > PAD_STICK_THRESHOLD) {
                state->phase = GASHAPON_PHASE_TILT;
            }
            break;
        }
        case GASHAPON_PHASE_TILT: {
            PadSlot *pad = state->pads[0];

            if (pad->prevSubstickX >= -PAD_STICK_THRESHOLD && pad->prevSubstickX <= PAD_STICK_THRESHOLD && pad->prevSubstickY >= -PAD_STICK_THRESHOLD && pad->prevSubstickY <= PAD_STICK_THRESHOLD) {
                if (GASHAPON_ANIM_DONE(state)) {
                    state->phase = GASHAPON_PHASE_IDLE;
                }
            } else if (GASHAPON_ANIM_DONE(state)) {
                SwitchAnimChannel(state->machine, GASHAPON_ANIM_SHAKE);
                PlayUISound(SFX_GASHAPON_TILT);
            }
            break;
        }
        case GASHAPON_PHASE_NO_MONEY:
            if (state->pads[0]->trg & (PAD_BUTTON_A | PAD_BUTTON_B)) {
                PlayUISound(SFX_MENU_CANCEL);
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                state->phase = GASHAPON_PHASE_LEAVE;
            }
            break;
        case GASHAPON_PHASE_PAY:
            if (GASHAPON_ANIM_DONE(state)) {
                g_currentSaveSlot->money -= 0x7D0;
                state->timer = 0.16666667f;
                state->phase = GASHAPON_PHASE_TURN;
                PlayUISound(SFX_GASHAPON_CRANK);
            }
            break;
        case GASHAPON_PHASE_TURN:
            if (state->timer > 0.0f) {
                state->timer -= 0.033333335f;
            } else if (GASHAPON_ANIM_DONE(state)) {
                SwitchAnimChannel(state->machine, GASHAPON_ANIM_AC);
                state->timer = 0.16666667f;
                state->phase = GASHAPON_PHASE_DROP;
            }
            break;
        case GASHAPON_PHASE_DROP:
            if (state->timer > 0.0f) {
                state->timer -= 0.033333335f;
            } else {
                Actor *capsule = g_actorTable[19];
                AlignedMtx44 identity;
                ShapePrimitive *prim;
                Actor *art;

                capsule->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
                prim = &GetActorShape(capsule)->firstPrimitive;
                art = g_actorTable[20 + (MTRandom() % 6)];
                prim->textureId = GetActorShape(art)->firstPrimitive.textureId;
                state->capsuleShown = 1;
                state->popupX = 220.0f;
                state->popupY = 330.0f;
                state->popupZ = 0.7f;
                state->popupScale = 0.7f;
                state->capsuleSpeed = 0.0f;
                Mtx44Identity(identity.m);
                Mtx44ToMtx33(identity.m, capsule->rotMtx);
                capsule->pos.x = state->machine->pos.x;
                capsule->pos.y = 0.31f + state->machine->pos.y;
                capsule->pos.z = state->machine->pos.z - 0.05f;
                capsule->scale.z = 0.8f;
                capsule->scale.y = 0.8f;
                capsule->scale.x = 0.8f;
                state->prize = PickGashaponPrize(save);
                state->phase = GASHAPON_PHASE_FALL;
            }
            break;
        case GASHAPON_PHASE_FALL: {
            Actor *capsule = g_actorTable[19];

            state->capsuleSpeed -= 0.002f;
            capsule->pos.y += state->capsuleSpeed;
            if (capsule->pos.y <= 0.18f + state->machine->pos.y) {
                capsule->pos.y = 0.18f + state->machine->pos.y;
                state->capsuleSpeed = 0.8f * -state->capsuleSpeed;
                state->phase = GASHAPON_PHASE_BOUNCE;
            }
            break;
        }
        case GASHAPON_PHASE_BOUNCE: {
            Actor *capsule = g_actorTable[19];
            AlignedMtx44 rot33;
            AlignedMtx44 turn;
            AlignedMtx44 both;

            Mtx33ToMtx44Alt(rot33.m, capsule->rotMtx);
            RotYXZToMtx44(turn.m, -DEG_TO_RAD(48.0f), 0.0f, 0.0f);
            ConcatMtx44(both.m, rot33.m, turn.m);
            Mtx44ToMtx33(both.m, capsule->rotMtx);
            state->capsuleSpeed -= 0.002f;
            capsule->pos.y += state->capsuleSpeed;
            capsule->pos.z -= 0.01f;
            if (capsule->pos.y <= state->machine->pos.y) {
                capsule->pos.y = state->machine->pos.y;
                state->timer = 0.016666668f;
                state->phase = GASHAPON_PHASE_OPEN;
                g_actorTable[19]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            break;
        }
        case GASHAPON_PHASE_OPEN: {
            Actor *capsule = g_actorTable[19];
            AlignedMtx44 rot33;
            AlignedMtx44 turn;
            AlignedMtx44 both;

            Mtx33ToMtx44Alt(rot33.m, capsule->rotMtx);
            RotYXZToMtx44(turn.m, -DEG_TO_RAD(48.0f), 0.0f, 0.0f);
            ConcatMtx44(both.m, rot33.m, turn.m);
            Mtx44ToMtx33(both.m, capsule->rotMtx);
            KERO_TWEEN(&state->popupY);
            state->popupY += 8.0f;
            KERO_TWEEN(&state->popupScale);
            state->popupScale += 0.02f;
            state->timer -= 0.033333335f;
            if (state->timer <= 0.0f) {
                AlignedMtx44 identity;

                Mtx44Identity(identity.m);
                Mtx44ToMtx33(identity.m, capsule->rotMtx);
                state->popupX = 200.0f;
                state->popupY = 420.0f;
                state->popupZ = 0.5f;
                state->capsuleShown = 0;
                state->popupGoalX = 496.0f;
                state->popupGoalY = 236.0f;
                state->popupScale = 0.3f;
                state->phase = GASHAPON_PHASE_PRIZE;
                PlayUISound(SFX_GASHAPON_PRIZE);
                {
                    SaveSlotData *slot = g_currentSaveSlot;

                    if (slot->prizeCount < 0x32U) {
                        if (++slot->prizeCount >= 0x32U) {
                            UnlockBottleCap(BOTTLE_CAP_FUV);
                        }
                    }
                }
            }
            break;
        }
        case GASHAPON_PHASE_PRIZE:
            if (state->prize < 0x11U && GetOwnedItemCount(save, state->prize) >= 0x63) {
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                state->phase = GASHAPON_PHASE_FULL;
            } else if (state->pads[0]->trg & (PAD_BUTTON_A | PAD_BUTTON_B)) {
                PlayUISound(SFX_MENU_DECIDE);
                switch (state->prize) {
                case 18:
                    save->frogGrowth[FROG_KIND_SEBASTIAN] = FROG_GROWTH_EGG;
                    break;
                case 19:
                    save->frogGrowth[FROG_KIND_SLUGGER] = FROG_GROWTH_EGG;
                    break;
                default:
                    save->itemCounts[state->prize] = save->itemCounts[state->prize] + 1;
                    break;
                }
                state->phase = GASHAPON_PHASE_IDLE;
            } else {
                KERO_TWEEN(&state->popupX);
                state->popupX += 0.3f * (state->popupGoalX - state->popupX);
                KERO_TWEEN(&state->popupY);
                state->popupY += 0.3f * (state->popupGoalY - state->popupY);
                KERO_TWEEN(&state->popupScale);
                state->popupScale = 0.3f * (1.0f - state->popupScale) + state->popupScale;
            }
            break;
        case GASHAPON_PHASE_FULL:
            if (state->pads[0]->trg & (PAD_BUTTON_A | PAD_BUTTON_B)) {
                PlayUISound(SFX_MESSAGE_CLOSE);
                state->phase = GASHAPON_PHASE_IDLE;
            } else {
                KERO_TWEEN(&state->popupX);
                state->popupX += 0.3f * (state->popupGoalX - state->popupX);
                KERO_TWEEN(&state->popupY);
                state->popupY += 0.3f * (state->popupGoalY - state->popupY);
                KERO_TWEEN(&state->popupScale);
                state->popupScale = 0.3f * (1.0f - state->popupScale) + state->popupScale;
            }
            break;
        case GASHAPON_PHASE_LEAVE:
            break;
        default:
            if (GASHAPON_ANIM_DONE(state)) {
                state->phase = GASHAPON_PHASE_IDLE;
            }
            break;
        }

        state->scroll += scrollStep;
        while (state->scroll > one) {
            state->scroll -= one;
        }
        AdvanceAnimTimerAndEvaluate(state->machine, 0.033333335f);
        TickSceneFrame(g_scene, 0.033333335f);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
    }
}

/**
 * @note Address: 0x80071B94
 * @note Size: 0x304
 *
 * GAME_STATE_GASHAPON (8)'s `update` handler - see game/GameStates.c's
 * dispatch table. First runs RunGashaponFrames, the screen's phase machine,
 * unconditionally. The per-frame draw only runs when g_frameUpdateSuspended
 * is zero - the same gate every other GAME_STATE_*'s `update` checks (see
 * UpdateShopState).
 *
 * The draw itself: resets the render state, paints a gradient fullscreen
 * quad, binds the texture of the render slot in g_actorTable[4] and draws a
 * 10-row x 6-column scrolling tiled background (60 quads of
 * g_gashaponRects[0x12], offset by `state->scroll`).
 *
 * Then 2 switches on the phase byte (+0x10; 1 after InitGashaponState,
 * advanced by RunGashaponFrames): the first draws DrawGashaponPanelAndCoins
 * in every phase but 4; the second draws the "Need more C's"/"inventory
 * full" message box (`g_activeVsSetupStringTable`'s
 * `needMoreCoinsMsg`/`inventoryFullMsg`, suggesting 3 is an
 * insufficient-funds result and 4 an inventory-full one) for case 3, both
 * that box and DrawGashaponPrizePopup(state) for case 4, and only
 * DrawGashaponPrizePopup for case 11. Finishes with the same "flush the
 * screen-fade overlay/fade state, then finish the frame" tail as every
 * other GAME_STATE_*'s `update` (see UpdateShopState).
 */
void UpdateGashaponState(s32 elapsedFrames) {
    GashaponState *state = g_gashaponState;

    RunGashaponFrames(state, elapsedFrames);

    if (g_frameUpdateSuspended == 0) {
        f32 pitchX, pitchY;
        f32 rowStart, colOffset;
        s32 row, col;
        u8 resultCode;

        ResetRenderState();
        SetScreenRenderState();
        DrawFullscreenGradientQuad(0x95EA33FF, 0x6BE927FF);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);

        BindActorShapeQuads(g_actorTable[4]);

        {
            TexturedRect *rect = &g_gashaponRects[0x12];

            pitchX = 128.0f;
            pitchY = 64.0f;
            row = 0;
            do {
                col = 0;
                do {
                    colOffset = pitchX * state->scroll;
                    rowStart = (pitchX * col) + colOffset;
                    DrawQuadOffsetXY(rect, 1,
                                      (rowStart - pitchX),
                                      ((pitchY * row) - colOffset));
                    col += 1;
                } while (col < 6);
                row += 1;
            } while (row < 0xA);
        }

        /* The panel is drawn in every phase but 4. */
        resultCode = state->phase;
        switch (resultCode) {
        case 4:
            break;
        case 0:
        case 1:
        case 2:
        case 5:
            DrawGashaponPanelAndCoins(state);
            break;
        case 3:
            DrawGashaponPanelAndCoins(state);
            break;
        }

        RestoreRenderState();
        DrawSceneFrame(g_scene);
        SetScreenRenderState();

        resultCode = state->phase;
        switch (resultCode) {
        case 3:
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            SetTexturedBlendState();
            SetColoredTexturedQuadState(1);
            DrawColoredQuad(&g_gashaponDimRect, 1, 0x7F);
            SetFontAtlas(0);
            DrawMultilineText(0xEB, 0x13D, 0x12, 0x18, 0,
                                      g_activeVsSetupStringTable->needMoreCoinsMsg, -1);
            break;
        case 11:
            DrawGashaponPrizePopup(state);
            break;
        case 4:
            DrawGashaponPrizePopup(state);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            SetTexturedBlendState();
            SetColoredTexturedQuadState(1);
            DrawColoredQuad(&g_gashaponDimRect, 1, 0x7F);
            SetFontAtlas(0);
            DrawMultilineText(0x9E, 0x13D, 0x12, 0x18, 1,
                                      g_activeVsSetupStringTable->inventoryFullMsg, -1);
            break;
        }

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1U);
        SetScreenRenderState();
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();
    }
}
