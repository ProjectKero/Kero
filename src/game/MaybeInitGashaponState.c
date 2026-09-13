#include <dolphin/types.h>
#include <string.h>
#include "game/MaybeInitGashaponState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/fn_800AD458.h"
#include "game/fn_800ABFE0.h"
#include "game/MaybeInitObjectPoolNodes.h"
#include "game/fn_8012ED64.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/fn_800BDC50.h"
#include "game/fn_8012D2B4.h"
#include "game/MaybeSetScreenFadeOverlayThresholds_6arg.h"
#include "game/SetScreenFadeOverlayEasingType.h"

extern void *lbl_8029C0E0; /* real Gashapon-state blob pointer, see game/MaybeExitGashaponState.c's own extern comment */
extern void *g_actorManager;
extern s32 lbl_80262AD8[]; /* real .bss render-slot-handle array (640 s32 entries), see game/DrawHolePreviewModeSelector.c's own extern comment */
extern u8 g_stateAssetTable[0xD0]; /* g_stateAssetTable, see game/PicwickState.c's own extern comment */
extern u8 lbl_8014A2C0[0x38]; /* .rodata, a real constant table this function reads both as a sub-struct pointer (own +0x2C, handed to fn_800ABFE0) and as 2 sets of 4 s32 "threshold" values (+0xC../+0x18, +0x1C../+0x28, handed to MaybeSetScreenFadeOverlayThresholds_6arg) - real full structure unconfirmed beyond that. */
extern s32 lbl_8029BC74; /* .sdata, real 4-byte constant, address-taken and handed to fn_800ABFE0 - real meaning unconfirmed */
extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - shared message/UI GX-state blob, see [[kero_message_channel_params]] memory / game/MessageChannelParams.c; own +0x1168 field is a message-texture-cache base, see game/CourseSelectStateInit.c's own extern comment */
extern u8 g_screenFadeOverlay[0xA0]; /* shared screen-fade overlay, see game/CharacterSelectState.c's own extern comment */
extern u8 g_fadeState[0x40]; /* shared fade-state struct, see game/CharacterSelectState.c's own extern comment */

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
extern void MaybeSetAmbientSoundChannel(s32 a, s32 b);

