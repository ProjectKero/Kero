#include <dolphin/types.h>
#include <dolphin/pad.h>
#include <string.h>

#include "game/PicwickScreen.h"
#include "game/main.h"
#include "game/Scene.h"
#include "game/ShopMenuGrid.h"
#include "game/Shop.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawQuad.h"
#include "game/TrigPoly.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/FadeState.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/DolphinRuntimeState.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PollPads.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetItemPurchaseCount.h"
#include "game/ShapeSkinning.h"
#include "game/Mtx44Mtx33Convert.h"
#include "game/CameraMatrices.h"
#include "game/KeroNatives.h"
#include "game/PlayUISound.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/AlignedMtx44.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/SaveSlotState.h"
#include "game/AssetTables.h"
#include "game/GetFontTextureBinding.h"
#include "game/DvdReadMode.h"
#include "game/PsVec.h"
#include "game/VsArenaIcon.h"
#include "doom/z_zone.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ShopState.h"
#include "game/InitDrawItemRecord.h"
#include "game/SceneCamera.h"
#include "game/SceneViewCameras.h"
#include "game/Color4f.h"
#include "game/MathConstants.h"
#include "dolphin/mtx.h"
#include "game/DrawItemList.h"
#include "game/RenderSlotExtraData.h"
#include "game/ShapeRecord.h"
#include "musyx/musyx.h"

ShopState *g_shopState;

/* Where the shop camera looks for each of the three tabs. */
Vec g_shopTabCameraTargets[3] = {
    { 0.303439975f, 0.710000038f, -0.0700000003f },
    { 0.473439962f, 0.75f, -0.0500000007f },
    { 0.613439918f, 0.710000038f, -0.150000006f },
};

/* TexturedRect[0x35]: REAL, independently confirmed via already-decompiled
 * project source - DrawShopGlowPanelsAndReadouts, ShopGridBadgeDraw and
 * ShopStateUpdate all declare
 * `extern TexturedRect g_shopRects[0x35];` and index it directly
 * (`&g_shopRects[i]`) as a shop-screen icon/digit atlas table. Not a
 * disasm re-derivation - this is the real type.
 */
TexturedRect g_shopRects[0x35] = {
    { 0, 0, 128, 64, 4352, 9472, 8448, 11520 },
    { 0, 0, 216, 48, 0, 0, 6912, 1536 },
    { 0, 0, 216, 48, 0, 1536, 6912, 3072 },
    { 0, 0, 216, 48, 6912, 0, 13824, 1536 },
    { 0, 0, 216, 48, 6912, 1536, 13824, 3072 },
    { 0, 0, 360, 72, 0, 4608, 11520, 6912 },
    { 0, 0, 360, 72, 0, 6912, 11520, 9216 },
    { 0, 0, 64, 72, 11520, 4608, 13568, 6912 },
    { 0, 0, 8, 72, 13568, 4608, 13824, 6912 },
    { 0, 0, 40, 72, 13824, 4608, 15104, 6912 },
    { 0, 0, 64, 72, 11520, 6912, 13568, 9216 },
    { 0, 0, 8, 72, 13568, 6912, 13824, 9216 },
    { 0, 0, 40, 72, 13824, 6912, 15104, 9216 },
    { 0, 0, 272, 40, 0, 11776, 8704, 13056 },
    { 0, 0, 32, 32, 13824, 2816, 14848, 3840 },
    { 0, 0, 128, 80, 0, 9216, 4096, 11776 },
    { 0, 0, 80, 40, 8704, 9216, 11264, 10496 },
    { 0, 0, 80, 40, 11264, 9216, 13824, 10496 },
    { 0, 0, 80, 40, 8704, 10496, 11264, 11776 },
    { 0, 0, 80, 40, 11264, 10496, 13824, 11776 },
    { 0, 0, 216, 48, 0, 3072, 6912, 4608 },
    { 0, 0, 216, 48, 6912, 3072, 13824, 4608 },
    { 0, 0, 32, 88, 13824, 0, 14848, 2816 },
    { 0, 0, 8, 88, 14848, 0, 15104, 2816 },
    { 0, 0, 32, 88, 15104, 0, 16128, 2816 },
    { 0, 0, 16, 24, 8704, 11776, 9216, 12544 },
    { 0, 0, 16, 24, 9216, 11776, 9728, 12544 },
    { 0, 0, 16, 24, 9728, 11776, 10240, 12544 },
    { 0, 0, 16, 24, 10240, 11776, 10752, 12544 },
    { 0, 0, 16, 24, 10752, 11776, 11264, 12544 },
    { 0, 0, 16, 24, 11264, 11776, 11776, 12544 },
    { 0, 0, 16, 24, 11776, 11776, 12288, 12544 },
    { 0, 0, 16, 24, 12288, 11776, 12800, 12544 },
    { 0, 0, 16, 24, 12800, 11776, 13312, 12544 },
    { 0, 0, 16, 24, 13312, 11776, 13824, 12544 },
    { 0, 0, 48, 48, 0, 13056, 1536, 14592 },
    { 0, 0, 48, 48, 1536, 13056, 3072, 14592 },
    { 0, 0, 48, 48, 3072, 13056, 4608, 14592 },
    { 0, 0, 48, 48, 4608, 13056, 6144, 14592 },
    { 0, 0, 48, 48, 6144, 13056, 7680, 14592 },
    { 0, 0, 48, 48, 7680, 13056, 9216, 14592 },
    { 0, 0, 48, 48, 9216, 13056, 10752, 14592 },
    { 0, 0, 48, 48, 10752, 13056, 12288, 14592 },
    { 0, 0, 48, 48, 12288, 13056, 13824, 14592 },
    { 0, 0, 48, 48, 0, 14592, 1536, 16128 },
    { 0, 0, 48, 48, 1536, 14592, 3072, 16128 },
    { 0, 0, 48, 48, 3072, 14592, 4608, 16128 },
    { 0, 0, 48, 48, 4608, 14592, 6144, 16128 },
    { 0, 0, 48, 48, 6144, 14592, 7680, 16128 },
    { 0, 0, 48, 48, 7680, 14592, 9216, 16128 },
    { 0, 0, 48, 48, 9216, 14592, 10752, 16128 },
    { 0, 0, 48, 48, 10752, 14592, 12288, 16128 },
    { 0, 0, 48, 48, 12288, 14592, 13824, 16128 },
};

/* TexturedRect[0x12]: REAL, independently confirmed via already-decompiled
 * project source - DrawShopGlowPanelsAndReadouts declares
 * `extern TexturedRect g_shopGlowPanelRects[0x12];` and indexes it directly
 * (`&g_shopGlowPanelRects[i]`) for the shop screen's panel/border quads.
 */
