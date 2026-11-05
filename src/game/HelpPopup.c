#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/AlignedMtx44.h"
#include "game/LocalizedText.h"
#include "game/SelectScreenState.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/Quads.h"
#include "game/FrontEnd.h"
#include "game/Mtx44.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"
#include "game/DrawNineSliceFrame.h"
#include "game/SoundPlayback.h"
#include "game/SaveSlotState.h"
#include "game/MathConstants.h"
#include "dolphin/gx/GXEnum.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"
#include <stddef.h>
#include "game/HelpPopup.h"
#include "game/DrawItemList.h"
#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"

/* The scoreboard message frame per style (DrawNineSliceFrame). */
ScreenRect g_helpPopupFrames[12] = {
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
TexturedRect g_helpPopupEntryKindRects[4] = {
    { 0, 0, 24, 24, 9216, 0, 12288, 3072 },
    { 0, 0, 24, 24, 9216, 3072, 12288, 6144 },
    { 0, 0, 24, 24, 9216, 6144, 12288, 9216 },
    { 0, 0, 24, 24, 9216, 9216, 12288, 12288 },
};

/* Per-language x offsets of the two captions. */
s16 g_helpPopupHelpTextXOffsets[6] = { 0, 0, 0, -12, -16, 33 };
s16 g_helpPopupInfoTextXOffsets[6] = { 0, -19, -20, 10, -20, -24 };

/* The item list's backing and marker rects. */
TexturedRect g_helpPopupRowRects[5] = {
    { 24, 54, 72, 78, 0, 0, 6144, 6144 },
    { 24, 54, 72, 78, 6144, 0, 12288, 6144 },
    { 24, 54, 72, 78, 3072, 0, 9216, 6144 },
    { 78, 58, 94, 74, 12288, 0, 14336, 4096 },
    { 78, 58, 94, 74, 14336, 0, 16384, 4096 },
};
#define HELP_POPUP_VISIBLE_ROWS 6

/* Artificial: an identity-style inline for the row below `index`, kept for register allocation. */
static inline s32 HelpPopupRowBelow(s32 index) {
    return index + 1;
}

/* Draws each item's marker: whether its id is set in the save slot's
 * fuvObjectsShown mask. */
static inline void DrawHelpPopupItemMarkers(PadTriggerPopupRecord *popup) {
    s32 i;

    for (i = 0; i < popup->itemCount; i++) {
        if (g_currentSaveSlot->fuvObjectsShown & ((u64) 1 << popup->items[i].id)) {
            DrawQuadOffsetY(&g_helpPopupRowRects[3], 1, i * 0x18);
        } else {
            DrawQuadOffsetY(&g_helpPopupRowRects[4], 1, i * 0x18);
        }
    }
}

/* Binds `entry`'s texture, loading it first if it is not loaded yet. */
static inline void BindLoadedTexture(TextureCacheEntry *entry) {
    if (entry->handle == -1) {
        LoadTextureCacheEntry(entry, 1, DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND);
    }
    BindTexture(entry->boundIndex);
}
#define GOODS_TOYS_FIRST 0
#define GOODS_TOYS_COUNT 10
#define GOODS_OBJECTS_FIRST 10
#define GOODS_OBJECTS_COUNT 10
#define GOODS_FASHION_FIRST 20
#define GOODS_FASHION_COUNT 6
#define GOODS_MAKEOVER_FIRST 26
#define GOODS_MAKEOVER_COUNT 8
#define GOODS_RANGE(first, count) ((((s64) 1 << (count)) - 1) << (first))
#define GOODS_RANGE_TOYS GOODS_RANGE(GOODS_TOYS_FIRST, GOODS_TOYS_COUNT)
#define GOODS_RANGE_OBJECTS GOODS_RANGE(GOODS_OBJECTS_FIRST, GOODS_OBJECTS_COUNT)
#define GOODS_RANGE_FASHION GOODS_RANGE(GOODS_FASHION_FIRST, GOODS_FASHION_COUNT)
#define GOODS_RANGE_MAKEOVER GOODS_RANGE(GOODS_MAKEOVER_FIRST, GOODS_MAKEOVER_COUNT)
#define GOODS_RANGE_ALL GOODS_RANGE(0, GOODS_MAKEOVER_FIRST + GOODS_MAKEOVER_COUNT)

/* Adds a popup item for each of the `count` goods from `first` on that the
 * current save slot has unlocked, texts from `table`; the first one added is
 * the default selection (flag 8). */
static inline void AddGoodsListItems(PadTriggerPopupRecord *node, char **table, s32 first, s32 count) {
    s32 i;
    s32 matched = 0;

    for (i = 0; i < count; i++) {
        s32 bit = i + first;

        if (g_currentSaveSlot->unlockedItems & ((s64) 1 << bit)) {
            AddPadTriggerPopupItem(node, bit, table[i], matched == 0 ? 8 : 0);
            matched += 1;
        }
    }
}

/**
 * @note Address: 0x800BFC14
 * @note Size: 0x680
 * @note Match: 100%
 *
 * Allocates a help popup (AllocPadTriggerPopupRecord) and fills it for
 * `flags` (0-16): each kind picks a screen position, a style and a
 * per-language table of lines.
 * - Kinds 7 and 9 set `lineStateMask` bits for goods groups the save's
 *   `unlockedItems` bits show nothing of yet.
 * - Kinds 10-13 list one item per unlocked goods item in their range, marking the
 *   first one.
 * - The other kinds add `lineCount` lines: 8 marks `focusIndex`'s line
 *   and 1 a masked line, which also pushes the focus past it.
 *   `recordCursor` numbers the item icons.
 * Every kind then installs HelpPopupCallback as the draw callback, places the
 * popup at (boxX, boxY) without sliding, sets its colors, and stores
 * `resourceSlot` when given. A kind above 16 skips the switch and uses
 * whatever the locals hold (there is no default case).
 *
 * Kinds 10-13 list the unlocked goods of one category each through
 * AddGoodsListItems.
 */
PadTriggerPopupRecord *SetupHelpPopupWidget(u32 flags, s32 focusIndex, TextureCacheEntry *resourceSlot) {
    PadTriggerPopupRecord *node = AllocPadTriggerPopupRecord();
    s32 boxX;
    s32 boxY;
    char **table;
    s32 lineCount;
    s32 recordCursor;
    u32 lineStateMask;
    s32 i;

    if (node != NULL) {
    recordCursor = 1;
    lineStateMask = 0;

    switch (flags) {
    case 0:
    case 5:
        boxX = 0xCC;
        boxY = 0xB4;
        table = g_helpPopupTexts0[GetLanguage()];
        lineCount = 2;
        node->style = 0;
        break;
    case 1:
        table = g_helpPopupTexts1[GetLanguage()];
        goto shared_b;
    case 2:
        table = g_helpPopupTexts2[GetLanguage()];
shared_b:
        boxX = 0xCC;
        node->style = 1;
        boxY = 0xA8;
        lineCount = 3;
        break;
    case 3:
        table = g_helpPopupTexts0[GetLanguage()];
        goto shared_b;
    case 4:
        boxX = 0x98;
        boxY = 0xB4;
        table = g_helpPopupTexts3[GetLanguage()];
        lineCount = 2;
        node->style = 2;
        break;
    case 6:
        table = g_helpPopupTexts4[GetLanguage()];
        goto shared_b;
    case 7:
        boxX = 0x62;
        boxY = 0x7C;
        table = g_helpPopupTexts5[GetLanguage()];
        lineCount = 4;
        node->style = 3;
        recordCursor = 0;
        if (!(g_currentSaveSlot->unlockedItems & GOODS_RANGE_ALL)) {
            lineStateMask |= 0x10;
        }
        break;
    case 8:
        boxX = 0xAC;
        boxY = 0xA4;
        table = g_helpPopupTexts6[GetLanguage()];
        lineCount = 3;
        recordCursor = 0;
        node->style = 4;
        break;
    case 9: {
        node->style = 5;
        table = g_goodsCategoryNames;
        boxX = 0x9C;
        boxY = 0x98;
        lineCount = 4;
        if (!(g_currentSaveSlot->unlockedItems & GOODS_RANGE_TOYS)) {
            lineStateMask |= 1;
        }
        if (!(g_currentSaveSlot->unlockedItems & GOODS_RANGE_OBJECTS)) {
            lineStateMask |= 2;
        }
        if (!(g_currentSaveSlot->unlockedItems & GOODS_RANGE_FASHION)) {
            lineStateMask |= 4;
        }
        if (!(g_currentSaveSlot->unlockedItems & GOODS_RANGE_MAKEOVER)) {
            lineStateMask |= 8;
        }
        recordCursor = 0;
        break;
    }
    case 10:
        boxX = 0x7C;
        boxY = 0x50;
        AddGoodsListItems(node, g_goodsToyNames, GOODS_TOYS_FIRST, GOODS_TOYS_COUNT);
        node->style = 6;
        goto tail;
    case 11:
        boxX = 0x7C;
        boxY = 0x50;
        AddGoodsListItems(node, g_goodsObjectNames, GOODS_OBJECTS_FIRST, GOODS_OBJECTS_COUNT);
        node->style = 7;
        goto tail;
    case 12:
        boxX = 0x7C;
        boxY = 0x80;
        AddGoodsListItems(node, g_goodsFashionNames, GOODS_FASHION_FIRST, GOODS_FASHION_COUNT);
        node->style = 8;
        goto tail;
    case 13:
        boxX = 0x7C;
        boxY = 0x68;
        AddGoodsListItems(node, g_goodsMakeoverNames, GOODS_MAKEOVER_FIRST, GOODS_MAKEOVER_COUNT);
        node->style = 9;
        goto tail;
    case 14:
        boxX = 0x9C;
        boxY = 0xD0;
        table = &g_helpPopupLines0[GetLanguage()];
        node->style = 0xA;
        lineCount = 1;
        recordCursor = 0;
        break;
    case 15:
        table = &g_helpPopupLines0[1];
        node->style = 0xB;
        boxX = 0x9C;
        boxY = 0xD0;
        lineCount = 1;
        recordCursor = 0;
        break;
    case 16:
        boxX = 0x9C;
        boxY = 0xD0;
        table = &g_helpPopupLines1[GetLanguage()];
        node->style = 0xB;
        lineCount = 1;
        recordCursor = 0;
        break;
    }

    for (i = 0; i < lineCount; i++) {
        s32 lineFlag = 0;

        if (lineStateMask & (1 << i)) {
            lineFlag = 1;
            if (i == focusIndex) {
                focusIndex += 1;
            }
        } else if (i == focusIndex) {
            lineFlag |= 8;
        }
        AddPadTriggerPopupItem(node, i, *table, lineFlag);
        if (recordCursor != 0) {
            node->items[i].icon = i + 1;
        }
        table += 1;
    }

tail:
    if (focusIndex < 0) {
        node->flags |= 0x800;
    }
    InitPadTriggerPopupRecord(node, HelpPopupCallback, PAD_TRIGGER_POPUP_CALL_DRAW | PAD_TRIGGER_POPUP_CALL_INPUT, 0);
    node->lineHeight = 0x18;
    SetPadTriggerPopupPos(node, boxX, boxY, 1);
    SetPadTriggerPopupSlidePos(node, boxX, boxY, 1);
    node->itemColor = 0xFFFFFFFF;
    node->disabledColor = 0x9DBDC1FF;
    node->highlightColor = 0xFFFFFFFF;
    node->textColor = 0x1E6173FF;
    if (resourceSlot != NULL) {
        node->resourceSlot = resourceSlot;
    }
    }
    return node;
}

/**
 * @note Address: 0x800BF94C
 * @note Size: 0x2C8
 * @note Match: 100%
 *
 * The help popup's pad handler (its callback's op 2), in place of
 * UpdatePadTriggerPopupRecord's own handling. Wraps `elapsed` into
 * [0, 2pi), then, once the popup is fully open and not yet answered, moves
 * the highlight like UpdatePadTriggerPopupRecord does, except that moving
 * onto a hidden neighbour scrolls the list: the neighbour is shown and
 * the row HELP_POPUP_VISIBLE_ROWS away is hidden. Plays the cursor sound
 * when the highlight moved. B cancels a cancellable popup; A answers with
 * the highlighted item's id, playing SFX_MENU_SELECT if the popup closes once
 * answered and 0x179 otherwise. Always returns 1, so the default handling never runs.
 */
s32 HandleHelpPopupInput(PadTriggerPopupRecord *record, s32 buttons) {
    PadTriggerPopupItem *entry;
    u8 count;
    s32 index;
    int i;

    if (record->elapsed > (2.0f * PI_F)) {
        record->elapsed -= (2.0f * PI_F);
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

    if (buttons & (PAD_BUTTON_DOWN | PAD_SYNTH_STICK_DOWN)) {
        s32 next;
        s32 below = HelpPopupRowBelow(index);

        if (below < count && (record->items[index + 1].flags & PAD_TRIGGER_POPUP_ITEM_HIDDEN)) {
            record->items[index - (HELP_POPUP_VISIBLE_ROWS - 1)].flags |= PAD_TRIGGER_POPUP_ITEM_HIDDEN;
            record->items[index + 1].flags &= ~PAD_TRIGGER_POPUP_ITEM_HIDDEN;
            next = below;
        } else {
            for (next = index + 1; next < count
                                   && (record->items[next].flags & (PAD_TRIGGER_POPUP_ITEM_DISABLED | PAD_TRIGGER_POPUP_ITEM_HIDDEN));
                 next++) {
            }
        }
        if (next < record->itemCount) {
            entry->flags &= ~PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
            record->items[next].flags |= PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED;
        }
    } else if (buttons & (PAD_BUTTON_UP | PAD_SYNTH_STICK_UP)) {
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
        PlayUISound(SFX_MENU_CURSOR);
    }

    if (buttons & PAD_BUTTON_B) {
        if (record->flags & PAD_TRIGGER_POPUP_CANCELLABLE) {
            record->result = -1;
            record->flags |= PAD_TRIGGER_POPUP_ANSWERED;
            PlayUISound(SFX_MENU_CANCEL);
        }
    } else if (buttons & PAD_BUTTON_A) {
        u8 c2 = record->itemCount;
        PadTriggerPopupItem *e2 = record->items;

        for (i = c2; i > 0; i--) {
            if (e2->flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                break;
            }
            e2++;
        }
        record->result = e2->id;
        record->flags |= PAD_TRIGGER_POPUP_ANSWERED;
        if (record->flags & PAD_TRIGGER_POPUP_CLOSE_WHEN_ANSWERED) {
            PlayUISound(SFX_MENU_SELECT);
        } else {
            PlayUISound(SFX_MENU_DECIDE);
        }
    }

    if ((record->flags & 0xC000) == 0xC000) {
        record->flags |= 2;
    }
    return 1;
}

/**
 * @note Address: 0x800BF0FC
 * @note Size: 0x850
 * @note Match: 100%
 *
 * The help popup's draw function (its callback's op 3, `textureId` being the
 * popup's texture). Draws the frame for `record->style` and each item's
 * icon, then the per-style caption (localized by GetLanguage) with its
 * title ornaments, then each item's text, in disabledColor when the item
 * is disabled and textColor otherwise. Styles 3-9 also get the highlight
 * bar behind the highlighted item, and styles 6-9 a marker per item that
 * shows whether that item's id is set in the save slot's
 * fuvObjectsShown mask. Returns 1 (drawn).
 */
s32 DrawHelpPopup(PadTriggerPopupRecord *record, s32 textureId) {
    AlignedMtx44 mtx;
    s32 textY;
    s32 itemIndex;
    s32 textX;
    s32 entryRow;
    s32 highlightedItem;

    Mtx44Identity(mtx.m);
    mtx.m[3][0] = record->pos.x;
    mtx.m[3][1] = record->pos.y;
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    BindTexture(textureId);
    SetPosS16TexVtxFormat();
    DrawNineSliceFrame(&g_helpPopupFrames[record->style], 2, record->style < 3 ? 0 : -1);

    for (entryRow = 0; entryRow < record->itemCount; entryRow++) {
        u8 entryKind = record->items[entryRow].icon;
        if ((s32) entryKind > 0) {
            DrawQuadOffsetXY(&g_helpPopupEntryKindRects[entryKind - 1], 1, 0x2E, entryRow * 0x18 + 0x33);
        }
    }

    SetFontAtlas(0);
    switch (record->style) {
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
        DrawTextGlyphs(196.0f, 11.0f, 1.0f, 0x1E6173FF, g_helpPopupTitleTexts[GetLanguage()], 0x12);
        textX = 0x4D;
        textY = 0x38;
        break;
    case 4:
        DrawNineSliceTitleOrnaments(3, 0xB, 0x1A, 4, 0x10D, 0xB, 0xF0, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs((g_helpPopupHelpTextXOffsets[GetLanguage()] + 0x64), 11.0f, 1.0f, 0x1E6173FF, g_helpPopupTexts5[GetLanguage()][3], 0x12);
        textX = 0x4D;
        textY = 0x38;
        break;
    case 5:
        DrawNineSliceTitleOrnaments(0xF, 0xB, 0x26, 4, 0x120, 0xB, 0x103, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(75.0f, 11.0f, 1.0f, 0x1E6173FF, g_helpPopupTexts5[GetLanguage()][4], 0x12);
        textX = 0x80;
        textY = 0x38;
        break;
    case 6:
    case 7:
    case 8:
        DrawNineSliceTitleOrnaments(0x62, 0xB, 0x79, 4, 0x10E, 0xB, 0xF1, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(161.0f, 11.0f, 1.0f, 0x1E6173FF, g_goodsCategoryNames[record->style - 6], 0x12);
        textX = 0x64;
        textY = 0x38;
        break;
    case 9:
        DrawNineSliceTitleOrnaments(0x59, 0xB, 0x70, 4, 0x117, 0xB, 0xFA, 4, 1);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs(152.0f, 11.0f, 1.0f, 0x1E6173FF, g_goodsCategoryNames[3], 0x12);
        textX = 0x64;
        textY = 0x38;
        break;
    case 10:
    case 11:
        DrawNineSliceTitleOrnaments(0x19, 0xB, 0x30, 4, 0x118, 0xB, 0xFA, 4, 1);
        DrawQuadOffsetXY(&g_helpPopupEntryKindRects[1], 1, 0x116, 0x2E);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        DrawTextGlyphs((g_helpPopupInfoTextXOffsets[GetLanguage()] + 0x80), 11.0f, 1.0f, 0x1E6173FF, g_helpPopupInfoTexts[GetLanguage()], 0x12);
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

    highlightedItem = -1;
    for (itemIndex = 0; itemIndex < record->itemCount; itemIndex++) {
        DrawTextGlyphs(textX, (textY + itemIndex * 0x18), 1.0f, (record->items[itemIndex].flags & PAD_TRIGGER_POPUP_ITEM_DISABLED) ? record->disabledColor : record->textColor, record->items[itemIndex].text, 0x12);
        if (record->items[itemIndex].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
            highlightedItem = itemIndex;
        }
    }

    SetPosS16TexVtxFormat();
    if ((record->style >= 3U) && (record->style < 0xAU)) {
        BindLoadedTexture(&g_selectScreenState.worldHub->texCache[3]);
        FlushChannelState();
        if (record->style == 5) {
            DrawQuadOffsetXY(&g_helpPopupRowRects[0], 1, 0x29, highlightedItem * 0x18);
        } else {
            DrawQuadOffsetY(&g_helpPopupRowRects[0], 1, highlightedItem * 0x18);
        }
        if (record->style >= 6U) {
            DrawHelpPopupItemMarkers(record);
        }
    }

    Mtx44Identity(mtx.m);
    SetChannelMtx(RS_MTX_MODEL, mtx.m);
    return 1;
}

/**
 * @note Address: 0x800BF0A8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * The help popup's callback: op 3 draws it with DrawHelpPopup,
 * and op 2 forwards the pad buttons to HandleHelpPopupInput unless flags bits
 * 0x1800 are set. Every other op returns 0.
 */
s32 HelpPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    if (op == 3) {
        return DrawHelpPopup(record, arg);
    }
    if (op == 2 && (record->flags & 0x1800) == 0) {
        return HandleHelpPopupInput(record, arg);
    }
    return 0;
}