/**
 * @note Address: 0x80072D7C
 * @note Size: 0x2F4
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
 * `MaybeInitObjectPoolNodes(g_actorManager, state + 0x400, 3)` pairs with
 * MaybeExitGashaponState's own `MaybeReleaseObjectPoolNodes(g_actorManager,
 * state + 0x400)` call - CONFIRMED exact +0x400 offset match, same
 * "Init pairs with Exit" convention game/ShopState.c's own comment
 * documents for its own +0x334 pool.
 *
 * Then, only when `lbl_80262AD8[0]` (a render-slot handle) is set, binds
 * that slot's own texture-cache entry via `GetMessageTexCacheSlot` (base
 * = `lbl_8029A810`'s own +0x1168 field, index = the render-slot's own
 * +0x2E texture-id halfword - the SAME "sub+0x2E" idiom game/
 * DrawHolePreviewModeSelector.c's own `Thunk_800A52D8`/`BindTextTexture`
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
 * `((s32*)lbl_80262AD8[0x13])->0x10` - a 2nd, DIFFERENT render slot
 * (index 0x13/19) than the one just bound above; real purpose
 * unconfirmed.
 *
 * The remainder initializes the real "game context" pointer
 * (`*(void**)(g_actorManager + 0xC)`, the SAME base game/
 * SetGameContextByte0x2F0.c's own `MaybeSetGameContextByte0x2F0` writes
 * through - confirmed via that file's own extern comment): clears its
 * own +0x2F0 byte, calls the established 4-arg `fn_800BDC50(dst, x, y,
 * z)` (game/fn_800BDC50.h, TRUE 4-arg confirmed via 5+ other real
 * callers project-wide) with `x` reusing the SAME `lbl_8029E034` value
 * just stored to `state->0x38` (a genuine single-value C-level reuse,
 * not a register-allocation artifact - confirmed via disasm: the value
 * is never reloaded from `lbl_8029E034` between the 2 uses), then writes
 * 9 more float fields (+0xC/+0x10/+0x14/+0x18/+0x1C/+0x20/+0x24/+0x28/
 * +0x2C, alternating between 2 fixed constants) plus a 10th at +0x164
 * and a final `fn_8012D2B4(gameContext)` call.
 *
 * Finishes with `SetSyncDvdRead()` (real 0-arg, game/game.h - the
 * trailing float register m2c's own first-pass draft guessed as an
 * argument here is dead, same misattribution class this project has
 * already fixed elsewhere, e.g. game/ShopStateUpdate.c's own
 * Thunk_800A52D8 fix) and the SAME shared `MaybeSetScreenFadeOverlayThresholds` "progress-bar
 * widget" setup game/ShopStateUpdate.c/game/HubTransitionUpdate.c's own
 * comments document - called here via its own already-established
 * 6-register-only partial-call shape (game/MaybeSetScreenFadeOverlayThresholds_6arg.h,
 * confirmed via direct disasm: only r3/r4/r5/r6/f1/f2 are set up before
 * the `bl`, no r7/r8/f3/f4 - same class as game/LevelStateUpdate.c's own
 * local 6-arg extern for this identical function) with 2 real 4-s32
 * "threshold" arrays copied from `lbl_8014A2C0`'s own +0xC..+0x28
 * fields, each needing a real 16-byte-aligned stack slot (the cause of
 * this function's own dynamic stack-realignment prologue, see this
 * project's established `aligned(16)` local-array technique). Sets
 * `g_screenFadeOverlay[3] |= 1` and calls `SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1)`,
 * clears `g_fadeState[0]`, and finally
 * `MaybeSetAmbientSoundChannel(0, 5)` (game/MaybeExitGashaponState.c's
 * own already-confirmed 2-arg signature).
 *
 * NonMatching, 68% match (65/202 real instruction mismatches per
 * objdiff-cli, raw_bytes_match confirms, object size within 8 bytes of
 * retail - build/GKREB2/asm/auto_01_80072D7C_text.s). m2c's own first-
 * pass draft mis-inferred a 3-arg signature from this function's real
 * dynamic stack-realignment prologue (`clrlwi`/`subfic`/`stwux`, not a
 * plain `stwu`) - the real signature is 0-arg (confirmed by both this
 * project's own established `void(void)` header and this function's own
 * epilogue, which restores everything from a single `lwz r10, 0x0(r1)`
 * with no incoming-argument-register save at all). Every callee/field-
 * offset/global below is cross-checked directly against disasm, not
 * guessed; genuinely unconfirmed struct fields are documented as such
 * above and kept as raw offset casts rather than invented names.
 *
 * 2 real structural fixes found via elfutil.py diff --full against
 * ground truth: `lbl_8029A810` needed its real `u8[0x1420]` array type
 * (see game/CourseSelectStateInit.c's own extern comment) instead of a
 * bogus `void*` - the wrong type made this function load the pointer
 * VALUE via a plain sda21 load instead of computing the struct's own
 * ADDRESS via lis/addi, corrupting the whole message-tex-cache lookup's
 * addressing shape; `&lbl_8014A2C0` genuinely needs to be cached in its
 * own local (`tbl` below, matching retail's real single-register reuse
 * across the ENTIRE function body, from the first fn_800ABFE0 call all
 * the way to the MaybeSetScreenFadeOverlayThresholds_6arg threshold-array reads near the end) -
 * MWCC's own register allocator still doesn't keep it live across the
 * very first use (the fn_800ABFE0 call re-materializes a fresh lis/addi
 * there despite the shared local), a genuine register-lifetime-
 * splitting tie-break not further chased. 2 repeated-float-constant
 * caching gaps (child->0x44/0x64 both lbl_8029E0B8; gameContext's own
 * 9-field block reusing only 2 real constants) were closed by
 * introducing explicit locals for the reused values, matching retail's
 * own single-load-multiple-store register caching. Remaining gap is
 * that one un-closed `tbl` re-materialization plus the message-tex-
 * cache lookup's own indexed-vs-immediate-offset addressing tie-break
 * (same class as game/DrawHolePreviewModeSelector.c's own documented,
 * still-open "entry+8" gap - tried nothing further here since that
 * file's own comment already records 4 failed variants against the
 * identical idiom).
 */
