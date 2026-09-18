#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ActorManager.h"
#include "game/MaybeExitVsSetupState.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"
#include <dolphin/mtx.h>
#include <string.h>
#include "game/GameState.h"
#include "game/SaveSlotState.h"
#include "game/AmbientSoundChannel.h"
#include "game/BuildRotationMatrices.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/InitObjectPoolNodes.h"
#include "game/Message.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/fn_800AD458.h"
#include "game/SetVec3.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/game.h"
#include "game/fn_80063B10.h"


extern const f32 lbl_8029E490;
extern const f32 lbl_8029E4A0;
extern void *g_currentSaveSlot; /* see include/game/SaveSlotState.h */
#include "game/LevelTransitionParams.h"
extern s8 g_frameTimeNeedsReset;
/* lbl_8029C100 is a real 8-byte blob (u8[0x8], see
 * game/OSInternalStateGap1a.c's own definition) with a real cross-TU type
 * mismatch from separate compilation: MaybeInitVsSetupState (this file's
 * own sole real write site) and game/VsSetupState.c both view it as the
 * s32 "wizard record global" (see that file's own extern comment), while
 * MaybeExitVsSetupState views it as its own "VS-Setup state's own private
 * blob pointer" (only the pointer word confirmed used there). MWCC
 * refuses a block-scope extern that redeclares a visible file-scope one
 * with a different type (a hard error, not a warning), so this fusion
 * keeps NEITHER declaration at file scope here - each function declares
 * its own function-local extern with its own real type (same fix class
 * as this project's DebugMarkerEventUtils.c fusion). */
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
extern u8 g_stateAssetTable[0xD0]; /* .data, see game/PicwickState.c's own extern comment */

/* Real per-VS-setup-wizard UI resource table (.rodata, confirmed size
 * 0x170 via symbols.txt). Same shared-table convention as the sibling
 * `kFadeColorBlackOpaqueScorecard`/`kFadeColorBlackTransparentScorecard` tables used identically by
 * game/LevelState.c/game/ScorecardStateInit.c's own SetScreenFadeOverlayThresholds callers
 * (a per-state ScreenFadeOverlay color/threshold quad) - here the rect/
 * threshold quad lives at +0xC..+0x28 instead of its own top-level
 * symbol, and 3 further +0x2C/+0x9C/+0x10C sub-tables feed the 3
 * fn_80063B10 text-panel calls below. */
extern u8 lbl_8014A740[0x170];

/* Real {u16 x, y}[0x59] on-screen slot-position grid, immediately
 * following lbl_8016CF90 in .data - same shared table already declared
 * this way in game/MaybeDrawVsSetupWizard.c (see that file's own
 * comment for the full 3-table layout evidence). */
extern struct {
    u16 x, y;
} lbl_8016CFEC[0x59];

extern s32 g_renderSlotHandleTable[640]; /* shared render-slot table, see e.g. game/ActorEventHandlerCluster_800295B8.c */
extern u8 lbl_8029A810[0x1420]; /* shared message/UI GX-state blob, see memory kero_message_channel_params */

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/
 * auto_09_8029C8A0_sdata2.s */
extern f32 lbl_8029E3C8; /* 640.0 */
extern f32 lbl_8029E3F4; /* 128.0 */
extern f32 lbl_8029E494; /* 1.0 */
extern f32 lbl_8029E49C; /* 1.25 */
extern f32 lbl_8029E4A4; /* 255.0 */
extern f32 lbl_8029E4A8; /* 0.2 */
extern f32 lbl_8029E4AC; /* 0.0 */
extern f32 lbl_8029E4C8; /* -0.2 */
extern f32 lbl_8029E4CC; /* 3.1415927 (pi) */
extern f32 lbl_8029E4D0; /* 0.1 */
extern f32 lbl_8029E4D4; /* 0.5 */
extern f32 lbl_8029E4D8; /* -1.4 */
extern f32 lbl_8029E4DC; /* 0.00078125 */
extern f32 lbl_8029E4E0; /* 0.015625 */

