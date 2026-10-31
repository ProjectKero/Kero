#include <dolphin/types.h>
#include <stddef.h>

#include "game/SetupHelpPopupWidget.h"
#include "game/LocalizedText.h"
#include "game/PadTriggerPopup.h"
#include "game/HelpPopupCallback.h"
#include "game/FrontEnd.h"
#include "game/SaveSlotState.h"
#include "game/TextureCacheEntry.h"

/* The four categories of the hintSeen bitmap, named for the popup headings in
 * g_helpPopupStyleTexts (toys, objects, fashion, redecorating). */
#define HINT_TOYS_FIRST 0
#define HINT_TOYS_COUNT 10
#define HINT_OBJECTS_FIRST 10
#define HINT_OBJECTS_COUNT 10
#define HINT_FASHION_FIRST 20
#define HINT_FASHION_COUNT 6
#define HINT_MAKEOVER_FIRST 26
#define HINT_MAKEOVER_COUNT 8
#define HINT_RANGE(first, count) ((((s64) 1 << (count)) - 1) << (first))
#define HINT_RANGE_TOYS HINT_RANGE(HINT_TOYS_FIRST, HINT_TOYS_COUNT)
#define HINT_RANGE_OBJECTS HINT_RANGE(HINT_OBJECTS_FIRST, HINT_OBJECTS_COUNT)
#define HINT_RANGE_FASHION HINT_RANGE(HINT_FASHION_FIRST, HINT_FASHION_COUNT)
#define HINT_RANGE_MAKEOVER HINT_RANGE(HINT_MAKEOVER_FIRST, HINT_MAKEOVER_COUNT)
#define HINT_RANGE_ALL HINT_RANGE(0, HINT_MAKEOVER_FIRST + HINT_MAKEOVER_COUNT)

/* Adds a popup item for each of the `count` hints from `first` on that the
 * current save slot has seen, texts from `table`; the first one added is
 * the default selection (flag 8). */
static inline void AddHintListItems(PadTriggerPopupRecord *node, char **table, s32 first, s32 count) {
    s32 i;
    s32 matched = 0;

    for (i = 0; i < count; i++) {
        s32 bit = i + first;

        if (g_currentSaveSlot->hintSeen & ((s64) 1 << bit)) {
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
 * per-language table of hint lines.
 * - Kinds 7 and 9 set `lineStateMask` bits for hint groups the save's
 *   `hintSeen` bits show nothing of yet.
 * - Kinds 10-13 list one item per seen hint in their range, marking the
 *   first one.
 * - The other kinds add `lineCount` lines: 8 marks `focusIndex`'s line
 *   and 1 a masked line, which also pushes the focus past it.
 *   `recordCursor` numbers the item icons.
 * Every kind then installs HelpPopupCallback as the draw callback, places the
 * popup at (boxX, boxY) without sliding, sets its colors, and stores
 * `resourceSlot` when given. A kind above 16 skips the switch and uses
 * whatever the locals hold (there is no default case).
 *
 * Kinds 10-13 list the seen hints of one range each through
 * AddHintListItems.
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
        if (!(g_currentSaveSlot->hintSeen & HINT_RANGE_ALL)) {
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
        table = g_helpPopupStyleTexts;
        boxX = 0x9C;
        boxY = 0x98;
        lineCount = 4;
        if (!(g_currentSaveSlot->hintSeen & HINT_RANGE_TOYS)) {
            lineStateMask |= 1;
        }
        if (!(g_currentSaveSlot->hintSeen & HINT_RANGE_OBJECTS)) {
            lineStateMask |= 2;
        }
        if (!(g_currentSaveSlot->hintSeen & HINT_RANGE_FASHION)) {
            lineStateMask |= 4;
        }
        if (!(g_currentSaveSlot->hintSeen & HINT_RANGE_MAKEOVER)) {
            lineStateMask |= 8;
        }
        recordCursor = 0;
        break;
    }
    case 10:
        boxX = 0x7C;
        boxY = 0x50;
        AddHintListItems(node, g_hintItems00, HINT_TOYS_FIRST, HINT_TOYS_COUNT);
        node->style = 6;
        goto tail;
    case 11:
        boxX = 0x7C;
        boxY = 0x50;
        AddHintListItems(node, g_hintItems10, HINT_OBJECTS_FIRST, HINT_OBJECTS_COUNT);
        node->style = 7;
        goto tail;
    case 12:
        boxX = 0x7C;
        boxY = 0x80;
        AddHintListItems(node, g_hintItems20, HINT_FASHION_FIRST, HINT_FASHION_COUNT);
        node->style = 8;
        goto tail;
    case 13:
        boxX = 0x7C;
        boxY = 0x68;
        AddHintListItems(node, g_hintItems26, HINT_MAKEOVER_FIRST, HINT_MAKEOVER_COUNT);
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
