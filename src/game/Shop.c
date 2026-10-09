#include "game/PicwickState.h"
#include "game/PicwickScreen.h"
#include <dolphin/types.h>
#include "game/main.h"
#include "game/Scene.h"
#include "game/ShopMenuGrid.h"
#include "game/Shop.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawQuad.h"
#include "game/SinCosPoly.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/FadeState.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"
#include "game/DolphinRuntimeState.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetItemPurchaseCount.h"
#include "game/ShapeSkinning.h"
#include "game/Mtx44Mtx33Convert.h"
#include "game/CameraMatrices.h"
#include "game/KeroNatives.h"
#include <dolphin/pad.h>
#include "game/PlayUISound.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/AlignedMtx44.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/SaveSlotState.h"
#include "game/AssetTables.h"
#include "game/StoreFontAtlasFieldGlobal.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/PsVec.h"
#include "doom/z_zone.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ShopState.h"
#include "game/InitDrawItemRecord.h"
#include "game/game.h"
#include "game/SceneCamera.h"
#include "game/SceneViewCameras.h"
#include "game/ChampionLevel.h"
#include "game/Color4f.h"
#include "game/MathConstants.h"

ShopState *g_shopState;

/* Where the shop camera looks for each of the three tabs. */
Vec g_shopTabCameraTargets[3] = {
    { 0.303439975f, 0.710000038f, -0.0700000003f },
    { 0.473439962f, 0.75f, -0.0500000007f },
    { 0.613439918f, 0.710000038f, -0.150000006f },
};

/* TexturedRect[0x35]: REAL, independently confirmed via already-decompiled
 * project source - game/DrawShopGlowPanelsAndReadouts.c, game/ShopGridBadgeDraw.c and
 * game/ShopStateUpdate.c all declare
 * `extern TexturedRect g_shopRects[0x35];` and index it directly
 * (`&g_shopRects[i]`) as a shop-screen icon/digit atlas table. Not a
 * disasm re-derivation - this is the real, already-landed type.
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
 * project source - game/DrawShopGlowPanelsAndReadouts.c declares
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
#define SHOP_HIGHLIGHT_GLOW_COLOR(raw)     (((u32) (u8) (s32) (255.0f * ((1.0f / 255.0f) * (f32) (raw)))) | 0xFFFFFF00)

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
        ctx->field003 = ctx->field003 | 1;
        ctx->field002 = 1;
    }
    if (GetItemPurchaseCount(slot, 0) >= 0x63 && GetItemPurchaseCount(slot, 1) >= 0x63 && GetItemPurchaseCount(slot, 2) >= 0x63) {
        ctx->field003 = ctx->field003 | 2;
        ctx->field002 = 0;
    }
}

/**
 * @note Address: 0x80066540
 * @note Size: 0x5BC
 * @note Match: 100.00% (fuzzy)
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
        alpha = (u8) (255.0f * (1.0f - texCacheEntry->transparency));
        texCacheEntry->defaultChanColor.rgba.a = alpha;
        texCacheEntry->color0C.rgba.a = alpha;
        texCacheEntry->unk1C |= 0x10;
        texCacheEntry->items->unk4 = 3;
    }

    {
        DrawItemListDesc *fontGlobal = StoreFontAtlasFieldGlobal();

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
            ctx->stockCount = ctx->stockCount + 1;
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
    ctx->dropY = 8400.0f;
    ctx->cursorY = 8400.0f;
    ctx->cursorX = 8400.0f;
    ctx->field0B4 = -100.0f;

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
 * @note Match: 100.00% (fuzzy)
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
 * @note Match: 99.91% (fuzzy)
 *
 * The Shop screen's (game state 5) third per-frame draw helper - called
 * from UpdateShopState (game/ShopStateUpdate.c) as
 * `DrawShopGridBadges(ctx)` right after DrawShopGlowPanelsAndReadouts (game/
 * DrawShopGlowPanelsAndReadouts.c). Was a completely unclaimed 0x1CC-byte gap before this
 * pass. Real structure confirmed via direct disasm
 * (build/GKREB2/asm/auto_01_80065680_text.s, tail end) plus m2c:
 *
 *  1. Binds the currently-selected item's texture - the SAME
 *     `g_actorTable[4]->0x14`-count-indexed `g_scene->0x4C` lookup
 *     game/DrawShopGlowPanelsAndReadouts.c's own "bind #1/#3" and UpdateShopState's own
 *     draw path all already use (real mechanism confirmed identical, not
 *     guessed), then draws one quad at `g_shopRects[ctx->0xA4 + 0x23]`,
 *     positioned at `(ctx->0x9C, ctx->0xA0)` - likely a "current tab"
 *     indicator, since `ctx->0xA4` mirrors game/ShopStateUpdate.c's own
 *     `ctx->0xA5` field (same `+0x23` atlas-index pattern, used there for
 *     the rotating background quad's own tab lookup).
 *  2. Loops 3 times over `g_currentSaveSlot[0x1E..0x20]` (the SAME 3
 *     per-category "items collected" counters game/DrawShopGlowPanelsAndReadouts.c's own
 *     second HUD readout draws as 2-digit numbers - see that file's own
 *     comment and include/game/SaveSlotState.h for the confirmed
 *     writer/reader mechanism - here used purely as nonzero boolean
 *     gates instead), drawing a small marker quad from
 *     `g_shopRects[i+0x23]` at a position taken from 2 parallel
 *     `f32[3]` arrays inside `ctx` (`+0x70`/`+0x90`) if the flag is set.
 *     Reads as "3 tab notification badges" (you have >=1 of this
 *     category) given the shop context, real-world category label still
 *     not confirmed.
 *  3. Loops 5 times over `g_currentSaveSlot[0x19..0x1D]` (5 more bytes,
 *     distinct from step 2's range), drawing a marker quad from
 *     `g_shopRects[badge+0x22]` (the byte VALUE selects which icon
 *     variant, not just a boolean - so this isn't a plain flag) at a
 *     position from 2 more parallel `f32[5]` arrays inside `ctx`
 *     (`+0x5C`/`+0x7C`). Reads as "5 grid-item notification badges", same
 *     caveat as step 2.
 *
 * NonMatching: register numbering only.
 */
/* Retail calls this out of line. */
#pragma dont_inline on
void DrawShopGridBadges(ShopState *ctx) {
    extern TexturedRect g_shopRects[0x35];

    SaveSlotData *save = g_currentSaveSlot;
    u8 tab;
    s32 i;

    {
        Actor *countHolder = g_actorTable[4];
        u16 count = countHolder->param2;
        ShapeRecord *shape = g_scene->shapeTable->entries[count].shape;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
    }
    SetTevPresetB(1);

    tab = ctx->cursorTab;
    DrawQuadOffsetXY(&g_shopRects[tab + 0x23], 1,
                      (s32) ctx->cursorX,
                      (s32) ctx->cursorY);

    for (i = 0; i < 3; i++) {
        if (save->itemCounts[i] != 0) {
            f32 yBaseline = (f32) (0x4C + i * 0x61);
            f32 itemX = ctx->counterOffsetX[i];
            f32 itemY = ctx->counterOffsetY[i];
            DrawQuadOffsetXY(&g_shopRects[i + 0x23], 1,
                              (s32) (itemX + yBaseline),
                              (s32) (284.0f + itemY));
        }
    }

    for (i = 0; i < 5; i++) {
        u8 badge = save->stockedItems[i];
        if (badge != 0) {
            f32 yBaseline = (f32) (0x42 + i * 0x3D);
            f32 itemX = ctx->stockOffsetX[i];
            f32 itemY = ctx->stockOffsetY[i];
            DrawQuadOffsetXY(&g_shopRects[badge + 0x22], 1,
                              (s32) (itemX + yBaseline),
                              (s32) (212.0f + itemY));
        }
    }
}
#pragma dont_inline reset