/**
 * @note Address: 0x80081414
 * @note Size: 0xF8
 * @note Match: 60/62 words (96.77%)
 *
 * Refreshes the GET READY screen's current cursor-highlight widget
 * position within a VS setup wizard record (see
 * game/MaybeUpdateVsSetupWizard.c's own struct-layout notes - `wizard`
 * is the same shared per-wizard record, field +0x38 the sub-state byte).
 * Only sub-states 1 and 2 (the 2 GET READY list layouts) compute a new
 * highlight rect at +0x1BA8/+0x1BAC/+0x1BB8/+0x1BBC (x/w/y/h); any other
 * state value is a no-op. State 2's row/column split (`% 5`, `/ 5`) is a
 * real compiler-generated signed-divide-by-5 idiom, not hand-written
 * shift/mask.
 *
 * Instruction-for-instruction identical to retail (62/62). Residual: 2
 * words referencing the u8->f32 conversion's MWCC-synthesized magic
 * double (lbl_8029E458) - not expressible as a source-level literal,
 * same accepted class as game/FloatSplitUtil.c's own comment.
 */
void UpdateVsWizardCursorWidgetPos(void *wizard) {
    s32 state = M2C_FIELD(wizard, u8 *, 0x38);

    switch (state) {
    case 1:
        M2C_FIELD(wizard, f32 *, 0x1BA8) = (f32) (M2C_FIELD(wizard, u8 *, 0x39) * 0x3D + 0x14A);
        M2C_FIELD(wizard, f32 *, 0x1BAC) = lbl_8029E4A0;
        M2C_FIELD(wizard, f32 *, 0x1BB8) = lbl_8029E490;
        M2C_FIELD(wizard, f32 *, 0x1BBC) = lbl_8029E4A0;
        return;
    case 2:
        M2C_FIELD(wizard, f32 *, 0x1BA8) = (f32) ((M2C_FIELD(wizard, u8 *, 0x3A) % 5) * 0x69 + 0x82);
        M2C_FIELD(wizard, f32 *, 0x1BAC) = lbl_8029E4A0;
        M2C_FIELD(wizard, f32 *, 0x1BB8) = (f32) ((M2C_FIELD(wizard, u8 *, 0x3A) / 5) * 0x28 + 0xFA);
        M2C_FIELD(wizard, f32 *, 0x1BBC) = lbl_8029E4A0;
        return;
    }
}

/**
 * @note Address: 0x8008150C
 * @note Size: 0xE8
 * @note Match: 95.69% (fuzzy)
 *
 * GAME_STATE_VS_SETUP (13)'s real exit handler - see game/GameStates.c's
 * own dispatch table.
 *
 * For each of g_levelTransitionParams' own 4 stride-0x24 per-player
 * records (real absolute offsets 6/0x2a/0x4e/0x72, i.e. base+6+i*0x24),
 * unconditionally copies that player's own +1..+5 sub-fields into
 * g_currentSaveSlot's own real "recently used key cache" (+6/+7/+8, see
 * include/game/SaveSlotState.h) and the first 5 bytes of its real
 * "per-category Shop item-collection counters" (+0x19..+0x1d of the
 * +0x19..+0x22 block) - since these destination fields are never
 * re-based per iteration, only the LAST (4th) player's copy actually
 * survives in the save slot; real intent (why iterate all 4 just to
 * keep the last) not independently confirmed from this function alone.
 *
 * NonMatching, 12/59 real word diffs remaining (down from an original
 * 60/88 - see git history for the full investigation). An earlier pass's
 * doc comment here had the primary residual completely backwards: retail
 * does NOT fully unroll this function - ground-truth disasm shows a real
 * `li r0,0x2; mtctr r0; ...; bdnz` 2-iteration counted loop, with each
 * iteration body covering 2 of the 4 player copies (a `player` pointer
 * that starts at `g_levelTransitionParams+4` and advances by 0x48 =
 * 2*0x24 per iteration). Rewriting the source as a genuine `for (i=0;
 * i<2; i++)` loop with 2 unrolled per-iteration copies (matching that
 * exact shape) closed the loop-vs-unroll structural mismatch outright
 * (61/88 -> 12/59) - this project's usual "MWCC auto-unrolls a real
 * source loop" class, not the opposite direction as previously claimed.
 *
 * The remaining 12/59 gap is a genuine register-tiebreak, permuter-
 * confirmed: retail keeps the per-iteration "+1" field value in r4 and
 * the hoisted `zero` constant in r3, this compile has them swapped
 * (r3/r4 reversed) despite identical instruction order/count/values,
 * plus a 1-instruction `mtctr` scheduling-position difference. Tried by
 * hand: declaration-order permutations of `player`/`slot`/`zero`/`i`
 * (one ordering closed a separate `g_currentSaveSlot`-load-position gap,
 * 14->12 diffs; found via permuter, re-verified TRUE against the real
 * project build - see git history), a named `zero` local (no effect
 * either way vs the bare literal), and a named temp for the "+1" value
 * (no effect). Then ran decomp-permuter for real: ~77,000 iterations
 * total across 2 rounds (43,116 from the original 61/88 base, reseeded
 * from the 12/59 improvement it found, then 33,686 more) with
 * `-j 18 --best-only --stop-on-zero` - plateaued firmly at the same
 * score with zero further improvement in the 2nd round. Genuinely
 * appears unreachable from this exact C shape without a more invasive
 * structural lever (e.g. the shared-pointer-helper-function trick that
 * has closed wholesale register swaps elsewhere in this project).
 *
 * Then: ClearPadSlotFlags(1), MaybeReleaseObjectPoolNodes(g_actorManager,
 * state+0x1ce4), MaybeResetActorManager(g_actorManager), GameHeapFree(state),
 * state = NULL - the identical teardown sequence game/MaybeExitGashaponState.c
 * already established (this state's own object-pool-chain offset is
 * +0x1ce4 here vs Gashapon's +0x400 - a real, much larger state blob).
 */
