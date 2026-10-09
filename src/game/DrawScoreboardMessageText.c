#include <dolphin/types.h>
#include "game/AlignedMtx44.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/LocalizedText.h"
#include "game/SelectScreenState.h"
#include <dolphin/mtx.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/DrawQuad.h"
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/FrontEnd.h"
#include "game/Mtx44Identity.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/DrawNineSliceFrame.h"
#include "game/DrawScoreboardMessageText.h"
#include "game/PlayUISound.h"
#include "game/HelpPopupCallback.h"
#include "game/SaveSlotState.h"
#include "game/MathConstants.h"


extern void *g_scoreboardInfoTexts[]; /* per-language pointer table, real shape unconfirmed */

/* The scoreboard message frame per style (DrawNineSliceFrame). */
ScreenRect g_scoreboardFrames[12] = {
    { 0, 0, 232, 120 },
    { 0, 0, 232, 144 },
    { 0, 0, 336, 120 },
    { 0, 0, 445, 180 },
    { -50, 0, 346, 152 },
    { 0, 0, 328, 176 },
    { 0, 0, 392, 320 },
    { 0, 0, 392, 320 },
    { 0, 0, 392, 224 },
    { 0, 0, 392, 272 },
    { 0, 0, 328, 88 },
    { 0, 0, 328, 88 },
};

/* The entry kind icons' uv rects. */
TexturedRect g_scoreboardEntryKindRects[4] = {
    { 0, 0, 24, 24, 9216, 0, 12288, 3072 },
    { 0, 0, 24, 24, 9216, 3072, 12288, 6144 },
    { 0, 0, 24, 24, 9216, 6144, 12288, 9216 },
    { 0, 0, 24, 24, 9216, 9216, 12288, 12288 },
};

/* Per-language x offsets of the two captions. */
s16 g_scoreboardHelpTextXOffsets[6] = { 0, 0, 0, -12, -16, 33 };
s16 g_scoreboardInfoTextXOffsets[6] = { 0, -19, -20, 10, -20, -24 };

/* The item list's backing and marker rects. */
TexturedRect g_scoreboardRowRects[5] = {
    { 24, 54, 72, 78, 0, 0, 6144, 6144 },
    { 24, 54, 72, 78, 6144, 0, 12288, 6144 },
    { 24, 54, 72, 78, 3072, 0, 9216, 6144 },
    { 78, 58, 94, 74, 12288, 0, 14336, 4096 },
    { 78, 58, 94, 74, 14336, 0, 16384, 4096 },
};

/**
 * @note Address: 0x800BF0FC
 * @note Size: 0x850
 * @note Match: 86.35% (fuzzy)
 *
 * Real message/scoreboard text-and-quad draw helper, dispatching on
 * `arg0->style` (0-11) to pick which per-style
 * caption text/glyph-position table entry (from `g_scoreboardFrames`'s own
 * data blob) and localized string (`g_scoreboardTitleTexts`/`g_helpPopupTexts5`/
 * `g_scoreboardInfoTexts`/`g_scoreboardStyleTexts`, indexed by `GetLanguage`) to draw,
 * then walks `arg0->items` drawing each one's own
 * glyph text (`DrawTextGlyphs`) and, for styles 3-9, an extra highlight
 * quad row gated by `g_currentSaveSlot`'s own +0xC0/+0xC4 bitmask
 * (each item's id selects which bit). Confirmed via
 * m2c (build/GKREB2/asm/auto_01_800BF0A8_text.s +
 * game/sweep_data/sweep_data_8024B138.c's own jump-table data) - no
 * paired-single content, zero M2C_ERROR spots. `DrawTextGlyphs`'s 3rd
 * `size` argument (always the literal 0x12 here) is a confirmed-dead
 * parameter per that function's own doc comment, dropped here to match
 * its real 5-arg signature. NonMatching first pass - `g_scoreboardFrames`'s
 * own data blob kept as raw offset casts, not independently confirmed.
 */