/**
 * @note Address: 0x80065680
 * @note Size: 0xC9C
 * @note Match: 98.40% (fuzzy)
 *
 * The Shop screen's (game state 5) second per-frame draw helper - called
 * from UpdateShopState (game/ShopStateUpdate.c) as `DrawShopGlowPanelsAndReadouts(ctx)`
 * right after the fullscreen gradient overlay and right before
 * DrawShopGridBadges (game/ShopGridBadgeDraw.c, was fn_8006631C), `ctx` being the same shop state
 * block (g_shopState) used throughout this whole subsystem. Was a
 * completely unclaimed 0xC9C-byte gap before this pass. Real structure
 * confirmed via direct disasm (build/GKREB2/asm/auto_01_80065680_text.s)
 * plus m2c; left as `DrawShopGlowPanelsAndReadouts` rather than a single confident name
 * since it bundles several distinct-looking UI pieces, in order:
 *
 *  1. Binds the currently-selected item's texture (the exact same
 *     `g_actorTable[4]->0x14`-count-indexed `g_scene->0x4C` lookup
 *     UpdateShopState's own draw path just did - real mechanism
 *     confirmed identical, not guessed) then draws a scrolling 10x6 grid
 *     of the SAME small atlas quad (`g_shopRects[0]`), whose screen
 *     position depends on both the grid cell AND `ctx->0xB8` (a float
 *     that appears to be a continuously-accumulating scroll offset,
 *     sliding the whole grid sideways over time) - real background tile
 *     pattern vs. some other visual purpose not confirmed.
 *  2. Binds a SECOND, different render-slot handle (`g_actorTable[5]`,
 *     same lookup mechanism but a different array slot than step 1/4) and
 *     draws a UI panel: 4 separate 3-piece bars (end-cap/stretched-middle/
 *     end-cap, the middle piece via game/DrawQuadAtCorners.c's own
 *     `DrawQuadAtCorners`) plus 2 standalone quads, all from
 *     `g_shopGlowPanelRects`'s own 18-entry atlas table, followed by 4
 *     `SHOP_HIGHLIGHT_GLOW_COLOR` overlays keyed to `ctx->0xE4..0xE7` - i.e.
 *     4 independent glow-highlighted UI elements (grid slots?
 *     stat rows? - exact real-world meaning not confirmed, but the
 *     highlight-easing MECHANISM is, per game/ShopMenuGrid.c's own
 *     comment on the same `ctx+0xE4..` field family).
 *  3. Re-binds the item texture from step 1 (SAME lookup, `g_actorTable[4]`
 *     again) and draws a second, similar bar/panel arrangement from
 *     `g_shopRects`'s own atlas table (a different sub-range of entries
 *     than step 1's background quad), followed by 8 more
 *     `SHOP_HIGHLIGHT_GLOW_COLOR` overlays spanning `ctx->0xE4` through
 *     `ctx->0xEE` (11 consecutive bytes total across both panels - a
 *     plausible "up to 11 visible grid slots" highlight-easing array).
 *  4. Renders `ctx->unk4` (an s32, clamped to 999999) as a right-aligned
 *     decimal number using per-digit icon quads from `g_shopRects`
 *     (index `digit+0x19`) - almost certainly a money/price HUD readout,
 *     consistent with game/ShopMenuGrid.c's own confirmed
 *     `g_currentSaveSlot+0x70` "money/points total" and its
 *     `ctx->unk4`-vs-`price` clamp logic (that file's own comment).
 *  5. Renders 3 MORE two-digit numbers, read directly from
 *     `g_currentSaveSlot[0x1E..0x20]` (3 raw bytes, each an independent
 *     0-99 value, NOT part of the 0x70 money total) - confirmed (see
 *     include/game/SaveSlotState.h's own comment) to be the first 3
 *     of a base+1-indexed array of per-category "items collected"
 *     counters, incremented by the level-side actor-event handlers in
 *     game/KeroNatives_8002A9B4.c and read back via
 *     `GetItemPurchaseCount(state, categoryId-1)`; game/ShopState.c/
 *     game/ShopMenuGrid.c copy these same 3 bytes into identical
 *     "counter widget" records (mode+target+duration) right alongside
 *     the money total, confirming this is a matching animated count-up
 *     readout, not a coincidence. The same 3 byte offsets are also
 *     reused as plain boolean "category has >=1" gates (not 2-digit
 *     numbers) by game/ShopGridBadgeDraw.c's own DrawShopGridBadges
 *     - see that file's own comment. Real-world label for what a
 *     "category" represents (materials? collectible sets?) is still not
 *     confirmed; only the counter mechanism is.
 *
 * NonMatching, first-cut: control flow/field-offsets/call-args cross-
 * checked against direct disasm and m2c; the per-slot int-to-float
 * conversions (retail uses a stack-spill "magic double" trick for both
 * loop counters and highlight bytes) are reproduced as plain `(f32)` casts
 * - semantically equivalent, not proven byte-identical, same accepted
 * class as this subsystem's other files (see game/ShopMenuGrid.c's own
 * comment on its inline position blend).
 */