void MaybeExitVsSetupState(void) {
    /* Real cross-TU type mismatch (see this file's own top comment on
     * lbl_8029C100): this function's own retail TU views the global as
     * a pointer, not the s32 the rest of this cluster uses - kept
     * function-local rather than mismatching the file-scope type. */
    extern void *lbl_8029C100; /* the VS-Setup state's own private blob pointer, size 0x8 per symbols.txt (only the pointer word confirmed used here) - sibling of game/MaybeExitGashaponState.c's own lbl_8029C0E0 */
    u8 *slot;
    u8 *player = (u8 *) &g_levelTransitionParams + 4;
    u8 zero;
    s32 i;

    zero = 0;
    for (i = 0; i < 2; i++) {
        slot = (u8 *) g_currentSaveSlot;
        slot[0x19] = player[0x3];
        slot[0x1a] = player[0x4];
        slot[0x1b] = player[0x5];
        slot[0x1c] = player[0x6];
        slot[0x1d] = player[0x7];
        slot[6] = player[0x2] + 1;
        slot[7] = zero;
        slot[8] = zero;

        slot[0x19] = player[0x27];
        slot[0x1a] = player[0x28];
        slot[0x1b] = player[0x29];
        slot[0x1c] = player[0x2a];
        slot[0x1d] = player[0x2b];
        slot[6] = player[0x26] + 1;
        slot[7] = zero;
        slot[8] = zero;

        player += 0x48;
    }

    ClearPadSlotFlags(1);
    MaybeReleaseObjectPoolNodes(g_actorManager, (u8 *) lbl_8029C100 + 0x1ce4);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C100);
    lbl_8029C100 = NULL;
}

/* Still-unclaimed sibling function living in the same auto blob as this
 * one - real confirmed 5-arg signature and 3 real call sites (each
 * copying one of lbl_8014A740's 3 sub-tables into one of this wizard's
 * own 0x300-byte text-panel buffers) only, out of this function's own
 * scope. Return value is a single confirmed byte (stored to the
 * wizard's own +0x81/+0x82/+0x83), real meaning not determined. */