s32 DrawScoreboardMessageText(PadTriggerPopupRecord *arg0, s32 arg1) {
    AlignedMtx44 mtx;
    s32 glyphColor;
    PadTriggerPopupItem *items3;
    s32 barY;
    PadTriggerPopupItem *items4;
    s32 textY;
    PadTriggerPopupItem *items2;
    s32 itemIndex;
    s32 textX;
    s32 entryRow;
    s32 barIndex;
    s32 entryY;
    u8 style2;
    s32 highlightedItem;

    Mtx44Identity(mtx.m);
    mtx.m[3][0] = (f32) arg0->pos.x;
    mtx.m[3][1] = (f32) arg0->pos.y;
    SetChannelMtx(0, mtx.m);
    BindTextTexture(arg1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    DrawNineSliceFrame(&g_scoreboardFrames[arg0->style], 2, arg0->style < 3 ? 0 : -1);

    items4 = arg0->items;
    entryRow = 0;
    entryY = 0x33;
    while (entryRow < (s32) arg0->itemCount) {
        u8 entryKind = items4->icon;
        if ((s32) entryKind > 0) {
            DrawQuadOffsetXY(&g_scoreboardEntryKindRects[entryKind - 1], 1, 0x2E, entryY);
        }
        items4 += 1;
        entryY += 0x18;
        entryRow += 1;
    }

    SetFontAtlas(0);
    switch (arg0->style) {
    case 2:
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        textX = 0x48;
        textY = 0x35;
        break;
    case 3:
        DrawNineSliceTitleOrnaments(0x7C, 0xB, 0x93, 4, 0x128, 0xB, 0x10B, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, g_scoreboardTitleTexts[GetLanguage()], 0x12, 196.0f, 11.0f, 1.0f);
        textX = 0x4D;
        textY = 0x38;
        break;
    case 4:
        DrawNineSliceTitleOrnaments(3, 0xB, 0x1A, 4, 0x10D, 0xB, 0xF0, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, g_helpPopupTexts5[GetLanguage()][3], 0x12, (f32) (g_scoreboardHelpTextXOffsets[GetLanguage()] + 0x64), 11.0f, 1.0f);
        textX = 0x4D;
        textY = 0x38;
        break;
    case 5:
        DrawNineSliceTitleOrnaments(0xF, 0xB, 0x26, 4, 0x120, 0xB, 0x103, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, g_helpPopupTexts5[GetLanguage()][4], 0x12, 75.0f, 11.0f, 1.0f);
        textX = 0x80;
        textY = 0x38;
        break;
    case 6:
    case 7:
    case 8:
        DrawNineSliceTitleOrnaments(0x62, 0xB, 0x79, 4, 0x10E, 0xB, 0xF1, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, g_scoreboardStyleTexts[arg0->style - 6], 0x12, 161.0f, 11.0f, 1.0f);
        textX = 0x64;
        textY = 0x38;
        break;
    case 9:
        DrawNineSliceTitleOrnaments(0x59, 0xB, 0x70, 4, 0x117, 0xB, 0xFA, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, g_scoreboardStyleTexts[3], 0x12, 152.0f, 11.0f, 1.0f);
        textX = 0x64;
        textY = 0x38;
        break;
    case 10:
    case 11:
        DrawNineSliceTitleOrnaments(0x19, 0xB, 0x30, 4, 0x118, 0xB, 0xFA, 4, 1);
        DrawQuadOffsetXY(&g_scoreboardEntryKindRects[1], 1, 0x116, 0x2E);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) g_scoreboardInfoTexts[GetLanguage()], 0x12, (f32) (g_scoreboardInfoTextXOffsets[GetLanguage()] + 0x80), 11.0f, 1.0f);
        textX = 0x1F;
        textY = 0x30;
        break;
    default:
        textX = 0x61;
        textY = 0x35;
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        break;
    }

    items3 = arg0->items;
    highlightedItem = -1;
    itemIndex = 0;
    while (itemIndex < (s32) arg0->itemCount) {
        if (items3->flags & 1) {
            glyphColor = arg0->disabledColor;
        } else {
            glyphColor = arg0->textColor;
        }
        DrawTextGlyphs((u32) glyphColor, items3->text, 0x12, (f32) textX, (f32) textY, 1.0f);
        if (items3->flags & 8) {
            highlightedItem = itemIndex;
        }
        items3 += 1;
        textY += 0x18;
        itemIndex += 1;
    }

    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    style2 = arg0->style;
    if ((style2 >= 3U) && (style2 < 0xAU)) {
        TextureCacheEntry *entry = &g_selectScreenState.courseSelect->texCache[3];
        if (entry->handle == -1) {
            LoadTextureCacheEntry(entry, 1, 0x430);
        }
        BindTextTexture(entry->boundIndex);
        FlushChannelState();
        if (arg0->style == 5) {
            DrawQuadOffsetXY(&g_scoreboardRowRects[0], 1, 0x29, highlightedItem * 0x18);
        } else {
            DrawQuadOffsetY(&g_scoreboardRowRects[0], 1, highlightedItem * 0x18);
        }
        if (arg0->style >= 6U) {
            barIndex = 0;
            items2 = arg0->items;
            barY = 0;
            while (barIndex < (s32) arg0->itemCount) {
                if (g_currentSaveSlot->fuvObjectsShown & ((u64) 1 << items2->id)) {
                    DrawQuadOffsetY(&g_scoreboardRowRects[3], 1, barY);
                } else {
                    DrawQuadOffsetY(&g_scoreboardRowRects[4], 1, barY);
                }
                items2 += 1;
                barY += 0x18;
                barIndex += 1;
            }
        }
    }

    Mtx44Identity(mtx.m);
    SetChannelMtx(0, mtx.m);
    return 1;
}

