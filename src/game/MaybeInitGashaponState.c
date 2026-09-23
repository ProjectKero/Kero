#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/MaybeInitGashaponState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/fn_800AD458.h"
#include "game/fn_800ABFE0.h"
#include "game/InitObjectPoolNodes.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/GetTextureCacheSlot.h"
#include "game/SetVec3.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/AmbientSoundChannel.h"
#include "game/GashaponStateRodata.h"
#include "game/Color4f.h"

extern void *lbl_8029C0E0; /* real Gashapon-state blob pointer, see game/MaybeExitGashaponState.c's own extern comment */
extern s32 g_renderSlotHandleTable[]; /* real .bss render-slot-handle array (640 s32 entries), see game/DrawHolePreviewModeSelector.c's own extern comment */
extern u8 g_stateAssetTable[0xD0]; /* g_stateAssetTable, see game/PicwickState.c's own extern comment */
extern s32 lbl_8029BC74; /* .sdata, real 4-byte constant, address-taken and handed to fn_800ABFE0 - real meaning unconfirmed */
extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - shared message/UI GX-state blob, see [[kero_message_channel_params]] memory / game/MessageChannelParams.c; own +0x1168 field is a message-texture-cache base, see game/CourseSelectStateInit.c's own extern comment */

extern f32 lbl_8029E034;
extern f32 lbl_8029E048;
extern f32 lbl_8029E078;
extern f32 lbl_8029E088;
extern f32 lbl_8029E0B4;
extern f32 lbl_8029E0B8;
extern f32 lbl_8029E0BC;
extern f32 lbl_8029E0C0;
extern f32 lbl_8029E0C4;
extern f32 lbl_8029E0C8;
extern f32 lbl_8029E0CC;
extern f32 lbl_8029E0D0;
extern f32 lbl_8029E0D4;
extern f32 lbl_8029E0D8;
extern f32 lbl_8029E0DC;

/* Real 2-arg signature confirmed via game/MaybeExitGashaponState.c's own
 * call site (called with (0, 0)); not yet independently landed. */