/**
 * @note Address: 0x800815F4
 * @note Size: 0x754
 * @note Match: 90.12% (fuzzy)
 *
 * Real init for GAME_STATE_VS_SETUP (state 13, "VS SETTINGS") - allocates
 * the 0x9170-byte wizard record read/written throughout
 * MaybeUpdateVsSetupWizard/MaybeDrawVsSetupWizard (game/
 * MaybeUpdateVsSetupWizard.c) and stores it into the shared global
 * `lbl_8029C100` those functions receive as their own `a`/`w`. Confirmed
 * by this function being the ONLY real write site to `lbl_8029C100`
 * found via a whole-.text scan, and by every wizard-record field this
 * function initializes (+0x30 state byte, +0xB1C/+0xB20 exclusion
 * bitmasks, +0xB24 generic widget array) matching offsets that function's
 * own switch/bit-test code already reads.
 *
 * Same struct convention as that sibling file: the true wizard-record
 * type is deliberately not modeled here either (see that file's own
 * comment for why) - every field access below is a raw confirmed byte
 * offset via M2C_FIELD, not yet promoted to named struct fields.
 *
 * Real logic, in order:
 * 1) GameHeapAlloc(0x9170), stored into lbl_8029C100, zeroed, plus a
 *    separate zero of g_levelTransitionParams (0xAC bytes).
 * 2) Common state-transition housekeeping shared with several other
 *    Init*State functions (MaybeResetActorManager, ResetFontAtlases,
 *    SetDvdReadMode(1), fn_800AD458(g_actorManager, g_stateAssetTable+0x14,
 *    0, 0)) plus one call to fn_80142330 building a rotation matrix
 *    (-0.2, pi, 0.0) into a local Mtx44 that's never read afterward -
 *    confirmed dead output via disasm (r3 is not read again before the
 *    next call clobbers it), kept anyway since it's genuinely what
 *    retail's own compiled code does; a real 16-byte-aligned local is
 *    what forces retail's own dynamic-stack-realignment prologue
 *    (`clrlwi`/`subfic`/`stwux`) here, same established convention as
 *    game/LevelState.c's own aligned `colorStart`/`colorEnd` locals (see that
 *    file's own comment for the fuller evidence trail).
 * 3) InitObjectPoolNodes(g_actorManager, wizard+0x1CE4, 4).
 * 4) If g_renderSlotHandleTable[0] (a real render-slot handle) is non-NULL, looks
 *    up that slot's own +0x14 icon id against a SEPARATE 8-byte-stride
 *    table reached via g_actorManager's own +0x4C field (structurally
 *    similar to, but a different table from, the lbl_8029A810+0x1168
 *    chain seen in game/ActorEventHandlerCluster_80026630.c's own
 *    OpOrChainElementFieldAlt), then calls GetMessageTexCacheSlot and
 *    configures the returned message-tex slot's alpha/flags fields for
 *    this screen's fade-in.
 * 5) Sets the wizard's own +0x30 state byte to 1 (ENTRY/ruleset-picker,
 *    matching MaybeUpdateVsSetupWizard's own documented state 1) and
 *    +0xB1C to a base of 0xF (4 always-available characters) OR'd with
 *    14 more bits gated on individual g_currentSaveSlot Bottle-Cap-
 *    unlock bits (+0x32/+0x33/+0x34, see include/game/SaveSlotState.h's
 *    own "+0x32 is a 50-bit Bottle Cap unlock bitmask" finding) - 18
 *    bits total, matching that file's own documented "18 = the real
 *    character count" for this same +0xB1C mask. The exact bit->
 *    character mapping isn't resolved here (out of this pass's scope);
 *    retail genuinely repeats one if-block per bit rather than looping
 *    a table, so that shape is preserved as-is rather than refactored.
 * 6) Same shape for +0xB20 (base 0xF OR'd with 7 more two-bit-OR'd
 *    conditions - 11 bits total, matching that same file's "11 = the
 *    real frog count").
 * 7) 3 calls to fn_80063B10 copying lbl_8014A740's own +0x2C/+0x9C/
 *    +0x10C sub-tables into 3 0x300-byte text-panel buffers at the
 *    wizard's own +0x84/+0x384/+0x684, each storing its own return byte
 *    at +0x81/+0x82/+0x83.
 * 8) Resets the actor manager's own viewport (g_actorManager+0xC, same
 *    confirmed field as game/ScorecardStateInit.c's own "viewport"
 *    finding) via SetVec3(viewport, 0.0, 0.5, -1.4) then a 9-float
 *    identity-shaped basis write (+0xC..+0x2C). Retail preloads all 10
 *    distinct .sdata2 float constants referenced anywhere in the rest
 *    of the function (this identity write, the following +0x984..
 *    +0xB10 literal block, and the widget-init loop's own fixed
 *    fields) into 10 separate registers right after this call and
 *    reuses them throughout - same established pattern as
 *    game/MaybeUpdateVsSetupWizard.c's own documented "hoist repeated
 *    .sdata2 constants into locals" fix.
 * 9) A long straight-line block of literal float writes across the
 *    wizard's own +0x984..+0xB10 range initializing a small number of
 *    fixed on-screen highlight quads (current/target/rate/threshold-
 *    shaped, same layout as UpdateVsArenaSetupState.h's own
 *    VsArenaWidget, but this is a different top-level struct so not
 *    modeled as that same type) - transcribed in retail's own exact
 *    store order/values, including 2 genuine same-address double-writes
 *    (+0x984/+0x988 each get an initial value immediately superseded by
 *    a second store later in the same block).
 * 10) A do/while loop over all 0x59 entries of the shared lbl_8016CFEC
 *     {x,y} position grid, converting each u16 pair to floats and
 *     writing a 0x30-byte generic widget record (3 stacked current/
 *     target/rate/threshold-shaped quads) at the wizard's own
 *     +0xB24 + i*0x30.
 * 11) ConfigurePadRepeatState(1, 0xF, 8, 4), SetSyncDvdRead(), then the same shared
 *     screen-fade overlay setup (SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType on
 *     g_screenFadeOverlay) already established by game/LevelState.c/game/
 *     ScorecardStateInit.c's own identical call shape - here fed from
 *     lbl_8014A740's own +0xC..+0x28 rect/threshold quad instead of a
 *     dedicated top-level symbol.
 * 12) Clears g_fadeState's own fade timer, and - only when the
 *     previous game state wasn't 0xC (GAME_STATE_SLIDESHOW) - cycles
 *     the ambient sound channel through SetAmbientSoundChannel/
 *     MaybeUpdateAmbientSoundChannel, matching the same
 *     "already-confirmed caller" relationship game/
 *     AmbientSoundChannel.c's own top comment documents.
 * 13) g_frameTimeNeedsReset = 1.
 *
 * NonMatching, ~90% match (objdiff-cli, `diff -1
 * build/GKREB2/obj/auto_01_800810F0_text.o` against this compiled object -
 * not yet claimed in splits.txt/report.json). Prologue, every call
 * argument/signature, both bit-test masks, the message-tex-cache slot
 * setup, and the widget-init loop are all TRUE/byte-exact; the real
 * frame size (0x90) and register set (r28-r31 only, no float saves)
 * match exactly. The remaining gap is entirely inside the +0xC..+0x2C
 * viewport-basis write and the following +0x984..+0xB10 literal block:
 * retail INTERLEAVES each constant's load with its own immediate store
 * (load-store, load-store, ...), while this compile schedules all 10
 * distinct .sdata2 constant loads as one batch before any of the
 * stores - same values, same store targets, same store ORDER, just a
 * load/store interleaving-vs-batching tie-break plus the resulting
 * register-number differences. Tried: matching retail's exact first-
 * load order via local declaration/assignment order (helped, 86%->90%);
 * not yet tried: splitting the 10-local preload into several smaller
 * per-group scopes to discourage MWCC from batching all 10 loads
 * together, or a permuter run scoped to just this block.
 */