TexturedRect g_shopGlowPanelRects[0x12] = {
    { 0, 0, 32, 56, 0, 5120, 1024, 8704 },
    { 0, 0, 8, 56, 1024, 5120, 1280, 8704 },
    { 0, 0, 32, 56, 1280, 5120, 2304, 8704 },
    { 0, 0, 32, 80, 0, 0, 1024, 5120 },
    { 0, 0, 8, 80, 1024, 0, 1280, 5120 },
    { 0, 0, 32, 80, 1280, 0, 2304, 5120 },
    { 0, 0, 32, 96, 2304, 0, 3328, 6144 },
    { 0, 0, 8, 96, 3328, 0, 3584, 6144 },
    { 0, 0, 32, 96, 3584, 0, 4608, 6144 },
    { 0, 0, 32, 88, 4608, 0, 5632, 5632 },
    { 0, 0, 8, 88, 5632, 0, 5888, 5632 },
    { 0, 0, 32, 88, 5888, 0, 6912, 5632 },
    { 0, 0, 280, 48, 6912, 0, 15872, 3072 },
    { 0, 0, 40, 40, 5120, 6144, 6400, 8704 },
    { 0, 0, 80, 40, 6912, 3072, 9472, 5632 },
    { 0, 0, 80, 40, 9728, 3072, 12288, 5632 },
    { 0, 0, 80, 40, 12544, 3072, 15104, 5632 },
    { 0, 0, 80, 40, 2304, 6144, 4864, 8704 },
};

/* Opaque-white overlay color whose alpha is a slot's cursor-highlight
 * easing byte (ctx+0xE4..; see UpdateShopMenuGrid). Retail repeats
 * this at every call site; as a macro its constants are pooled where it's
 * used, matching retail's pool order (a helper function pools them where
 * it is defined). */
/* A highlight glow's colour: white with the glow's alpha byte. */
static inline u32 ShopGlowColor(u8 raw) {
    return ((u32) (u8) (s32) (255.0f * ((1.0f / 255.0f) * (f32) raw))) | 0xFFFFFF00;
}

typedef struct { u32 w[8]; } TextListHeader;

/* Puts one thing up for sale. */
static inline void SetShopItem(ShopItem *item, u8 kind, u16 price, u8 count) {
    item->kind = kind;
    item->price = price;
    item->count = count;
}

/* Puts the three things up for sale with the counts the save slot holds,
 * then sets field 3 bit 0 (and selects the item counters) when all five
 * stock slots are full, and bit 1 (selecting the stock) when every item
 * is held 99 times. */
static inline void StockShopItems(ShopState *ctx, SaveSlotData *slot) {
    SetShopItem(&ctx->items[0], 1, 0x3E8, slot->itemCounts[1]);
    SetShopItem(&ctx->items[1], 0, 0x1F4, slot->itemCounts[0]);
    SetShopItem(&ctx->items[2], 2, 0x12C, slot->itemCounts[2]);
    ctx->field003 = 0;
    if (ctx->stockCount >= 5) {
        ctx->field003 |= 1;
        ctx->field002 = 1;
    }
    if (GetItemPurchaseCount(slot, 0) >= 0x63 && GetItemPurchaseCount(slot, 1) >= 0x63 && GetItemPurchaseCount(slot, 2) >= 0x63) {
        ctx->field003 |= 2;
        ctx->field002 = 0;
    }
}

/**
 * @note Address: 0x80066540
 * @note Size: 0x5BC
 * @note Match: 100%
 *
 * Init handler for game state 5 (the shop). Allocates and clears the
 * ShopState, loads the shop scene, sets up the catalog display and its
 * pointing hand (scaled to 0.7, animation channel 2), configures the pad
 * repeat, makes the first actor's texture 10% transparent, gives the two
 * text lists copies of the font binding with their own colors, copies the
 * save slot's item counts and stock (empty stock slots read 0xFF), and
 * resets the rotation to identity, the popup and the cursor. The hand
 * starts at tab 1's camera target. The three things for sale are the
 * second, first and third item at 1000, 500 and 300. Field 3 bit 0 marks
 * all five stock slots full and bit 1 every item held 99 times. Finally
 * the view is reset to the eye at (0, 0.5, -1.4) with an identity basis,
 * the screen fades in from black and ambient sound channel 5 starts.
 */
void InitShopState(void) {
    Scene *scene = g_scene;
    SaveSlotData *saveSlot = g_currentSaveSlot;
    ShopState *ctx;
    Actor *hand;
    int i;
    int slot;

    ctx = Z_Malloc(sizeof(*ctx));
    g_shopState = ctx;
    memset(ctx, 0, sizeof(*ctx));

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[2], FALSE, NULL);
    InitCatalogDisplay(scene, &ctx->catalog, 2);

    hand = ctx->catalog.hand;
    {
        RenderSlotExtraData *extra = hand->extraData;

        hand->scale.x = 0.7f;
        hand->scale.y = 0.7f;
        hand->scale.z = 0.7f;
        hand->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        hand->flags = 0x18000000;
        extra->flags |= 0x40000000;
    }
    SwitchAnimChannel(hand, 2);

    ConfigurePadRepeatState(1, 0xF, 8, 4);

    if (g_actorTable[0] != 0) {
        u16 count = g_actorTable[0]->shapeIndex;
        ShapeRecord *shape = scene->shapeTable->entries[count].shape;
        void *texBindingCache = g_renderState.texBindingCache;
        DrawItemList *texCacheEntry = GetTextureCacheSlot(texBindingCache, shape->firstPrimitive.textureId);
        u8 alpha;

        texCacheEntry->transparency = 0.1f;
        alpha = (255.0f * (1.0f - texCacheEntry->transparency));
        texCacheEntry->defaultChanColor.rgba.a = alpha;
        texCacheEntry->color0C.rgba.a = alpha;
        texCacheEntry->unk1C |= 0x10;
        texCacheEntry->items->unk4 = 3;
    }

    {
        DrawItemListDesc *fontGlobal = GetFontTextureBinding();

        /* Both text lists copy the font binding's 0x20-byte header and
         * point at the item that follows it. */
        *(TextListHeader *) &ctx->textLists[0] = *(TextListHeader *) fontGlobal;
        *(TextListHeader *) &ctx->textLists[1] = *(TextListHeader *) fontGlobal;
        ctx->textLists[0].items = (DrawItemRecord *) ((TextListHeader *) fontGlobal + 1);
        ctx->textLists[1].items = (DrawItemRecord *) ((TextListHeader *) fontGlobal + 1);
        ctx->textLists[0].unk18 = 0x5DA4FFFF;
        ctx->textLists[1].unk18 = 0xAFAFFF;
    }

    for (i = 0; i != 20; i++) {
        ctx->itemCounts[i] = saveSlot->itemCounts[i];
    }

    ctx->stockCount = 0;
    for (slot = 0; slot < 5; slot++) {
        u8 v = saveSlot->stockedItems[slot];

        if (v != 0) {
            ctx->stock[slot] = v - 1;
            ctx->stockCount += 1;
        } else {
            ctx->stock[slot] = 0xFF;
        }
    }

    for (i = 0; i < 10; i++) {
        ctx->field0BC[i] = 0.5f;
    }

    {
        f32 identity[4][4];

        Mtx44Identity(identity);
        Mtx44ToMtx33(identity, ctx->rotation);
    }

    ctx->popupX = 320.0f;
    ctx->popupY = 160.0f;
    ctx->field2F8 = 0.2f;
    ctx->popupScale = 1.0f;
    ctx->tab = 1;

    {
        u8 tab = ctx->tab;

        ctx->catalog.hand->pos = g_shopTabCameraTargets[tab];
    }

    ctx->stickRepeatY = 0;
    ctx->stickRepeatX = 0;
    ctx->dropY = -100.0f;
    ctx->cursorY = -100.0f;
    ctx->cursorX = -100.0f;
    ctx->field0B4 = 8400.0f;

    ctx->money = g_currentSaveSlot->money;
    StockShopItems(ctx, g_currentSaveSlot);

    {
        SceneView *view = scene->activeView;

        view->status = 0;
        SetVec3(&view->camera.eye, 0.0f, 0.5f, -1.4f);
        view->fovY = DEG_TO_RAD(55.0f);
        UpdateSceneViewProjection(view);
        view->camera.right.x = 1.0f;
        view->camera.right.y = 0.0f;
        view->camera.right.z = 0.0f;
        view->camera.up.x = 0.0f;
        view->camera.up.y = 1.0f;
        view->camera.up.z = 0.0f;
        view->camera.forward.x = 0.0f;
        view->camera.forward.y = 0.0f;
        view->camera.forward.z = 1.0f;
    }

    SetSyncDvdRead();

    {
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 5);
}

