#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeResetActorManager.h"
#include "game/MaybeInitObjectPoolNodes.h"
#include "game/fn_8012C2B0.h"
#include "game/fn_8012ED64.h"
#include "game/fn_801400A0.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8006E3DC.h"
#include "game/Mtx44Identity.h"
#include "game/Mtx44ToMtx33.h"

/**
 * @note Address: 0x80066540
 * @note Size: 0x5BC
 *
 * The Shop screen's (game state 5) real `init` entry point -
 * `g_gameStates[GAME_STATE_SHOP].init` (game/GameState.h). Was a
 * completely unclaimed gap before this pass. Takes NO real arguments
 * (confirmed via disasm: the huge `clrlwi/subfic/stwux` dynamic-size
 * prologue never reads r3/r4 before overwriting them), same convention
 * as MaybeInitPicwickState/MaybeInitLevelState.
 *
 * Allocates+zeroes the 0x77C0-byte shop state block (`lbl_8029C0D0`,
 * shared with game/ShopMenuGrid.c/game/ShopStateUpdate.c), resets the
 * actor manager and font atlases, kicks off a synchronous DVD read mode,
 * initializes a per-state object-node pool (`MaybeInitObjectPoolNodes`,
 * paired with `MaybeExitShopState`'s own `MaybeReleaseObjectPoolNodes`
 * call at the SAME `ctx+0x334` offset - see that function's own header),
 * configures the state's own animation-channel substruct
 * (`ctx->0x700->0x74`, via `fn_8012C2B0(renderCtx, 2)` - real 2-arg
 * signature, see game/fn_8012C2B0.h) and a shared 3D-text config
 * (`fn_8012ED64(1, 0xF, 8, 4)`), optionally preps a per-item text-cache
 * fade-in entry if `lbl_80262AD8` (see game/ShopMenuGrid.c) is non-NULL,
 * copies a shared font-atlas 3x3-ish matrix block
 * (`StoreFontAtlasFieldGlobal`'s own real return value, `&lbl_8016C378`
 * - NOT void despite that file's own C-level `void` signature; see this
 * file's own local extern comment) into TWO places in the state block
 * (`ctx+0x2A8.. `/`ctx+0x2CC..`), copies a 20-byte block of `soundState`
 * fields into `ctx+0x31E..0x331` and a 5-byte "unlock streak" table from
 * `soundState+0x19..0x1D` into `ctx+0x318..0x31C` (counting non-zero
 * entries into `ctx+0x31D`), inits the camera-target 3x3 matrix at
 * `ctx+0x38` to identity, seeds `ctx->0x700`'s own camera-target fields
 * from `lbl_8016B738[1]` (the SAME per-tab table game/ShopMenuGrid.c's
 * own tail block blends toward every frame - this seeds tab 1's target
 * as the initial value, since `ctx->1` = 1 here), and finally configures
 * the shared loading/progress-bar widget (`fn_801400A0`, real 10-arg
 * signature - game/fn_801400A0.h) before enabling ambient sound channel 5.
 *
 * NonMatching, honest first-cut: control flow/field-offsets/call-args
 * cross-checked against direct disasm
 * (build/GKREB2/asm/auto_01_80066540_text.s); one real m2c misattribution
 * found and fixed by hand - `fn_8012C2B0`'s call site guessed a bogus
 * 5-arg signature (3 unrelated leftover live registers), same class of
 * bug already documented+fixed in game/ShopMenuGrid.c's own call to the
 * same function (real 2-arg signature independently confirmed by 4 other
 * project-wide callers). The 2 repeating byte-copy loops (soundState's
 * own +0x1E../+0x19.. fields) are reproduced as plain loops/`memcpy`
 * rather than the exact retail unrolled-by-2/unrolled-by-1 shape.
 */