/* How many of a help popup's items are shown at once; the rest are
 * PAD_TRIGGER_POPUP_ITEM_HIDDEN until the cursor scrolls to them. */
#define HELP_POPUP_VISIBLE_ROWS 6

/**
 * @note Address: 0x800BF94C
 * @note Size: 0x2C8
 * @note Match: 98.09% (fuzzy)
 *
 * The help popup's pad handler (its callback's op 2), in place of
 * UpdatePadTriggerPopupRecord's own handling. Wraps `elapsed` into
 * [0, 2pi), then, once the popup is fully open and not yet answered, moves
 * the highlight like UpdatePadTriggerPopupRecord does, except that moving
 * onto a hidden neighbour scrolls the list: the neighbour is shown and
 * the row HELP_POPUP_VISIBLE_ROWS away is hidden. Plays the cursor sound
 * when the highlight moved. B cancels a cancellable popup; A answers with
 * the highlighted item's id, playing sound 0x178 if the popup closes once
 * answered and 0x179 otherwise. Always returns 1, so the default handling never runs.
 *
 * NonMatching: register numbering only. Retail holds the item count in r5
 * and the highlighted index in r7, and keeps `index + 1` in its own
 * register through the scroll step.
 */
s32 HandleHelpPopupInput(PadTriggerPopupRecord *record, s32 buttons) {
    PadTriggerPopupItem *entry;
    u8 count;
    s32 index;
    s32 i;

    if (record->elapsed > (2.0f * PI_F)) {
        record->elapsed = record->elapsed - (2.0f * PI_F);
    }

    count = record->itemCount;
    entry = record->items;
    index = 0;
    for (i = count; i > 0; i--) {
        if (entry->flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
            break;
        }
        entry++;
        index++;
    }
    if (index >= count) {
        return 1;
    }
    if (record->openness < 1.0f || (record->flags & 0x9000)) {
        return 1;
    }

    if (buttons & 0x200004) {
        if (index + 1 < count && (record->items[index + 1].flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            record->items[index - (HELP_POPUP_VISIBLE_ROWS - 1)].flags |= PAD_TRIGGER_POPUP_ITEM_HIDDEN;
            record->items[index + 1].flags &= ~PAD_TRIGGER_POPUP_ITEM_HIDDEN;
            index++;
        } else {
            for (index++; index < count
                          && (record->items[index].flags & (PAD_TRIGGER_POPUP_ITEM_DISABLED | PAD_TRIGGER_POPUP_ITEM_HIDDEN));
                 index++) {
            }
        }
        if (index < record->itemCount) {
            entry->flags &= ~PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
            record->items[index].flags |= PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
        }
    } else if (buttons & 0x100008) {
        s32 prev;

        if (index > 0 && (record->items[index - 1].flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            record->items[index + (HELP_POPUP_VISIBLE_ROWS - 1)].flags |= PAD_TRIGGER_POPUP_ITEM_HIDDEN;
            prev = index - 1;
            record->items[index - 1].flags &= ~PAD_TRIGGER_POPUP_ITEM_HIDDEN;
        } else {
            for (prev = index - 1; prev >= 0
                                   && (record->items[prev].flags & (PAD_TRIGGER_POPUP_ITEM_DISABLED | PAD_TRIGGER_POPUP_ITEM_HIDDEN));
                 prev--) {
            }
        }
        if (prev >= 0) {
            entry->flags &= ~PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
            record->items[prev].flags |= PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
        }
    }

    if (!(entry->flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED)) {
        PlayUISound(0x177);
    }

    if (buttons & 0x200) {
        if (record->flags & 0x2000) {
            record->result = -1;
            record->flags |= 0x8000;
            PlayUISound(0x17B);
        }
    } else if (buttons & 0x100) {
        u8 c2 = record->itemCount;
        PadTriggerPopupItem *e2 = record->items;

        for (i = c2; i > 0; i--) {
            if (e2->flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                break;
            }
            e2++;
        }
        record->result = e2->id;
        record->flags |= 0x8000;
        if (record->flags & 0x4000) {
            PlayUISound(0x178);
        } else {
            PlayUISound(0x179);
        }
    }

    if ((record->flags & 0xC000) == 0xC000) {
        record->flags |= 2;
    }
    return 1;
}