/**
 * @note Address: 0x800664E8
 * @note Size: 0x58
 * @note Match: 100%
 *
 * Exit handler for game state 5 (shop). Tears down the same pool node
 * (`ctx+0x334`) InitShopState's own InitCatalogDisplay call
 * sets up, resets the scene, and frees the shared state block.
 */
void ExitShopState(void) {

    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1U);
    ReleaseCatalogDisplay(g_scene, &g_shopState->catalog);
    ResetScene(g_scene);
    Z_Free(g_shopState);
    g_shopState = NULL;
}

/**
 * @note Address: 0x8006631C
 * @note Size: 0x1CC
 * @note Match: 100%
 *
 * Draws the shop's badges from render slot 4's sheet: the cursor's item at
 * (cursorX, cursorY), the badge of each of the three things for sale that the
 * save slot holds, at its counter offset, and the badge of each stocked item,
 * at its stock offset.
 */
/* Retail calls this out of line. */
#pragma dont_inline on
void DrawShopGridBadges(ShopState *ctx) {

    SaveSlotData *save = g_currentSaveSlot;
    u8 tab;
    s32 i;

    {
        ShapeRecord *shape = GetRenderSlotIcon(g_actorTable[4]);

        EnableBlendingB();
        BindTexture(shape->firstPrimitive.textureId);
    }
    SetTexturedQuadState(1);

    tab = ctx->cursorTab;
    DrawQuadOffsetXY(&g_shopRects[tab + 0x23], 1,
                      ctx->cursorX,
                      ctx->cursorY);

    for (i = 0; i < 3; i++) {
        if (save->itemCounts[i] != 0) {
            f32 yBaseline = (0x4C + i * 0x61);
            f32 itemX = ctx->counterOffsetX[i];
            f32 itemY = ctx->counterOffsetY[i];
            DrawQuadOffsetXY(&g_shopRects[i + 0x23], 1,
                              (itemX + yBaseline),
                              (284.0f + itemY));
        }
    }

    for (i = 0; i < 5; i++) {
        u8 badge = save->stockedItems[i];
        if (badge != 0) {
            f32 yBaseline = (0x42 + i * 0x3D);
            f32 itemX = ctx->stockOffsetX[i];
            f32 itemY = ctx->stockOffsetY[i];
            DrawQuadOffsetXY(&g_shopRects[badge + 0x22], 1,
                              (itemX + yBaseline),
                              (212.0f + itemY));
        }
    }
}
#pragma dont_inline reset

/**
 * @note Address: 0x80065680
 * @note Size: 0xC9C
 * @note Match: 99.79% (fuzzy) 27 (objcmp) 27 (rawdiff) equivalent
 *
 * Draws the shop's panels: a 10 x 6 grid of background tiles scrolled by
 * ctx->scroll (render slot 4's sheet), the first panel's bars and frames
 * with the four item glows (slot 5's sheet), the second panel's bars and
 * frames with the glows and fades (slot 4's sheet again), the money readout
 * (at most 999999, right-aligned) and the two-digit count of each of the
 * three things for sale.
 */
