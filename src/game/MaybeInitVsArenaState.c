#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "game/GameSystem.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/fn_800AD458.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/fn_80141044.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/game.h"

extern void *g_currentSaveSlot;
extern VsArenaSetupState *lbl_8029C198; /* VsArenaSetupState's own real backing storage global - this function's only write site */
extern u8 g_stateAssetTable[0xD0];  /* .data, see game/PicwickState.c's own extern comment */
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"

extern s32 kFadeColorBlackOpaqueVsArena[4]; /* .rodata fade-threshold color quad for this screen, same shape as game/LevelState.c's kFadeColorBlackOpaqueScorecard/kFadeColorBlackTransparentScorecard pair */
extern s32 kFadeColorBlackTransparentVsArena[4]; /* .rodata fade-threshold color quad, see kFadeColorBlackOpaqueVsArena */

/* Real {stocked[17]{x,y}; picked[5]{x,y};} on-screen slot-position grid
 * for THIS wizard's own GET READY screen (a separate table from the
 * MaybeUpdateVsSetupWizard cluster's own lbl_8016CFEC/lbl_802502B0+0x50 -
 * confirmed real size 0x58 = 22 {s16 x, y} pairs = 17 STOCKED items +
 * 5 picked-item review slots, matching DrawVsArenaItemShop's own widget-index
 * math (+0x15/+0x6D for the 17 stocked slots, +0x59/+0xB1 for the 5
 * picked slots) exactly. */
extern struct {
    s16 x, y;
} lbl_80250300[22];

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/auto_09_8029C8A0_sdata2.s */
extern const f32 lbl_8029EED0; /* 20.0 */
extern const f32 lbl_8029EF58; /* 15.0 */
extern const f32 lbl_8029EEE8; /* 30.0 */
extern const f32 lbl_8029EF20; /* 10.0 */

