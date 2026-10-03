#include <dolphin/types.h>
#include "game/SetupHelpPopupWidget.h"
#include "game/SelectScreenState.h"
#include <dolphin/mtx.h>
#include "m2c_macros.h"
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawTextGlyphs.h"
#include "game/GetLanguage.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/TextureCacheEntry.h"
#include "game/DrawNineSliceFrame.h"
#include "game/DrawScoreboardMessageText.h"
#include "game/PlayUISound.h"
#include "game/HelpPopupCallback.h"
#include "game/SaveSlotState.h"
#include "game/MathConstants.h"


extern s32 lbl_8016A328[]; /* per-language string table, real shape unconfirmed */
extern void *lbl_8016A384[]; /* per-language pointer table, real shape unconfirmed */
/* Real .data blob (font-atlas glyph/quad layout table) - shape not
 * independently confirmed, kept as raw offset casts from its own base
 * address like the rest of this function. */

u8 lbl_80250130[264] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0xE8, 0x00, 0x78,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xE8, 0x00, 0x90,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x50, 0x00, 0x78,
    0x00, 0x00, 0x00, 0x00, 0x01, 0xBD, 0x00, 0xB4,
    0xFF, 0xCE, 0x00, 0x00, 0x01, 0x5A, 0x00, 0x98,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x48, 0x00, 0xB0,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x88, 0x01, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x88, 0x01, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x88, 0x00, 0xE0,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x88, 0x01, 0x10,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x48, 0x00, 0x58,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x48, 0x00, 0x58,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x18,
    0x24, 0x00, 0x00, 0x00, 0x30, 0x00, 0x0C, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x18,
    0x24, 0x00, 0x0C, 0x00, 0x30, 0x00, 0x18, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x18,
    0x24, 0x00, 0x18, 0x00, 0x30, 0x00, 0x24, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x18,
    0x24, 0x00, 0x24, 0x00, 0x30, 0x00, 0x30, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xF4,
    0xFF, 0xF0, 0x00, 0x21, 0x00, 0x00, 0xFF, 0xED,
    0xFF, 0xEC, 0x00, 0x0A, 0xFF, 0xEC, 0xFF, 0xE8,
    0x00, 0x18, 0x00, 0x36, 0x00, 0x48, 0x00, 0x4E,
    0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x18, 0x00,
    0x00, 0x18, 0x00, 0x36, 0x00, 0x48, 0x00, 0x4E,
    0x18, 0x00, 0x00, 0x00, 0x30, 0x00, 0x18, 0x00,
    0x00, 0x18, 0x00, 0x36, 0x00, 0x48, 0x00, 0x4E,
    0x0C, 0x00, 0x00, 0x00, 0x24, 0x00, 0x18, 0x00,
    0x00, 0x4E, 0x00, 0x3A, 0x00, 0x5E, 0x00, 0x4A,
    0x30, 0x00, 0x00, 0x00, 0x38, 0x00, 0x10, 0x00,
    0x00, 0x4E, 0x00, 0x3A, 0x00, 0x5E, 0x00, 0x4A,
    0x38, 0x00, 0x00, 0x00, 0x40, 0x00, 0x10, 0x00,
};

/**
 * @note Address: 0x800BF0FC
 * @note Size: 0x850
 * @note Match: 77.38% (fuzzy)
 *
 * Real message/scoreboard text-and-quad draw helper, dispatching on
 * `arg0->style` (0-11) to pick which per-style
 * caption text/glyph-position table entry (from `lbl_80250130`'s own
 * data blob) and localized string (`lbl_8016A328`/`lbl_80169E40`/
 * `lbl_8016A384`/`lbl_80169D30`, indexed by `GetLanguage`) to draw,
 * then walks `arg0->items` drawing each one's own
 * glyph text (`DrawTextGlyphs`) and, for styles 3-9, an extra highlight
 * quad row gated by `g_currentSaveSlot`'s own +0xC0/+0xC4 bitmask
 * (each item's id selects which bit). Confirmed via
 * m2c (build/GKREB2/asm/auto_01_800BF0A8_text.s +
 * game/sweep_data/sweep_data_8024B138.c's own jump-table data) - no
 * paired-single content, zero M2C_ERROR spots. `DrawTextGlyphs`'s 3rd
 * `size` argument (always the literal 0x12 here) is a confirmed-dead
 * parameter per that function's own doc comment, dropped here to match
 * its real 5-arg signature. NonMatching first pass - `lbl_80250130`'s
 * own data blob kept as raw offset casts, not independently confirmed.
 */
