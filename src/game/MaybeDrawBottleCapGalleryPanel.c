#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/Message.h"
#include "game/SetTevPresetA.h"
#include "game/fn_80140A30.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/LanguageStringTables.h"
#include "game/ActorManager.h"

extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array */
extern void *g_currentSaveSlot;

/* The Bottle Cap gallery screen's own private 0x7C0-byte (0x7C-entry)
 * TexturedRect layout table - confirmed size via symbols.txt, confirmed
 * private to this screen (no reference anywhere outside MaybeUpdateBottleCapGallery.c/
 * MaybeDrawBottleCapGalleryPanel.c). Indices used here are exact byte-offset/0x10 (all real
 * byte immediates in the disasm are multiples of sizeof(TexturedRect)). */
extern TexturedRect lbl_8016DA20[0x7C];

/* Pointer to the currently-selected-language Bottle Cap gallery table
 * (one of g_bottleCapTableEnglish/Spanish/French/German/Italian, picked by
 * SetLanguageStringTables) - see game/sweep_data/sweep_data_8024B138.c's
 * own top comment for the full 50-entry identification writeup. Only
 * the first 2 fields (name/tagline) are read here. */
extern BottleCapEntry *g_activeBottleCapTable;

/* real shape CONFIRMED 2026-09-11 via direct string-content reads, see
 * include/game/LanguageStringTables.h's own top comment - `itemGalleryHeaderPrompt`
 * ([12], "Select/OK/Return") is read here. Same table
 * game/ScorecardStateUpdate.c reads its own `modeDescription[2]` field from. */
extern VsSetupStringTable *g_activeVsSetupStringTable;


/* -5.0f threshold shared with MaybeUpdateBottleCapGallery */
extern f32 lbl_8029E790; /* 0.35f */
extern f32 lbl_8029E78C; /* 0.65f */
extern f32 lbl_8029E794; /* 255.0f */

/*
 * Binds the texture of the message-channel render-slot handle
 * `g_renderSlotHandleTable[slotIdx]` (a "count" index into `g_actorManager`'s own
 * +0x4C array of 8-byte records, whose own +0x8 field is the textured
 * object bound below) - the SAME `g_renderSlotHandleTable[N]->0x14`-count-indexed
 * `g_actorManager->0x4C` lookup game/ShopGridBadgeDraw.c's own
 * MaybeDrawShopGridBadges already confirmed real. Factored into a helper
 * purely for readability (this exact 6-instruction sequence repeats 5
 * times in the real function with only the slot index changing) - not
 * expected to be codegen-neutral with retail's inlined copies.
 */
static void BindMessageChannelTexture(s32 slotIdx) {
    void *countHolder = (void *) g_renderSlotHandleTable[slotIdx];
    u16 count = M2C_FIELD(countHolder, u16 *, 0x14);
    void *item = (u8 *) (u8 *) g_actorManager->shapeTable + count * 8;
    MaybeEnableBlendingB();
    BindTextTexture((s32) M2C_FIELD(M2C_FIELD(item, void **, 8), u16 *, 0x2E));
}

/**
 * @note Address: 0x8008BEFC
 * @note Size: 0x47C
 * @note Match: 73.25% (fuzzy)
 *
 * The Bottle Cap gallery screen's (game state 15, see game/BottleCapState.c)
 * background/chrome draw pass - called once per frame from MaybeUpdateBottleCapGallery
 * (game/MaybeUpdateBottleCapGallery.c, the gallery's own top-level per-frame update+draw
 * routine) before that function's own flash-overlay/hover-rotation/cursor-
 * pulse work. Ground-truth disasm confirmed (build/GKREB2/asm/
 * auto_01_8008AF9C_text.s):
 *
 *  1. Draws a slowly-rotating background panel quad (`lbl_8016DA20[0]`) at
 *     an angle eased from `ctx->0x34` (a free-running timer, incremented
 *     every frame by fn_8008AF9C) via fn_80140A30 - the SAME easing
 *     helper game/InterpolateEasedValue.c already calls. fn_80140A30's
 *     own confirmed signature takes 2 floats, but only f1 is loaded at
 *     this call site (f2 is whatever `SetTextRenderState` etc. left
 *     behind, a dead/don't-care value - same "spurious extra argument"
 *     class as game/LevelStateUpdateAttractMode.c's own fn_800A4FA8 call).
 *  2. Draws 2 more static message-channel-textured quads
 *     (`lbl_8016DA20[2]`, using render-slot index 5).
 *  3. Draws a pulsing highlight box behind the currently-focused grid
 *     slot (`lbl_8016DA20[0x35 + ctx->0x30]`) - color is R=G=(u8)(255*
 *     easedAngle), B=0, A=0xFF, i.e. a pulsing yellow underline whose
 *     brightness oscillates between roughly 0.65 and 1.0 of full (255 *
 *     (0.35*ease+0.65)).
 *  4. Re-binds render-slot index 5's texture (setup for the "new item"
 *     markers below).
 *  5. If `ctx->0x1B` is set, loops the 50 grid slots (`ctx+0x50`, stride
 *     0xA0) and draws a small marker quad (`lbl_8016DA20[i+3]`) for every
 *     slot whose own +0x5 byte is set - reads as a per-slot "newly
 *     unlocked" marker icon.
 *  6. Looks up the currently-focused slot id (`ctx->0x2C`) in the 50-bit
 *     unlock bitmask at `g_currentSaveSlot`'s own +0x32 byte offset (the
 *     SAME bit-test shape as game/ActorEventHandlerCluster_80026A30.c's
 *     OpTestBottleCapUnlocked) and forwards either the unlocked entry's
 *     real name (`table[id].field0`) or its locked tagline
 *     (`table[id].field1`, offset +4) to `MaybeForwardSimpleEvent1` as
 *     the label text - confirms the previously-documented "unlocked name
 *     vs. locked tagline" display mechanism exactly.
 *  7. If `ctx->0x1A` is set (a "show detail panel" flag), draws a 9-slice
 *     description-panel background (`lbl_8016DA20[0x6A..0x78]`, a mix of
 *     plain quads and corner-stretched `DrawQuadAtCorners` panels) and
 *     forwards a fixed header/label string (`g_activeVsSetupStringTable`'s own +0x30
 *     field - a different, un-identified opaque table, NOT the per-item
 *     gallery table) as a second `MaybeForwardSimpleEvent1` event.
 *
 * NonMatching (71.9% fuzzy, ninja build/GKREB2/report.json 2026-09-05):
 * control flow, field offsets and call arguments cross-checked directly
 * against ground-truth disasm (not just m2c's guess); the 3D look-at/
 * rotation math this function doesn't touch lives in
 * MaybeUpdateBottleCapGallery instead. Remaining gap is register-
 * allocation residuals, mostly in the 9-slice detail-panel block's own
 * argument-loading order - logic-identical, not chased further. Real
 * struct/field names for the 0xA0-byte grid slot record and the
 * gallery's own `ctx` context are still largely unconfirmed beyond the
 * offsets named above.
 */