/**
 * @note Address: 0x80072D7C
 * @note Size: 0x2F4
 * @note Match: 84.66% (fuzzy)
 *
 * GAME_STATE_GASHAPON (8)'s real `init` handler - see game/GameStates.c's
 * own dispatch-table entry. Allocates the Gashapon state's own 0x788C-byte
 * heap blob (`GameHeapAlloc`, zeroed via `memset`, stored to `lbl_8029C0E0`
 * - see game/MaybeExitGashaponState.c's own extern comment for the shared
 * global), then runs the SAME generic per-level-entry setup sequence every
 * other Init*State function in this cluster uses (`MaybeResetActorManager`,
 * `ResetFontAtlases`, `SetDvdReadMode(1)` - see game/MaybeInitVsArenaState.c/
 * game/MaybeInitVsSetupState.c's own top comments for the establishe
 * pattern), then `fn_800AD458(g_actorManager, &g_stateAssetTable[3], 0, 0)` -
 * the SAME shared "populate scene from template list" helper game/
 * PicwickState.c ([2]) and game/ShopState.c ([2]) call with their own
 * index into `g_stateAssetTable` (real name `g_stateAssetTable`) - Gashapon's
 * own real index here is 3 (`+0xC` == `[3]`, confirmed via direct disasm).
 *
 * `state->0x14` ("child", same field/name MaybeExitGashaponState.c's own
 * top comment already documents) is set from `fn_800ABFE0(g_actorManager,
 * &lbl_8029BC74, &lbl_8014A2C0[0x2C])`'s return; when non-NULL, a real
 * child-init block runs: clears bits 0x68000040 of `child->0x10`, writes
 * 6 real float fields (+0x38/+0x40/+0x44/+0x4C/+0x5C/+0x64 - from a fixed
 * set of .sdata2 constants, `lbl_8029E0B4` reused for both +0x44 and
 * +0x64), and ORs 0xC0000000 into `*(s32*)(child->0x74)` (a further
 * nested pointer this function only ever reaches through `child`, not
 * independently identified). Real field NAMES beyond this usage are
 * unconfirmed - kept as raw offset casts with this comment as the only
 * documentation, matching this project's established honest-first-cut
 * convention (see e.g. game/ShopState.c's own MaybeInitShopState).
 *
 * `InitObjectPoolNodes(g_actorManager, state + 0x400, 3)` pairs with
 * MaybeExitGashaponState's own `MaybeReleaseObjectPoolNodes(g_actorManager,
 * state + 0x400)` call - CONFIRMED exact +0x400 offset match, same
 * "Init pairs with Exit" convention game/ShopState.c's own comment
 * documents for its own +0x334 pool.
 *
 * Then, only when `g_renderSlotHandleTable[0]` (a render-slot handle) is set, binds
 * that slot's own texture-cache entry via `GetTextureCacheSlot` (base
 * = `lbl_8029A810`'s own +0x1168 field, index = the render-slot's own
 * +0x2E texture-id halfword - the SAME "sub+0x2E" idiom game/
 * DrawHolePreviewModeSelector.c's own `MaybeEnableBlendingB`/`BindTextTexture`
 * pair and this cluster's own MaybeUpdateGashaponState use) and writes a
 * computed fade-progress byte (`(s8)(lbl_8029E0C8 * (lbl_8029E088 -
 * cacheSlot->0x14))`, stored to both +3 and +0xF) plus an OR-mask on the
 * slot's own +0x1C halfword and a byte write through its own +0x20
 * pointer field - all raw offsets, real struct unconfirmed.
 *
 * Sets `state->0x10 = 1` (the Gashapon "purchase result" code this
 * cluster's own MaybeUpdateGashaponState later switches on - starts at
 * 1, i.e. no result yet) and `state->0x38` (the scrolling-background
 * pitch/offset accumulator MaybeUpdateGashaponState's own tiled-
 * background loop reads). ORs 0x18000040 into
 * `((s32*)g_renderSlotHandleTable[0x13])->0x10` - a 2nd, DIFFERENT render slot
 * (index 0x13/19) than the one just bound above; real purpose
 * unconfirmed.
 *
 * The remainder initializes the real "game context" pointer
 * (`*(void**)(g_actorManager + 0xC)`, the SAME base game/
 * SetGameContextByte0x2F0.c's own `OpSetGameContextByte0x2F0` writes
 * through - confirmed via that file's own extern comment): clears its
 * own +0x2F0 byte, calls the established 4-arg `SetVec3(dst, x, y,
 * z)` (game/SetVec3.h, TRUE 4-arg confirmed via 5+ other real
 * callers project-wide) with `x` reusing the SAME `lbl_8029E034` value
 * just stored to `state->0x38` (a genuine single-value C-level reuse,
 * not a register-allocation artifact - confirmed via disasm: the value
 * is never reloaded from `lbl_8029E034` between the 2 uses), then writes
 * 9 more float fields (+0xC/+0x10/+0x14/+0x18/+0x1C/+0x20/+0x24/+0x28/
 * +0x2C, alternating between 2 fixed constants) plus a 10th at +0x164
 * and a final `SetupActorFogCurveParams(gameContext)` call.
 *
 * Finishes with `SetSyncDvdRead()`, a fade from opaque to transparent
 * black on g_screenFadeOverlay (colors from `lbl_8014A2C0`, see
 * game/GashaponStateRodata.h),
 * clears `g_fadeState[0]`, and finally
 * `SetAmbientSoundChannel(0, 5)` (game/MaybeExitGashaponState.c's
 * own already-confirmed 2-arg signature).
 *
 * Remaining gap: MWCC re-materializes `&lbl_8014A2C0` with a fresh
 * lis/addi at the first fn_800ABFE0 call instead of keeping `tbl` live in
 * one saved register for the whole body as retail does, and the
 * message-tex-cache lookup uses indexed instead of immediate-offset
 * addressing (the same open gap as game/DrawHolePreviewModeSelector.c's
 * "entry+8").
 */
