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

/* Real generic per-player-slot {x,y} on-screen position grid (17 STOCKED
 * item slots + 5 picked-item review slots), same object game/
 * MaybeInitVsArenaState.c already declares this way. */
extern struct {
    s16 x, y;
} lbl_80250300[22];

/* Real TexturedRect UV-crop tables, all 3 real separate .data objects
 * immediately following lbl_802502B0/lbl_80250300 in memory (dtk's own
 * relocation-based symbol boundaries - see game/sweep_data/
 * sweep_data_8024B138.c's own raw byte definitions). lbl_802509C8 is the
 * same object game/VsArenaStateCluster.c already declares this way. */
extern TexturedRect lbl_80250358[0x39];
extern TexturedRect lbl_802506E8[0x2E];
extern TexturedRect lbl_802509C8[0x3B];

/* Real per-character-select-row 6-column-id table, same shared UI-layout
 * resource region as lbl_80250300/lbl_80250358/lbl_802506E8/lbl_802509C8
 * above (game/VsArenaStateCluster.c's own char/frog default-pick lookup
 * tables occupy this object's earlier +0x00/+0x14 bytes) - not
 * independently named/sized beyond this one confirmed sub-field. */
extern u8 lbl_802502B0[0x50];

/* still-unclaimed sibling in the same auto blob, real confirmed 4-arg call site only, out of this function's own scope */