void DrawShopGlowPanelsAndReadouts(ShopState *ctx)
{
  SaveSlotData *save = g_currentSaveSlot;
  ShapeRecord *shape;
  s32 i;
  s32 amount;
  s32 xPos;
  s32 row;
  s32 col;
  int one;
  u8 *glowAlphas;
  u8 *fadeAlphas;
  s32 digitCount;
  u32 colorEA;
  s32 rectIndex;
  s32 zero;
  Actor *iconActor;
  /* Artificial register-allocator perturbation with no retail source basis: the table read is
   * also stored in iconActor, which nothing else uses. */
  shape = GetRenderSlotIcon(iconActor = g_actorTable[4]);
  EnableBlendingB();
  BindTexture(shape->firstPrimitive.textureId);
  rectIndex = 0;
  SetTexturedQuadState(1);
  for (row = 0; row < 10; row++)
  {
    for (col = 0; col < 6; col++)
    {
      f32 colOffset = 128.0f * ctx->scroll;
      f32 colPos = (128.0f * (col)) + colOffset;
      s32 dx = (colPos - 128.0f);
      s32 dy = ((64.0f * (row)) - colOffset);
      DrawQuadOffsetXY(&g_shopRects[rectIndex], 1, dx, dy);
    }

  }

  shape = GetRenderSlotIcon(g_actorTable[5]);
  EnableBlendingB();
  BindTexture(shape->firstPrimitive.textureId);
  SetTexturedQuadState(1);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[0], 1, 0x12, 0x2B);
  DrawQuadAtCorners(&g_shopGlowPanelRects[1], 1, 0x32, 0x2B, 0xD2, 0x63);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[2], 1, 0xD2, 0x2B);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[0], 1, 0x12, 0x5B);
  DrawQuadAtCorners(&g_shopGlowPanelRects[1], 1, 0x32, 0x5B, 0xD2, 0x93);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[2], 1, 0xD2, 0x5B);
  one = 1;
  DrawQuadOffsetXY(&g_shopGlowPanelRects[3], one, 0x10, 0xC4);
  DrawQuadAtCorners(&g_shopGlowPanelRects[4], 1, 0x30, 0xC4, 0x160, 0x114);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[5], one, 0x160, 0xC4);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[3], one, 0x10, 0x10D);
  zero = 0;
  DrawQuadAtCorners(&g_shopGlowPanelRects[4], one, 0x30, 0x10D, 0x160, 0x15D);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[5], 1, 0x160, 0x10D);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[6], 1, 0x10, 0x160);
  DrawQuadAtCorners(&g_shopGlowPanelRects[7], one, 0x30, 0x160, 0x160, 0x1C0);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[8], one, 0x160, 0x160);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[9], 1, 0xF6, 0x2B);
  DrawQuadAtCorners(&g_shopGlowPanelRects[10], one, 0x116, 0x2B, 0x15E, 0x83);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[11], 1, 0x15E, 0x2B);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[12], one, 0x7A, 0x94);
  DrawQuadOffsetXY(&g_shopGlowPanelRects[13], 1, 0x11, 0x97);
  SetColoredTexturedQuadState(one);
  DrawColoredQuadOffset(&g_shopGlowPanelRects[14], one, ShopGlowColor(ctx->glowAlpha[zero]), 0x2F, 0x96);
  DrawColoredQuadOffset(&g_shopGlowPanelRects[15], one, ShopGlowColor(ctx->glowAlpha[one]), 0x2F, 0x96);
  DrawColoredQuadOffset(&g_shopGlowPanelRects[16], one, ShopGlowColor(ctx->glowAlpha[2]), 0x2F, 0x96);
  DrawColoredQuadOffset(&g_shopGlowPanelRects[17], 1, ShopGlowColor(ctx->glowAlpha[3]), 0x2F, 0x96);
  shape = GetRenderSlotIcon(g_actorTable[4]);
  EnableBlendingB();
  BindTexture(shape->firstPrimitive.textureId);
  SetTexturedQuadState(one);
  DrawQuadOffsetXY(&g_shopRects[1], one, 0x14, 0x2D);
  DrawQuadOffsetXY(&g_shopRects[3], one, 0x14, 0x5D);
  DrawQuadOffsetXY(&g_shopRects[0x16], 1, 0x12, 0x162);
  DrawQuadAtCorners(&g_shopRects[0x17], 1, 0x32, 0x162, 0x15A, 0x1BA);
  DrawQuadOffsetXY(&g_shopRects[0x18], one, 0x15A, 0x162);
  DrawQuadOffsetXY(&g_shopRects[0xD], one, 0x7C, 0x96);
  DrawQuadOffsetXY(&g_shopRects[0xE], one, 0x13, 0x99);
  DrawQuadOffsetXY(&g_shopRects[0xF], 1, 0xF8, 0x2D);
  DrawQuadOffsetXY(&g_shopRects[5], one, 0x12, 0xC6);
  DrawQuadOffsetXY(&g_shopRects[7], one, 0x12, 0x10F);
  DrawQuadAtCorners(&g_shopRects[8], one, 0x52, 0x10F, 0x152, 0x157);
  DrawQuadOffsetXY(&g_shopRects[9], one, 0x152, 0x10F);
  SetColoredTexturedQuadState(one);
  DrawColoredQuadOffset(&g_shopRects[0x10], one, ShopGlowColor(ctx->glowAlpha[zero]), 0x2F, 0x96);
  DrawColoredQuadOffset(&g_shopRects[0x11], 1, ShopGlowColor(ctx->glowAlpha[one]), 0x2F, 0x96);
  DrawColoredQuadOffset(&g_shopRects[0x12], 1, ShopGlowColor((glowAlphas = ctx->glowAlpha)[2]), 0x2F, 0x96);
  DrawColoredQuadOffset(&g_shopRects[0x13], one, ShopGlowColor(glowAlphas[3]), 0x2F, 0x96);
  DrawColoredQuadOffset(&g_shopRects[6], one, ShopGlowColor((fadeAlphas = ctx->fadeAlpha)[1]), 0x12, 0xC6);
  colorEA = ShopGlowColor(ctx->fadeAlpha[2]);
  DrawColoredQuadOffset(&g_shopRects[0xA], 1, colorEA, 0x12, 0x10F);
  DrawColoredQuadAtCorners(&g_shopRects[0xB], 1, colorEA, 0x52, 0x10F, 0x152, 0x157);
  DrawColoredQuadOffset(&g_shopRects[0xC], 1, colorEA, 0x152, 0x10F);
  DrawColoredQuadOffset(&g_shopRects[0x14], 1, ShopGlowColor(fadeAlphas[3]), 0x14, 0x2D);
  DrawColoredQuadOffset(&g_shopRects[0x15], one, ShopGlowColor((fadeAlphas = ctx->fadeAlpha)[4]), 0x14, 0x5D);
  DrawColoredQuadOffset(&g_shopRects[2], 1, ShopGlowColor(fadeAlphas[5]), 0x14, 0x2D);
  DrawColoredQuadOffset(&g_shopRects[4], one, ShopGlowColor(fadeAlphas[6]), 0x14, 0x5D);
  SetTexturedQuadState(one);
  amount = ctx->money;
  if (amount > 1000000)
  {
    amount = 999999;
  }
  if (amount < 10)
  {
    digitCount = one;
  }
  else
    if (amount < 100)
  {
    digitCount = 2;
  }
  else
    if (amount < 1000)
  {
    digitCount = 3;
  }
  else
    if (amount < 10000)
  {
    digitCount = 4;
  }
  else
    if (amount < 100000)
  {
    digitCount = 5;
  }
  else
  {
    digitCount = 6;
  }
  xPos = 0x149;
  for (i = zero; i < digitCount; i++)
  {
    DrawQuadOffsetXY(&g_shopRects[(amount % 10) + 0x19], one, xPos, 0x57);
    amount /= 10;
    xPos -= 0xC;
  }

  for (i = zero, xPos = 0x79; i < 3; i++)
  {
    u8 raw = save->itemCounts[i];
    s32 tens = raw / 10;
    s32 ones = raw % 10;
    if (tens != 0)
    {
      DrawQuadOffsetXY(&g_shopRects[tens + 0x19], one, xPos, 0x12B);
      DrawQuadOffsetXY(&g_shopRects[ones + 0x19], one, xPos + 0xC, 0x12B);
    }
    else
      if (ones != 0)
    {
      DrawQuadOffsetXY(&g_shopRects[ones + 0x19], one, xPos + 0xC, 0x12B);
    }
    xPos += 0x61;
  }

}

