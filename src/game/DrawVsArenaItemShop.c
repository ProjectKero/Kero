#include <dolphin/types.h>
#include "game/UpdateVsArenaSetupState.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/Message.h"
#include "game/SetTevPresetA.h"
#include "game/fn_800C4910.h"
#include "game/LanguageStringTables.h"
#include "game/DrawVsArenaItemShop.h"
#include "game/ActorManager.h"

extern s32 g_renderSlotHandleTable[640]; /* shared render-slot table, see e.g. game/ActorEventHandlerCluster_800295B8.c */
extern StockedItemEntry *g_activeStockedItemTable;    /* language-selected STOCKED item name+desc table pointer, see game/ShopStateUpdate.c/game/DrawAttractModeThrowMarkerBoard.c's own extern comment */

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/auto_09_8029C8A0_sdata2.s */
extern const f32 lbl_8029EEB0; /* 1.0 */
extern const f32 lbl_8029EF18; /* 255.0 */

/* Real per-player-slot generic 8-byte {value,pad[4]} table immediately
 * following lbl_802502B0 (same shared UI-layout resource region already
 * established in game/UpdateVsArenaSetupState.c - the widget-position
 * grid at lbl_802502B0+0x50 confirmed there is the SAME table this
 * function reaches via `grid`/var_r17 below), reached here at further
 * +0x438/+0x718/+0x968/+0x1C8/+0x308 byte offsets for this GET READY
 * panel's own quad rects - not independently named/sized, kept as raw
 * offsets off the same base per that file's own established convention. */
extern u8 lbl_802502B0[0x50];

/* still-unclaimed sibling in the same auto blob, real confirmed 4-arg call site only, out of this function's own scope */

/* Real per-render-slot texture-cache icon lookup (10 call sites in this
 * function, each preceding a Thunk_800A52D8/BindTextTexture/
 * MaybeSetTevPresetA sequence). Written with real array-indexed access
 * (not raw byte-pointer arithmetic) so MWCC folds `slot+1`'s constant
 * `+1` into the load's own displacement instead of pre-adding it into
 * the index register - CONFIRMED via elfutil.py diff --full to match
 * retail's real addressing mode (`slwi`+`add` then a fixed `lwz #8`)
 * at every site once inlined; a raw-pointer-arithmetic version of this
 * same expression compiles to a computed-index `lwzx` instead. */
static void *GetRenderSlotIcon(void *renderSlot) {
    struct { s32 a, b; } *table = g_actorManager->shapeTable;
    u16 slot = *(u16 *) ((u8 *) renderSlot + 0x14);
    return (void *) table[slot + 1].a;
}