void MaybeInitGashaponState(void) {
    u8 *tbl = lbl_8014A2C0; /* &lbl_8014A2C0 - real address computed ONCE at function entry and kept live in its own saved register all the way to the MaybeSetScreenFadeOverlayThresholds_6arg threshold-array reads near the end (confirmed via disasm: same register at both ends). NOT reused by our own compile at the EARLIER fn_800ABFE0 call site despite this shared local - a genuine MWCC register-lifetime-splitting tie-break, not closed. */
    void *actorManager = g_actorManager;
    u8 *state;
    void *child;
    void *gameContext;
    f32 scrollPitch;
    s32 thresholdsA[4] __attribute__((aligned(16)));
    s32 thresholdsB[4] __attribute__((aligned(16)));

    state = (u8 *) GameHeapAlloc(0x788C);
    lbl_8029C0E0 = state;
    memset(state, 0, 0x788C);

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable + 0xC, 0, 0);

    *(void **) (state + 0x14) = fn_800ABFE0(actorManager, &lbl_8029BC74, tbl + 0x2C);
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

    MaybeInitObjectPoolNodes((s32) actorManager, state + 0x400, 3);
    fn_8012ED64(1, 0xF, 8, 4);

    if (lbl_80262AD8[0] != 0) {
        void *slotRec = (void *) lbl_80262AD8[0];
        u16 idx = *(u16 *) ((u8 *) slotRec + 0x14);
        void *base = *(void **) ((u8 *) lbl_8029A810 + 0x1168);
        void *nested = *(void **) ((u8 *) actorManager + 0x4C);
        void *entry = (u8 *) nested + (idx * 8);
        void *sub = *(void **) ((u8 *) entry + 8);
        u16 texId = *(u16 *) ((u8 *) sub + 0x2E);
        void *cacheSlot = GetMessageTexCacheSlot(base, texId);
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

    *(s32 *) ((u8 *) lbl_80262AD8[0x13] + 0x10) |= 0x18000040;

    *(f32 *) (state + 0x18) = lbl_8029E0CC;
    *(f32 *) (state + 0x1C) = lbl_8029E0D0;
    *(f32 *) (state + 0x20) = lbl_8029E0D4;
    *(f32 *) (state + 0x24) = lbl_8029E088;

    gameContext = *(void **) ((u8 *) actorManager + 0xC);
    *(u8 *) ((u8 *) gameContext + 0x2F0) = 0;
    fn_800BDC50(gameContext, scrollPitch, lbl_8029E078, lbl_8029E0D8);
    *(f32 *) ((u8 *) gameContext + 0x164) = lbl_8029E0DC;
    fn_8012D2B4(gameContext);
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

    thresholdsA[0] = *(s32 *) (tbl + 0xC);
    thresholdsA[1] = *(s32 *) (tbl + 0x10);
    thresholdsA[2] = *(s32 *) (tbl + 0x14);
    thresholdsA[3] = *(s32 *) (tbl + 0x18);
    thresholdsB[0] = *(s32 *) (tbl + 0x1C);
    thresholdsB[1] = *(s32 *) (tbl + 0x20);
    thresholdsB[2] = *(s32 *) (tbl + 0x24);
    thresholdsB[3] = *(s32 *) (tbl + 0x28);
    MaybeSetScreenFadeOverlayThresholds_6arg(g_screenFadeOverlay, 1, thresholdsA, thresholdsB, lbl_8029E088, lbl_8029E078);

    g_screenFadeOverlay[3] |= 1;
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);
    g_fadeState[0] = 0;

    MaybeSetAmbientSoundChannel(0, 5);
}