/* Whether an item can be bought: 3 when field 3 says so, 2 when it is held
 * 99 times, 1 when the money is short, else 0. The two field 2 branches
 * are the same. */
static inline void UpdateShopItemBlock(ShopState *ctx, ShopItem *item, SaveSlotData *slot) {
    switch (ctx->field003) {
    case 3:
        item->blocked = 3;
        break;
    default:
        if (ctx->field002 != 0) {
            if (GetItemPurchaseCount(slot, item->kind) >= 0x63) {
                item->blocked = 2;
            } else if (g_currentSaveSlot->money < item->price) {
                item->blocked = 1;
            } else {
                item->blocked = 0;
            }
        } else {
            if (GetItemPurchaseCount(slot, item->kind) >= 0x63) {
                item->blocked = 2;
            } else if (g_currentSaveSlot->money < item->price) {
                item->blocked = 1;
            } else {
                item->blocked = 0;
            }
        }
        break;
    }
}

/**
 * @note Address: 0x80063F84
 * @note Size: 0x16FC
 * @note Match: 100%
 *
 * The shop's per-frame update, run once per catch-up frame (`catchUpFrames`
 * frames). Each frame refreshes the four pads (pad 0 is the cached
 * g_padStatus on the first frame), turns the stick into repeating d-pad
 * presses, and runs the mode:
 *  - idle: B returns to the world hub, X opens the Picwick screen, A buys
 *    the item under the cursor (when it is not blocked), up/down choose
 *    between the stock and the item counters and left/right move the
 *    cursor;
 *  - the money readout counts down to the save slot's money;
 *  - the bought item rises from its shelf, the popup drops and spins into
 *    place, the camera pans down, and the item lands in its counter or
 *    stock slot, after which the items are restocked.
 * Then it marks the cursor item blocked (3 when field 3 says so, 2 when
 * it is held 99 times, 1 when the money is short), eases the glow and
 * fade levels and their alpha bytes, eases the stock and counter offsets
 * back to 0, moves the hand toward the tab's camera target, scrolls the
 * background, and ticks the scene and the screen fade.
 */