/**
 * @note Address: 0x800C3E7C
 * @note Size: 0xA94
 * @note Match: 65.22%
 *
 * Draws the GET READY item-shop screen for one player of
 * UpdateVsArenaSetupState's own VsArenaSetupState wizard (states 6-9,
 * one call per active player's turn) - `state` is the same
 * VsArenaSetupState already confirmed in game/UpdateVsArenaSetupState.c/
 * include/game/UpdateVsArenaSetupState.h, `playerIndex` selects which of
 * the 4 joined players' turn this is. Every per-player field access
 * below (readySubState/stockedCursor/pickedCursor/characterCursor/
 * frogCursor/unk74/pickedCount/pickedItems/tabGlow[4+playerIndex]) is a
 * real confirmed VsArenaSetupState field indexed by playerIndex,
 * matching ground-truth disasm's own `state + playerIndex` pointer-shift
 * addressing (a shift-then-fixed-displacement idiom that lands on the
 * SAME byte as `state->field[playerIndex]` for every one of these
 * per-player-stride-1 arrays).
 *
 * Real logic, in order:
 * 1) Builds a fade-blended ARGB-ish color (`panelColor`) from
 *    tabGlow[4+playerIndex].value (0-1 fade fraction) and unkFC (a 2nd
 *    generic flash timer), then draws the item-name text panel + its
 *    background quad using MessageTexCacheSlot-style icon lookups
 *    through g_actorManager+0x4C/g_renderSlotHandleTable (same chain already
 *    established in game/MaybeInitVsSetupState.c).
 * 2) 4 more static background quads/corner-quads for the panel frame,
 *    2 of which use `state->widgets[12].current`-scaled corner offsets (a shared
 *    "panel scale" field also read directly, not otherwise modeled
 *    here) and one keyed off `state->characterCursor[playerIndex]+8`.
 * 3) If `(*(u8 *) ((u8 *) state + 0x100)) < 0xFF` (not yet documented elsewhere - a real
 *    byte field currently inside VsArenaSetupState's own +0x100..+0x11C
 *    padding range, confirmed used here but not named/promoted in that
 *    struct in this pass): draws the "STOCKED" item catalog grid (17
 *    slots, `stockedItemCounts[i] != 0` gates each), the current
 *    player's own 5-slot picked-item review row (only while animating -
 *    `widgets[player*5+slot+0x59].current != .target` OR the +0xB1
 *    sibling widget hasn't settled either), and the panel's own item-
 *    count/highlight background quads.
 * 4) If `(*(u8 *) ((u8 *) state + 0x100)) != 0`: a 3-iteration loop drawing the ENTRY/
 *    ASSIGN-PLAYERS-style controller-port highlight row background
 *    quads (`+0x27`/`+0x54`/`+0x108`/`+0x1BC` column x-positions per
 *    row, `lbl_8016CFEC`-independent local table `&lbl_802502B0[0x3C]`
 *    supplying 6 per-row column-slot ids).
 * 5) Draws the current player's own picked-item review row again
 *    (unconditionally this time, gated only by `pickedCount[playerIndex]`)
 *    and 2 more per-player summary panels (character portrait frame at
 *    `characterCursor[playerIndex]`, frog portrait frame at
 *    `frogCursor[playerIndex]`), each preceded by the same
 *    icon-lookup+BindTextTexture+MaybeSetTevPresetA sequence.
 * 6) If `(*(u8 *) ((u8 *) state + 0x100)) < 0xFF`: a 2-case switch on
 *    `readySubState[playerIndex]` forwards a "STOCKED"/picked-item name
 *    tooltip event (MaybeForwardSimpleEvent1) using the item id under
 *    the cursor (case 0: `stockedCursor[playerIndex]`; case 1: the
 *    OTHER active player's own `pickedItems[..][pickedCursor[
 *    playerIndex]]` - exact cross-player indexing not fully resolved
 *    here) looked up in the shared `g_activeStockedItemTable` name/desc table.
 * 7) If `state->unk56` (menu-input-locked flag) is set, forwards to
 *    fn_800C4910 (still-unclaimed sibling, real 4-arg call site only).
 *
 * NonMatching - was ~61.6% (objdiff-cli against build/GKREB2/obj/
 * auto_01_800C2E80_text.o). Every call signature/struct field/constant
 * is disasm-confirmed, including 2 real m2c misattribution bugs fixed
 * here: Thunk_800A52D8 is a CONFIRMED 0-arg function (include/
 * game/SetTevPresetA.h) - m2c's own 7/2-arg guesses at different call
 * sites were both wrong, extra live registers misread as arguments, same
 * bug class already documented in game/MaybeDrawVsSetupWizard.c; and
 * MaybeForwardSimpleEvent1's real confirmed signature (include/game/
 * ForwardSimpleEvent1.h) is 7 args, not the 9 m2c printed at either call
 * site. The `panelColor`/`leftColor`/`rightColor` fade-blend formulas
 * were also fixed from an initial bare-255.0f/1.0f-literal guess to the
 * real named `lbl_8029EF18`/`lbl_8029EEB0` .sdata2 constants (per this
 * project's "always extern const, never a bare literal" pooled-constant
 * rule) - closed a real relocation mismatch, not just a style nit.
 * UPDATED 2026-09-10 (elfutil.py diff --full byte-level pass): the
 * repeated "icon lookup" expression (`*(void**)(iconTable + slotIndex*8
 * + 8)`, 10 call sites, one per Thunk_800A52D8/BindTextTexture/
 * MaybeSetTevPresetA sequence) was compiling to a computed-index
 * `lwzx` load at every site where retail uses a scaled-index `add` plus
 * a fixed `+8` load displacement. Extracted into a `static` helper
 * (`GetRenderSlotIcon`, array-indexed as `((struct{s32 a,b;}*)table)
 * [slot+1].a` instead of raw byte-pointer arithmetic) that MWCC inlines
 * back in and which reliably produces retail's exact addressing mode at
 * every one of the 10 sites - 498->464 real mismatches (raw_bytes_match
 * confirmed), a genuine structural fix, not a register tie-break. Tried
 * and REJECTED: caching `lbl_802502B0`'s base address into a local
 * pointer once at function entry (retail's disasm does cache it into a
 * persistent register, but only for a handful of call sites, not
 * globally) - applying it uniformly shrank the compiled size well below
 * retail's real 2708 bytes and regressed mismatches 464->500; reverted.
 * Remaining gap (2724 vs retail's 2708, 16 bytes over) is dominated by
 * the pre-existing color-computation scheduling tie-break documented
 * below, plus a handful of remaining `lbl_802502B0`/`g_renderSlotHandleTable`
 * base-pointer caching choices that don't fit a single uniform rule -
 * not fully chased this pass.
 *
 * Real gap NOT yet root-caused: retail computes all 3 colors as one
 * tight block right after the prologue (confirmed via disasm - r19/r30
 * are both live before the very first function call), matching this
 * source's own declaration order, but this compile's scheduler still
 * interleaves the `lbl_8029EEB0`/`lbl_8029EF18` loads in the opposite
 * order retail uses for the FIRST couple of instructions - a pure
 * instruction-scheduling tie-break within an otherwise-correct 3-value
 * preload, not tried against the permuter yet (this session's own
 * permuter attempt hit an unrelated environment gap - decomp-permuter's
 * `preprocess()` shells out to a bare `cpp` binary not present on
 * PATH in this worktree, independent of the project's own decompctx.py-
 * based fix for the same step).
 */