s32 DrawScoreboardMessageText(PadTriggerPopupRecord *arg0, s32 arg1) {
    Mtx44 mtx;
    s32 var_r24, var_r25, var_r26_2, var_r27_2, var_r28, var_r30;
    s32 var_r24_2, var_r24_3, var_r3;
    PadTriggerPopupItem *var_r25_2, *var_r26, *var_r27;
    u8 temp_r0_2;

    Mtx44Identity(mtx);
    mtx[3][0] = (f32) arg0->pos.x;
    mtx[3][1] = (f32) arg0->pos.y;
    SetChannelMtx(0, mtx);
    BindTextTexture(arg1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    DrawNineSliceFrame(&((ScreenRect *) lbl_80250130)[arg0->style], 2, arg0->style < 3 ? 0 : -1);

    var_r27 = arg0->items;
    var_r24 = 0;
    var_r28 = 0x33;
    while (var_r24 < (s32) arg0->itemCount) {
        u8 entryKind = var_r27->icon;
        if ((s32) entryKind > 0) {
            DrawQuadOffsetXY((TexturedRect *) (lbl_80250130 + 0x60 + ((entryKind - 1) * 0x10)), 1, 0x2E, var_r28);
        }
        var_r27 += 1;
        var_r28 += 0x18;
        var_r24 += 1;
    }

    SetFontAtlas(0);
    switch (arg0->style) {
    case 2:
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        var_r24_2 = 0x48;
        var_r25 = 0x35;
        break;
    case 3:
        DrawNineSliceTitleOrnaments(0x7C, 0xB, 0x93, 4, 0x128, 0xB, 0x10B, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) lbl_8016A328[GetLanguage()], 0x12, 196.0f, 11.0f, 1.0f);
        var_r24_2 = 0x4D;
        var_r25 = 0x38;
        break;
    case 4:
        DrawNineSliceTitleOrnaments(3, 0xB, 0x1A, 4, 0x10D, 0xB, 0xF0, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, lbl_80169E40[GetLanguage()][3], 0x12, (f32) (*(s16 *) (lbl_80250130 + 0xA0 + (GetLanguage() * 2)) + 0x64), 11.0f, 1.0f);
        var_r24_2 = 0x4D;
        var_r25 = 0x38;
        break;
    case 5:
        DrawNineSliceTitleOrnaments(0xF, 0xB, 0x26, 4, 0x120, 0xB, 0x103, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, lbl_80169E40[GetLanguage()][4], 0x12, 75.0f, 11.0f, 1.0f);
        var_r24_2 = 0x80;
        var_r25 = 0x38;
        break;
    case 6:
    case 7:
    case 8:
        DrawNineSliceTitleOrnaments(0x62, 0xB, 0x79, 4, 0x10E, 0xB, 0xF1, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, lbl_80169D30[arg0->style - 6], 0x12, 161.0f, 11.0f, 1.0f);
        var_r24_2 = 0x64;
        var_r25 = 0x38;
        break;
    case 9:
        DrawNineSliceTitleOrnaments(0x59, 0xB, 0x70, 4, 0x117, 0xB, 0xFA, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, lbl_80169D30[3], 0x12, 152.0f, 11.0f, 1.0f);
        var_r24_2 = 0x64;
        var_r25 = 0x38;
        break;
    case 10:
    case 11:
        DrawNineSliceTitleOrnaments(0x19, 0xB, 0x30, 4, 0x118, 0xB, 0xFA, 4, 1);
        DrawQuadOffsetXY((TexturedRect *) (lbl_80250130 + 0x60 + 0x10), 1, 0x116, 0x2E);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) lbl_8016A384[GetLanguage()], 0x12, (f32) (*(s16 *) (lbl_80250130 + 0xAC + (GetLanguage() * 2)) + 0x80), 11.0f, 1.0f);
        var_r24_2 = 0x1F;
        var_r25 = 0x30;
        break;
    default:
        var_r24_2 = 0x61;
        var_r25 = 0x35;
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        break;
    }

    var_r26 = arg0->items;
    var_r30 = -1;
    var_r24_3 = 0;
    while (var_r24_3 < (s32) arg0->itemCount) {
        if (var_r26->flags & 1) {
            var_r3 = arg0->disabledColor;
        } else {
            var_r3 = arg0->textColor;
        }
        DrawTextGlyphs((u32) var_r3, var_r26->text, 0x12, (f32) var_r24_2, (f32) var_r25, 1.0f);
        if (var_r26->flags & 8) {
            var_r30 = var_r24_3;
        }
        var_r26 += 1;
        var_r25 += 0x18;
        var_r24_3 += 1;
    }

    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    temp_r0_2 = arg0->style;
    if ((temp_r0_2 >= 3U) && (temp_r0_2 < 0xAU)) {
        TextureCacheEntry *entry = &g_selectScreenState.courseSelect->texCache[3];
        if (entry->handle == -1) {
            LoadTextureCacheEntry(entry, 1, 0x430);
        }
        BindTextTexture(entry->boundIndex);
        FlushChannelState();
        if (arg0->style == 5) {
            DrawQuadOffsetXY((TexturedRect *) (lbl_80250130 + 0xB8), 1, 0x29, var_r30 * 0x18);
        } else {
            DrawQuadOffsetY((TexturedRect *) (lbl_80250130 + 0xB8), 1, var_r30 * 0x18);
        }
        if (arg0->style >= 6U) {
            u8 *base = lbl_80250130 + 0xB8;
            var_r27_2 = 0;
            var_r25_2 = arg0->items;
            var_r26_2 = 0;
            while (var_r27_2 < (s32) arg0->itemCount) {
                if (g_currentSaveSlot->fuvObjectsShown & ((u64) 1 << var_r25_2->id)) {
                    DrawQuadOffsetY((TexturedRect *) (base + 0x30), 1, var_r26_2);
                } else {
                    DrawQuadOffsetY((TexturedRect *) (base + 0x40), 1, var_r26_2);
                }
                var_r25_2 += 1;
                var_r26_2 += 0x18;
                var_r27_2 += 1;
            }
        }
    }

    Mtx44Identity(mtx);
    SetChannelMtx(0, mtx);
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