void MaybeDrawBottleCapGalleryPanel(void *ctx) {
    TexturedRect *base = lbl_8016DA20; /* kept live the whole function - real disasm holds this in one register (r30) from entry to return */
    f32 unusedEaseArg; /* dead register at this call site - see fn_80140A30 note above */
    f32 easedAngle;
    s32 focusedId;
    u32 highlightColor;
    u8 highlightByte;
    s32 i;

    easedAngle = lbl_8029E790 * fn_80140A30(M2C_FIELD(ctx, f32 *, 0x34), unusedEaseArg) + lbl_8029E78C;

    BindMessageChannelTexture(4);
    MaybeSetTevPresetB(1);
    DrawQuad(&base[0], 1);

    BindMessageChannelTexture(5);
    MaybeSetTevPresetB(1);
    DrawQuad(&base[2], 1);

    BindMessageChannelTexture(7);
    MaybeSetTevPresetA(1);

    highlightByte = (u8) (s32) (lbl_8029E794 * easedAngle);
    highlightColor = ((u32) highlightByte << 24) | ((u32) highlightByte << 16) | 0xFFU;
    DrawColoredQuad(&base[0x35 + M2C_FIELD(ctx, s32 *, 0x30)], 1, highlightColor);

    BindMessageChannelTexture(5);

    if (M2C_FIELD(ctx, u8 *, 0x1B) != 0) {
        MaybeSetTevPresetB(1);
        for (i = 0; i < 0x32; i++) {
            void *slot = (u8 *) ctx + 0x50 + i * 0xA0;
            if (M2C_FIELD(slot, u8 *, 5) != 0) {
                DrawQuad(&base[2 + i + 1], 1);
            }
        }
    }

    focusedId = M2C_FIELD(ctx, s32 *, 0x2C);
    SetFontAtlas(0);
    {
        u8 *unlockBits = (u8 *) g_currentSaveSlot;
        BottleCapEntry *entry = &g_activeBottleCapTable[focusedId];
        const char *label;

        if (unlockBits[(focusedId >> 3) + 0x32] & (1 << (focusedId & 7))) {
            label = entry->name; /* unlocked: real name */
        } else {
            label = entry->tagline; /* locked: tagline */
        }
        MaybeForwardSimpleEvent1(0x29, 0x18D, 0x12, 0x18, 1, (void *) label, 0x362F2DFFU);
    }

    if (M2C_FIELD(ctx, u8 *, 0x1A) != 0) {
        BindMessageChannelTexture(6);
        MaybeSetTevPresetB(1);
        DrawQuadOffsetXY(&base[0x6A], 1, 0xC8, 0x96);
        DrawQuadAtCorners(&base[0x6B], 1, 0xC8, 0xCE, 0xE8, 0x106);
        DrawQuadOffsetXY(&base[0x6C], 1, 0xC8, 0x106);
        DrawQuadAtCorners(&base[0x6D], 1, 0xE8, 0x96, 0x190, 0xCE);
        DrawQuadAtCorners(&base[0x6E], 1, 0xE8, 0xCE, 0x190, 0x106);
        DrawQuadAtCorners(&base[0x6F], 1, 0xE8, 0x106, 0x190, 0x126);
        DrawQuadOffsetXY(&base[0x70], 1, 0x190, 0x96);
        DrawQuadAtCorners(&base[0x71], 1, 0x190, 0xCE, 0x1B0, 0x106);
        DrawQuadOffsetXY(&base[0x72], 1, 0x190, 0x106);
        DrawQuadOffsetXY(&base[0x73], 1, 0x11E, 0x9C);
        DrawQuadOffsetXY(&base[0x74], 1, 0xF7, 0x9A);
        DrawQuadOffsetXY(&base[0x74], 1, 0x164, 0x9A);
        DrawQuadOffsetXY(&base[0x75], 1, 0xE0, 0xA1);
        DrawQuadOffsetXY(&base[0x75], 1, 0x181, 0xA1);
        DrawQuadOffsetXY(&base[0x76], 1, 0xEB, 0xC9);
        DrawQuadOffsetXY(&base[0x77], 1, 0xEB, 0xE1);
        DrawQuadOffsetXY(&base[0x78], 1, 0xEB, 0xF9);
        SetFontAtlas(0);
        MaybeForwardSimpleEvent1(0x117, 0xCB, 0x12, 0x18, 1, (void *) g_activeVsSetupStringTable->itemGalleryHeaderPrompt, 0x1E6173FFU);
    }
}