/* Real per-render-slot texture-cache icon lookup (10 call sites in this
 * function, each preceding a MaybeEnableBlendingB/BindTextTexture/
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
 * @note Match: 66.19% (fuzzy)
 *
 * Draws the GET READY item-shop screen for one player of
 * UpdateVsArenaSetupState's own VsArenaSetupState wizard (states 6-9,
 * one call per active player's turn) - `state` is the same
 * VsArenaSetupState already confirmed in game/UpdateVsArenaSetupState.c/
 * include/game/UpdateVsArenaSetupState.h, `playerIndex` selects which of
 * the 4 joined players' turn this is. Every per-player field access
 * below (readySubState/stockedCursor/pickedCursor/characterCursor/
 * frogCursor/doneMenuCursor/pickedCount/pickedItems/tabGlow[4+playerIndex]) is a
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
 *    supplying 6 per-row column-slot ids into `lbl_802509C8`).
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
 * 7) If `state->menuInputLocked` (menu-input-locked flag) is set, forwards to
 *    fn_800C4910 (still-unclaimed sibling, real 4-arg call site only).
 *
 * NonMatching, 427/765 instruction mismatches. The repeated "icon
 * lookup" (10 call sites, one per MaybeEnableBlendingB/BindTextTexture/
 * MaybeSetTevPresetA sequence) is extracted into a `static` helper
 * (`GetRenderSlotIcon`, array-indexed as `((struct{s32 a,b;}*)table)
 * [slot+1].a` instead of raw byte-pointer arithmetic) that MWCC inlines
 * back in - this specific indexing style is required to reproduce
 * retail's exact addressing mode at every site; raw pointer arithmetic
 * here compiles to a different, wrong addressing mode. Tried and
 * REJECTED: caching `lbl_802502B0`'s base address into a local pointer
 * once at function entry (retail's disasm does cache it, but only for
 * a handful of call sites, not globally) - applying it uniformly
 * regressed mismatches.
 *
 * All quad-rect lookups past `lbl_802502B0`'s own 0x50-byte bound are
 * now expressed as real array indices into the actual neighboring .data
 * objects (`lbl_80250300`/`lbl_80250358`/`lbl_802506E8`/`lbl_802509C8` -
 * dtk's own real relocation-based symbol boundaries, not artificial
 * splits) instead of raw `lbl_802502B0 + N` byte-pointer casts - this
 * closed 31 instruction mismatches and shrank the byte-length gap
 * (2688 vs retail's 2708, was 2724) without any caching. Remaining gap
 * is dominated by the pre-existing color-computation scheduling
 * tie-break documented below, plus a handful of remaining
 * `g_renderSlotHandleTable` base-pointer caching choices that don't fit
 * a single uniform rule.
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
    MaybeEnableBlendingB();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802506E8[playerIndex + 0x1D], 1, panelColor, 0x9D, 0x21);

    renderSlot = (void *) g_renderSlotHandleTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    MaybeEnableBlendingB();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802509C8[1], 1, panelColor, 0x207, 0x26);
    DrawColoredQuadOffset(&lbl_802509C8[4], 1, panelColor, 0xC7, 0x1F);
    DrawColoredQuadOffset(&lbl_802509C8[5], 1, panelColor, 0xE7, 0x56);
    DrawColoredQuad(&lbl_802509C8[6], 1, panelColor);
    DrawColoredQuadAtCorners(&lbl_802509C8[7], 1, panelColor,
                              (s32) (-100.0f * state->widgets[12].current) + 0x81, (s32) (-28.0f * state->widgets[12].current) + 0x90,
                              (s32) (100.0f * state->widgets[12].current) + 0x81, (s32) (28.0f * state->widgets[12].current) + 0x90);
    DrawColoredQuadAtCorners(&lbl_802509C8[state->characterCursor[playerIndex] + 8], 1, panelColor,
                              (s32) (56.0f * state->widgets[12].current) + 0x81, (s32) (-15.0f * state->widgets[12].current) + 0x90,
                              (s32) (88.0f * state->widgets[12].current) + 0x81, (s32) (17.0f * state->widgets[12].current) + 0x90);

    if ((*(u8 *) ((u8 *) state + 0x100)) < 0xFF) {
        DrawColoredQuadOffset(&lbl_802509C8[0xB], 1, leftColor, 0x21D, 0xAD);
    }
    if ((*(u8 *) ((u8 *) state + 0x100)) < 0xFF) {
        renderSlot = (void *) g_renderSlotHandleTable[6];
        icon = GetRenderSlotIcon(renderSlot);
        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_802509C8[0x25], 1, leftColor, 0x1D, 0xAD);

        renderSlot = (void *) g_renderSlotHandleTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = state->stockedItemCounts[i];

            if (itemId != 0) {
                DrawColoredQuadOffset(&lbl_802509C8[itemId + 0xC], 1, leftColor,
                                      lbl_80250300[i].x + 0x3C, lbl_80250300[i].y + 0x14);
            }
        }

        renderSlot = (void *) g_renderSlotHandleTable[7];
        icon = GetRenderSlotIcon(renderSlot);
        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);

        for (i = 0; i < 0x11; i++) {
            if (state->stockedItemCounts[i] != 0) {
                s32 idx = i + playerIndex * 0x11;

                DrawColoredQuadOffset(&lbl_802509C8[0x26], 1, leftColor,
                                      (s32) state->widgets[idx + 0x15].current, (s32) state->widgets[idx + 0x6D].current);
            }
        }

        for (i = state->pickedCount[playerIndex]; i < 5; i++) {
            s32 idx = playerIndex * 5 + i;
            VsArenaWidget *wx = &state->widgets[idx + 0x59];
            VsArenaWidget *wy = &state->widgets[idx + 0xB1];

            if ((wx->current != wx->target) || (wy->current != wy->target)) {
                DrawColoredQuadOffset(&lbl_802509C8[0x26 + state->pickedItems[playerIndex][i]], 1, leftColor,
                                      (s32) wx->current, (s32) wy->current);
            }
        }
    }

    if ((*(u8 *) ((u8 *) state + 0x100)) != 0) {
        u8 *columnIds = &lbl_802502B0[0x3C];
        s32 y = 0xB0;

        renderSlot = (void *) g_renderSlotHandleTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);

        for (i = 0; i < 3; i++) {
            s32 y2 = y + 0x50;

            DrawColoredQuadOffset(&lbl_802509C8[0x17], 1, rightColor, 0x1C, y);
            DrawColoredQuadAtCorners(&lbl_802509C8[0x18], 1, rightColor, 0xFC, y, 0x124, y2);
            DrawColoredQuadOffset(&lbl_802509C8[0x19], 1, rightColor, 0x124, y);
            DrawColoredQuadAtCorners(&lbl_802509C8[0x18], 1, rightColor, 0x1B4, y, 0x1D4, y2);
            DrawColoredQuadOffset(&lbl_802509C8[0x1A], 1, rightColor, 0x1D4, y);
            DrawColoredQuadOffset(&lbl_802509C8[i + 8], 1, rightColor, 0x27, y + 0x17);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[0] + 0x1B], 1, rightColor, 0x54, y + 0x11);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[1] + 0x1B], 1, rightColor, 0x54, y + 0x27);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[2] + 0x1B], 1, rightColor, 0x108, y + 0x11);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[3] + 0x1B], 1, rightColor, 0x108, y + 0x27);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[4] + 0x1B], 1, rightColor, 0x1BC, y + 0x11);
            DrawColoredQuadOffset(&lbl_802509C8[columnIds[5] + 0x1B], 1, rightColor, 0x1BC, y + 0x27);

            y += 0x50;
            columnIds += 6;
        }
    }

    renderSlot = (void *) g_renderSlotHandleTable[7];
    icon = GetRenderSlotIcon(renderSlot);
    MaybeEnableBlendingB();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);

    for (i = 0; i < state->pickedCount[playerIndex]; i++) {
        s32 idx = playerIndex * 5 + i;

        DrawColoredQuadOffset(&lbl_802509C8[0x26 + state->pickedItems[playerIndex][i]], 1, panelColor,
                              (s32) state->widgets[idx + 0x59].current, (s32) state->widgets[idx + 0xB1].current);
    }

    renderSlot = (void *) g_renderSlotHandleTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    MaybeEnableBlendingB();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802509C8[0x16], 1, panelColor,
                          (s32) state->widgets[playerIndex + 13].current, (s32) state->widgets[playerIndex + 17].current);

    {
        void *charSlot = (void *) g_renderSlotHandleTable[state->characterCursor[playerIndex] / 9 * 4 + 9];

        renderSlot = charSlot;
        icon = GetRenderSlotIcon(renderSlot);
        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
        MaybeSetTevPresetA(1);
        DrawColoredQuadAtCorners(&lbl_80250358[0x12 + state->characterCursor[playerIndex]], 1, panelColor, 0x23, 0x13, 0x93, 0x83);
    }

    renderSlot = (void *) g_renderSlotHandleTable[0xB];
    icon = GetRenderSlotIcon(renderSlot);
    MaybeEnableBlendingB();
    BindTextTexture(*(u16 *) ((u8 *) icon + 0x2E));
    MaybeSetTevPresetA(1);
    DrawColoredQuadAtCorners(&lbl_80250358[0x26 + state->frogCursor[playerIndex]], 1, panelColor, 0x8A, 0x57, 0xB6, 0x83);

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

    if (state->menuInputLocked != 0) {
        s32 sp8 = (s32) panelColor;

        fn_800C4910(state, 1, &sp8, *(u8 *) ((u8 *) &state->tabGlow[4 + playerIndex] + 4));
    }
}