void MaybeInitVsSetupState(void) {
    /* Real cross-TU type mismatch (see this file's own top comment on
     * lbl_8029C100): this function's own retail TU views the global as
     * s32, the same "wizard record global" game/VsSetupState.c uses -
     * kept function-local rather than mismatching MaybeExitVsSetupState's
     * own void * view in the same fused file. */
    extern s32 lbl_8029C100; /* the wizard record global, see game/VsSetupState.c's own extern comment */
    u8 *table = lbl_8014A740;
    void *saveSlot = g_currentSaveSlot;
    ActorManager *actorManager = g_actorManager;
    u8 *w;
    Mtx44 unusedMtx __attribute__((aligned(16)));
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));
    u8 *grid;
    u8 *rec;
    s32 i;
    u8 saveFlags32;
    u8 saveFlags33;
    f32 c494, c4AC, c3C8, c4D4, c4A8, c49C, c4DC, c4A4, c3F4, c4E0;

    w = GameHeapAlloc(0x9170);
    lbl_8029C100 = (s32) w;
    memset(w, 0, 0x9170);
    memset(&g_levelTransitionParams, 0, 0xAC);

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable + 0x14, 0, 0);
    fn_80142330(unusedMtx, lbl_8029E4C8, lbl_8029E4CC, lbl_8029E4AC);
    InitObjectPoolNodes(actorManager, w + 0x1CE4, 4);

    if ((u32) g_renderSlotHandleTable[0] != 0) {
        void *slot = (void *) g_renderSlotHandleTable[0];
        s32 iconId = *(u16 *) ((u8 *) slot + 0x14);
        u8 *renderTable = (u8 *) actorManager->shapeTable;
        s32 elemOff = iconId * 8 + 8;
        void *elem = *(void **) (elemOff + renderTable);
        s32 texIndex = *(u16 *) ((u8 *) elem + 0x2E);
        u8 *msgSlot = GetMessageTexCacheSlot(*(void **) (lbl_8029A810 + 0x1168), texIndex);
        u8 alpha;

        *(f32 *) (msgSlot + 0x14) = lbl_8029E4D0;
        alpha = (u8) ((lbl_8029E494 - *(f32 *) (msgSlot + 0x14)) * lbl_8029E4A4);
        *(u8 *) (msgSlot + 3) = alpha;
        *(u8 *) (msgSlot + 0xF) = alpha;
        *(u16 *) (msgSlot + 0x1C) = (u16) (*(u16 *) (msgSlot + 0x1C) | 0x10);
        *(u8 *) ((u8 *) *(void **) (msgSlot + 0x20) + 4) = 3;
    }

    M2C_FIELD(w, u8 *, 0x30) = 1;
    M2C_FIELD(w, s32 *, 0xB1C) = 0xF;
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x08) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x10;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x10) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x20;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x20) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x40;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x10) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x80;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x20) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x100;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x40) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x80) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x400;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x01) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x800;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x02) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x1000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x04) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x2000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x08) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x4000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x40) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x8000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x80) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x10000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        M2C_FIELD(w, s32 *, 0xB1C) |= 0x20000;
    }

    M2C_FIELD(w, s32 *, 0xB20) = 0xF;
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x10) || (saveFlags32 & 0x20)) {
        M2C_FIELD(w, s32 *, 0xB20) |= 0x10;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x10) || (saveFlags33 & 0x20)) {
        M2C_FIELD(w, s32 *, 0xB20) |= 0x20;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x40) || (saveFlags33 & 0x80)) {
        M2C_FIELD(w, s32 *, 0xB20) |= 0x40;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x01) || (saveFlags33 & 0x02)) {
        M2C_FIELD(w, s32 *, 0xB20) |= 0x80;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x04) || (saveFlags33 & 0x08)) {
        M2C_FIELD(w, s32 *, 0xB20) |= 0x100;
    }
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x40) || (saveFlags32 & 0x80)) {
        M2C_FIELD(w, s32 *, 0xB20) |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        M2C_FIELD(w, s32 *, 0xB20) |= 0x400;
    }

    M2C_FIELD(w, u8 *, 0x81) = fn_80063B10(w + 0x84, table + 0x2C, 0x80, 0x14B, 0x1A);
    M2C_FIELD(w, u8 *, 0x82) = fn_80063B10(w + 0x384, table + 0x9C, 0x80, 0x14B, 0x1A);
    M2C_FIELD(w, u8 *, 0x83) = fn_80063B10(w + 0x684, table + 0x10C, 0x80, 0x15F, 0x1A);

    {
        void *viewport = actorManager->primaryWidget;

        *(u8 *) ((u8 *) viewport + 0x2F0) = 0;

        SetVec3(viewport, lbl_8029E4AC, lbl_8029E4D4, lbl_8029E4D8);
        /* These 4 constants are ALSO referenced earlier (fn_80142330's
         * angle3 arg, this same call's arg1/arg2, and the message-tex
         * alpha calc above) - a plain re-copy here lets MWCC's CSE
         * treat every use as one value that must survive across all the
         * intervening calls, forcing extra non-volatile float saves
         * retail's own prologue doesn't have (confirmed via disasm: real
         * frame stays 0x90, no f30/f31 spill). The double-negation is a
         * value-preserving perturbation that blocks that merge, matching
         * this project's established "semantically-empty perturbation"
         * technique for forcing a genuinely separate reload. */
        c494 = -(-lbl_8029E494);
        c4AC = -(-lbl_8029E4AC);
        c3C8 = lbl_8029E3C8;
        c4D4 = -(-lbl_8029E4D4);
        c4A8 = lbl_8029E4A8;
        c49C = lbl_8029E49C;
        c4DC = lbl_8029E4DC;
        c4A4 = -(-lbl_8029E4A4);
        c3F4 = lbl_8029E3F4;
        c4E0 = lbl_8029E4E0;
        *(f32 *) ((u8 *) viewport + 0xC) = c494;
        *(f32 *) ((u8 *) viewport + 0x10) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x14) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x18) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x1C) = c494;
        *(f32 *) ((u8 *) viewport + 0x20) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x24) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x28) = c4AC;
        *(f32 *) ((u8 *) viewport + 0x2C) = c494;
    }

    M2C_FIELD(w, f32 *, 0x988) = c3C8;
    M2C_FIELD(w, f32 *, 0x984) = c3C8;
    M2C_FIELD(w, f32 *, 0x98C) = c4AC;
    M2C_FIELD(w, f32 *, 0x990) = c4D4;
    M2C_FIELD(w, f32 *, 0x998) = c3C8;
    M2C_FIELD(w, f32 *, 0x994) = c3C8;
    M2C_FIELD(w, f32 *, 0x99C) = c4AC;
    M2C_FIELD(w, f32 *, 0x9A0) = c4D4;
    M2C_FIELD(w, f32 *, 0x9A8) = c3C8;
    M2C_FIELD(w, f32 *, 0x9A4) = c3C8;
    M2C_FIELD(w, f32 *, 0x9AC) = c4AC;
    M2C_FIELD(w, f32 *, 0x9B0) = c4D4;
    M2C_FIELD(w, f32 *, 0x9B8) = c3C8;
    M2C_FIELD(w, f32 *, 0x9B4) = c3C8;
    M2C_FIELD(w, f32 *, 0x9BC) = c4AC;
    M2C_FIELD(w, f32 *, 0x9C0) = c4D4;
    M2C_FIELD(w, f32 *, 0x9C8) = c3C8;
    M2C_FIELD(w, f32 *, 0x9C4) = c3C8;
    M2C_FIELD(w, f32 *, 0x9CC) = c4AC;
    M2C_FIELD(w, f32 *, 0x9D0) = c4D4;
    M2C_FIELD(w, f32 *, 0x9D8) = c3C8;
    M2C_FIELD(w, f32 *, 0x9D4) = c3C8;
    M2C_FIELD(w, f32 *, 0x9DC) = c4AC;
    M2C_FIELD(w, f32 *, 0x9E0) = c4D4;
    M2C_FIELD(w, f32 *, 0x9E8) = c3C8;
    M2C_FIELD(w, f32 *, 0x9E4) = c3C8;
    M2C_FIELD(w, f32 *, 0x9EC) = c4AC;
    M2C_FIELD(w, f32 *, 0x9F0) = c4D4;
    M2C_FIELD(w, f32 *, 0x9F8) = c3C8;
    M2C_FIELD(w, f32 *, 0x9F4) = c3C8;
    M2C_FIELD(w, f32 *, 0x9FC) = c4AC;
    M2C_FIELD(w, f32 *, 0xA00) = c4D4;
    M2C_FIELD(w, f32 *, 0x988) = c4AC;
    M2C_FIELD(w, f32 *, 0x98C) = c4A8;
    M2C_FIELD(w, f32 *, 0xA08) = c49C;
    M2C_FIELD(w, f32 *, 0xA04) = c49C;
    M2C_FIELD(w, f32 *, 0xA0C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA10) = c4DC;
    M2C_FIELD(w, f32 *, 0xA18) = c4A4;
    M2C_FIELD(w, f32 *, 0xA14) = c4A4;
    M2C_FIELD(w, f32 *, 0xA1C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA20) = c494;
    M2C_FIELD(w, f32 *, 0xA28) = c494;
    M2C_FIELD(w, f32 *, 0xA24) = c494;
    M2C_FIELD(w, f32 *, 0xA2C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA30) = c4DC;
    M2C_FIELD(w, f32 *, 0xA38) = c4AC;
    M2C_FIELD(w, f32 *, 0xA34) = c4AC;
    M2C_FIELD(w, f32 *, 0xA3C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA40) = c494;
    M2C_FIELD(w, f32 *, 0xA48) = c49C;
    M2C_FIELD(w, f32 *, 0xA44) = c49C;
    M2C_FIELD(w, f32 *, 0xA4C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA50) = c4DC;
    M2C_FIELD(w, f32 *, 0xA88) = c4A4;
    M2C_FIELD(w, f32 *, 0xA84) = c4A4;
    M2C_FIELD(w, f32 *, 0xA8C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA90) = c494;
    M2C_FIELD(w, f32 *, 0xA58) = c494;
    M2C_FIELD(w, f32 *, 0xA54) = c494;
    M2C_FIELD(w, f32 *, 0xA5C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA60) = c4DC;
    M2C_FIELD(w, f32 *, 0xA98) = c3F4;
    M2C_FIELD(w, f32 *, 0xA94) = c3F4;
    M2C_FIELD(w, f32 *, 0xA9C) = c4AC;
    M2C_FIELD(w, f32 *, 0xAA0) = c494;
    M2C_FIELD(w, f32 *, 0xA68) = c494;
    M2C_FIELD(w, f32 *, 0xA64) = c494;
    M2C_FIELD(w, f32 *, 0xA6C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA70) = c4DC;
    M2C_FIELD(w, f32 *, 0xAA8) = c3F4;
    M2C_FIELD(w, f32 *, 0xAA4) = c3F4;
    M2C_FIELD(w, f32 *, 0xAAC) = c4AC;
    M2C_FIELD(w, f32 *, 0xAB0) = c494;
    M2C_FIELD(w, f32 *, 0xA78) = c494;
    M2C_FIELD(w, f32 *, 0xA74) = c494;
    M2C_FIELD(w, f32 *, 0xA7C) = c4AC;
    M2C_FIELD(w, f32 *, 0xA80) = c4DC;
    M2C_FIELD(w, f32 *, 0xAB8) = c3F4;
    M2C_FIELD(w, f32 *, 0xAB4) = c3F4;
    M2C_FIELD(w, f32 *, 0xABC) = c4AC;
    M2C_FIELD(w, f32 *, 0xAC0) = c494;
    M2C_FIELD(w, f32 *, 0xAC8) = c49C;
    M2C_FIELD(w, f32 *, 0xAC4) = c49C;
    M2C_FIELD(w, f32 *, 0xACC) = c4AC;
    M2C_FIELD(w, f32 *, 0xAD0) = c4DC;
    M2C_FIELD(w, f32 *, 0xAD8) = c494;
    M2C_FIELD(w, f32 *, 0xAD4) = c494;
    M2C_FIELD(w, f32 *, 0xADC) = c4AC;
    M2C_FIELD(w, f32 *, 0xAE0) = c4DC;
    M2C_FIELD(w, f32 *, 0xAE8) = c494;
    M2C_FIELD(w, f32 *, 0xAE4) = c494;
    M2C_FIELD(w, f32 *, 0xAEC) = c4AC;
    M2C_FIELD(w, f32 *, 0xAF0) = c4DC;
    M2C_FIELD(w, f32 *, 0xAF8) = c494;
    M2C_FIELD(w, f32 *, 0xAF4) = c494;
    M2C_FIELD(w, f32 *, 0xAFC) = c4AC;
    M2C_FIELD(w, f32 *, 0xB00) = c4DC;
    M2C_FIELD(w, f32 *, 0xB08) = c494;
    M2C_FIELD(w, f32 *, 0xB04) = c494;
    M2C_FIELD(w, f32 *, 0xB0C) = c4AC;
    M2C_FIELD(w, f32 *, 0xB10) = c4DC;

    grid = (u8 *) lbl_8016CFEC;
    rec = w + 0xB24;
    for (i = 0; i < 0x59; i++) {
        f32 gx = (f32) *(u16 *) (grid + 0);

        *(f32 *) (rec + 0x4) = gx;
        *(f32 *) (rec + 0x0) = gx;
        *(f32 *) (rec + 0x8) = c4AC;
        *(f32 *) (rec + 0xC) = c494;
        {
            f32 gy = (f32) *(u16 *) (grid + 2);

            grid += 4;
            *(f32 *) (rec + 0x14) = gy;
            *(f32 *) (rec + 0x10) = gy;
        }
        *(f32 *) (rec + 0x18) = c4AC;
        *(f32 *) (rec + 0x1C) = c494;
        *(f32 *) (rec + 0x24) = c4AC;
        *(f32 *) (rec + 0x20) = c4AC;
        *(f32 *) (rec + 0x28) = c4AC;
        *(f32 *) (rec + 0x2C) = c4E0;

        rec += 0x30;
    }

    ConfigurePadRepeatState(1, 0xF, 8, 4);
    SetSyncDvdRead();

    colorStart[0] = *(s32 *) (table + 0xC);
    colorStart[1] = *(s32 *) (table + 0x10);
    colorStart[2] = *(s32 *) (table + 0x14);
    colorStart[3] = *(s32 *) (table + 0x18);
    colorEnd[0] = *(s32 *) (table + 0x1C);
    colorEnd[1] = *(s32 *) (table + 0x20);
    colorEnd[2] = *(s32 *) (table + 0x24);
    colorEnd[3] = *(s32 *) (table + 0x28);

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
                colorEnd[2], colorEnd[1], colorEnd[0],
                *(void **) (table + 0x18), lbl_8029E494, lbl_8029E4D4);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    if (g_prevGameStateIndex != 0xC) {
        SetAmbientSoundChannel(0, 0);
        MaybeUpdateAmbientSoundChannel();
        SetAmbientSoundChannel(0, 3);
    }

    g_frameTimeNeedsReset = 1;
}