void DrawShopGlowPanelsAndReadouts(ShopState *ctx) {
    extern TexturedRect g_shopRects[0x35];
    extern TexturedRect g_shopGlowPanelRects[0x12];

    f32 rowStep = 64.0f;
    f32 colStep = 128.0f;
    s32 row, col;
    ShapeRecord *shape;
    u32 colorEA;
    s32 amount;
    s32 digitCount;
    s32 xPos;
    s32 i;

    /* --- bind #1: the currently-selected item's texture (slot 4) --- */
    {
        Actor *countHolder = g_actorTable[4];
        u16 count = countHolder->param2;
        shape = g_scene->shapeTable->entries[count].shape;
    }
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    /* Scrolling 10x6 background grid, same small atlas quad every cell. */
    for (row = 0; row < 10; row++) {
        for (col = 0; col < 6; col++) {
            f32 colOffset = colStep * ctx->scroll;
            f32 colPos = colStep * (f32) col + colOffset;
            s32 dx = (s32) (colPos - colStep);
            s32 dy = (s32) (rowStep * (f32) row - colOffset);
            DrawQuadOffsetXY(&g_shopRects[0], 1, dx, dy);
        }
    }

    /* --- bind #2: a second, different render-slot handle (slot 5) --- */
    {
        Actor *countHolder = g_actorTable[5];
        u16 count = countHolder->param2;
        shape = g_scene->shapeTable->entries[count].shape;
    }
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    /* First panel: 4 separate 3-piece bars + 2 standalone quads. */
    DrawQuadOffsetXY(&g_shopGlowPanelRects[0], 1, 0x12, 0x2B);
    DrawQuadAtCorners(&g_shopGlowPanelRects[1], 1, 0x32, 0x2B, 0xD2, 0x63);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[2], 1, 0xD2, 0x2B);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[0], 1, 0x12, 0x5B);
    DrawQuadAtCorners(&g_shopGlowPanelRects[1], 1, 0x32, 0x5B, 0xD2, 0x93);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[2], 1, 0xD2, 0x5B);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[3], 1, 0x10, 0xC4);
    DrawQuadAtCorners(&g_shopGlowPanelRects[4], 1, 0x30, 0xC4, 0x160, 0x114);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[5], 1, 0x160, 0xC4);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[3], 1, 0x10, 0x10D);
    DrawQuadAtCorners(&g_shopGlowPanelRects[4], 1, 0x30, 0x10D, 0x160, 0x15D);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[5], 1, 0x160, 0x10D);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[6], 1, 0x10, 0x160);
    DrawQuadAtCorners(&g_shopGlowPanelRects[7], 1, 0x30, 0x160, 0x160, 0x1C0);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[8], 1, 0x160, 0x160);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[9], 1, 0xF6, 0x2B);
    DrawQuadAtCorners(&g_shopGlowPanelRects[10], 1, 0x116, 0x2B, 0x15E, 0x83);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[11], 1, 0x15E, 0x2B);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[12], 1, 0x7A, 0x94);
    DrawQuadOffsetXY(&g_shopGlowPanelRects[13], 1, 0x11, 0x97);

    SetTevPresetA(1);

    DrawColoredQuadOffset(&g_shopGlowPanelRects[14], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[0]), 0x2F, 0x96);
    DrawColoredQuadOffset(&g_shopGlowPanelRects[15], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[1]), 0x2F, 0x96);
    DrawColoredQuadOffset(&g_shopGlowPanelRects[16], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[2]), 0x2F, 0x96);
    DrawColoredQuadOffset(&g_shopGlowPanelRects[17], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[3]), 0x2F, 0x96);

    /* --- bind #3: the item texture again (slot 4, same lookup as #1) --- */
    {
        Actor *countHolder = g_actorTable[4];
        u16 count = countHolder->param2;
        ShapeTableEntry *entry = &g_scene->shapeTable->entries[count];

        shape = entry->shape;
    }
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    /* Second panel: another bar/frame arrangement, this time from
     * g_shopRects's own atlas entries. */
    DrawQuadOffsetXY(&g_shopRects[1], 1, 0x14, 0x2D);
    DrawQuadOffsetXY(&g_shopRects[3], 1, 0x14, 0x5D);
    DrawQuadOffsetXY(&g_shopRects[0x16], 1, 0x12, 0x162);
    DrawQuadAtCorners(&g_shopRects[0x17], 1, 0x32, 0x162, 0x15A, 0x1BA);
    DrawQuadOffsetXY(&g_shopRects[0x18], 1, 0x15A, 0x162);
    DrawQuadOffsetXY(&g_shopRects[0xD], 1, 0x7C, 0x96);
    DrawQuadOffsetXY(&g_shopRects[0xE], 1, 0x13, 0x99);
    DrawQuadOffsetXY(&g_shopRects[0xF], 1, 0xF8, 0x2D);
    DrawQuadOffsetXY(&g_shopRects[5], 1, 0x12, 0xC6);
    DrawQuadOffsetXY(&g_shopRects[7], 1, 0x12, 0x10F);
    DrawQuadAtCorners(&g_shopRects[8], 1, 0x52, 0x10F, 0x152, 0x157);
    DrawQuadOffsetXY(&g_shopRects[9], 1, 0x152, 0x10F);

    SetTevPresetA(1);

    DrawColoredQuadOffset(&g_shopRects[0x10], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[0]), 0x2F, 0x96);
    DrawColoredQuadOffset(&g_shopRects[0x11], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[1]), 0x2F, 0x96);
    DrawColoredQuadOffset(&g_shopRects[0x12], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[2]), 0x2F, 0x96);
    DrawColoredQuadOffset(&g_shopRects[0x13], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->glowAlpha[3]), 0x2F, 0x96);
    DrawColoredQuadOffset(&g_shopRects[6], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->fadeAlpha[1]), 0x12, 0xC6);

    colorEA = SHOP_HIGHLIGHT_GLOW_COLOR(ctx->fadeAlpha[2]);
    DrawColoredQuadOffset(&g_shopRects[0xA], 1, colorEA, 0x12, 0x10F);
    DrawColoredQuadAtCorners(&g_shopRects[0xB], 1, colorEA, 0x52, 0x10F, 0x152, 0x157);
    DrawColoredQuadOffset(&g_shopRects[0xC], 1, colorEA, 0x152, 0x10F);

    DrawColoredQuadOffset(&g_shopRects[0x14], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->fadeAlpha[3]), 0x14, 0x2D);
    DrawColoredQuadOffset(&g_shopRects[0x15], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->fadeAlpha[4]), 0x14, 0x5D);
    DrawColoredQuadOffset(&g_shopRects[2], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->fadeAlpha[5]), 0x14, 0x2D);
    DrawColoredQuadOffset(&g_shopRects[4], 1, SHOP_HIGHLIGHT_GLOW_COLOR(ctx->fadeAlpha[6]), 0x14, 0x5D);

    SetTevPresetB(1);

    /* Money/price HUD readout: ctx->unk4, clamped to 999999, drawn
     * right-to-left as decimal digit icons. */
    amount = ctx->money;
    if (amount > 1000000) {
        amount = 999999;
    }
    if (amount < 10) {
        digitCount = 1;
    } else if (amount < 100) {
        digitCount = 2;
    } else if (amount < 1000) {
        digitCount = 3;
    } else if (amount < 10000) {
        digitCount = 4;
    } else if (amount < 100000) {
        digitCount = 5;
    } else {
        digitCount = 6;
    }

    xPos = 0x149;
    for (i = 0; i < digitCount; i++) {
        DrawQuadOffsetXY(&g_shopRects[(amount % 10) + 0x19], 1, xPos, 0x57);
        xPos -= 0xC;
        amount /= 10;
    }

    /* Second HUD readout: 3 independent 2-digit numbers taken directly
     * from g_currentSaveSlot[0x1E..0x20] - confirmed to be the first 3
     * of a per-category "items collected" counter array (0-99 each,
     * capped via GetItemPurchaseCount), NOT part of the money total; same 3
     * bytes are also used as plain nonzero gates for the tab badges in
     * game/ShopGridBadgeDraw.c. See include/game/SaveSlotState.h for
     * the full disasm-verified writer/reader mechanism; the real-world
     * "category" label itself is still unconfirmed. */
    xPos = 0x79;
    for (i = 0; i < 3; i++) {
        u8 raw = g_currentSaveSlot->itemCounts[i];
        s32 tens = raw / 10;
        s32 ones = raw % 10;
        if (tens != 0) {
            DrawQuadOffsetXY(&g_shopRects[tens + 0x19], 1, xPos, 0x12B);
            DrawQuadOffsetXY(&g_shopRects[ones + 0x19], 1, xPos + 0xC, 0x12B);
        } else if (ones != 0) {
            DrawQuadOffsetXY(&g_shopRects[ones + 0x19], 1, xPos + 0xC, 0x12B);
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
            } else if ((u32) g_currentSaveSlot->money < item->price) {
                item->blocked = 1;
            } else {
                item->blocked = 0;
            }
        } else {
            if (GetItemPurchaseCount(slot, item->kind) >= 0x63) {
                item->blocked = 2;
            } else if ((u32) g_currentSaveSlot->money < item->price) {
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
 * @note Match: 99.92% (fuzzy)
 *
 * The shop's per-frame update, run once per catch-up frame (`arg1`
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
void UpdateShopMenuGrid(ShopState *arg0, s32 arg1) {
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


    for (playerIndex = 0; playerIndex < arg1; playerIndex++) {
        if (playerIndex > 0) {
            arg0->pads[0] = UpdatePadSystem(0);
        } else {
            arg0->pads[0] = g_padStatus;
        }
        arg0->pads[1] = UpdatePadSystem(1);
        arg0->pads[2] = UpdatePadSystem(2);
        arg0->pads[3] = UpdatePadSystem(3);

        pad = arg0->pads[0];
        inputBits = pad->trg;

        stickX = pad->prevStickX;
        if (stickX < -0x1E) {
            if (arg0->stickRepeatX == 0) {
                inputBits |= PAD_BUTTON_LEFT;
            }
            arg0->stickRepeatX = stickX + arg0->stickRepeatX + 0x1E;
        } else if (stickX > 0x1E) {
            if (arg0->stickRepeatX == 0) {
                inputBits |= PAD_BUTTON_RIGHT;
            }
            arg0->stickRepeatX = (stickX + arg0->stickRepeatX) - 0x1E;
        } else {
            arg0->stickRepeatX = 0;
        }

        stickY = pad->prevStickY;
        if (stickY < -0x1E) {
            if (arg0->stickRepeatY == 0) {
                inputBits |= PAD_BUTTON_DOWN;
            }
            arg0->stickRepeatY = stickY + arg0->stickRepeatY + 0x1E;
        } else if (stickY > 0x1E) {
            if (arg0->stickRepeatY == 0) {
                inputBits |= PAD_BUTTON_UP;
            }
            arg0->stickRepeatY = (stickY + arg0->stickRepeatY) - 0x1E;
        } else {
            arg0->stickRepeatY = 0;
        }

        if (arg0->stickRepeatX < -500) {
            inputBits |= PAD_BUTTON_LEFT;
            arg0->stickRepeatX += 200;
        } else if (arg0->stickRepeatX > 500) {
            inputBits |= PAD_BUTTON_RIGHT;
            arg0->stickRepeatX -= 200;
        }

        if (arg0->stickRepeatY < -500) {
            inputBits |= PAD_BUTTON_DOWN;
            arg0->stickRepeatY += 200;
        } else if (arg0->stickRepeatY > 500) {
            inputBits |= PAD_BUTTON_UP;
            arg0->stickRepeatY -= 200;
        }

        mode = arg0->mode;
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
                if (arg0->items[arg0->tab].blocked == 0) {
                    g_currentSaveSlot->money -= arg0->items[arg0->tab].price;
                    arg0->mode = SHOP_GRID_MODE_UNKNOWN_2;
                    arg0->field30C = 0.23333335f;
                    arg0->field310 = 0.0f;
                    SwitchAnimChannel(arg0->catalog.hand, 3);
                } else {
                    PlayUISound(0x17C);
                }
            } else {
                if (inputBits & PAD_BUTTON_UP) {
                    if (arg0->field002 != 0 && arg0->field003 == 0) {
                        arg0->field002 = 0;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (arg0->field002 == 0 && arg0->field003 == 0) {
                        arg0->field002 = 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_LEFT) {
                    if (arg0->tab != 0) {
                        arg0->tab -= 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (inputBits & PAD_BUTTON_RIGHT) {
                    if (arg0->tab < 2) {
                        arg0->tab += 1;
                        PlayUISound(0x184);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_1:
            if (arg0->field30C > 0.0f) {
                arg0->field30C -= (1.0f / 30.0f);
            } else {
                u32 price = (u32) g_currentSaveSlot->money;
                if ((u32) arg0->money > price) {
                    PlayUISound(0x42);
                    arg0->money -= 100;
                    arg0->field30C = (1.0f / 15.0f);
                } else {
                    arg0->money = price;
                    arg0->field30C = 0.23333335f;
                    arg0->field310 = 0.0f;
                    arg0->mode = SHOP_GRID_MODE_IDLE;
                }
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_2: {
            u8 itemId = arg0->items[arg0->tab].kind;
            Actor *anchor = g_actorTable[itemId + 10];
            if (arg0->field30C > 0.0f) {
                arg0->field30C -= (1.0f / 30.0f);
                if (arg0->field30C <= 0.0f) {
                    PlayUISound(0x3F);
                }
            } else {
                if (arg0->field310 < 0.03f) {
                    arg0->field310 += 0.02f;
                    anchor->pos.y -= 0.02f;
                } else {
                    anchor->pos.y += 0.03f - arg0->field310;
                    arg0->field310 = 0.03f;
                    arg0->field30C = 0.10000001f;
                    arg0->mode = SHOP_GRID_MODE_UNKNOWN_3;
                    arg0->fallSpeed = 0.0f;
                    arg0->popupX = 500.0f;
                    arg0->popupY = 250.0f;
                    arg0->field2F8 = 0.664f;
                    arg0->popupScale = 1.0f;
                    arg0->dropY = 200.0f;
                    arg0->field0B4 = 8450.0f;
                    arg0->dropSpeed = 0.0f;
                    arg0->shownKind = arg0->items[arg0->tab].kind;
                }
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_3: {
            Actor *anchor;
            arg0->spin += 0.6f;
            if (arg0->spin > 6.281853f) {
                arg0->spin -= 6.281853f;
            }
            arg0->dropY += 20.000002f;
            if (arg0->dropY >= 321.0f) {
                arg0->dropY = 321.0f;
            }
            {
                u8 itemId = arg0->items[arg0->tab].kind;
                anchor = g_actorTable[itemId + 10];
            }
            if (arg0->field30C > 0.0f) {
                arg0->field30C -= (1.0f / 30.0f);
            } else if (arg0->field310 > 0.0f) {
                arg0->field310 -= 0.02f;
                anchor->pos.y += 0.02f;
            } else {
                anchor->pos.y -= arg0->field310;
                arg0->mode = SHOP_GRID_MODE_UNKNOWN_4;
                arg0->field310 = 0.0f;
                PlayUISound(0x46);
            }
            arg0->fallSpeed += 1.2f;
            arg0->popupY += arg0->fallSpeed;
            if (arg0->popupY >= 365.0f) {
                arg0->popupY = 365.0f;
            }
            break;
        }
        case SHOP_GRID_MODE_UNKNOWN_4:
            arg0->spin += 0.6f;
            if (arg0->spin > 6.281853f) {
                arg0->spin -= 6.281853f;
            }
            arg0->dropY += 20.000002f;
            if (arg0->dropY >= 356.0f) {
                arg0->dropY = 356.0f;
                arg0->field30C = (1.0f / 6.0f);
                arg0->mode = SHOP_GRID_MODE_UNKNOWN_5;
            }
            arg0->fallSpeed += 1.2f;
            arg0->popupY += arg0->fallSpeed;
            if (arg0->popupY >= 365.0f) {
                arg0->popupY = 365.0f;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_5:
            arg0->field0B4 += 0.3f * (8400.0f - arg0->field0B4);
            arg0->dropSpeed += 0.8000001f;
            arg0->dropY += arg0->dropSpeed;
            arg0->spin -= 60.0f * (0.2f * arg0->spin) * (1.0f / 30.0f);
            if (arg0->dropY >= 424.0f) {
                arg0->dropY = 424.0f;
                arg0->field30C = (1.0f / 3.0f);
                arg0->mode = SHOP_GRID_MODE_CAMERA_PAN;
            }
            break;
        case SHOP_GRID_MODE_CAMERA_PAN:
            Mtx33ToMtx44Alt(tmp3.m, &arg0->rotation[0]);
            RotYXZToMtx44(tmp2.m, -DEG_TO_RAD(48.0f), 0.0f, 0.0f);
            ConcatMtx44(tmp1.m, tmp3.m, tmp2.m);
            Mtx44ToMtx33(tmp1.m, &arg0->rotation[0]);
            arg0->popupY += 3.5f;
            arg0->field2F8 -= 0.0009f;
            arg0->popupScale += 0.04f;
            arg0->field30C -= (1.0f / 30.0f);
            if (arg0->field30C <= 0.0f) {
                Mtx44Identity(tmp0.m);
                Mtx44ToMtx33(tmp0.m, &arg0->rotation[0]);
                arg0->popupY = 420.0f;
                arg0->field2F8 = 0.6f;
                arg0->field30C = (1.0f / 3.0f);
                arg0->mode = SHOP_GRID_MODE_UNKNOWN_7;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_7:
            arg0->field30C -= (1.0f / 30.0f);
            if (arg0->field30C <= 0.0f) {
                arg0->dropY = -100.0f;
                if (arg0->field002 != 0) {
                    u8 tab = arg0->items[arg0->tab].kind;
                    if (save->itemCounts[tab] != 0) {
                        arg0->cursorTab = tab;
                        arg0->cursorX = (f32) (tab * 0x61 + 0x4C);
                        arg0->cursorY = 284.0f;
                    }
                    save->itemCounts[tab]++;
                    arg0->popupGoalX = (f32) (tab * 0x61 + 0x5A);
                    arg0->popupGoalY = 308.0f;
                    arg0->counterOffsetX[tab] = (f32) (0x1E0 - (tab * 0x61 + 0x4C));
                    arg0->counterOffsetY[tab] = 116.0f;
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
                    arg0->stockSlot = tab;
                    save->stockedItems[tab] = arg0->items[arg0->tab].kind + 1;
                    arg0->popupGoalX = (f32) (tab * 0x3D + 0x5A);
                    arg0->popupGoalY = 234.0f;
                    arg0->stockOffsetX[tab] = (f32) (0x1E0 - (tab * 0x3D + 0x42));
                    arg0->stockOffsetY[tab] = 188.0f;
                }
                if (g_currentSaveSlot->purchaseCount < 0x32) {
                    if (++g_currentSaveSlot->purchaseCount >= 0x32) {
                        UnlockBottleCap(0x2F);
                    }
                }
                arg0->field310 = 1.0f;
                arg0->mode = SHOP_GRID_MODE_UNKNOWN_8;
            }
            break;
        case SHOP_GRID_MODE_UNKNOWN_8:
            arg0->field310 -= 0.20000002f;
            arg0->popupX = ((500.0f - arg0->popupGoalX) * arg0->field310) + arg0->popupGoalX;
            arg0->popupY = ((420.0f - arg0->popupGoalY) * arg0->field310) + arg0->popupGoalY;
            arg0->field2F8 = (-0.181f * arg0->field310) + 0.8f;
            arg0->popupScale = (0.5f * arg0->field310) + 1.0f;
            if (arg0->field310 <= 0.0f) {
                arg0->field310 = 0.0f;
                if (arg0->field002 != 0) {
                    arg0->itemCounts[arg0->items[arg0->tab].kind] += 1;
                } else {
                    arg0->stock[arg0->stockSlot] = arg0->items[arg0->tab].kind;
                    arg0->stockCount += 1;
                }
                StockShopItems(arg0, g_currentSaveSlot);
                arg0->mode = SHOP_GRID_MODE_UNKNOWN_1;
            }
            break;
        }

        UpdateShopItemBlock(arg0, &arg0->items[arg0->tab], g_currentSaveSlot);

        if (arg0->mode == 0) {
            /* The glow under the cursor item's block state fades in and the
             * others fade out. */
            for (i = 0; i < 4; i++) {
                if (i == arg0->items[arg0->tab].blocked) {
                    arg0->glowLevel[i] += 0.23333335f;
                    if (arg0->glowLevel[i] > 1.0f) {
                        arg0->glowLevel[i] = 1.0f;
                    }
                    arg0->glowAlpha[i] = (s8) (255.0f * arg0->glowLevel[i]);
                } else {
                    arg0->glowLevel[i] -= 0.23333335f;
                    if (arg0->glowLevel[i] < 0.0f) {
                        arg0->glowLevel[i] = 0.0f;
                    }
                    arg0->glowAlpha[i] = (s8) (255.0f * arg0->glowLevel[i]);
                }
            }

            if (arg0->items[arg0->tab].blocked != 0) {
                arg0->fadeLevel[0] += (1.0f / 6.0f);
                if (arg0->fadeLevel[0] > 1.0f) {
                    arg0->fadeLevel[0] = 1.0f;
                }
                arg0->fadeAlpha[0] = (s8) (255.0f * arg0->fadeLevel[0]);
            } else {
                arg0->fadeLevel[0] -= (1.0f / 6.0f);
                if (arg0->fadeLevel[0] < 0.0f) {
                    arg0->fadeLevel[0] = 0.0f;
                }
                arg0->fadeAlpha[0] = (s8) (255.0f * arg0->fadeLevel[0]);
            }
        }

        /* The tab fades, by field 3. */
        switch (arg0->field003) {
        case 0:
            if (arg0->field002 != 0) {
                arg0->fadeLevel[1] -= 0.10000001f;
                if (arg0->fadeLevel[1] < 0.0f) arg0->fadeLevel[1] = 0.0f;
                arg0->fadeAlpha[1] = (s8) (255.0f * arg0->fadeLevel[1]);
                arg0->fadeLevel[2] += (1.0f / 6.0f);
                if (arg0->fadeLevel[2] > 1.0f) arg0->fadeLevel[2] = 1.0f;
                arg0->fadeAlpha[2] = (s8) (255.0f * arg0->fadeLevel[2]);
                arg0->fadeLevel[5] -= 0.10000001f;
                if (arg0->fadeLevel[5] < 0.0f) arg0->fadeLevel[5] = 0.0f;
                arg0->fadeAlpha[5] = (s8) (255.0f * arg0->fadeLevel[5]);
                arg0->fadeLevel[6] += (1.0f / 6.0f);
                if (arg0->fadeLevel[6] > 1.0f) arg0->fadeLevel[6] = 1.0f;
                arg0->fadeAlpha[6] = (s8) (255.0f * arg0->fadeLevel[6]);
            } else {
                arg0->fadeLevel[1] += (1.0f / 6.0f);
                if (arg0->fadeLevel[1] > 1.0f) arg0->fadeLevel[1] = 1.0f;
                arg0->fadeAlpha[1] = (s8) (255.0f * arg0->fadeLevel[1]);
                arg0->fadeLevel[2] -= 0.10000001f;
                if (arg0->fadeLevel[2] < 0.0f) arg0->fadeLevel[2] = 0.0f;
                arg0->fadeAlpha[2] = (s8) (255.0f * arg0->fadeLevel[2]);
                arg0->fadeLevel[5] += (1.0f / 6.0f);
                if (arg0->fadeLevel[5] > 1.0f) arg0->fadeLevel[5] = 1.0f;
                arg0->fadeAlpha[5] = (s8) (255.0f * arg0->fadeLevel[5]);
                arg0->fadeLevel[6] -= 0.10000001f;
                if (arg0->fadeLevel[6] < 0.0f) arg0->fadeLevel[6] = 0.0f;
                arg0->fadeAlpha[6] = (s8) (255.0f * arg0->fadeLevel[6]);
            }
            arg0->fadeLevel[3] -= 0.10000001f;
            if (arg0->fadeLevel[3] < 0.0f) arg0->fadeLevel[3] = 0.0f;
            arg0->fadeAlpha[3] = (s8) (255.0f * arg0->fadeLevel[3]);
            arg0->fadeLevel[4] -= 0.10000001f;
            if (arg0->fadeLevel[4] < 0.0f) arg0->fadeLevel[4] = 0.0f;
            arg0->fadeAlpha[4] = (s8) (255.0f * arg0->fadeLevel[4]);
            break;
        case 1:
            arg0->fadeLevel[1] -= 0.10000001f;
            if (arg0->fadeLevel[1] < 0.0f) arg0->fadeLevel[1] = 0.0f;
            arg0->fadeAlpha[1] = (s8) (255.0f * arg0->fadeLevel[1]);
            arg0->fadeLevel[2] += (1.0f / 6.0f);
            if (arg0->fadeLevel[2] > 1.0f) arg0->fadeLevel[2] = 1.0f;
            arg0->fadeAlpha[2] = (s8) (255.0f * arg0->fadeLevel[2]);
            arg0->fadeLevel[3] += 0.23333335f;
            if (arg0->fadeLevel[3] > 1.0f) arg0->fadeLevel[3] = 1.0f;
            arg0->fadeAlpha[3] = (s8) (255.0f * arg0->fadeLevel[3]);
            arg0->fadeLevel[4] -= 0.23333335f;
            if (arg0->fadeLevel[4] < 0.0f) arg0->fadeLevel[4] = 0.0f;
            arg0->fadeAlpha[4] = (s8) (255.0f * arg0->fadeLevel[4]);
            arg0->fadeLevel[5] -= 0.10000001f;
            if (arg0->fadeLevel[5] < 0.0f) arg0->fadeLevel[5] = 0.0f;
            arg0->fadeAlpha[5] = (s8) (255.0f * arg0->fadeLevel[5]);
            arg0->fadeLevel[6] += (1.0f / 6.0f);
            if (arg0->fadeLevel[6] > 1.0f) arg0->fadeLevel[6] = 1.0f;
            arg0->fadeAlpha[6] = (s8) (255.0f * arg0->fadeLevel[6]);
            break;
        case 2:
            arg0->fadeLevel[1] += (1.0f / 6.0f);
            if (arg0->fadeLevel[1] > 1.0f) arg0->fadeLevel[1] = 1.0f;
            arg0->fadeAlpha[1] = (s8) (255.0f * arg0->fadeLevel[1]);
            arg0->fadeLevel[2] -= 0.10000001f;
            if (arg0->fadeLevel[2] < 0.0f) arg0->fadeLevel[2] = 0.0f;
            arg0->fadeAlpha[2] = (s8) (255.0f * arg0->fadeLevel[2]);
            arg0->fadeLevel[3] -= 0.23333335f;
            if (arg0->fadeLevel[3] < 0.0f) arg0->fadeLevel[3] = 0.0f;
            arg0->fadeAlpha[3] = (s8) (255.0f * arg0->fadeLevel[3]);
            arg0->fadeLevel[4] += 0.23333335f;
            if (arg0->fadeLevel[4] > 1.0f) arg0->fadeLevel[4] = 1.0f;
            arg0->fadeAlpha[4] = (s8) (255.0f * arg0->fadeLevel[4]);
            arg0->fadeLevel[5] += (1.0f / 6.0f);
            if (arg0->fadeLevel[5] > 1.0f) arg0->fadeLevel[5] = 1.0f;
            arg0->fadeAlpha[5] = (s8) (255.0f * arg0->fadeLevel[5]);
            arg0->fadeLevel[6] -= 0.10000001f;
            if (arg0->fadeLevel[6] < 0.0f) arg0->fadeLevel[6] = 0.0f;
            arg0->fadeAlpha[6] = (s8) (255.0f * arg0->fadeLevel[6]);
            break;
        case 3:
            arg0->fadeLevel[1] -= 0.10000001f;
            if (arg0->fadeLevel[1] < 0.0f) arg0->fadeLevel[1] = 0.0f;
            arg0->fadeAlpha[1] = (s8) (255.0f * arg0->fadeLevel[1]);
            arg0->fadeLevel[2] -= 0.10000001f;
            if (arg0->fadeLevel[2] < 0.0f) arg0->fadeLevel[2] = 0.0f;
            arg0->fadeAlpha[2] = (s8) (255.0f * arg0->fadeLevel[2]);
            arg0->fadeLevel[3] += 0.23333335f;
            if (arg0->fadeLevel[3] > 1.0f) arg0->fadeLevel[3] = 1.0f;
            arg0->fadeAlpha[3] = (s8) (255.0f * arg0->fadeLevel[3]);
            arg0->fadeLevel[4] += 0.23333335f;
            if (arg0->fadeLevel[4] > 1.0f) arg0->fadeLevel[4] = 1.0f;
            arg0->fadeAlpha[4] = (s8) (255.0f * arg0->fadeLevel[4]);
            arg0->fadeLevel[5] -= (1.0f / 15.0f);
            if (arg0->fadeLevel[5] < 0.0f) arg0->fadeLevel[5] = 0.0f;
            arg0->fadeAlpha[5] = (s8) (255.0f * arg0->fadeLevel[5]);
            arg0->fadeLevel[6] -= (1.0f / 15.0f);
            if (arg0->fadeLevel[6] < 0.0f) arg0->fadeLevel[6] = 0.0f;
            arg0->fadeAlpha[6] = (s8) (255.0f * arg0->fadeLevel[6]);
            break;
        }

        /* The stock and counter offsets ease back to 0. */
        arg0->stockOffsetX[0] -= 0.2f * arg0->stockOffsetX[0];
        arg0->stockOffsetY[0] -= 0.2f * arg0->stockOffsetY[0];
        arg0->stockOffsetX[1] -= 0.2f * arg0->stockOffsetX[1];
        arg0->stockOffsetY[1] -= 0.2f * arg0->stockOffsetY[1];
        arg0->stockOffsetX[2] -= 0.2f * arg0->stockOffsetX[2];
        arg0->stockOffsetY[2] -= 0.2f * arg0->stockOffsetY[2];
        arg0->stockOffsetX[3] -= 0.2f * arg0->stockOffsetX[3];
        arg0->stockOffsetY[3] -= 0.2f * arg0->stockOffsetY[3];
        arg0->stockOffsetX[4] -= 0.2f * arg0->stockOffsetX[4];
        arg0->stockOffsetY[4] -= 0.2f * arg0->stockOffsetY[4];
        arg0->counterOffsetX[0] -= 0.2f * arg0->counterOffsetX[0];
        arg0->counterOffsetY[0] -= 0.2f * arg0->counterOffsetY[0];
        arg0->counterOffsetX[1] -= 0.2f * arg0->counterOffsetX[1];
        arg0->counterOffsetY[1] -= 0.2f * arg0->counterOffsetY[1];
        arg0->counterOffsetX[2] -= 0.2f * arg0->counterOffsetX[2];
        arg0->counterOffsetY[2] -= 0.2f * arg0->counterOffsetY[2];

        /* The hand moves 40% of the way to the tab's camera target. */
        {
            Vec delta;

            SubVec(&delta, &g_shopTabCameraTargets[arg0->tab], &arg0->catalog.hand->pos);
            ScaleVec(&delta, &delta, 0.4f);
            AddVec(&arg0->catalog.hand->pos, &arg0->catalog.hand->pos, &delta);
            AdvanceAnimTimerAndEvaluate(arg0->catalog.hand, 255.0f);
        }

        arg0->scroll += 0.0078125f;
        while (arg0->scroll > 1.0f) {
            arg0->scroll -= 1.0f;
        }

        TickChampionSceneFrame(g_scene, (1.0f / 30.0f));
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
    }
}

/**
 * @note Address: 0x80063D0C
 * @note Size: 0x278
 * @note Match: 99.81% (fuzzy)
 *
 * The Shop screen's (game state 5) real per-frame `update` entry point -
 * `g_gameStates[GAME_STATE_SHOP].update` (game/GameState.h). Was a
 * completely unclaimed gap (no splits.txt/configure.py entry at all)
 * before this pass; split into its own file (address non-contiguous with
 * InitShopState/ExitShopState, game/ShopState.c) - same
 * convention as game/PicwickState_2.c's own UpdatePicwickState.
 *
 * `arg` is forwarded UNCHANGED to `UpdateShopMenuGrid(g_shopState,
 * arg)` (game/ShopMenuGrid.c/game/ShopMenuGrid.h) - confirmed via direct
 * disasm (`mr r4, r3` happens before anything else touches r3/r4), the
 * exact "state-block + caller's own arg" forwarding convention
 * UpdatePicwickState already uses for `UpdatePicwickScreenFrame`.
 *
 * After the grid update, if `g_frameUpdateSuspended` (a real, project-wide
 * "hide/suppress this frame's own draw" gate - purpose beyond that
 * unconfirmed) is zero, this function ALSO does the Shop screen's own
 * real per-frame DRAW: resets/binds text render state, paints a solid
 * fullscreen overlay quad (`DrawFullscreenGradientQuad` called with
 * the SAME color for both arguments, so not really a gradient here),
 * calls 2 further draw helpers, both taking just `ctx` - `DrawShopGlowPanelsAndReadouts`
 * (game/DrawShopGlowPanelsAndReadouts.c, a bundle of highlight-glow panels + 2 numeric HUD
 * readouts, left unnamed - see that file's own comment) and
 * `DrawShopGridBadges` (game/ShopGridBadgeDraw.c, per-tab/per-item
 * notification badges) - draws 2 text labels (`DrawMultilineText`),
 * rebinds a texture via
 * `EnableBlendingB`/
 * `BindTextTexture`, and finally spawns a rotating background quad via
 * `DrawQuadAtPointsF` (entry pointer + 8 SinCosPoly-rotated corner
 * coordinates + 1 depth float).
 *
 * NonMatching, control flow/field-offsets/call-args cross-checked against
 * direct disasm (build/GKREB2/asm/auto_01_80063A08_text.s). 2 real m2c
 * call-site misattributions found and fixed by hand in the honest-first-cut
 * pass: `SetFontAtlas` guessed a bogus 2nd arg (real signature is 1-arg,
 * `game/Message.h` - the 2nd register m2c grabbed is just a leftover live
 * value, never read by the real function); `EnableBlendingB` guessed 2
 * bogus args (real signature is 0-arg, TRUE 100% elsewhere - see
 * game/SetTevPresetA.c - the 2 registers m2c grabbed are only used to
 * compute `BindTextTexture`'s own real argument, unrelated to this call).
 * `AdvanceAnimTimerAndEvaluate`-class ps_sub/ps_muls0/ps_add paired-single math is NOT
 * present in this function (SinCosPoly + fctiwz-based float-to-int here
 * decode cleanly via m2c, unlike game/ShopMenuGrid.c's inline blend).
 *
 * Object size matches retail exactly (632 bytes both sides). 4 real
 * bugs found and fixed via ground-truth disasm, in order of impact:
 * (1) `DrawQuadAtPointsF`'s call site was missing an 8th int corner argument -
 * real disasm has exactly 8 `fctiwz` int conversions (the 8th spills to
 * the caller's own outgoing-arg stack slot at r1+0x8, since only 8 GPRs -
 * r3..r10 - cover the entry pointer + first 7), not 7; the missing 8th is
 * `cosScaled + tiltMinus`, the natural 4th corner pairing with the
 * existing `sumA + sinScaled`/`tiltMinus - cosScaled` combos already
 * present. The call's 3 trailing "extra" float args (`sinScaled`/
 * `sumA`/`tiltPlus`) were themselves an m2c misattribution of the SAME
 * class - real retail sets up NO float registers beyond `f1` (the
 * scale) before the `bl`, so those 3 were just live-but-unread leftover
 * registers, not real arguments. Net effect: same 11 total non-entry-
 * pointer args before and after, just a 7-int/4-float split corrected
 * to the real 8-int/1-float one.
 * (2) Retail scales `sinRaw`/`cosRaw` (SinCosPoly's own address-taken
 * outputs) IN PLACE (`stfs` back to the exact same stack slots) rather
 * than into separate `sinScaled`/`cosScaled` locals - the same
 * address-taken-local-reuse convention already established in
 * game/LevelState.c's own comment. Mutating `sinRaw`/`cosRaw` directly
 * also closed the whole-function stack-frame size gap (0x60 vs
 * retail's real 0x70) that the separate locals were hiding.
 * (3) The 2 `DrawMultilineText` calls do NOT share one cached
 * `tableEntry` pointer - retail reloads `g_activeStockedItemTable`
 * fresh and re-derives the index address independently for EACH call
 * (2 separate `lwz ...,g_activeStockedItemTable@sda21`, confirmed via
 * disasm). Recomputing the address inline at each call site instead of
 * caching it in a shared local reproduces that redundant-load shape.
 * (4) `g_fadeState` was declared as a lone `u8`, but its real symbol size
 * is 0x40 (config/GKREB2/symbols.txt) - the undersized declaration made
 * MWCC wrongly treat it as SDA-eligible (a single `lbz ...@sda21`) where
 * retail's real (non-SDA, too-big-for-sdata) symbol uses full `lis`/`lbzu`
 * addressing. Re-declaring it `u8[0x40]` fixed the addressing and
 * closed the function's own length mismatch.
 *
 * `g_activeStockedItemTable` is a real `StockedItemEntry *` (see
 * [[kero_exploded_struct_to_array_pattern]]), indexed as
 * `g_activeStockedItemTable[itemTabByte].name/.desc` rather than a raw
 * byte-offset cast - real
 * struct-field indexing reproduces retail's `lwz table@sda21; lwzx`
 * shape better than raw offset math did, not just a cosmetic cleanup.
 *
 * The remaining gap is 2 SEPARATE, already-diagnosed residuals, both
 * the same 2 tie-break classes documented project-wide (see the
 * Register-tiebreak playbook) - none are logic/structure bugs:
 * (a) TWO remaining call sites (the `tab`/`itemTabByte` byte lookup near the
 * top, and the `shape`/`BindTextTexture` double-indirection near
 * `EnableBlendingB`) still derive a pointer as `base + scaledIndex` and then
 * dereference it at a small nonzero constant offset. Retail materializes a
 * real intermediate pointer (`add rX,base,idx`) and does a plain
 * immediate-offset load (`lwz`/`lbz`); this compile's -O4 instead folds
 * the constant offset into the index register and emits a combined
 * indexed load (`lwzx`/`lbzx`). Tried: introducing a real named
 * intermediate pointer local for each (matches source shape already used
 * for 2 of the 3) - MWCC still folds it once the pointer has no OTHER use
 * after the dereference, so this is a genuine value-forwarding
 * optimization tie-break, not a source-shape issue. NOT tried: passing
 * `item` as a real (if dead) 2nd arg to `SetFontAtlas` to force it to
 * survive to a real call boundary - this WOULD very likely close residual
 * (a)'s first instance (it's exactly why the 2nd-arg-guess existed before
 * being corrected to the real 1-arg signature), but would misrepresent
 * `SetFontAtlas`'s own real prototype for a byte-match; left as the
 * documented honesty/byte-match trade-off, not reverted.
 * (b) The `sinRaw`/`cosRaw` reload right after `SinCosPoly` returns lands
 * in `f0`/`f2` swapped from retail (`f2`/`f0`) despite identical stack
 * offsets and identical subsequent evaluation order - tried swapping the
 * local declaration order (fixed the STACK OFFSETS, a real, kept win) and
 * swapping the 2 scaling statements' order (changed the downstream
 * register shape for the worse, reverted) - a genuine register-allocation
 * tie-break, not chased further by hand.
 * A permuter run scoped to just this function is the reasonable next step
 * for (a)/(b), not further hand permutation.
 */
void UpdateShopState(s32 arg) {
    extern TexturedRect g_shopRects[0x35]; /* .data, a real 0x35-entry TexturedRect atlas table (0x10-byte stride == sizeof(TexturedRect) exactly) - confirmed while landing game/DrawShopGlowPanelsAndReadouts.c/game/ShopGridBadgeDraw.c, which both index this same table; per-entry real meaning still otherwise unconfirmed */

    ShopState *ctx = g_shopState;
    f32 angleScale;
    f32 sumA, sumB;

    UpdateShopMenuGrid(ctx, arg);

    if (g_frameUpdateSuspended == 0) {
        f32 cosRaw, sinRaw;
        u8 tab;
        s32 itemTabByte;
        ShapeRecord *shape;

        ResetRenderState();
        SetTextRenderState();
        DrawFullscreenGradientQuad(0x5DA4FFFF, 0x5DA4FFFF);
        DrawShopGlowPanelsAndReadouts(ctx);
        DrawShopGridBadges(ctx);

        tab = ctx->tab;
        itemTabByte = ctx->items[tab].kind;
        SetFontAtlas(0);

        /* Retail does NOT cache a single `tableEntry` pointer across both
         * calls below - it reloads `g_activeStockedItemTable` fresh and re-derives the
         * index address independently for EACH forward call (confirmed via
         * disasm: 2 separate `lwz ...,g_activeStockedItemTable@sda21` instructions, one
         * per call site). Recomputing the address inline at each call site
         * (instead of a shared local) reproduces that redundant-load shape. */
        DrawMultilineText(0x36, 0x170, 0x12, 0x14, 0,
                                  g_activeStockedItemTable[itemTabByte].name,
                                  0xE758A5FF);
        DrawMultilineText(0x36, 0x185, 0x12, 0x15, 1,
                                  g_activeStockedItemTable[itemTabByte].desc,
                                  0x5757FF);
        RestoreRenderState();
        DrawChampionSceneFrame(g_scene);
        SetTextRenderState();

        shape = g_scene->shapeTable->entries[(g_actorTable[4])->param2].shape;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
        SetTevPresetB(1);

        angleScale = (ctx->mode < 5) ? 9999.0f : 1.0f;
        SinCosPoly(&sinRaw, &cosRaw, ctx->spin);
        /* Retail scales sinRaw/cosRaw IN PLACE (stfs back to the exact same
         * stack slots SinCosPoly wrote its outputs to) rather than into
         * separate "scaled" locals - matches this project's established
         * address-taken-local-reuse convention (see game/LevelState.c's own
         * comment). */
        sinRaw *= 24.0f;
        cosRaw *= 24.0f;
        sumA = 498.0f + cosRaw; /* == cosScaled's "outer" corner */
        sumB = 498.0f - cosRaw; /* == cosScaled's "inner" corner */
        {
            f32 tilt = ctx->dropY;
            f32 tiltMinus = tilt - sinRaw;
            f32 tiltPlus = tilt + sinRaw;
            void *entry = &g_shopRects[ctx->shownKind + 0x23]; /* see this file's own comment on g_shopRects */

            DrawQuadAtPointsF(entry,
                        (s32) (sumB - sinRaw), (s32) (tiltPlus - cosRaw),
                        (s32) (sumA - sinRaw), (s32) (tiltMinus - cosRaw),
                        (s32) (sumB + sinRaw), (s32) (cosRaw + tiltPlus),
                        (s32) (sumA + sinRaw), (s32) (cosRaw + tiltMinus),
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