/**
 * @note Address: 0x800C4E48
 * @note Size: 0xBE4
 * @note Match: 61.06%
 *
 * Real init for GAME_STATE_VS_ARENA (state 20) - allocates the
 * 0xD6C-byte VsArenaSetupState record (GameHeapAlloc(0xD6C), matching
 * that struct's own confirmed size: 0x11C + 0xC5 widgets * 0x10) and
 * stores it into `lbl_8029C198`, the global UpdateVsArenaSetupState/
 * MaybeUpdateVsArenaState/MaybeExitVsArenaState/DrawVsArenaItemShop all
 * operate on (confirmed by this being the only real write site to that
 * global across the whole auto blob).
 *
 * Real logic, in order:
 * 1) Alloc + zero, then seed 6 randomized idle-animation timers
 *    (unk98/unk9C, unkA0[4]) via fn_80141044() (confirmed real 0-arg
 *    f32 RNG).
 * 2) availableCharacterMask (0xB4): base 0xF (4 always-available
 *    characters) OR'd with 15 more g_currentSaveSlot Bottle-Cap-unlock
 *    bit tests (+0x32/+0x33/+0x34/+0x7C) - 20 bits total, matching this
 *    struct's own documented "20 characters" for this mask. `+0x7C` is
 *    the real `unlockMask` s32 field (include/game/SaveSlotState.h) -
 *    CORRECTED: was read as `u8`/`lbz` here (3 sites, also feeding
 *    availableFrogMask below), retail's disasm shows a real `lwz` word
 *    load at all 3 sites; fixed to `*(s32 *)`, now byte-identical at
 *    every one of those load instructions. One more condition (`+0x7C &
 *    0x20`) than the sibling wizard's own +0xB1C mask in
 *    game/MaybeInitVsSetupState.c, consistent with this being a
 *    genuinely different, independently-implemented character roster
 *    check.
 * 3) availableFrogMask (0xB8): base 0xF OR'd with 9 more two-bit-OR'd
 *    conditions (including 2 more `+0x7C` bit tests than the sibling
 *    wizard's own +0xB20) - matching this struct's own documented "15
 *    real frog list" (memory kero_frog_roster).
 * 4) FadeUpPicwickOverlay(state+0x104, 1.0f) - a real byte/float pair inside
 *    this struct's own +0x100..+0x11C padding range (same still-
 *    unnamed region game/DrawVsArenaItemShop.c's own +0x100 byte read touches;
 *    not promoted to a named field in this pass either).
 * 5) Bulk-initializes all 0xC5 VsArenaWidget entries to the "already
 *    settled" default (current=target=1.0, rate=0.0, threshold=0.00001)
 *    - MWCC's own `-O4` optimizer already unrolls a plain `for (i=0;
 *    i<0xC5;i++)` loop over this exactly the way retail's disasm shows
 *    (a 16-wide unrolled `mtctr 0xc`/`bdnz` main loop plus a separate
 *    5-entry `mtctr`/`bdnz` remainder tail) with no special source
 *    shape needed - CONFIRMED via elfutil.py diff --full, this whole
 *    64-store unrolled block is now raw-byte-identical to retail. The
 *    real per-field store order inside each unrolled group is `target`
 *    then `current` (not declaration order) - retail's disasm stores
 *    the higher-offset field first at every site in this file that
 *    touches a VsArenaWidget pair.
 * 6) Sets 2 fixed highlight widgets (`widgets[unk66]`/`widgets[unk66+
 *    4]`, where unk66 is this struct's own confirmed "number of joined
 *    players" field) to 1.2 - the ASSIGN PLAYERS cursor-highlight scale
 *    for whichever row is currently selected. CORRECTED: the 2nd
 *    widget's index is `unk66+4`, not `unk66+68` - confirmed via raw
 *    retail disasm address arithmetic (the literal store displacement
 *    off the `state+unk66*0x10` base is 0x160/0x15c, i.e. widget slot 4
 *    relative to `unk66`, not slot 68). The old `+68` index pointed at
 *    a real, unrelated widget inside the per-player STOCKED-item grid
 *    range (item 8 below) - a genuine logic bug, not a cosmetic offset.
 * 7) Seeds the 4 ENTRY-row controller-slot highlight widgets (indices
 *    13-16 for x, 17-20 for y) to a shared starting position
 *    (`lbl_80250300[0].x+0x1A`, `.y+0x12`).
 * 8) For each of the 4 player slots: seeds that player's own 17 STOCKED-
 *    item grid widgets (`widgets[player*17+item+0x15]`/`+0x6D`) and 5
 *    picked-item review widgets (`widgets[player*5+slot+0x59]`/`+0xB1`)
 *    from `lbl_80250300`'s own stocked/picked position tables -
 *    confirmed the SAME widget-index formulas game/DrawVsArenaItemShop.c reads
 *    at draw time.
 * 9) Common state-transition housekeeping shared with other Init*State
 *    functions (MaybeResetActorManager, ResetFontAtlases,
 *    SetDvdReadMode(1), fn_800AD458(g_actorManager, g_stateAssetTable+0xCC,
 *    0, 0), SetSyncDvdRead()) plus the same shared screen-fade overlay
 *    setup (SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType on g_screenFadeOverlay) already established
 *    by game/LevelState.c/game/ScorecardStateInit.c/game/
 *    MaybeInitVsSetupState.c's own identical call shape, here fed from
 *    2 dedicated 4-word .rodata tables (kFadeColorBlackOpaqueVsArena/kFadeColorBlackTransparentVsArena)
 *    instead of one shared table's sub-offsets.
 * 10) Clears g_fadeState's own fade timer and calls
 *     ConfigurePadRepeatState(0x1F, 0xF, 8, 4) - a wider slot mask (0x1F, 5 bits)
 *     than the sibling wizard's own ConfigurePadRepeatState(1, ...) call, consistent
 *     with this screen supporting more simultaneous input sources.
 *
 * NonMatching - was ~59.6% (objdiff-cli against build/GKREB2/obj/
 * auto_01_800C2E80_text.o). Every field offset, call signature, and
 * constant was cross-checked against ground-truth disasm and this
 * project's own already-confirmed VsArenaSetupState struct (include/
 * game/UpdateVsArenaSetupState.h). UPDATED 2026-09-10 (elfutil.py
 * diff --full byte-level pass, compiled size 3020 vs retail's real
 * 3044, both unchanged by this pass): found and fixed 3 more real bugs
 * beyond the earlier prologue/register-caching fixes - (1) all 3 reads
 * of `saveSlot+0x7C` (the real `unlockMask` s32 field) were `u8`/`lbz`
 * instead of `s32`/`lwz`, now byte-identical at every one of those
 * loads; (2) every VsArenaWidget pair-store in this function needed
 * `target` written before `current` (not source declaration order) to
 * match retail's real store order - fixed throughout (bulk 197-entry
 * loop, the 2 highlight widgets, the 4 ENTRY-row widgets); (3) the 2nd
 * highlight widget's real index is `unk66+4`, not `unk66+68` (a genuine
 * logic bug - `+68` pointed at an unrelated widget inside the per-
 * player STOCKED-item grid range), confirmed via raw address arithmetic
 * against retail's disasm. Also CONFIRMED the bulk widget-init loop's
 * "16-wide unrolled mtctr/bdnz + 5-entry remainder tail" shape (item 5
 * above) was a stale claim - MWCC's `-O4` already produces that exact
 * shape from the plain `for (i=0;i<0xC5;i++)` loop with no rewrite
 * needed; that whole 64-store block is now raw-byte-identical to
 * retail. Remaining gap is a register-allocation residual: retail's
 * prologue saves r24-r31 (`stmw r24,-0x20`) - one more callee-saved GPR
 * than this compile's r25-r31 (`stmw r25,-0x1c`) - which shifts every
 * later stack slot/branch-target offset through the rest of the
 * function; not yet root-caused which extra value retail keeps live in
 * that 8th register, a scoped follow-up for a future pass.
 */