void DrawVsArenaItemShop(VsArenaSetupState *state, s32 playerIndex) {
    f32 tabValue = state->tabGlow[4 + playerIndex].value;
    u32 panelColor = (u8) (s32) (lbl_8029EF18 * tabValue) | 0xFFFFFF00;
    u32 leftColor, rightColor;
    void *renderSlot;
    void *icon;
    s32 i;

    tabValue = state->tabGlow[4 + playerIndex].value;
    leftColor = (u8) (s32) (lbl_8029EF18 * (tabValue * (lbl_8029EEB0 - state->unkFC))) | 0xFFFFFF00;
    rightColor = (u8) (s32) (lbl_8029EF18 * (tabValue * state->unkFC)) | 0xFFFFFF00;

    renderSlot = (void *) g_renderSlotHandleTable[4];
    icon = GetRenderSlotIcon(renderSlot);
    Thunk_800A52D8();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x438 + (playerIndex + 0x1D) * 0x10), 1, panelColor, 0x9D, 0x21);

    renderSlot = (void *) g_renderSlotHandleTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    Thunk_800A52D8();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0x10), 1, panelColor, 0x207, 0x26);
    DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0x40), 1, panelColor, 0xC7, 0x1F);
    DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0x50), 1, panelColor, 0xE7, 0x56);
    DrawColoredQuad((TexturedRect *) (lbl_802502B0 + 0x718 + 0x60), 1, panelColor);
    DrawColoredQuadAtCorners((TexturedRect *) (lbl_802502B0 + 0x718 + 0x70), 1, panelColor,
                              (s32) (-100.0f * state->widgets[12].current) + 0x81, (s32) (-28.0f * state->widgets[12].current) + 0x90,
                              (s32) (100.0f * state->widgets[12].current) + 0x81, (s32) (28.0f * state->widgets[12].current) + 0x90);
    DrawColoredQuadAtCorners((TexturedRect *) (lbl_802502B0 + 0x718 + (state->characterCursor[playerIndex] + 8) * 0x10), 1, panelColor,
                              (s32) (56.0f * state->widgets[12].current) + 0x81, (s32) (-15.0f * state->widgets[12].current) + 0x90,
                              (s32) (88.0f * state->widgets[12].current) + 0x81, (s32) (17.0f * state->widgets[12].current) + 0x90);

    if ((*(u8 *) ((u8 *) state + 0x100)) < 0xFF) {
        DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0xB0), 1, leftColor, 0x21D, 0xAD);
    }
    if ((*(u8 *) ((u8 *) state + 0x100)) < 0xFF) {
        s16 *grid;

        renderSlot = (void *) g_renderSlotHandleTable[6];
        icon = GetRenderSlotIcon(renderSlot);
        Thunk_800A52D8();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);
        DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x968), 1, leftColor, 0x1D, 0xAD);

        renderSlot = (void *) g_renderSlotHandleTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        Thunk_800A52D8();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);

        grid = (s16 *) (lbl_802502B0 + 0x50);
        for (i = 0; i < 0x11; i++) {
            u8 itemId = state->stockedItemCounts[i];

            if (itemId != 0) {
                DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (itemId + 0xC) * 0x10), 1, leftColor,
                                      grid[i * 2] + 0x3C, grid[i * 2 + 1] + 0x14);
            }
        }

        renderSlot = (void *) g_renderSlotHandleTable[7];
        icon = GetRenderSlotIcon(renderSlot);
        Thunk_800A52D8();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);

        for (i = 0; i < 0x11; i++) {
            if (state->stockedItemCounts[i] != 0) {
                s32 idx = i + playerIndex * 0x11;

                DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x978), 1, leftColor,
                                      (s32) state->widgets[idx + 0x15].current, (s32) state->widgets[idx + 0x6D].current);
            }
        }

        for (i = state->pickedCount[playerIndex]; i < 5; i++) {
            s32 idx = playerIndex * 5 + i;
            VsArenaWidget *wx = &state->widgets[idx + 0x59];
            VsArenaWidget *wy = &state->widgets[idx + 0xB1];

            if ((wx->current != wx->target) || (wy->current != wy->target)) {
                DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x978 + state->pickedItems[playerIndex][i] * 0x10), 1, leftColor,
                                      (s32) wx->current, (s32) wy->current);
            }
        }
    }

    if ((*(u8 *) ((u8 *) state + 0x100)) != 0) {
        u8 *columnIds = &lbl_802502B0[0x3C];
        s32 y = 0xB0;

        renderSlot = (void *) g_renderSlotHandleTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        Thunk_800A52D8();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);

        for (i = 0; i < 3; i++) {
            s32 y2 = y + 0x50;

            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0x170), 1, rightColor, 0x1C, y);
            DrawColoredQuadAtCorners((TexturedRect *) (lbl_802502B0 + 0x718 + 0x180), 1, rightColor, 0xFC, y, 0x124, y2);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0x190), 1, rightColor, 0x124, y);
            DrawColoredQuadAtCorners((TexturedRect *) (lbl_802502B0 + 0x718 + 0x180), 1, rightColor, 0x1B4, y, 0x1D4, y2);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0x1A0), 1, rightColor, 0x1D4, y);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (i + 8) * 0x10), 1, rightColor, 0x27, y + 0x17);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (columnIds[0] + 0x1B) * 0x10), 1, rightColor, 0x54, y + 0x11);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (columnIds[1] + 0x1B) * 0x10), 1, rightColor, 0x54, y + 0x27);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (columnIds[2] + 0x1B) * 0x10), 1, rightColor, 0x108, y + 0x11);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (columnIds[3] + 0x1B) * 0x10), 1, rightColor, 0x108, y + 0x27);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (columnIds[4] + 0x1B) * 0x10), 1, rightColor, 0x1BC, y + 0x11);
            DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + (columnIds[5] + 0x1B) * 0x10), 1, rightColor, 0x1BC, y + 0x27);

            y += 0x50;
            columnIds += 6;
        }
    }

    renderSlot = (void *) g_renderSlotHandleTable[7];
    icon = GetRenderSlotIcon(renderSlot);
    Thunk_800A52D8();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);

    for (i = 0; i < state->pickedCount[playerIndex]; i++) {
        s32 idx = playerIndex * 5 + i;

        DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x978 + state->pickedItems[playerIndex][i] * 0x10), 1, panelColor,
                              (s32) state->widgets[idx + 0x59].current, (s32) state->widgets[idx + 0xB1].current);
    }

    renderSlot = (void *) g_renderSlotHandleTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    Thunk_800A52D8();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadOffset((TexturedRect *) (lbl_802502B0 + 0x718 + 0x160), 1, panelColor,
                          (s32) state->widgets[playerIndex + 13].current, (s32) state->widgets[playerIndex + 17].current);

    {
        void *charSlot = (void *) g_renderSlotHandleTable[state->characterCursor[playerIndex] / 9 * 4 + 9];

        renderSlot = charSlot;
        icon = GetRenderSlotIcon(renderSlot);
        Thunk_800A52D8();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);
        DrawColoredQuadAtCorners((TexturedRect *) (lbl_802502B0 + 0x1C8 + state->characterCursor[playerIndex] * 0x10), 1, panelColor, 0x23, 0x13, 0x93, 0x83);
    }

    renderSlot = (void *) g_renderSlotHandleTable[0xB];
    icon = GetRenderSlotIcon(renderSlot);
    Thunk_800A52D8();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadAtCorners((TexturedRect *) (lbl_802502B0 + 0x308 + state->frogCursor[playerIndex] * 0x10), 1, panelColor, 0x8A, 0x57, 0xB6, 0x83);

    if ((*(u8 *) ((u8 *) state + 0x100)) < 0xFF) {
        SetFontAtlas(0);
        switch (state->readySubState[playerIndex]) {
        case 0: {
            u8 stockedId = state->stockedCursor[playerIndex];

            if (state->stockedItemCounts[stockedId] != 0) {
                MaybeForwardSimpleEvent1(0x41, 0x17F, 0x12, 0x14, 0,
                                          (void *) g_activeStockedItemTable[stockedId].desc,
                                          (u8) (s32) (lbl_8029EF18 * (state->tabGlow[4 + playerIndex].value * (lbl_8029EEB0 - state->unkFC))) | 0x7D0000 | 0xFC00);
            }
            break;
        }
        case 1: {
            u8 pickedId = state->pickedItems[playerIndex][state->pickedCursor[playerIndex]];

            MaybeForwardSimpleEvent1(0x41, 0x17F, 0x12, 0x14, 0,
                                      (void *) g_activeStockedItemTable[pickedId].desc,
                                      (u8) (s32) (lbl_8029EF18 * (state->tabGlow[4 + playerIndex].value * (lbl_8029EEB0 - state->unkFC))) | 0x7D0000 | 0xFC00);
            break;
        }
        }
    }

    if (state->unk56 != 0) {
        s32 sp8 = (s32) panelColor;

        fn_800C4910(state, 1, &sp8, *(u8 *) ((u8 *) &state->tabGlow[4 + playerIndex] + 4));
    }
}