void MaybeInitShopState(void) {
    extern void *g_actorManager;
    extern void *g_soundEngineState;
    extern void *lbl_8029C0D0;
    extern s32 lbl_80262AD8[];   /* real .bss render-slot-handle array - see game/ShopMenuGrid.c's own comment */
    extern u8 lbl_8029A810[0x1420]; /* shared message/UI GX-state blob, see game/MessageChannelParams.h */
    extern u8 lbl_80262520[0xA0]; /* shared progress-bar widget */
    extern u8 lbl_802624E0;
    extern u8 lbl_80167448[0xD0]; /* .data, real g_levelAssetTable-style table - see game/PicwickState.c's own comment */
    extern u8 lbl_8016B738[0x24]; /* .data, 3 x 0xC-byte per-tab camera-target records - see game/ShopMenuGrid.c's own comment */
    extern s32 lbl_8014A290[4];   /* .rodata */
    extern s32 lbl_8014A2A0[4];   /* .rodata */

    extern void SetDvdReadMode(s32 useSync);
    extern void SetAsyncDvdRead(void); /* real 0-arg signature, TRUE 100% elsewhere - see game/DvdReadMode.c. This call site loads `lbl_8029DCD4` into f1 right before the `bl`, but the real function never reads it - same class of dead-argument m2c misattribution as elsewhere in this file. */
    extern void fn_800AD458(void *actorManager, void *arg1, s32 arg2, s32 arg3); /* real 4-arg signature - see game/PicwickState.c's own comment */
    extern void ResetFontAtlases(void);
    extern void *StoreFontAtlasFieldGlobal(void); /* game/StoreFontAtlasFieldGlobal.c's own C source declares this `void` (and its body is TRUE 100% as such) - but its real compiled body leaves r3 = &lbl_8016C378 at every return (the last value computed, never explicitly returned), which THIS caller genuinely relies on. Declared here with its real observed return type instead of touching the already-Matching original. */
    extern void fn_800BDC50(f32 *dst, f32 x, f32 y, f32 z); /* TRUE 100% elsewhere, see game/sweep/sweep_800BDC50.c */
    extern void fn_8012D2B4(void *dst); /* still-unclaimed (0x1D8 bytes) - out of scope this pass */
    extern void fn_80140098(u8 *widget, s32 mode); /* TRUE 100% elsewhere, see game/SetProgressBarWidgetMode.c */

    extern f32 lbl_8029DCD4, lbl_8029DCE4, lbl_8029DD84, lbl_8029DD88;
    extern f32 lbl_8029DD34, lbl_8029DD60;
    extern f32 lbl_8029DDBC, lbl_8029DDC0, lbl_8029DDC4, lbl_8029DDC8, lbl_8029DDCC, lbl_8029DDD0;

    void *actorManager = g_actorManager;
    void *soundState = g_soundEngineState;
    void *ctx;
    void *renderCtx;
    s32 i;
    u8 unlockStreak;

    ctx = GameHeapAlloc(0x77C0);
    lbl_8029C0D0 = ctx;
    memset(ctx, 0, 0x77C0);

    MaybeResetActorManager((s32) actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, lbl_80167448 + 8, 0, 0);
    MaybeInitObjectPoolNodes((s32) actorManager, (u8 *) ctx + 0x334, 2);

    renderCtx = M2C_FIELD(ctx, void **, 0x700);
    M2C_FIELD(renderCtx, f32 *, 0x68) = lbl_8029DDBC;
    M2C_FIELD(renderCtx, f32 *, 0x6C) = lbl_8029DDBC;
    M2C_FIELD(renderCtx, f32 *, 0x70) = lbl_8029DDBC;
    M2C_FIELD(renderCtx, s32 *, 0x10) = M2C_FIELD(renderCtx, s32 *, 0x10) & 0x9FFFFFBF; /* dead - immediately overwritten below, kept for honest byte-for-byte parity with retail */
    M2C_FIELD(renderCtx, s32 *, 0x10) = 0x18000000;
    *M2C_FIELD(renderCtx, s32 **, 0x74) |= 0x40000000;
    fn_8012C2B0(renderCtx, 2);

    fn_8012ED64(1, 0xF, 8, 4);

    if (lbl_80262AD8[0] != 0) {
        u16 count = M2C_FIELD((void *) lbl_80262AD8[0], u16 *, 0x14);
        void *item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
        void *texIdHolder = M2C_FIELD(item, void **, 8);
        void *messageTexCacheBase = ((RenderState *) lbl_8029A810)->messageTexCacheBase;
        void *texCacheEntry = GetMessageTexCacheSlot(messageTexCacheBase, M2C_FIELD(texIdHolder, u16 *, 0x2E));
        u8 alpha;

        M2C_FIELD(texCacheEntry, f32 *, 0x14) = lbl_8029DDC0;
        alpha = (u8) (lbl_8029DD88 * (lbl_8029DCD4 - M2C_FIELD(texCacheEntry, f32 *, 0x14)));
        M2C_FIELD(texCacheEntry, u8 *, 3) = alpha;
        M2C_FIELD(texCacheEntry, u8 *, 0xF) = alpha;
        M2C_FIELD(texCacheEntry, u16 *, 0x1C) = (u16) (M2C_FIELD(texCacheEntry, u16 *, 0x1C) | 0x10);
        M2C_FIELD(M2C_FIELD(texCacheEntry, void **, 0x20), u8 *, 4) = 3;
    }

    {
        /* real return value = &lbl_8016C378 - NOT void despite that
         * file's own C-level `void` signature, see this file's own
         * local extern comment on StoreFontAtlasFieldGlobal. */
        void *fontGlobal = StoreFontAtlasFieldGlobal();

        /* Same 8 words copied to 2 separate destinations in ctx. */
        for (i = 0; i < 8; i++) {
            s32 word = M2C_FIELD(fontGlobal, s32 *, i * 4);

            M2C_FIELD(ctx, s32 *, 0x2A8 + i * 4) = word;
            M2C_FIELD(ctx, s32 *, 0x2CC + i * 4) = word;
        }
        M2C_FIELD(ctx, void **, 0x2C8) = (u8 *) fontGlobal + 0x20;
        M2C_FIELD(ctx, void **, 0x2EC) = (u8 *) fontGlobal + 0x20;
        M2C_FIELD(ctx, s32 *, 0x2C0) = 0x5DA4FFFF;
        M2C_FIELD(ctx, s32 *, 0x2E4) = 0xAFAFFF;
    }

    memcpy((u8 *) ctx + 0x31E, (u8 *) soundState + 0x1E, 20);

    M2C_FIELD(ctx, u8 *, 0x31D) = 0;
    for (i = 0; i < 5; i++) {
        u8 v = M2C_FIELD(soundState, u8 *, 0x19 + i);

        if (v != 0) {
            M2C_FIELD(ctx, u8 *, 0x318 + i) = v - 1;
            M2C_FIELD(ctx, u8 *, 0x31D) = M2C_FIELD(ctx, u8 *, 0x31D) + 1;
        } else {
            M2C_FIELD(ctx, u8 *, 0x318 + i) = 0xFF;
        }
    }

    M2C_FIELD(ctx, f32 *, 0xBC) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xC0) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xC4) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xC8) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xCC) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xD0) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xD4) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xD8) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xDC) = lbl_8029DD84;
    M2C_FIELD(ctx, f32 *, 0xE0) = lbl_8029DD84;

    {
        f32 identity[4][4];

        Mtx44Identity(identity);
        Mtx44ToMtx33(identity, (u8 *) ctx + 0x38);
    }

    M2C_FIELD(ctx, f32 *, 0x2F0) = lbl_8029DDC4;
    M2C_FIELD(ctx, f32 *, 0x2F4) = lbl_8029DDC8;
    M2C_FIELD(ctx, f32 *, 0x2F8) = lbl_8029DCE4;
    M2C_FIELD(ctx, f32 *, 0x2FC) = lbl_8029DCD4;
    M2C_FIELD(ctx, u8 *, 1) = 1;

    {
        u8 tab = M2C_FIELD(ctx, u8 *, 1);
        u8 *tabRecord = lbl_8016B738 + tab * 0xC;

        M2C_FIELD(renderCtx, s32 *, 0x38) = M2C_FIELD(tabRecord, s32 *, 0);
        M2C_FIELD(renderCtx, s32 *, 0x3C) = M2C_FIELD(tabRecord, s32 *, 4);
        M2C_FIELD(renderCtx, s32 *, 0x40) = M2C_FIELD(tabRecord, s32 *, 8);
    }

    M2C_FIELD(ctx, s32 *, 0x34) = 0;
    M2C_FIELD(ctx, s32 *, 0x30) = 0;
    M2C_FIELD(ctx, f32 *, 0xAC) = lbl_8029DD34;
    M2C_FIELD(ctx, f32 *, 0xA0) = lbl_8029DD34;
    M2C_FIELD(ctx, f32 *, 0x9C) = lbl_8029DD34;
    M2C_FIELD(ctx, f32 *, 0xB4) = lbl_8029DD60;

    M2C_FIELD(ctx, s32 *, 4) = M2C_FIELD(soundState, s32 *, 0x70);
    M2C_FIELD(ctx, u8 *, 8) = 1;
    M2C_FIELD(ctx, s16 *, 0xE) = 0x3E8;
    M2C_FIELD(ctx, u8 *, 0xB) = M2C_FIELD(soundState, u8 *, 0x1F);
    M2C_FIELD(ctx, u8 *, 0x10) = 0;
    M2C_FIELD(ctx, s16 *, 0x16) = 0x1F4;
    M2C_FIELD(ctx, u8 *, 0x13) = M2C_FIELD(soundState, u8 *, 0x1E);
    M2C_FIELD(ctx, u8 *, 0x18) = 2;
    M2C_FIELD(ctx, s16 *, 0x1E) = 0x12C;
    M2C_FIELD(ctx, u8 *, 0x1B) = M2C_FIELD(soundState, u8 *, 0x20);
    M2C_FIELD(ctx, u8 *, 3) = 0;

    unlockStreak = M2C_FIELD(ctx, u8 *, 0x31D);
    if (unlockStreak >= 5) {
        M2C_FIELD(ctx, u8 *, 3) = M2C_FIELD(ctx, u8 *, 3) | 1;
        M2C_FIELD(ctx, u8 *, 2) = 1;
    }
    if (fn_8006E3DC(soundState, 0) >= 0x63 && fn_8006E3DC(soundState, 1) >= 0x63 && fn_8006E3DC(soundState, 2) >= 0x63) {
        M2C_FIELD(ctx, u8 *, 3) = M2C_FIELD(ctx, u8 *, 3) | 2;
        M2C_FIELD(ctx, u8 *, 2) = 0;
    }

    {
        void *sub = M2C_FIELD(g_actorManager, void **, 0xC);

        M2C_FIELD(sub, u8 *, 0x2F0) = 0;
        fn_800BDC50(sub, lbl_8029DCE4, lbl_8029DD84, lbl_8029DDCC);
        M2C_FIELD(sub, f32 *, 0x164) = lbl_8029DDD0;
        fn_8012D2B4(sub);
        M2C_FIELD(sub, f32 *, 0xC) = lbl_8029DCD4;
        M2C_FIELD(sub, f32 *, 0x10) = lbl_8029DCE4;
        M2C_FIELD(sub, f32 *, 0x14) = lbl_8029DCE4;
        M2C_FIELD(sub, f32 *, 0x18) = lbl_8029DCE4;
        M2C_FIELD(sub, f32 *, 0x1C) = lbl_8029DCD4;
        M2C_FIELD(sub, f32 *, 0x20) = lbl_8029DCE4;
        M2C_FIELD(sub, f32 *, 0x24) = lbl_8029DCE4;
        M2C_FIELD(sub, f32 *, 0x28) = lbl_8029DCE4;
        M2C_FIELD(sub, f32 *, 0x2C) = lbl_8029DCD4;
    }

    SetAsyncDvdRead();

    {
        s32 thresholdsA[4];
        s32 thresholdsB[4];

        for (i = 0; i < 4; i++) {
            thresholdsA[i] = lbl_8014A290[i];
            thresholdsB[i] = lbl_8014A2A0[i];
        }

        fn_801400A0(lbl_80262520, 1, thresholdsA, thresholdsB,
                    lbl_8014A2A0[2], lbl_8014A2A0[1], lbl_8014A2A0[0], lbl_8014A2A0,
                    lbl_8029DCD4, lbl_8029DD84);
    }
    M2C_FIELD(lbl_80262520, u8 *, 3) = M2C_FIELD(lbl_80262520, u8 *, 3) | 1;
    fn_80140098(lbl_80262520, 1);
    lbl_802624E0 = 0;
    MaybeSetAmbientSoundChannel(0, 5);
}

/* Exit handler for game state 5 (shop). TRUE 100% (independently
 * re-verified via rawdiff obj vs src). Tears down the same pool node
 * (`ctx+0x334`) MaybeInitShopState's own MaybeInitObjectPoolNodes call
 * sets up, resets the actor manager, and frees the shared state block. */
void MaybeExitShopState(void) {
    extern s32 g_actorManager;
    extern void *lbl_8029C0D0;

    MaybeSetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1U);
    MaybeReleaseObjectPoolNodes(g_actorManager, (u8 *) lbl_8029C0D0 + 0x334);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C0D0);
    lbl_8029C0D0 = 0;
}