void MaybeInitVsArenaState(void) {
    ActorManager *actorManager = g_actorManager;
    void *saveSlot = g_currentSaveSlot;
    VsArenaSetupState *state;
    s32 saveFlags32;
    s32 saveFlags33;
    s32 saveFlags7C;
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));
    s32 player;
    s32 item;
    s32 i;

    state = GameHeapAlloc(0xD6C);
    lbl_8029C198 = state;
    memset(state, 0, 0xD6C);

    state->unk98 = lbl_8029EED0 * fn_80141044() + lbl_8029EF58;
    state->unk9C = lbl_8029EED0 * fn_80141044() + lbl_8029EF58;
    state->unkA0[0] = lbl_8029EEE8 * fn_80141044() + lbl_8029EF20;
    state->unkA0[1] = lbl_8029EEE8 * fn_80141044() + lbl_8029EF20;
    state->unkA0[2] = lbl_8029EEE8 * fn_80141044() + lbl_8029EF20;
    state->unkA0[3] = lbl_8029EEE8 * fn_80141044() + lbl_8029EF20;

    state->availableCharacterMask = 0xF;
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x08) {
        state->availableCharacterMask |= 0x10;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x10) {
        state->availableCharacterMask |= 0x20;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x20) {
        state->availableCharacterMask |= 0x40;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x10) {
        state->availableCharacterMask |= 0x80;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x20) {
        state->availableCharacterMask |= 0x100;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x40) {
        state->availableCharacterMask |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x80) {
        state->availableCharacterMask |= 0x400;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x01) {
        state->availableCharacterMask |= 0x800;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x02) {
        state->availableCharacterMask |= 0x1000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x04) {
        state->availableCharacterMask |= 0x2000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x33) & 0x08) {
        state->availableCharacterMask |= 0x4000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x40) {
        state->availableCharacterMask |= 0x8000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x32) & 0x80) {
        state->availableCharacterMask |= 0x10000;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        state->availableCharacterMask |= 0x20000;
    }
    if (*(s32 *) ((u8 *) saveSlot + 0x7C) & 0x20) {
        state->availableCharacterMask |= 0x40000;
    }

    state->availableFrogMask = 0xF;
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x10) || (saveFlags32 & 0x20)) {
        state->availableFrogMask |= 0x10;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x10) || (saveFlags33 & 0x20)) {
        state->availableFrogMask |= 0x20;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x40) || (saveFlags33 & 0x80)) {
        state->availableFrogMask |= 0x40;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x01) || (saveFlags33 & 0x02)) {
        state->availableFrogMask |= 0x80;
    }
    saveFlags33 = *(u8 *) ((u8 *) saveSlot + 0x33);
    if ((saveFlags33 & 0x04) || (saveFlags33 & 0x08)) {
        state->availableFrogMask |= 0x100;
    }
    saveFlags32 = *(u8 *) ((u8 *) saveSlot + 0x32);
    if ((saveFlags32 & 0x40) || (saveFlags32 & 0x80)) {
        state->availableFrogMask |= 0x200;
    }
    if (*(u8 *) ((u8 *) saveSlot + 0x34) & 0x01) {
        state->availableFrogMask |= 0x400;
    }
    saveFlags7C = *(s32 *) ((u8 *) saveSlot + 0x7C);
    if (saveFlags7C & 0x10) {
        state->availableFrogMask |= 0x1000;
    }
    saveFlags7C = *(s32 *) ((u8 *) saveSlot + 0x7C);
    if (saveFlags7C & 0x20) {
        state->availableFrogMask |= 0x2000;
    }

    FadeUpPicwickOverlay((u8 *) state + 0x104, 1.0f);

    for (i = 0; i < 0xC5; i++) {
        state->widgets[i].target = 1.0f;
        state->widgets[i].current = 1.0f;
        state->widgets[i].rate = 0.0f;
        state->widgets[i].threshold = 0.00001f;
    }

    state->widgets[state->unk66].target = 1.2f;
    state->widgets[state->unk66].current = 1.2f;
    state->widgets[state->unk66 + 4].target = 1.2f;
    state->widgets[state->unk66 + 4].current = 1.2f;

    for (i = 0; i < 4; i++) {
        f32 x = (f32) (lbl_80250300[0].x + 0x1A);
        f32 y = (f32) (lbl_80250300[0].y + 0x12);

        state->widgets[13 + i].target = x;
        state->widgets[13 + i].current = x;
        state->widgets[17 + i].target = y;
        state->widgets[17 + i].current = y;
    }

    for (player = 0; player < 4; player++) {
        s32 stockedBase = player * 0x11;
        s32 pickedBase = player * 5;

        for (item = 0; item < 0x11; item++) {
            f32 x = (f32) lbl_80250300[item].x;
            f32 y = (f32) lbl_80250300[item].y;

            state->widgets[stockedBase + item + 0x15].current = x;
            state->widgets[stockedBase + item + 0x15].target = x;
            state->widgets[stockedBase + item + 0x6D].current = y;
            state->widgets[stockedBase + item + 0x6D].target = y;
        }
        for (item = 0; item < 5; item++) {
            f32 x = (f32) lbl_80250300[0x11 + item].x;
            f32 y = (f32) lbl_80250300[0x11 + item].y;

            state->widgets[pickedBase + item + 0x59].current = x;
            state->widgets[pickedBase + item + 0x59].target = x;
            state->widgets[pickedBase + item + 0xB1].current = y;
            state->widgets[pickedBase + item + 0xB1].target = y;
        }
    }

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable + 0xCC, 0, 0);
    SetSyncDvdRead();

    colorStart[0] = kFadeColorBlackOpaqueVsArena[0];
    colorStart[1] = kFadeColorBlackOpaqueVsArena[1];
    colorStart[2] = kFadeColorBlackOpaqueVsArena[2];
    colorStart[3] = kFadeColorBlackOpaqueVsArena[3];
    colorEnd[0] = kFadeColorBlackTransparentVsArena[0];
    colorEnd[1] = kFadeColorBlackTransparentVsArena[1];
    colorEnd[2] = kFadeColorBlackTransparentVsArena[2];
    colorEnd[3] = kFadeColorBlackTransparentVsArena[3];

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
                kFadeColorBlackTransparentVsArena[2], kFadeColorBlackTransparentVsArena[1], kFadeColorBlackTransparentVsArena[0], kFadeColorBlackTransparentVsArena, 1.0f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    ConfigurePadRepeatState(0x1F, 0xF, 8, 4);
}