void UpdateShopMenuGrid(ShopState *state, s32 catchUpFrames) {
    SaveSlotData *save = g_currentSaveSlot;
    s32 playerIndex;
    s8 stickX, stickY;
    PadSlot *pad;
    s32 inputBits;
    u8 mode;
    s32 i;

    /* Matrices for the camera pan. */
    AlignedMtx44 tmp3;
    AlignedMtx44 tmp2;
    AlignedMtx44 tmp1;
    AlignedMtx44 tmp0;


    for (playerIndex = 0; playerIndex < catchUpFrames; playerIndex++) {
        PollPads(state->pads, playerIndex);

        pad = state->pads[0];
        inputBits = pad->trg;

        stickX = pad->prevStickX;
        if (stickX < -PAD_STICK_THRESHOLD) {
            if (state->stickRepeatX == 0) {
                inputBits |= PAD_BUTTON_LEFT;
            }
            state->stickRepeatX = stickX + state->stickRepeatX + PAD_STICK_THRESHOLD;
        } else if (stickX > PAD_STICK_THRESHOLD) {
            if (state->stickRepeatX == 0) {
                inputBits |= PAD_BUTTON_RIGHT;
            }
            state->stickRepeatX = (stickX + state->stickRepeatX) - PAD_STICK_THRESHOLD;
        } else {
            state->stickRepeatX = 0;
        }

        stickY = pad->prevStickY;
        if (stickY < -PAD_STICK_THRESHOLD) {
            if (state->stickRepeatY == 0) {
                inputBits |= PAD_BUTTON_DOWN;
            }
            state->stickRepeatY = stickY + state->stickRepeatY + PAD_STICK_THRESHOLD;
        } else if (stickY > PAD_STICK_THRESHOLD) {
            if (state->stickRepeatY == 0) {
                inputBits |= PAD_BUTTON_UP;
            }
            state->stickRepeatY = (stickY + state->stickRepeatY) - PAD_STICK_THRESHOLD;
        } else {
            state->stickRepeatY = 0;
        }

        if (state->stickRepeatX < -500) {
            inputBits |= PAD_BUTTON_LEFT;
            state->stickRepeatX += 200;
        } else if (state->stickRepeatX > 500) {
            inputBits |= PAD_BUTTON_RIGHT;
            state->stickRepeatX -= 200;
        }

        if (state->stickRepeatY < -500) {
            inputBits |= PAD_BUTTON_DOWN;
            state->stickRepeatY += 200;
        } else if (state->stickRepeatY > 500) {
            inputBits |= PAD_BUTTON_UP;
            state->stickRepeatY -= 200;
        }

        mode = state->mode;
        switch (mode) {
        case SHOP_GRID_MODE_IDLE: /* idle - awaiting input */
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(0x17B);
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            } else if (inputBits & PAD_BUTTON_X) {
                PlayUISound(0x187);
                g_picwickFromShop = 1;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_PICWICK;
            } else if (inputBits & PAD_BUTTON_A) {
                if (state->items[state->tab].blocked == 0) {
                    g_currentSaveSlot->money -= state->items[state->tab].price;
                    state->mode = SHOP_GRID_MODE_UNKNOWN_2;
                    state->field30C = 0.23333335f;
                    state->field310 = 0.0f;
                    SwitchAnimChannel(state->catalog.hand, 3);
                } else {
                    PlayUISound(0x17C);
                }
            } else {
                if (inputBits & PAD_BUTTON_UP) {
                    if (state->field002 != 0 && state->field003 == 0) {
                        state->field002 = 0;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (state->field002 == 0 && state->field003 == 0) {
                        state->field002 = 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_LEFT) {
                    if (state->tab != 0) {
                        state->tab -= 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_RIGHT) {
                    if (state->tab < 2) {
                        state->tab += 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_1:
            if (state->field30C > 0.0f) {
                state->field30C -= (1.0f / 30.0f);
            } else {
                u32 price = g_currentSaveSlot->money;
                if (state->money > price) {
                    PlayUISound(0x42);
                    state->money -= 100;
                    state->field30C = (1.0f / 15.0f);
                } else {
                    state->money = price;
                    state->field30C = 0.23333335f;
                    state->field310 = 0.0f;
                    state->mode = SHOP_GRID_MODE_IDLE;
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_2: {
            u8 itemId = state->items[state->tab].kind;
            Actor *anchor = g_actorTable[itemId + 10];
            if (state->field30C > 0.0f) {
                state->field30C -= (1.0f / 30.0f);
                if (state->field30C <= 0.0f) {
                    PlayUISound(0x3F);
                }
            } else {
                if (state->field310 < 0.03f) {
                    state->field310 += 0.02f;
                    anchor->pos.y -= 0.02f;
                } else {
                    anchor->pos.y += 0.03f - state->field310;
                    state->field310 = 0.03f;
                    state->field30C = 0.10000001f;
                    state->mode = SHOP_GRID_MODE_UNKNOWN_3;
                    state->fallSpeed = 0.0f;
                    state->popupX = 500.0f;
                    state->popupY = 250.0f;
                    state->field2F8 = 0.664f;
                    state->popupScale = 1.0f;
                    state->dropY = 200.0f;
                    state->field0B4 = 8450.0f;
                    state->dropSpeed = 0.0f;
                    state->shownKind = state->items[state->tab].kind;
                }
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_3: {
            Actor *anchor;
            state->spin += 0.6f;
            if (state->spin > 6.281853f) {
                state->spin -= 6.281853f;
            }
            state->dropY += 20.000002f;
            if (state->dropY >= 321.0f) {
                state->dropY = 321.0f;
            }
            {
                u8 itemId = state->items[state->tab].kind;
                anchor = g_actorTable[itemId + 10];
            }
            if (state->field30C > 0.0f) {
                state->field30C -= (1.0f / 30.0f);
            } else if (state->field310 > 0.0f) {
                state->field310 -= 0.02f;
                anchor->pos.y += 0.02f;
            } else {
                anchor->pos.y -= state->field310;
                state->mode = SHOP_GRID_MODE_UNKNOWN_4;
                state->field310 = 0.0f;
                PlayUISound(0x46);
            }
            state->fallSpeed += 1.2f;
            state->popupY += state->fallSpeed;
            if (state->popupY >= 365.0f) {
                state->popupY = 365.0f;
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_4:
            state->spin += 0.6f;
            if (state->spin > 6.281853f) {
                state->spin -= 6.281853f;
            }
            state->dropY += 20.000002f;
            if (state->dropY >= 356.0f) {
                state->dropY = 356.0f;
                state->field30C = (1.0f / 6.0f);
                state->mode = SHOP_GRID_MODE_UNKNOWN_5;
            }
            state->fallSpeed += 1.2f;
            state->popupY += state->fallSpeed;
            if (state->popupY >= 365.0f) {
                state->popupY = 365.0f;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_5: {
            f32 frameTime = 1.0f / 30.0f;

            state->field0B4 += 0.3f * (8400.0f - state->field0B4);
            state->dropSpeed += 0.8000001f;
            state->dropY += state->dropSpeed;
            state->spin -= 60.0f * (0.2f * state->spin) * frameTime;
            if (state->dropY >= 424.0f) {
                state->dropY = 424.0f;
                state->field30C = (1.0f / 3.0f);
                state->mode = SHOP_GRID_MODE_CAMERA_PAN;
            }
            break;
        }
        case SHOP_GRID_MODE_CAMERA_PAN:
            Mtx33ToMtx44Alt(tmp3.m, &state->rotation[0]);
            RotYXZToMtx44(tmp2.m, -DEG_TO_RAD(48.0f), 0.0f, 0.0f);
            ConcatMtx44(tmp1.m, tmp3.m, tmp2.m);
            Mtx44ToMtx33(tmp1.m, &state->rotation[0]);
            state->popupY += 3.5f;
            state->field2F8 -= 0.0009f;
            state->popupScale += 0.04f;
            state->field30C -= (1.0f / 30.0f);
            if (state->field30C <= 0.0f) {
                Mtx44Identity(tmp0.m);
                Mtx44ToMtx33(tmp0.m, &state->rotation[0]);
                state->popupY = 420.0f;
                state->field2F8 = 0.6f;
                state->field30C = (1.0f / 3.0f);
                state->mode = SHOP_GRID_MODE_UNKNOWN_7;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_7:
            state->field30C -= (1.0f / 30.0f);
            if (state->field30C <= 0.0f) {
                state->dropY = -100.0f;
                if (state->field002 != 0) {
                    u8 tab = state->items[state->tab].kind;
                    if (save->itemCounts[tab] != 0) {
                        state->cursorTab = tab;
                        state->cursorX = (tab * 0x61 + 0x4C);
                        state->cursorY = 284.0f;
                    }
                    save->itemCounts[tab]++;
                    state->popupGoalX = (tab * 0x61 + 0x5A);
                    state->popupGoalY = 308.0f;
                    state->counterOffsetX[tab] = (0x1E0 - (tab * 0x61 + 0x4C));
                    state->counterOffsetY[tab] = 116.0f;
                } else {
                    s32 tab = -1;
                    if (save->stockedItems[0] == 0) {
                        tab = 0;
                    } else if (save->stockedItems[1] == 0) {
                        tab = 1;
                    } else if (save->stockedItems[2] == 0) {
                        tab = 2;
                    } else if (save->stockedItems[3] == 0) {
                        tab = 3;
                    } else if (save->stockedItems[4] == 0) {
                        tab = 4;
                    }
                    state->stockSlot = tab;
                    save->stockedItems[tab] = state->items[state->tab].kind + 1;
                    state->popupGoalX = (tab * 0x3D + 0x5A);
                    state->popupGoalY = 234.0f;
                    state->stockOffsetX[tab] = (0x1E0 - (tab * 0x3D + 0x42));
                    state->stockOffsetY[tab] = 188.0f;
                }
                if (g_currentSaveSlot->purchaseCount < 0x32) {
                    if (++g_currentSaveSlot->purchaseCount >= 0x32) {
                        UnlockBottleCap(0x2F);
                    }
                }
                state->field310 = 1.0f;
                state->mode = SHOP_GRID_MODE_UNKNOWN_8;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_8:
            state->field310 -= 0.20000002f;
            state->popupX = ((500.0f - state->popupGoalX) * state->field310) + state->popupGoalX;
            state->popupY = ((420.0f - state->popupGoalY) * state->field310) + state->popupGoalY;
            state->field2F8 = (-0.181f * state->field310) + 0.8f;
            state->popupScale = (0.5f * state->field310) + 1.0f;
            if (state->field310 <= 0.0f) {
                state->field310 = 0.0f;
                if (state->field002 != 0) {
                    state->itemCounts[state->items[state->tab].kind] += 1;
                } else {
                    state->stock[state->stockSlot] = state->items[state->tab].kind;
                    state->stockCount += 1;
                }
                StockShopItems(state, g_currentSaveSlot);
                state->mode = SHOP_GRID_MODE_UNKNOWN_1;
            }
            break;
        }

        UpdateShopItemBlock(state, &state->items[state->tab], g_currentSaveSlot);

        if (state->mode == 0) {
            /* The glow under the cursor item's block state fades in and the
             * others fade out. */
            for (i = 0; i < 4; i++) {
                if (i == state->items[state->tab].blocked) {
                    state->glowLevel[i] += 0.23333335f;
                    if (state->glowLevel[i] > 1.0f) {
                        state->glowLevel[i] = 1.0f;
                    }
                    state->glowAlpha[i] = (255.0f * state->glowLevel[i]);
                } else {
                    state->glowLevel[i] -= 0.23333335f;
                    if (state->glowLevel[i] < 0.0f) {
                        state->glowLevel[i] = 0.0f;
                    }
                    state->glowAlpha[i] = (255.0f * state->glowLevel[i]);
                }
            }

            if (state->items[state->tab].blocked != 0) {
                state->fadeLevel[0] += (1.0f / 6.0f);
                if (state->fadeLevel[0] > 1.0f) {
                    state->fadeLevel[0] = 1.0f;
                }
                state->fadeAlpha[0] = (255.0f * state->fadeLevel[0]);
            } else {
                state->fadeLevel[0] -= (1.0f / 6.0f);
                if (state->fadeLevel[0] < 0.0f) {
                    state->fadeLevel[0] = 0.0f;
                }
                state->fadeAlpha[0] = (255.0f * state->fadeLevel[0]);
            }
        }

        /* The tab fades, by field 3. */
        switch (state->field003) {
        case 0:
            if (state->field002 != 0) {
                state->fadeLevel[1] -= 0.10000001f;
                if (state->fadeLevel[1] < 0.0f) state->fadeLevel[1] = 0.0f;
                state->fadeAlpha[1] = (255.0f * state->fadeLevel[1]);
                state->fadeLevel[2] += (1.0f / 6.0f);
                if (state->fadeLevel[2] > 1.0f) state->fadeLevel[2] = 1.0f;
                state->fadeAlpha[2] = (255.0f * state->fadeLevel[2]);
                state->fadeLevel[5] -= 0.10000001f;
                if (state->fadeLevel[5] < 0.0f) state->fadeLevel[5] = 0.0f;
                state->fadeAlpha[5] = (255.0f * state->fadeLevel[5]);
                state->fadeLevel[6] += (1.0f / 6.0f);
                if (state->fadeLevel[6] > 1.0f) state->fadeLevel[6] = 1.0f;
                state->fadeAlpha[6] = (255.0f * state->fadeLevel[6]);
            } else {
                state->fadeLevel[1] += (1.0f / 6.0f);
                if (state->fadeLevel[1] > 1.0f) state->fadeLevel[1] = 1.0f;
                state->fadeAlpha[1] = (255.0f * state->fadeLevel[1]);
                state->fadeLevel[2] -= 0.10000001f;
                if (state->fadeLevel[2] < 0.0f) state->fadeLevel[2] = 0.0f;
                state->fadeAlpha[2] = (255.0f * state->fadeLevel[2]);
                state->fadeLevel[5] += (1.0f / 6.0f);
                if (state->fadeLevel[5] > 1.0f) state->fadeLevel[5] = 1.0f;
                state->fadeAlpha[5] = (255.0f * state->fadeLevel[5]);
                state->fadeLevel[6] -= 0.10000001f;
                if (state->fadeLevel[6] < 0.0f) state->fadeLevel[6] = 0.0f;
                state->fadeAlpha[6] = (255.0f * state->fadeLevel[6]);
            }
            state->fadeLevel[3] -= 0.10000001f;
            if (state->fadeLevel[3] < 0.0f) state->fadeLevel[3] = 0.0f;
            state->fadeAlpha[3] = (255.0f * state->fadeLevel[3]);
            state->fadeLevel[4] -= 0.10000001f;
            if (state->fadeLevel[4] < 0.0f) state->fadeLevel[4] = 0.0f;
            state->fadeAlpha[4] = (255.0f * state->fadeLevel[4]);
            break;
        case 1:
            state->fadeLevel[1] -= 0.10000001f;
            if (state->fadeLevel[1] < 0.0f) state->fadeLevel[1] = 0.0f;
            state->fadeAlpha[1] = (255.0f * state->fadeLevel[1]);
            state->fadeLevel[2] += (1.0f / 6.0f);
            if (state->fadeLevel[2] > 1.0f) state->fadeLevel[2] = 1.0f;
            state->fadeAlpha[2] = (255.0f * state->fadeLevel[2]);
            state->fadeLevel[3] += 0.23333335f;
            if (state->fadeLevel[3] > 1.0f) state->fadeLevel[3] = 1.0f;
            state->fadeAlpha[3] = (255.0f * state->fadeLevel[3]);
            state->fadeLevel[4] -= 0.23333335f;
            if (state->fadeLevel[4] < 0.0f) state->fadeLevel[4] = 0.0f;
            state->fadeAlpha[4] = (255.0f * state->fadeLevel[4]);
            state->fadeLevel[5] -= 0.10000001f;
            if (state->fadeLevel[5] < 0.0f) state->fadeLevel[5] = 0.0f;
            state->fadeAlpha[5] = (255.0f * state->fadeLevel[5]);
            state->fadeLevel[6] += (1.0f / 6.0f);
            if (state->fadeLevel[6] > 1.0f) state->fadeLevel[6] = 1.0f;
            state->fadeAlpha[6] = (255.0f * state->fadeLevel[6]);
            break;
        case 2:
            state->fadeLevel[1] += (1.0f / 6.0f);
            if (state->fadeLevel[1] > 1.0f) state->fadeLevel[1] = 1.0f;
            state->fadeAlpha[1] = (255.0f * state->fadeLevel[1]);
            state->fadeLevel[2] -= 0.10000001f;
            if (state->fadeLevel[2] < 0.0f) state->fadeLevel[2] = 0.0f;
            state->fadeAlpha[2] = (255.0f * state->fadeLevel[2]);
            state->fadeLevel[3] -= 0.23333335f;
            if (state->fadeLevel[3] < 0.0f) state->fadeLevel[3] = 0.0f;
            state->fadeAlpha[3] = (255.0f * state->fadeLevel[3]);
            state->fadeLevel[4] += 0.23333335f;
            if (state->fadeLevel[4] > 1.0f) state->fadeLevel[4] = 1.0f;
            state->fadeAlpha[4] = (255.0f * state->fadeLevel[4]);
            state->fadeLevel[5] += (1.0f / 6.0f);
            if (state->fadeLevel[5] > 1.0f) state->fadeLevel[5] = 1.0f;
            state->fadeAlpha[5] = (255.0f * state->fadeLevel[5]);
            state->fadeLevel[6] -= 0.10000001f;
            if (state->fadeLevel[6] < 0.0f) state->fadeLevel[6] = 0.0f;
            state->fadeAlpha[6] = (255.0f * state->fadeLevel[6]);
            break;
        case 3:
            state->fadeLevel[1] -= 0.10000001f;
            if (state->fadeLevel[1] < 0.0f) state->fadeLevel[1] = 0.0f;
            state->fadeAlpha[1] = (255.0f * state->fadeLevel[1]);
            state->fadeLevel[2] -= 0.10000001f;
            if (state->fadeLevel[2] < 0.0f) state->fadeLevel[2] = 0.0f;
            state->fadeAlpha[2] = (255.0f * state->fadeLevel[2]);
            state->fadeLevel[3] += 0.23333335f;
            if (state->fadeLevel[3] > 1.0f) state->fadeLevel[3] = 1.0f;
            state->fadeAlpha[3] = (255.0f * state->fadeLevel[3]);
            state->fadeLevel[4] += 0.23333335f;
            if (state->fadeLevel[4] > 1.0f) state->fadeLevel[4] = 1.0f;
            state->fadeAlpha[4] = (255.0f * state->fadeLevel[4]);
            state->fadeLevel[5] -= (1.0f / 15.0f);
            if (state->fadeLevel[5] < 0.0f) state->fadeLevel[5] = 0.0f;
            state->fadeAlpha[5] = (255.0f * state->fadeLevel[5]);
            state->fadeLevel[6] -= (1.0f / 15.0f);
            if (state->fadeLevel[6] < 0.0f) state->fadeLevel[6] = 0.0f;
            state->fadeAlpha[6] = (255.0f * state->fadeLevel[6]);
            break;
        }

        /* The stock and counter offsets ease back to 0. */
        state->stockOffsetX[0] -= 0.2f * state->stockOffsetX[0];
        state->stockOffsetY[0] -= 0.2f * state->stockOffsetY[0];
        state->stockOffsetX[1] -= 0.2f * state->stockOffsetX[1];
        state->stockOffsetY[1] -= 0.2f * state->stockOffsetY[1];
        state->stockOffsetX[2] -= 0.2f * state->stockOffsetX[2];
        state->stockOffsetY[2] -= 0.2f * state->stockOffsetY[2];
        state->stockOffsetX[3] -= 0.2f * state->stockOffsetX[3];
        state->stockOffsetY[3] -= 0.2f * state->stockOffsetY[3];
        state->stockOffsetX[4] -= 0.2f * state->stockOffsetX[4];
        state->stockOffsetY[4] -= 0.2f * state->stockOffsetY[4];
        state->counterOffsetX[0] -= 0.2f * state->counterOffsetX[0];
        state->counterOffsetY[0] -= 0.2f * state->counterOffsetY[0];
        state->counterOffsetX[1] -= 0.2f * state->counterOffsetX[1];
        state->counterOffsetY[1] -= 0.2f * state->counterOffsetY[1];
        state->counterOffsetX[2] -= 0.2f * state->counterOffsetX[2];
        state->counterOffsetY[2] -= 0.2f * state->counterOffsetY[2];

        /* The hand moves 40% of the way to the tab's camera target. */
        {
            Vec delta;

            SubVec(&delta, &g_shopTabCameraTargets[state->tab], &state->catalog.hand->pos);
            ScaleVec(&delta, &delta, 0.4f);
            AddVec(&state->catalog.hand->pos, &state->catalog.hand->pos, &delta);
            AdvanceAnimTimerAndEvaluate(state->catalog.hand, (1.0f / 30.0f));
        }

        state->scroll += 0.0078125f;
        while (state->scroll > 1.0f) {
            state->scroll -= 1.0f;
        }

        TickChampionSceneFrame(g_scene, (1.0f / 30.0f));
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
    }
}

/**
 * @note Address: 0x80063D0C
 * @note Size: 0x278
 * @note Match: 100%
 *
 * Update handler for game state 5 (the shop): runs UpdateShopMenuGrid, then,
 * unless frame updates are suspended, draws the shop: a flat background, the
 * glow panels and readouts, the grid badges, the name and description of the
 * item under the cursor, the scene, the bought item's popup spinning about
 * its centre (drawn far back until mode 5), and the screen fades.
 */
void UpdateShopState(s32 elapsedFrames) {

    ShopState *ctx = g_shopState;
    f32 angleScale;
    f32 sumA, sumB;

    UpdateShopMenuGrid(ctx, elapsedFrames);

    if (g_frameUpdateSuspended == 0) {
        f32 cosRaw, sinRaw;
        u8 tab;
        s32 itemTabByte;
        ShapeRecord *shape;

        ResetRenderState();
        SetScreenRenderState();
        DrawFullscreenGradientQuad(0x5DA4FFFF, 0x5DA4FFFF);
        DrawShopGlowPanelsAndReadouts(ctx);
        DrawShopGridBadges(ctx);

        tab = ctx->tab;
        itemTabByte = ctx->items[tab].kind;
        SetFontAtlas(0);

        /* The name and description of the item under the cursor. */
        DrawMultilineText(0x36, 0x170, 0x12, 0x14, 0,
                                  g_activeStockedItemTable[itemTabByte].name,
                                  0xE758A5FF);
        DrawMultilineText(0x36, 0x185, 0x12, 0x15, 1,
                                  g_activeStockedItemTable[itemTabByte].desc,
                                  0x5757FF);
        RestoreRenderState();
        DrawChampionSceneFrame(g_scene);
        SetScreenRenderState();

        shape = GetRenderSlotIcon(g_actorTable[4]);
        EnableBlendingB();
        BindTexture(shape->firstPrimitive.textureId);

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
        SetTexturedQuadState(1);

        angleScale = (ctx->mode < 5) ? 9999.0f : 1.0f;
        SinCosPoly(&sinRaw, &cosRaw, ctx->spin);
        /* The bought item's popup spins about its centre. */
        sinRaw *= 24.0f;
        cosRaw *= 24.0f;
        sumA = 498.0f + cosRaw;
        sumB = 498.0f - cosRaw;
        {
            f32 tiltMinus = ctx->dropY - sinRaw;
            f32 tiltPlus = ctx->dropY + sinRaw;
            void *entry = &g_shopRects[ctx->shownKind + 0x23]; /* see this file's own comment on g_shopRects */

            DrawQuadAtPointsF(entry,
                        (sumB - sinRaw), (tiltPlus - cosRaw),
                        (sumA - sinRaw), (tiltMinus - cosRaw),
                        (sumB + sinRaw), (cosRaw + tiltPlus),
                        (sumA + sinRaw), (cosRaw + tiltMinus),
                        angleScale);
        }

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