void MaybeInitGashaponState(void) {
    GashaponStateRodata *tbl = &lbl_8014A2C0;
    ActorManager *actorManager = g_actorManager;
    u8 *state;
    void *child;
    void *gameContext;
    f32 scrollPitch;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    state = (u8 *) GameHeapAlloc(0x788C);
    lbl_8029C0E0 = state;
    memset(state, 0, 0x788C);

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable + 0xC, 0, 0);

    *(void **) (state + 0x14) = fn_800ABFE0(actorManager, &lbl_8029BC74, tbl->name);
    child = *(void **) (state + 0x14);
    if (child != NULL) {
        s32 mask = *(s32 *) ((u8 *) child + 0x10);
        s32 *flagsField = *(s32 **) ((u8 *) child + 0x74);
        f32 v0B8 = lbl_8029E0B8; /* same value written to both +0x44 and +0x64 below - a genuine single-value C-level reuse, matching retail's own real single-register caching (confirmed via disasm: only 1 real lfs of this constant) */

        mask &= 0x97FFFFBF;
        *(s32 *) ((u8 *) child + 0x10) = mask;
        *(f32 *) ((u8 *) child + 0x38) = lbl_8029E0B4;
        *(f32 *) ((u8 *) child + 0x40) = lbl_8029E048;
        *(f32 *) ((u8 *) child + 0x44) = v0B8;
        *(f32 *) ((u8 *) child + 0x4C) = lbl_8029E0BC;
        *(f32 *) ((u8 *) child + 0x5C) = lbl_8029E0C0;
        *(f32 *) ((u8 *) child + 0x64) = v0B8;
        *flagsField |= 0xC0000000;
    }

    InitObjectPoolNodes(actorManager, state + 0x400, 3);
    ConfigurePadRepeatState(1, 0xF, 8, 4);

    if (g_renderSlotHandleTable[0] != 0) {
        void *slotRec = (void *) g_renderSlotHandleTable[0];
        u16 idx = *(u16 *) ((u8 *) slotRec + 0x14);
        void *base = *(void **) ((u8 *) lbl_8029A810 + 0x1168);
        void *nested = actorManager->shapeTable;
        void *entry = (u8 *) nested + (idx * 8);
        void *sub = *(void **) ((u8 *) entry + 8);
        u16 texId = *(u16 *) ((u8 *) sub + 0x2E);
        void *cacheSlot = GetTextureCacheSlot(base, texId);
        f32 progress = lbl_8029E0C4;
        s8 fadeByte;

        *(f32 *) ((u8 *) cacheSlot + 0x14) = progress;
        fadeByte = (s8) (lbl_8029E0C8 * (lbl_8029E088 - *(f32 *) ((u8 *) cacheSlot + 0x14)));
        *(s8 *) ((u8 *) cacheSlot + 3) = fadeByte;
        *(s8 *) ((u8 *) cacheSlot + 0xF) = fadeByte;
        *(u16 *) ((u8 *) cacheSlot + 0x1C) |= 0x10;
        *(s8 *) (*(u8 **) ((u8 *) cacheSlot + 0x20) + 4) = 3;
    }

    state[0x10] = 1;
    scrollPitch = lbl_8029E034;
    *(f32 *) (state + 0x38) = scrollPitch;

    *(s32 *) ((u8 *) g_renderSlotHandleTable[0x13] + 0x10) |= 0x18000040;

    *(f32 *) (state + 0x18) = lbl_8029E0CC;
    *(f32 *) (state + 0x1C) = lbl_8029E0D0;
    *(f32 *) (state + 0x20) = lbl_8029E0D4;
    *(f32 *) (state + 0x24) = lbl_8029E088;

    gameContext = actorManager->primaryWidget;
    *(u8 *) ((u8 *) gameContext + 0x2F0) = 0;
    SetVec3(gameContext, scrollPitch, lbl_8029E078, lbl_8029E0D8);
    *(f32 *) ((u8 *) gameContext + 0x164) = lbl_8029E0DC;
    SetupActorFogCurveParams(gameContext);
    {
        /* Retail caches BOTH of these constants in 1 register each,
         * reused 3x (v088) / 6x (v034) - confirmed via disasm (only 2
         * real lfs instructions cover all 9 stores below). */
        f32 v088 = lbl_8029E088;
        f32 v034 = lbl_8029E034;

        *(f32 *) ((u8 *) gameContext + 0xC) = v088;
        *(f32 *) ((u8 *) gameContext + 0x10) = v034;
        *(f32 *) ((u8 *) gameContext + 0x14) = v034;
        *(f32 *) ((u8 *) gameContext + 0x18) = v034;
        *(f32 *) ((u8 *) gameContext + 0x1C) = v088;
        *(f32 *) ((u8 *) gameContext + 0x20) = v034;
        *(f32 *) ((u8 *) gameContext + 0x24) = v034;
        *(f32 *) ((u8 *) gameContext + 0x28) = v034;
        *(f32 *) ((u8 *) gameContext + 0x2C) = v088;
    }

    SetSyncDvdRead();

    colorStart.c = tbl->fadeColorStart;
    colorEnd.c = tbl->fadeColorEnd;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, lbl_8029E088, lbl_8029E078);

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    SetAmbientSoundChannel(0, 5);
}
