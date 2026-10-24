#include <dolphin/types.h>
#include <dolphin/pad.h>
#include <stddef.h>

#include "game/ApplyCustomizationEntry.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ThrowResult.h"
#include "game/PlayUISound.h"
#include "game/ChampionLevel.h"
#include "game/Scene.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/DrawQuad.h"
#include "game/Font.h"
#include "game/ResourceSlotTable.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/TevSlotOption.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/LevelTransitionParams.h"
#include "game/SaveSlotState.h"
#include "game/LayoutGlyphCells.h"
#include "dolphin/gx/GXEnum.h"
#include "game/ApproachValue.h"
#include "game/ThrowResultScreen.h"
#include "game/MTRandom.h"


/* The signature confirmed via disasm: a 4-float "approach" integrator
 * (current@0, target@4, rate@8, threshold@0xC) - if |target-current| is
 * still past the threshold, nudges current toward target by rate and
 * returns TRUE; otherwise snaps current to target and returns FALSE. */


TexturedRect g_throwMarkerBoardRect = { 0, 0, 640, 480, 0, 0, 16384, -4096 };

TexturedRect g_stackedPanelRects[2] = {
    { 0, 0, 224, 48, 0, 9216, 7168, 15360 },
    { 0, 0, 224, 40, 7168, 9216, 14336, 14336 },
};

TexturedRect g_stackedPanelForegroundRect = { 0, 0, 216, 88, 2816, 10240, 9728, 15872 };

TexturedRect g_smallFrameRects[3] = {
    { 1, 1, 24, 55, 11808, 128, 12544, 7040 },
    { 0, 1, 8, 55, 12544, 128, 12800, 7040 },
    { 0, 1, 23, 55, 12832, 128, 13568, 7040 },
};

TexturedRect g_iconFrameRects[3] = {
    { 1, 1, 24, 47, 14368, 4672, 15104, 7616 },
    { 0, 1, 8, 47, 15104, 4672, 15360, 7616 },
    { 0, 1, 23, 47, 15392, 4672, 16128, 7616 },
};

TexturedRect g_frameIconsWhenSet[2] = {
    { 1, 1, 87, 23, 32, 10304, 2784, 11712 },
    { 1, 1, 87, 23, 32, 11840, 2784, 13248 },
};

TexturedRect g_frameIconsUnlessOne[2] = {
    { 1, 1, 87, 23, 32, 13376, 2784, 14784 },
    { 1, 1, 87, 23, 32, 14912, 2784, 16320 },
};

TexturedRect g_wideFrameRects[3] = {
    { 0, 0, 368, 32, 0, 0, 11776, 4096 },
    { 0, 0, 368, 8, 0, 4096, 11776, 5120 },
    { 0, 0, 368, 32, 0, 5120, 11776, 9216 },
};

TexturedRect g_wideFrameForegroundRects[2] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 360, 80, 0, 0, 11520, 5120 },
};

TexturedRect g_splitFrameRects[6] = {
    { 0, 0, 200, 32, 0, 0, 6400, 4096 },
    { 0, 0, 200, 8, 0, 4096, 6400, 5120 },
    { 0, 0, 200, 32, 0, 5120, 6400, 9216 },
    { 0, 0, 32, 32, 13568, 0, 14592, 4096 },
    { 0, 0, 32, 8, 13568, 4096, 14592, 5120 },
    { 0, 0, 32, 32, 13568, 5120, 14592, 9216 },
};

TexturedRect g_splitFrameForegroundRects[10] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 228, 80, 0, 5120, 7296, 10240 },
    { 0, 0, 8, 64, 15360, 0, 15616, 8192 },
    { 0, 0, 24, 64, 15616, 0, 16384, 8192 },
    { 0, 0, 24, 32, 15616, 8192, 16384, 12288 },
    { 0, 0, 24, 32, 15616, 12288, 16384, 16384 },
    { 0, 0, 8, 32, 15360, 12288, 15616, 16384 },
    { 0, 0, 24, 32, 14592, 12288, 15360, 16384 },
    { 0, 0, 24, 32, 14592, 8192, 15360, 12288 },
    { 0, 0, 24, 64, 14592, 0, 15360, 8192 },
};

TexturedRect g_windowFrameRects[10] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 7, 64, 13568, 0, 13792, 4096 },
    { 0, 0, 32, 64, 13824, 0, 14848, 4096 },
    { 0, 0, 32, 7, 13824, 4096, 14848, 4544 },
    { 0, 0, 32, 32, 14848, 2048, 15872, 4096 },
    { 0, 0, 7, 32, 15872, 0, 16096, 2048 },
    { 0, 0, 32, 32, 14848, 0, 15872, 2048 },
    { 0, 0, 32, 7, 11520, 4096, 12544, 4544 },
    { 0, 0, 64, 64, 11520, 0, 13568, 4096 },
    { 0, 0, 32, 32, 14336, 7680, 15360, 9728 },
};

TexturedRect g_offsetQuadRect = { 0, 0, 72, 96, 12032, 4608, 14336, 10752 };

TexturedRect g_throwMarkerIcons[18] = {
    { 0, 0, 48, 48, 0, 0, 1536, 6144 },
    { 0, 0, 48, 48, 1536, 0, 3072, 6144 },
    { 0, 0, 48, 48, 3072, 0, 4608, 6144 },
    { 0, 0, 48, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 48, 48, 6144, 0, 7680, 6144 },
    { 0, 0, 48, 48, 7680, 0, 9216, 6144 },
    { 0, 0, 48, 48, 9216, 0, 10752, 6144 },
    { 0, 0, 48, 48, 10752, 0, 12288, 6144 },
    { 0, 0, 48, 48, 12288, 0, 13824, 6144 },
    { 0, 0, 48, 48, 0, 6144, 1536, 12288 },
    { 0, 0, 48, 48, 1536, 6144, 3072, 12288 },
    { 0, 0, 48, 48, 3072, 6144, 4608, 12288 },
    { 0, 0, 48, 48, 4608, 6144, 6144, 12288 },
    { 0, 0, 48, 48, 6144, 6144, 7680, 12288 },
    { 0, 0, 48, 48, 7680, 6144, 9216, 12288 },
    { 0, 0, 48, 48, 9216, 6144, 10752, 12288 },
    { 0, 0, 48, 48, 10752, 6144, 12288, 12288 },
    { 0, 0, 48, 48, 12288, 6144, 13824, 12288 },
};

TexturedRect g_throwResultCornerRectA = { 0, 0, 64, 64, 12288, 0, 16384, 8192 };

TexturedRect g_throwResultCornerRectB = { 0, 0, 48, 56, 14848, 12800, 16384, 16384 };

ThrowMarkerEntry g_throwMarkerDraws[8] = {
    { DrawStackedPanelForeground, DrawStackedPanel },
    { DrawFrameWithIconWhenSet, DrawSmallFrame },
    { DrawFrameWithIconUnlessOne, DrawSmallFrame },
    { DrawWideFrameForeground, DrawWideFrame },
    { DrawSplitFrameForeground, DrawSplitFrame },
    { DrawOffsetQuadWithScroll, NULL },
    { DrawWindowFrame, DrawWindowFrameBackground },
    { DrawAlphaBlendedOffsetQuad, NULL },
};

/* What the throw-result board's A button does with stocked item `slot`
 * (the action prompt shown for it): 0 feed it to a frog, 1 use it,
 * 2 take it off the list (the last item used), 3 swap it, 4 nothing (an
 * empty slot). `item` is the item number, `lastUsed` the slot of the last
 * item used, -1 for none. */
static inline s32 GetItemActionKind(u8 slot) {
    s32 item;
    s32 lastUsed;
    s32 kind;

    item = g_levelData->playerStates[g_levelData->activePlayer].stockedItems[slot] - 1;
    lastUsed = g_levelData->playerStates[g_levelData->activePlayer].thrownCount - 1;
    if (item < 0) {
        kind = 4;
    } else if (item < 3) {
        kind = 0;
    } else if (lastUsed < 0) {
        kind = 1;
    } else if (lastUsed == slot) {
        kind = 2;
    } else {
        kind = 3;
    }
    return kind;
}

/* The active player's record. */
static inline PlayerState *GetActivePlayerState(void) {
    return &g_levelData->playerStates[g_levelData->activePlayer];
}

/* Lays out the eight tween slots: the first five 0x96 apart from x = 20,
 * the rest 0x118 apart from x = 40. */
static inline void LayOutThrowResultSlots(ThrowResultScreen *screen) {
    s32 i;
    ApproachValue *slot;
    f32 x;

    slot = screen->slots[0];
    for (i = 0; i < 5; i++, slot += 5) {
        x = (0x14 + i * 0x96);
        slot[0].target = x;
        slot[0].current = x;
        slot[1].target = 460.0f;
        slot[1].current = 460.0f;
        slot[2].target = 0.0f;
        slot[2].current = 0.0f;
        slot[3].target = 0.0f;
        slot[3].current = 0.0f;
        slot[3].rate = 0.0f;
        slot[2].rate = 0.0f;
        slot[1].rate = 0.0f;
        slot[0].rate = 0.0f;
        slot[1].threshold = 1.0f;
        slot[0].threshold = 1.0f;
        slot[2].threshold = 0.015625f;
        slot[3].threshold = 0.001f;
    }
    for (; i < 8; i++, slot += 5) {
        x = ((i - 5) * 0x118 + 0x28);
        slot[0].target = x;
        slot[0].current = x;
        slot[1].target = 400.0f;
        slot[1].current = 400.0f;
        slot[2].target = 0.0f;
        slot[2].current = 0.0f;
        slot[4].target = 0.0f;
        slot[4].current = 0.0f;
        slot[3].rate = 0.0f;
        slot[2].rate = 0.0f;
        slot[1].rate = 0.0f;
        slot[0].rate = 0.0f;
        slot[4].threshold = 1.0f;
        slot[1].threshold = 1.0f;
        slot[0].threshold = 1.0f;
        slot[2].threshold = 0.015625f;
        slot[3].threshold = 0.001f;
        slot[4].rate = 0.3f;
    }
    slot[4].target = 0.0f;
    slot[4].current = 0.0f;
    slot[4].threshold = 1.0f;
    slot[1].threshold = 1.0f;
    slot[0].threshold = 1.0f;
    slot[2].threshold = 0.015625f;
    slot[3].threshold = 0.001f;
    slot[2].current = 0.0f;
    slot[2].target = 1.0f;
    slot[1].rate = 0.3f;
    slot[0].rate = 0.3f;
    slot[3].rate = 0.0f;
    slot[2].rate = 0.1f;
    slot[4].rate = 0.3f;
}

/**
 * @note Address: 0x8006D70C
 * @note Size: 0x4F4
 * @note Match: 100%
 *
 * Sets the throw-result board `screen` (ctx+0x808) to its resting layout: the
 * screen positions, scales and fades of its widgets in pairs of a current
 * value and its target, followed by the eight tween slots from +0x558 (0x50
 * bytes each, the first five laid out 0x96 apart from x = 20, the rest
 * 0x118 apart from x = 40). Board layout kind (+0xA) is 1 when the active
 * player's record is in use or the level was left for reason 2, 4 or 5, and
 * 0 otherwise; the two kinds differ in the position and size of the top
 * widgets.
 *
 * The slots are laid out by an inline (LayOutThrowResultSlots): its counter
 * is a temporary, so the backend's value numbering gives it the zero just
 * stored to the fade alphas, as retail does.
 */
void ResetThrowResultBoardLayout(ThrowResultScreen *screen) {
    f32 x;

    if (g_levelData->playerStates[g_levelData->activePlayer].strokeIndex != 0 || (u8) (g_levelTransitionParams.exitReason - 4) <= 1 || g_levelTransitionParams.exitReason == 2) {
        screen->layoutKind = 1;
        x = 211.0f + screen->field00C * 0x43;
        screen->slots[8][0].target = x;
        screen->slots[8][0].current = x;
        screen->slots[8][1].target = 281.0f;
        screen->slots[8][1].current = 281.0f;
        screen->pairs[0][0].target = -250.0f;
        screen->pairs[0][0].current = -250.0f;
        screen->pairs[0][1].target = 106.0f;
        screen->pairs[0][1].current = 106.0f;
        screen->pairs[0][1].threshold = 1.0f;
        screen->pairs[0][0].threshold = 1.0f;
        screen->pairs[1][0].target = 650.0f;
        screen->pairs[1][0].current = 650.0f;
        screen->pairs[1][1].target = 126.0f;
        screen->pairs[1][1].current = 126.0f;
        screen->pairs[1][1].threshold = 1.0f;
        screen->pairs[1][0].threshold = 1.0f;
        screen->pairs[2][0].current = 650.0f;
        screen->pairs[2][0].current = 650.0f;
        screen->pairs[2][1].current = 500.0f;
        screen->pairs[2][1].current = 500.0f;
        screen->pairs[2][1].threshold = 1.0f;
        screen->pairs[2][0].threshold = 1.0f;
    } else {
        screen->layoutKind = 0;
        screen->slots[8][0].target = 371.0f;
        screen->slots[8][0].current = 371.0f;
        x = 271.0f + screen->field00B * 0x35;
        screen->slots[8][1].target = x;
        screen->slots[8][1].current = x;
        screen->pairs[0][0].target = 206.0f;
        screen->pairs[0][0].current = 206.0f;
        screen->pairs[0][1].target = -150.0f;
        screen->pairs[0][1].current = -150.0f;
        screen->pairs[0][1].threshold = 1.0f;
        screen->pairs[0][0].threshold = 1.0f;
        screen->pairs[1][0].target = 244.0f;
        screen->pairs[1][0].current = 244.0f;
        screen->pairs[1][1].target = 500.0f;
        screen->pairs[1][1].current = 500.0f;
        screen->pairs[1][1].threshold = 1.0f;
        screen->pairs[1][0].threshold = 1.0f;
        screen->pairs[2][0].target = 244.0f;
        screen->pairs[2][0].current = 244.0f;
        screen->pairs[2][1].target = 500.0f;
        screen->pairs[2][1].current = 500.0f;
        screen->pairs[2][1].threshold = 1.0f;
        screen->pairs[2][0].threshold = 1.0f;
    }
    screen->pairs[3][0].target = 650.0f;
    screen->pairs[3][0].current = 650.0f;
    screen->pairs[3][1].target = 207.0f;
    screen->pairs[3][1].current = 207.0f;
    screen->pairs[3][1].threshold = 1.0f;
    screen->pairs[3][0].threshold = 1.0f;
    screen->pairs[6][0].target = -450.0f;
    screen->pairs[6][0].current = -450.0f;
    screen->pairs[6][1].target = 298.0f;
    screen->pairs[6][1].current = 298.0f;
    screen->pairs[6][1].threshold = 1.0f;
    screen->pairs[6][0].threshold = 1.0f;
    screen->pairs[7][0].target = 9.0f;
    screen->pairs[7][0].current = 9.0f;
    screen->pairs[7][1].target = -20.0f;
    screen->pairs[7][1].current = -20.0f;
    screen->pairs[7][1].threshold = 1.0f;
    screen->pairs[7][0].threshold = 1.0f;
    screen->pairs[5][0].target = 9.0f;
    screen->pairs[5][0].current = 9.0f;
    screen->pairs[5][1].target = -20.0f;
    screen->pairs[5][1].current = -20.0f;
    screen->pairs[5][1].threshold = 1.0f;
    screen->pairs[5][0].threshold = 1.0f;
    screen->pairs[4][0].target = 650.0f;
    screen->pairs[4][0].current = 650.0f;
    screen->pairs[4][1].target = 207.0f;
    screen->pairs[4][1].current = 207.0f;
    screen->pairs[4][1].threshold = 1.0f;
    screen->pairs[4][0].threshold = 1.0f;
    screen->fades[0].rate = 0.0f;
    screen->fades[0].target = 0.0f;
    screen->fades[0].current = 0.0f;
    screen->fades[0].threshold = 0.003921569f;
    screen->fadeAlpha[0] = 0;
    screen->fades[1].rate = 0.0f;
    screen->fades[1].target = 0.0f;
    screen->fades[1].current = 0.0f;
    screen->fades[1].threshold = 0.003921569f;
    screen->fadeAlpha[1] = 0;
    screen->fades[2].rate = 0.0f;
    screen->fades[2].target = 0.0f;
    screen->fades[2].current = 0.0f;
    screen->fades[2].threshold = 0.003921569f;
    screen->fadeAlpha[2] = 0;
    screen->fades[0].target = 0.5f;
    screen->fades[0].rate = 0.3f;
    LayOutThrowResultSlots(screen);
}

/**
 * @note Address: 0x8006D57C
 * @note Size: 0x190
 * @note Match: 100%
 *
 * Sets up the throw-result screen's record `screen` (the one at ctx+0x808):
 * lays out the seven action prompts of the language's VS-setup string table
 * (the five item actions, then the two frog actions; strings 13 to 19) into
 * its seven glyph blocks of 0xC0 bytes from +0x18, keeping each block's cell
 * count at +0xE. Every player record (four, 0xA0 bytes apart from
 * g_levelData+0x14) then has its thrownCount (+0x77) and frogInPlay (+0x7C)
 * cleared, and the first free one (its +3 byte zero) gets the current save
 * slot's look bytes and its three preset bytes when the level was left for
 * reason 0, 1 or 3. Finally runs ResetThrowResultBoardLayout on `screen` and clears its first
 * two words.
 */
void InitThrowResultScreen(ThrowResultScreen *screen) {
    PlayerState *record;
    PlayerState *freeRecord = NULL;
    SaveSlotData *slot = g_currentSaveSlot;
    s32 i;

    /* the five item prompts are followed directly by the two frog prompts */
    for (i = 0; i < 7; i++) {
        screen->promptCellCounts[i] = LayoutGlyphCells(screen->prompts[i], (char *) g_activeVsSetupStringTable->actionPrompt[i], 0x42, 0x14);
    }
    record = g_levelData->playerStates;
    for (i = 0; i < 4; i++, record++) {
        if (freeRecord == NULL && record->character == 0) {
            freeRecord = record;
        }
        record->thrownCount = 0;
        record->frogInPlay = 0;
    }
    switch (g_levelTransitionParams.exitReason) {
    case 2:
        break;
    case 0:
    case 1:
    case 3:
        if (freeRecord != NULL) {
            freeRecord->stockedItems[0] = slot->stockedItems[0];
            freeRecord->stockedItems[1] = slot->stockedItems[1];
            freeRecord->stockedItems[2] = slot->stockedItems[2];
            freeRecord->stockedItems[3] = slot->stockedItems[3];
            freeRecord->stockedItems[4] = slot->stockedItems[4];
            freeRecord->frogIds[0] = slot->partyFrogs[0];
            freeRecord->frogIds[1] = slot->partyFrogs[1];
            freeRecord->frogIds[2] = slot->partyFrogs[2];
        }
        break;
    }
    ResetThrowResultBoardLayout(screen);
    screen->field004 = 0;
    screen->field000 = 0;
}

/**
 * @note Address: 0x8006D49C
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * When a level is left for reason 0, 1, 3 or 7, copies the customization
 * bytes (+0x71..+0x75) of the first of the four player records (0xA0 bytes
 * each, from g_levelData+0x14) whose byte +3 is clear into the current save
 * slot's `look`. `screen` is not read; callers pass their level's throw
 * result screen.
 */
void CopyPlayerCustomization(ThrowResultScreen *screen) {
    PlayerState *found = NULL;
    PlayerState *rec = g_levelData->playerStates;
    SaveSlotData *slot = g_currentSaveSlot;
    s32 i;

    for (i = 0; i < 4; i++, rec++) {
        if (found == NULL && rec->character == 0) {
            found = rec;
        }
    }
    switch (g_levelTransitionParams.exitReason) {
    case 0:
    case 1:
    case 3:
    case 7:
        if (found != NULL) {
            slot->stockedItems[0] = found->stockedItems[0];
            slot->stockedItems[1] = found->stockedItems[1];
            slot->stockedItems[2] = found->stockedItems[2];
            slot->stockedItems[3] = found->stockedItems[3];
            slot->stockedItems[4] = found->stockedItems[4];
        }
        break;
    }
}

/**
 * @note Address: 0x8006D15C
 * @note Size: 0x340
 * @note Match: 100%
 *
 * Opens the throw-result board's stocked item list (phase 1, layout kind
 * 1): slides the board widgets to their item-list positions, lays the
 * five item slots out 0x43 apart from x = 0xB4 with randomly jittered
 * ease rates, moves the cursor to the selected item, and shows the "no
 * item" and thrown-count markers as they apply.
 */
void OpenThrowResultItemList(ThrowResultScreen *screen) {
    s32 pos;
    ApproachValue *entry;
    s32 i;

    screen->phase = 1;
    screen->layoutKind = 1;
    screen->pairs[0][0].target = 126.0f;
    screen->pairs[0][1].target = 106.0f;
    screen->pairs[0][1].rate = 0.4f;
    screen->pairs[0][0].rate = 0.4f;
    screen->pairs[1][0].target = 345.0f;
    screen->pairs[1][1].target = 126.0f;
    screen->pairs[1][1].rate = 0.3f;
    screen->pairs[1][0].rate = 0.3f;
    screen->pairs[2][0].target = 244.0f;
    screen->pairs[2][1].target = 500.0f;
    screen->pairs[2][1].rate = 0.5f;
    screen->pairs[2][0].rate = 0.5f;
    screen->pairs[3][0].current = 650.0f;
    screen->pairs[3][1].current = 207.0f;
    screen->pairs[3][0].target = 136.0f;
    screen->pairs[3][1].target = 207.0f;
    screen->pairs[3][1].rate = 0.3f;
    screen->pairs[3][0].rate = 0.3f;
    screen->pairs[6][0].current = -450.0f;
    screen->pairs[6][1].current = 298.0f;
    screen->pairs[6][0].target = 96.0f;
    screen->pairs[6][1].target = 298.0f;
    screen->pairs[6][1].rate = 0.2f;
    screen->pairs[6][0].rate = 0.2f;

    entry = screen->slots[0];
    for (i = 0, pos = 0xB4; i < 5; i++) {
        f32 posF = pos;
        entry[0].target = posF;
        entry[0].current = posF;
        entry[1].current = 20.0f;
        entry[1].target = 247.0f;
        entry[2].target = 1.0f;
        entry[1].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.2f;
        entry[2].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.2f;
        entry[4].target = 255.0f;
        pos += 0x43;
        entry += 5;
    }

    screen->slots[8][0].target = 211.0f + screen->field00C * 0x43;
    screen->slots[8][1].target = 281.0f;
    screen->slots[8][4].target = 255.0f;

    if (GetItemActionKind(screen->field00C) == 4) {
        screen->fades[2].target = 1.0f;
        screen->fades[2].rate = 0.4f;
    } else {
        screen->fades[2].target = 0.0f;
        screen->fades[2].rate = 0.3f;
    }

    {
        LevelData *level = g_levelData;
        s32 thrownCount = level->playerStates[level->activePlayer].thrownCount;

        if (thrownCount != 0) {
            f32 v = (((thrownCount - 1) * 0x43) + 9);
            screen->fades[1].target = 1.0f;
            screen->fades[1].rate = 0.4f;
            screen->pairs[7][0].current = screen->pairs[7][0].target = v;
        } else {
            screen->fades[1].target = 0.0f;
            screen->fades[1].rate = 0.3f;
        }
    }
}

/**
 * @note Address: 0x8006CE34
 * @note Size: 0x328
 * @note Match: 100%
 *
 * Opens the throw-result board's frog list (phase 2, layout kind 2):
 * slides the board widgets to their frog-list positions, lays the three
 * frog slots out with randomly jittered ease rates, moves the cursor to
 * the selected frog, and marks the frog in play.
 */
void OpenThrowResultFrogList(ThrowResultScreen *screen) {

    screen->phase = 2;
    screen->layoutKind = 2;
    screen->pairs[0][0].target = 126.0f;
    screen->pairs[0][1].target = 106.0f;
    screen->pairs[0][1].rate = 0.4f;
    screen->pairs[0][0].rate = 0.4f;
    screen->pairs[2][0].target = 345.0f;
    screen->pairs[2][1].target = 126.0f;
    screen->pairs[2][1].rate = 0.3f;
    screen->pairs[2][0].rate = 0.3f;
    screen->pairs[1][0].target = 244.0f;
    screen->pairs[1][1].target = 500.0f;
    screen->pairs[1][1].rate = 0.5f;
    screen->pairs[1][0].rate = 0.5f;
    screen->pairs[4][0].current = 650.0f;
    screen->pairs[4][1].current = 207.0f;
    screen->pairs[4][0].target = 207.0f;
    screen->pairs[4][1].target = 207.0f;
    screen->pairs[4][1].rate = 0.3f;
    screen->pairs[4][0].rate = 0.3f;
    screen->pairs[6][0].current = -450.0f;
    screen->pairs[6][1].current = 298.0f;
    screen->pairs[6][0].target = 136.0f;
    screen->pairs[6][1].target = 298.0f;
    screen->pairs[6][1].rate = 0.2f;
    screen->pairs[6][0].rate = 0.2f;
    screen->slots[5][0].target = 251.0f;
    screen->slots[5][0].current = 251.0f;
    screen->slots[5][1].current = 20.0f;
    screen->slots[5][1].target = 247.0f;
    screen->slots[5][2].target = 1.0f;

    screen->slots[5][1].rate = 9.155553e-06f * (MTRandom() & 0x7FFF) + 0.2f;
    screen->slots[5][2].rate = 9.155553e-06f * (MTRandom() & 0x7FFF) + 0.2f;

    screen->slots[5][4].target = 255.0f;
    screen->slots[6][0].target = 318.0f;
    screen->slots[6][0].current = 318.0f;
    screen->slots[6][1].current = 20.0f;
    screen->slots[6][1].target = 247.0f;
    screen->slots[6][2].target = 1.0f;

    screen->slots[6][1].rate = 9.155553e-06f * (MTRandom() & 0x7FFF) + 0.2f;
    screen->slots[6][2].rate = 9.155553e-06f * (MTRandom() & 0x7FFF) + 0.2f;

    screen->slots[6][4].target = 255.0f;
    screen->slots[7][0].target = 385.0f;
    screen->slots[7][0].current = 385.0f;
    screen->slots[7][1].current = 20.0f;
    screen->slots[7][1].target = 247.0f;
    screen->slots[7][2].target = 1.0f;

    screen->slots[7][1].rate = 9.155553e-06f * (MTRandom() & 0x7FFF) + 0.2f;
    screen->slots[7][2].rate = 9.155553e-06f * (MTRandom() & 0x7FFF) + 0.2f;

    screen->slots[7][4].target = 255.0f;
    screen->slots[8][0].target = 282.0f + screen->field00D * 0x43;
    screen->slots[8][1].target = 281.0f;

    {
        if (screen->field00D == GetActivePlayerState()->frogInPlay) {
            screen->fades[2].target = 1.0f;
            screen->fades[2].rate = 0.4f;
        } else {
            screen->fades[2].target = 0.0f;
            screen->fades[2].rate = 0.3f;
        }
    }

    {
        LevelData *level = g_levelData;
        f32 v = ((level->playerStates[level->activePlayer].frogInPlay * 0x43) + 9);
        screen->pairs[5][0].target = v;
        screen->pairs[5][0].current = v;
    }
}

/**
 * @note Address: 0x8006CCF0
 * @note Size: 0x144
 * @note Match: 100%
 *
 * Starts the throw-result screen on the record `screen` (ctx+0x808 of the
 * attract/level state): clears its +0xB..+0xD bytes, has ResetThrowResultBoardLayout set up
 * its later phase, then either resets the layout through
 * OpenThrowResultItemList (when the active player's record has byte
 * +0x14 set, or the level was left for reason 2, 4 or 5) or lays out the
 * caption board at its resting positions. Finally sets up the pad's repeat
 * state, marks the screen started and plays UI sound 0x187.
 *
 * The active player's sub-record (the 0xA0-byte records start at
 * g_levelData+0x14 in this view) is indexed as an array of 0xA0-byte rows:
 * that spelling keeps the +0x14 as a displacement like retail. NonMatching
 * only for the int-to-float bias double, which lives in the pool shared
 * with the neighbouring throw-result functions.
 */
void StartThrowResultScreen(ThrowResultScreen *screen) {

    screen->field00D = 0;
    screen->field00C = 0;
    screen->field00B = 0;
    ResetThrowResultBoardLayout(screen);
    if (g_levelData->playerStates[g_levelData->activePlayer].strokeIndex != 0 ||
        (u8) (g_levelTransitionParams.exitReason - 4) <= 1 || g_levelTransitionParams.exitReason == 2) {
        OpenThrowResultItemList(screen);
    } else {
        screen->phase = 0;
        screen->pairs[0][0].target = 206.0f;
        screen->pairs[0][1].target = 125.0f;
        screen->pairs[0][1].rate = 0.1f;
        screen->pairs[0][0].rate = 0.1f;
        screen->pairs[1][0].target = 244.0f;
        screen->pairs[1][1].target = 223.0f;
        screen->pairs[1][1].rate = 0.3f;
        screen->pairs[1][0].rate = 0.3f;
        screen->pairs[2][0].target = 244.0f;
        screen->pairs[2][1].target = 276.0f;
        screen->pairs[2][1].rate = 0.2f;
        screen->pairs[2][0].rate = 0.2f;
        screen->slots[8][0].target = 371.0f;
        screen->slots[8][1].target = 271.0f + screen->field00B * 0x35;
        screen->slots[8][4].target = 255.0f;
    }
    ConfigurePadRepeatState(1, 0xF, 8, 4);
    screen->started = 1;
    PlayUISound(0x187);
}

/**
 * @note Address: 0x8006CB7C
 * @note Size: 0x174
 * @note Match: 100%
 *
 * Steps 3 independent accumulators forward by `dt` in fixed
 * `0.033333335f` (~1/30s) increments, each running until its own
 * accumulator drops to 0.0f:
 * 1. Every tick, calls `TickApproachIntegratorWidget` on 5 approach-integrators (0x10
 *    bytes apart) in each of 9 groups (0x50 bytes apart) starting at
 *    `ctx+0x558` - a 9x5 grid of value-approach integrators.
 * 2. Every tick, calls `TickApproachIntegratorWidget` on 2 approach-integrators (0x10
 *    bytes apart) in each of 8 groups (0x20 bytes apart) starting at
 *    `ctx+0x828`.
 * 3. Every tick, calls `TickApproachIntegratorWidget` on 3 approach-integrators (0x10
 *    bytes apart) starting at `ctx+0x92C`, and after each call reads
 *    that integrator's own current value back out, scales it by
 *    `255.0f` (255.0f, the UNORM8 color-channel scale), and
 *    stores the truncated result as a byte into `screen[0x928 + i]` -
 *    3 quantized RGB color-channel bytes derived from 3 smoothly-
 *    animated float channels.
 *
 * The outer `threshold`/`step`/`acc` locals must stay declared in
 * that order, and the 3rd block needs its own separate
 * `blockStep`/`blockThreshold` locals rather than reusing the outer
 * pair - both are load-bearing register-allocation constraints, not
 * style choices.
 */
void TickThrowResultApproachValues(ThrowResultScreen *screen, f32 dt) {
    f32 threshold;
    f32 step;
    f32 acc;

    acc = dt;
    step = 0.033333335f;
    threshold = 0.0f;
    while (acc > threshold) {
        s32 i = 0;
        ApproachValue *group = screen->slots[0];

        for (; i < 9; i++) {
            TickApproachIntegratorWidget(&group[0]);
            TickApproachIntegratorWidget(&group[1]);
            TickApproachIntegratorWidget(&group[2]);
            TickApproachIntegratorWidget(&group[3]);
            TickApproachIntegratorWidget(&group[4]);
            group += 5;
        }
        acc -= step;
    }

    acc = dt;
    step = 0.033333335f;
    threshold = 0.0f;
    while (acc > threshold) {
        s32 i = 0;
        ApproachValue *group = screen->pairs[0];

        for (; i < 8; i++) {
            TickApproachIntegratorWidget(&group[0]);
            TickApproachIntegratorWidget(&group[1]);
            group += 2;
        }
        acc -= step;
    }

    {
        f32 scale = 255.0f;
        f32 blockStep = 0.033333335f;
        f32 blockThreshold = 0.0f;
        while (dt > blockThreshold) {
            s32 i = 0;
            ApproachValue *entry = screen->fades;

            for (; i < 3; i++) {
                TickApproachIntegratorWidget(entry);
                screen->fadeAlpha[i] = scale * entry->current;
                entry++;
            }
            dt -= blockStep;
        }
    }
}

/**
 * @note Address: 0x8006CAF4
 * @note Size: 0x88
 * @note Match: 100%
 *
 * `screen` is dead (retail's own body overwrites r3 before ever reading it).
 * Calls SetTexturedQuadState(1), then draws both rects of
 * `g_stackedPanelRects` (a 2-element array) via DrawQuadOffsetXY, each with
 * the same truncated (round-toward-zero) offsets read from `board[0]`/
 * `board[4]` (except the 2nd call's dy offset has 0x30 added). One of g_throwMarkerDraws' entries.
 */
void DrawStackedPanel(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 dx = board[0];
    s32 dy = board[4];

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_stackedPanelRects[0], 1, dx, dy);
    DrawQuadOffsetXY(&g_stackedPanelRects[1], 1, dx, dy + 0x30);
}

/**
 * @note Address: 0x8006CA88
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * `screen` is dead (retail's own body overwrites r3 before ever reading it).
 * Calls SetTexturedQuadState(1), then draws `g_stackedPanelForegroundRect` via
 * DrawQuadOffsetXY(&g_stackedPanelForegroundRect, 1, b[0], b[4]) - the 2
 * float-to-int truncated (round-toward-zero) offsets read from `board`.
 * One of g_throwMarkerDraws' entries.
 */
void DrawStackedPanelForeground(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 dx = board[0];
    s32 dy = board[4];

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_stackedPanelForegroundRect, 1, dx, dy);
}

/**
 * @note Address: 0x8006C9C8
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * A three-piece frame (left cap, 0x68-wide strip, right cap) placed one pixel
 * up and left of the truncated x/y in `board[0]`/`board[4]`. `screen` is dead.
 */
void DrawSmallFrame(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 y;
    s32 x;
    s32 right;

    x = (s32) board[0] - 1;
    y = (s32) board[4] - 1;

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_smallFrameRects[0], 1, x, y);
    right = x + 0x80;
    DrawQuadAtCorners(&g_smallFrameRects[1], 1, x + 0x18, y + 1, right, y + 0x37);
    DrawQuadOffsetXY(&g_smallFrameRects[2], 1, right, y);
}

/**
 * @note Address: 0x8006C8D0
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * The same three-piece frame as DrawFrameWithIconUnlessOne, with an icon that is the first
 * picture when the byte at a[0xB] is 0 and the second otherwise.
 */
void DrawFrameWithIconWhenSet(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 x = board[0];
    s32 y = board[4];
    s32 right;

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_iconFrameRects[0], 1, x, y);
    right = x + 0x78;
    DrawQuadAtCorners(&g_iconFrameRects[1], 1, x + 0x18, y + 1, right, y + 0x2F);
    DrawQuadOffsetXY(&g_iconFrameRects[2], 1, right, y);
    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_frameIconsWhenSet[((ThrowResultScreen *) screen)->field00B != 0], 1, x + 0x1C, y + 0xC);
}

/**
 * @note Address: 0x8006C7D4
 * @note Size: 0xFC
 * @note Match: 100%
 *
 * A three-piece frame (left cap, strip, right cap) with an icon on it: the
 * icon is the second picture unless the byte at a[0xB] is 1.
 */
void DrawFrameWithIconUnlessOne(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 x = board[0];
    s32 y = board[4];
    s32 right;

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_iconFrameRects[0], 1, x, y);
    right = x + 0x78;
    DrawQuadAtCorners(&g_iconFrameRects[1], 1, x + 0x18, y + 1, right, y + 0x2F);
    DrawQuadOffsetXY(&g_iconFrameRects[2], 1, right, y);
    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_frameIconsUnlessOne[((ThrowResultScreen *) screen)->field00B != 1], 1, x + 0x1C, y + 0xC);
}

/**
 * @note Address: 0x8006C71C
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * A three-piece wide frame (top cap, a 0x170-wide strip, bottom cap) placed
 * from the truncated x/y in `board[0]`/`board[4]`. `screen` is dead.
 */
void DrawWideFrame(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 bottom;
    s32 x = board[0];
    s32 y = board[4];

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_wideFrameRects[0], 1, x, y);
    bottom = y + 0x38;
    DrawQuadAtCorners(&g_wideFrameRects[1], 1, x, y + 0x20, x + 0x170, bottom);
    DrawQuadOffsetXY(&g_wideFrameRects[2], 1, x, bottom);
}

/**
 * @note Address: 0x8006C68C
 * @note Size: 0x90
 * @note Match: 100%
 *
 * Byte-shape twin of DrawSplitFrameForeground:
 * `screen` is dead. Calls SetTexturedQuadState(1), then draws
 * `g_wideFrameForegroundRects[0]` via DrawQuadAtCorners with corners offset from the
 * truncated (round-toward-zero) x/y read from `board[0]`/`board[4]`
 * (x+0x12,y+0xc,x+0x157,y+0x44), then draws `g_wideFrameForegroundRects[1]` via
 * DrawQuadOffsetXY using the same x/y unmodified. One of g_throwMarkerDraws' entries.
 */
void DrawWideFrameForeground(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 x = board[0];
    s32 y = board[4];

    SetTexturedQuadState(1);
    DrawQuadAtCorners(&g_wideFrameForegroundRects[0], 1, x + 0x12, y + 0xc, x + 0x157, y + 0x44);
    DrawQuadOffsetXY(&g_wideFrameForegroundRects[1], 1, x, y);
}

/**
 * @note Address: 0x8006C580
 * @note Size: 0x10C
 * @note Match: 100%
 *
 * A six-piece frame (a 200-wide left half, a 32-wide right cap): left cap,
 * body strip, bottom-left corner, top of the right half, its strip and its
 * bottom corner, all placed from the truncated x/y in `board[0]`/`board[4]`. `screen` is dead.
 */
void DrawSplitFrame(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 bottom;
    s32 mid;
    s32 shelf;
    s32 x;
    s32 y;

    x = board[0];
    y = board[4];

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_splitFrameRects[0], 1, x, y);
    shelf = y + 0x20;
    /* mid and bottom are first assigned inside the call, which is where retail
     * computes them (after the next quad address is formed). */
    DrawQuadAtCorners(&g_splitFrameRects[1], 1, x, shelf, mid = x + 0xC8, bottom = y + 0x38);
    DrawQuadOffsetXY(&g_splitFrameRects[2], 1, x, bottom);
    DrawQuadOffsetXY(&g_splitFrameRects[3], 1, mid, y);
    DrawQuadAtCorners(&g_splitFrameRects[4], 1, mid, shelf, x + 0xE8, bottom);
    DrawQuadOffsetXY(&g_splitFrameRects[5], 1, mid, bottom);
}

/**
 * @note Address: 0x8006C4F0
 * @note Size: 0x90
 * @note Match: 100%
 *
 * `screen` is dead (retail's own body overwrites r3 before ever reading
 * it). Calls SetTexturedQuadState(1), then draws `g_splitFrameForegroundRects[0]` via
 * DrawQuadAtCorners with corners offset from the truncated
 * (round-toward-zero) x/y read from `board[0]`/`board[4]` (x+0x12,y+0xc,
 * x+0xd0,y+0x44), then draws `g_splitFrameForegroundRects[1]` via DrawQuadOffsetXY
 * using the same x/y unmodified. One of g_throwMarkerDraws' entries.
 */
void DrawSplitFrameForeground(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 x = board[0];
    s32 y = board[4];

    SetTexturedQuadState(1);
    DrawQuadAtCorners(&g_splitFrameForegroundRects[0], 1, x + 0x12, y + 0xc, x + 0xd0, y + 0x44);
    DrawQuadOffsetXY(&g_splitFrameForegroundRects[1], 1, x, y);
}

/**
 * @note Address: 0x8006C144
 * @note Size: 0x3AC
 * @note Match: 100%
 *
 * A byte-identical copy of DrawWindowFrame; the other table entry.
 */
void DrawWindowFrameBackground(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth) {
    s32 y;
    s32 x;
    s32 y2;
    s32 right;
    s32 left;
    s32 lower;
    s32 bottom;
    s32 top;
    s32 x3;
    s32 x2;
    f32 edge;
    f32 width = 440.0f;
    f32 height = 128.0f;

    x = pos[0];
    y = pos[4];
    SetTexturedQuadState(1);
    DrawQuadAtCorners(&g_windowFrameRects[0], 1, x + 0xA, y + 0x31, (((x + 0xA) + width) - 21.0f),
                      (((y + 0x31) + height) - 58.0f));
    x2 = x + 0x40;
    DrawQuadAtCorners(&g_windowFrameRects[1], 1, x2, y, (((x2 + width) - 64.0f) - 32.0f), y2 = y + 0x40);
    edge = (x + width) - 32.0f;
    left = edge;
    right = (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[2], 1, left, y, right, y2);
    DrawQuadAtCorners(&g_windowFrameRects[3], 1, left, y2, right, lower = ((((y + 0x40) + height) - 64.0f) - 32.0f));
    edge = (y + height) - 32.0f;
    top = edge;
    bottom = (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[4], 1, left, top, right, bottom);
    x3 = x + 0x20;
    DrawQuadAtCorners(&g_windowFrameRects[5], 1, x3, top, (((x3 + width) - 32.0f) - 32.0f), bottom);
    DrawQuadAtCorners(&g_windowFrameRects[6], 1, x, top, x3, bottom);
    DrawQuadAtCorners(&g_windowFrameRects[7], 1, x, y2, x3, lower);
    DrawQuadAtCorners(&g_windowFrameRects[8], 1, x, y, x2, y2);
    if ((s32) (255.0f * ((ThrowResultScreen *) window)->fades[2].current) != 0) {
        SetColoredTexturedQuadState(1);
        DrawColoredQuadOffset(&g_windowFrameRects[9], 1, (u8) (s32) (255.0f * ((ThrowResultScreen *) window)->fades[2].current) | 0xFFFFFF00, x + 0x1D, y + 0xD);
    }
}

/**
 * @note Address: 0x8006BD98
 * @note Size: 0x3AC
 * @note Match: 100%
 *
 * Draws a window's frame at `pos` ((pos[0], pos[4]) is its top left): the nine
 * pieces of g_windowFrameRects (corners, edges and the fill) and, when the window's
 * fade value (+0x94C, 0 to 1) is not zero, the tinted overlay on top of them.
 * A table entry; the window object's other fields are not known yet.
 *
 * The frame size is in float locals: written as literals, MWCC puts the
 * constant first in each `x + width` and the float registers come out
 * swapped. `y2` and `lower` are assigned inside the call arguments, which
 * is what places their adds where retail has them.
 */
void DrawWindowFrame(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth) {
    s32 y;
    s32 x;
    s32 y2;
    s32 right;
    s32 left;
    s32 lower;
    s32 bottom;
    s32 top;
    s32 x3;
    s32 x2;
    f32 edge;
    f32 width = 440.0f;
    f32 height = 128.0f;

    x = pos[0];
    y = pos[4];
    SetTexturedQuadState(1);
    DrawQuadAtCorners(&g_windowFrameRects[0], 1, x + 0xA, y + 0x31, (((x + 0xA) + width) - 21.0f),
                      (((y + 0x31) + height) - 58.0f));
    x2 = x + 0x40;
    DrawQuadAtCorners(&g_windowFrameRects[1], 1, x2, y, (((x2 + width) - 64.0f) - 32.0f), y2 = y + 0x40);
    edge = (x + width) - 32.0f;
    left = edge;
    right = (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[2], 1, left, y, right, y2);
    DrawQuadAtCorners(&g_windowFrameRects[3], 1, left, y2, right, lower = ((((y + 0x40) + height) - 64.0f) - 32.0f));
    edge = (y + height) - 32.0f;
    top = edge;
    bottom = (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[4], 1, left, top, right, bottom);
    x3 = x + 0x20;
    DrawQuadAtCorners(&g_windowFrameRects[5], 1, x3, top, (((x3 + width) - 32.0f) - 32.0f), bottom);
    DrawQuadAtCorners(&g_windowFrameRects[6], 1, x, top, x3, bottom);
    DrawQuadAtCorners(&g_windowFrameRects[7], 1, x, y2, x3, lower);
    DrawQuadAtCorners(&g_windowFrameRects[8], 1, x, y, x2, y2);
    if ((s32) (255.0f * ((ThrowResultScreen *) window)->fades[2].current) != 0) {
        SetColoredTexturedQuadState(1);
        DrawColoredQuadOffset(&g_windowFrameRects[9], 1, (u8) (s32) (255.0f * ((ThrowResultScreen *) window)->fades[2].current) | 0xFFFFFF00, x + 0x1D, y + 0xD);
    }
}

/**
 * @note Address: 0x8006BD1C
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Draws `g_offsetQuadRect` with the textured quad state at the board
 * position plus the screen's scroll offset (pairs[4]), truncated to whole
 * pixels: a version of DrawStackedPanelForeground with that offset, like
 * DrawAlphaBlendedOffsetQuad (pairs[3]). One of g_throwMarkerDraws' entries,
 * so the screen arrives as `void *`.
 */
void DrawOffsetQuadWithScroll(void *arg, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    ThrowResultScreen *screen = arg;
    s32 dx = board[0] + screen->pairs[4][0].current;
    s32 dy = board[4] + screen->pairs[4][1].current;

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_offsetQuadRect, 1, dx, dy);
}

/**
 * @note Address: 0x8006BC50
 * @note Size: 0xCC
 * @note Match: 100%
 *
 * If `screen`'s +0x93C alpha field (as a 0-255 byte) is nonzero, sets the
 * TEV preset then draws a fixed white quad with that alpha, offset by
 * `board`'s position (+0/+0x10) plus `screen`'s +0x888/+0x898 offsets.
 */
void DrawAlphaBlendedOffsetQuad(void *screen, f32 *board, f32 boardW, f32 boardH, f32 depth) {
    s32 dx, dy;

    dx = (board[0] + ((ThrowResultScreen *) screen)->pairs[3][0].current);
    dy = (board[4] + ((ThrowResultScreen *) screen)->pairs[3][1].current);
    if ((s32) (255.0f * ((ThrowResultScreen *) screen)->fades[1].current) != 0) {
        SetColoredTexturedQuadState(1);
        DrawColoredQuadOffset(&g_offsetQuadRect, 1,
            (u8) (s32) (255.0f * ((ThrowResultScreen *) screen)->fades[1].current) | 0xFFFFFF00,
            dx, dy);
    }
}

/**
 * @note Address: 0x8006B074
 * @note Size: 0xBDC
 * @note Match: 99.64% (fuzzy) 44 (objcmp) 44 (rawdiff) equivalent
 *
 * The throw-result board, drawn by UpdateLevelStateAttractMode while the
 * active player's sub-state is 7 (while UpdateSuddenDeathThrowResult takes
 * the input). Draws:
 *  1. A translucent backdrop (g_throwMarkerBoardRect) faded by fades[0].
 *  2. The 8 markers of g_throwMarkerDraws, each called with
 *     `(ctx, ctx+0x828+i*0x20, boardW, boardH, 9999.0f)`: every
 *     background first, then the foregrounds over GetResourceSlot(3)'s
 *     texture.
 *  3. An icon per stocked item of the active player, from
 *     g_throwMarkerIcons[item - 1].
 *  4. Each of the player's frogs, textured from g_levelData->textures[frog
 *     + 0xC] over a frame.
 *  5. The selected item's (layoutKind 1: g_activeStockedItemTable) or
 *     frog's (2: g_activeFrogRosterTable) name and description as two
 *     stacked captions via DrawMultilineText.
 *  6. A final shaking quad with the same corner offsets as
 *     UpdateLevelStateAttractMode's caption quad.
 *
 * Residual: saved-register numbering around the two marker loops.
 */
void DrawAttractModeThrowMarkerBoard(ThrowResultScreen *screen) {
    SceneView *actor = g_scene->activeView;
    f32 boardW = actor->viewportWidth;
    f32 boardH = actor->viewportHeight;
    PlayerState *player;
    TextureCacheEntry *entry;
    s32 i;

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();
    SetTexturedBlendState();
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetColoredTexturedQuadState(1);
    DrawColoredQuad(&g_throwMarkerBoardRect, 1, (u8) (s32) (255.0f * (0.5f * screen->fades[0].current)) | 0x6400);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    {
        TextureCacheEntry *slot4 = GetResourceSlot(4);
        if (slot4->handle == -1) {
            LoadTextureCacheEntry(slot4, 1, 0x430);
        }
        EnableBlendingA();
        BindTexture(slot4->boundIndex);
    }
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);

    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = g_throwMarkerDraws[i].drawBackground;
        if (f != NULL) {
            f(screen, &screen->pairs[i][0].current, boardW, boardH, 9999.0f);
        }
    }

    {
        TextureCacheEntry *slot3 = GetResourceSlot(3);
        if (slot3->handle == -1) {
            LoadTextureCacheEntry(slot3, 1, 0x430);
        }
        EnableBlendingA();
        BindTexture(slot3->boundIndex);
    }
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();

    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = g_throwMarkerDraws[i].drawForeground;
        if (f != NULL) {
            f(screen, &screen->pairs[i][0].current, boardW, boardH, 9999.0f);
        }
    }

    {
        TextureCacheEntry *slot6 = GetResourceSlot(6);
        if (slot6->handle == -1) {
            LoadTextureCacheEntry(slot6, 1, 0x430);
        }

        /* The active player's stocked items. */
        player = GetActivePlayerState();
        for (i = 0; i < 5; i++) {
            s32 code = (u8) player->stockedItems[i];
            if (code != 0) {
                s32 x, y;

                EnableBlendingA();
                BindTexture(slot6->boundIndex);
                x = (s32) screen->pairs[3][0].current + i * 0x43;
                y = screen->pairs[3][1].current;
                SetTexturedQuadState(1);
                DrawQuadAtCorners(&g_throwMarkerIcons[code - 1], 1,
                    x + 0x17, y + 0x10, x + 0x47, y + 0x40);
            }
        }
    }

    {
        LevelData *level = g_levelData;

        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        SetTevOrder(0, 0xFF, 0xFF, 4);
        SetTexCoordGenCount(0);
        DisableTexCoordGen(0, 1, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        FlushChannelState();

        /* The active player's frogs, each over a frame. */
        {
            PlayerState *activeState = GetActivePlayerState();
            for (i = 5; i < 8; i++) {
                s32 frogKind = activeState->frogIds[i - 5];
                if (frogKind != 0) {
                    s32 x;
                    s32 y;
                    TextureCacheEntry *texSlot;

                    EnableBlendingA();
                    BindTexture(level->textures[2].boundIndex);
                    x = (s32) screen->pairs[4][0].current + (i - 4) * 0x43;
                    y = screen->pairs[4][1].current;
                    texSlot = &g_levelData->textures[frogKind + 0xC];
                    EnableBlendingA();
                    BindTexture(texSlot->boundIndex);
                    SetTexturedQuadState(1);
                    DrawQuadAtCorners(&g_throwResultCornerRectA, 1, x - 0x31, y + 9, x + 7, y + 0x41);
                }
            }
        }
    }

    switch (screen->layoutKind) {
    case 1: {
        s32 kind;
        s32 itemId;

        SetFontAtlas(0);
        kind = GetItemActionKind(screen->field00C);
        DrawMultilineText((s32) screen->pairs[6][0].current + 0x42, (s32) screen->pairs[6][1].current + 0x14,
            0x12, 0x14, 0, g_activeVsSetupStringTable->actionPrompt[kind], 0xFFFF);
        /* item ID (0-16) into the language-selected STOCKED item table. */
        itemId = g_levelData->playerStates[g_levelData->activePlayer].stockedItems[screen->field00C] - 1;
        if ((itemId >= 0) && (itemId <= 0x10)) {
            DrawMultilineText((s32) screen->pairs[6][0].current + 0x1B, (s32) screen->pairs[6][1].current + 0x36,
                0x12, 0x15, 0, g_activeStockedItemTable[itemId].name, 0xF8588FFF);
            DrawMultilineText((s32) screen->pairs[6][0].current + 0x1B, (s32) screen->pairs[6][1].current + 0x4B,
                0x12, 0x15, 1, g_activeStockedItemTable[itemId].desc, 0xBEA0FF);
        }
        break;
    }
    case 2: {
        u8 slot;
        u8 frogInPlay;
        s32 promptIndex;
        s32 frogId;

        SetFontAtlas(0);
        slot = screen->field00D;
        frogInPlay = g_levelData->playerStates[g_levelData->activePlayer].frogInPlay;
        /* "In use" for the frog in play, "Swap frogs" for the others. */
        promptIndex = (slot == frogInPlay) ? 5 : 6;
        DrawMultilineText((s32) screen->pairs[6][0].current + 0x42, (s32) screen->pairs[6][1].current + 0x14,
            0x12, 0x14, 0, g_activeVsSetupStringTable->actionPrompt[promptIndex], 0xFFFF);
        /* frog ID (0-14) into the language-selected 15-frog roster table. */
        frogId = g_levelData->playerStates[g_levelData->activePlayer].frogIds[screen->field00D] - 1;
        if ((frogId >= 0) && (frogId <= 0xE)) {
            DrawMultilineText((s32) screen->pairs[6][0].current + 0x1B, (s32) screen->pairs[6][1].current + 0x36,
                0x12, 0x15, 0, g_activeFrogRosterTable[frogId].name, 0xF8588FFF);
            DrawMultilineText((s32) screen->pairs[6][0].current + 0x1B, (s32) screen->pairs[6][1].current + 0x4B,
                0x12, 0x15, 2, g_activeFrogRosterTable[frogId].bio, 0xBEA0FF);
        }
        break;
    }
    }

    entry = GetResourceSlot(3);
    EnableBlendingA();
    BindTexture(entry->boundIndex);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();
    SetTexturedQuadState(1);

    {
        f32 fc;
        f32 fx = screen->slots[8][1].current - 25.0f;
        f32 fy;
        fc = screen->slots[8][2].current;
        fy = screen->slots[8][0].current - 15.0f;

        DrawQuadAtCorners(&g_throwResultCornerRectB, 1,
            -((7.0f * fc) - fy), -((6.0f * fc) - fx),
            ((41.0f * fc) + fy), ((50.0f * fc) + fx));
    }
}

/**
 * @note Address: 0x80069BE0
 * @note Size: 0x1494
 * @note Match: 100%
 *
 * Input handler of the throw-result board (`ctx->throwResult`) while it is
 * on screen; returns 0 once the board has faded out after being dismissed
 * and -1 otherwise. The stick acts as a d-pad (the same tilt accumulator
 * as the menus). By board phase:
 *  - 0: the top menu. B dismisses the board (phase 3), A opens the item
 *    list (phase 1) or the frog list (phase 2), up/down move the cursor.
 *  - 1: the stocked item list. A uses the selected item (UseStockedItem),
 *    shifting the later items up and playing the sound of the item's
 *    group; left/right move the cursor. B dismisses the board when the
 *    player has already thrown or the level was left for reason 2, 4 or
 *    5, and returns to the top menu otherwise.
 *  - 2: the frog list. A swaps in the selected frog (SwapActivePlayerActor),
 *    left/right move the cursor; B returns to the top menu.
 *  - 3: waits for the fade-out.
 * Phase 1 repeats phase 0's whole dismiss handler, its own test included.
 */
s32 UpdateSuddenDeathThrowResult(LevelData *ctx, PadSlot *pad, f32 dt) {
    ThrowResultScreen *board = &ctx->throwResult;
    PlayerState *player = &g_levelData->playerStates[g_levelData->activePlayer];
    u32 mask = pad->trg;
    s8 stickX;
    s8 stickY;

    stickX = pad->prevStickX;
    if (stickX < -PAD_STICK_THRESHOLD) {
        if (board->field000 == 0) {
            mask |= PAD_BUTTON_LEFT;
        }
        board->field000 += stickX + PAD_STICK_THRESHOLD;
    } else if (stickX > PAD_STICK_THRESHOLD) {
        if (board->field000 == 0) {
            mask |= PAD_BUTTON_RIGHT;
        }
        board->field000 += stickX - PAD_STICK_THRESHOLD;
    } else {
        board->field000 = 0;
    }

    stickY = pad->prevStickY;
    if (stickY < -PAD_STICK_THRESHOLD) {
        if (board->field004 == 0) {
            mask |= PAD_BUTTON_DOWN;
        }
        board->field004 += stickY + PAD_STICK_THRESHOLD;
    } else if (stickY > PAD_STICK_THRESHOLD) {
        if (board->field004 == 0) {
            mask |= PAD_BUTTON_UP;
        }
        board->field004 += stickY - PAD_STICK_THRESHOLD;
    } else {
        board->field004 = 0;
    }

    if (board->field000 < -0x1F4) {
        mask |= PAD_BUTTON_LEFT;
        board->field000 += 0xC8;
    } else if (board->field000 > 0x1F4) {
        mask |= PAD_BUTTON_RIGHT;
        board->field000 -= 0xC8;
    }
    if (board->field004 < -0x1F4) {
        mask |= PAD_BUTTON_DOWN;
        board->field004 += 0xC8;
    } else if (board->field004 > 0x1F4) {
        mask |= PAD_BUTTON_UP;
        board->field004 -= 0xC8;
    }

    switch (board->phase) {
    case 3:
        if (board->fadeAlpha[0] == 0) {
            return 0;
        }
        break;

    case 0:
        if (mask & PAD_BUTTON_B) {
            ApproachValue *e;
            s32 i;

            if ((g_levelData->playerStates[g_levelData->activePlayer].strokeIndex != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                e = board->slots[0];
                board->pairs[0][0].target = -250.0f;
                board->pairs[0][1].target = 106.0f;
                board->pairs[0][1].rate = 0.1f;
                board->pairs[0][0].rate = 0.1f;
                board->pairs[1][0].target = 650.0f;
                board->pairs[1][1].target = 126.0f;
                board->pairs[1][1].rate = 0.3f;
                board->pairs[1][0].rate = 0.3f;
                board->pairs[3][0].target = -400.0f;
                board->pairs[3][1].target = 207.0f;
                board->pairs[3][1].rate = 0.3f;
                board->pairs[3][0].rate = 0.3f;
                board->pairs[6][0].target = 650.0f;
                board->pairs[6][1].target = 298.0f;
                board->pairs[6][1].rate = 0.2f;
                board->pairs[6][0].rate = 0.2f;
                for (i = 0; i < 5; i++) {
                    e[1].target = 460.0f;
                    e[2].target = 0.0f;
                    e[1].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
                    e[2].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
                    e[4].target = 0.0f;
                    e += 5;
                }
                board->slots[8][2].target = 0.0f;
                board->slots[8][2].rate = 0.3f;
                board->slots[8][4].target = 0.0f;
            } else {
                board->pairs[0][0].target = 206.0f;
                board->pairs[0][1].target = -150.0f;
                board->pairs[0][1].rate = 0.3f;
                board->pairs[0][0].rate = 0.3f;
                board->pairs[1][0].target = 244.0f;
                board->pairs[1][1].target = 500.0f;
                board->pairs[1][1].rate = 0.5f;
                board->pairs[1][0].rate = 0.5f;
                board->pairs[2][0].target = 244.0f;
                board->pairs[2][1].target = 500.0f;
                board->pairs[2][1].rate = 0.5f;
                board->pairs[2][0].rate = 0.5f;
                board->slots[8][2].target = 0.0f;
                board->slots[8][2].rate = 0.3f;
                board->slots[8][4].target = 0.0f;
            }
            board->phase = 3;
            ClearPadSlotFlags(1);
            board->started = 0;
            board->fades[0].target = 0.0f;
            board->fades[0].rate = 0.4f;
            PlayUISound(0x188);
        } else if (mask & PAD_BUTTON_A) {
            PlayUISound(0x178);
            if (board->field00B != 0) {
                OpenThrowResultFrogList(board);
            } else {
                OpenThrowResultItemList(board);
            }
        } else {
            if (mask & PAD_BUTTON_UP) {
                if (board->field00B != 0) {
                    PlayUISound(0x184);
                    board->field00B = 0;
                    board->slots[8][1].target = 271.0f + (board->field00B * 0x35);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_DOWN) {
                if (board->field00B == 0) {
                    PlayUISound(0x184);
                    board->field00B = 1;
                    board->slots[8][1].target = 271.0f + (board->field00B * 0x35);
                } else {
                    PlayUISound(0x17C);
                }
            }
        }
        break;

    case 1:
        if (mask & PAD_BUTTON_B) {
            if ((g_levelData->playerStates[g_levelData->activePlayer].strokeIndex != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                s32 i;
                ApproachValue *e;

                if ((g_levelData->playerStates[g_levelData->activePlayer].strokeIndex != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                    e = board->slots[0];
                    board->pairs[0][0].target = -250.0f;
                    board->pairs[0][1].target = 106.0f;
                    board->pairs[0][1].rate = 0.1f;
                    board->pairs[0][0].rate = 0.1f;
                    board->pairs[1][0].target = 650.0f;
                    board->pairs[1][1].target = 126.0f;
                    board->pairs[1][1].rate = 0.3f;
                    board->pairs[1][0].rate = 0.3f;
                    board->pairs[3][0].target = -400.0f;
                    board->pairs[3][1].target = 207.0f;
                    board->pairs[3][1].rate = 0.3f;
                    board->pairs[3][0].rate = 0.3f;
                    board->pairs[6][0].target = 650.0f;
                    board->pairs[6][1].target = 298.0f;
                    board->pairs[6][1].rate = 0.2f;
                    board->pairs[6][0].rate = 0.2f;
                    for (i = 0; i < 5; i++) {
                        e[1].target = 460.0f;
                        e[2].target = 0.0f;
                        e[1].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
                        e[2].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
                        e[4].target = 0.0f;
                        e += 5;
                    }
                    board->slots[8][2].target = 0.0f;
                    board->slots[8][2].rate = 0.3f;
                    board->slots[8][4].target = 0.0f;
                } else {
                    board->pairs[0][0].target = 206.0f;
                    board->pairs[0][1].target = -150.0f;
                    board->pairs[0][1].rate = 0.3f;
                    board->pairs[0][0].rate = 0.3f;
                    board->pairs[1][0].target = 244.0f;
                    board->pairs[1][1].target = 500.0f;
                    board->pairs[1][1].rate = 0.5f;
                    board->pairs[1][0].rate = 0.5f;
                    board->pairs[2][0].target = 244.0f;
                    board->pairs[2][1].target = 500.0f;
                    board->pairs[2][1].rate = 0.5f;
                    board->pairs[2][0].rate = 0.5f;
                    board->slots[8][2].target = 0.0f;
                    board->slots[8][2].rate = 0.3f;
                    board->slots[8][4].target = 0.0f;
                }
                board->phase = 3;
                ClearPadSlotFlags(1);
                board->started = 0;
                board->fades[0].target = 0.0f;
                board->fades[0].rate = 0.4f;
                PlayUISound(0x188);
            } else {
                ApproachValue *e;
                s32 i;

                PlayUISound(0x17B);
                board->phase = i = 0;
                e = board->slots[0];
                board->pairs[0][0].target = 206.0f;
                board->pairs[0][1].target = 125.0f;
                board->pairs[0][1].rate = 0.1f;
                board->pairs[0][0].rate = 0.1f;
                board->pairs[1][0].target = 244.0f;
                board->pairs[1][1].target = 223.0f;
                board->pairs[1][1].rate = 0.3f;
                board->pairs[1][0].rate = 0.3f;
                board->pairs[2][0].target = 244.0f;
                board->pairs[2][1].target = 276.0f;
                board->pairs[2][1].rate = 0.2f;
                board->pairs[2][0].rate = 0.2f;
                board->slots[8][0].target = 371.0f;
                board->slots[8][1].target = 271.0f + (board->field00B * 0x35);
                board->slots[8][4].target = 255.0f;
                board->pairs[3][0].target = -400.0f;
                board->pairs[3][1].target = 207.0f;
                board->pairs[3][1].rate = 0.3f;
                board->pairs[3][0].rate = 0.3f;
                board->pairs[6][0].target = 650.0f;
                board->pairs[6][1].target = 298.0f;
                board->pairs[6][1].rate = 0.2f;
                board->pairs[6][0].rate = 0.2f;
                for (; i < 5; i++) {
                    e[1].target = 460.0f;
                    e[2].target = 0.0f;
                    e[1].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
                    e[2].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
                    e[4].target = 0.0f;
                    e += 5;
                }
            }
        } else if (mask & PAD_BUTTON_A) {
            switch (GetItemActionKind(board->field00C)) {
            case 0: {
                s32 i;

                PlayUISound(0x131);
                UseStockedItem(player->stockedItems[board->field00C]);
                if (player->thrownCount > board->field00C) {
                    player->thrownCount -= 1;
                    board->pairs[7][0].target = (((player->thrownCount - 1) * 0x43) + 9);
                    board->pairs[7][0].rate = 0.4f;
                }

                for (i = board->field00C; i < 4; i++) {
                    player->stockedItems[i] = player->stockedItems[i + 1];
                    board->slots[i][0].target = ((i * 0x43) + 0xB4);
                    board->slots[i][0].current = (((i + 1) * 0x43) + 0xB4);
                    board->slots[i][0].rate = 0.4f;
                }

                player->stockedItems[4] = 0;
                if (player->stockedItems[board->field00C] == 0) {
                    board->slots[board->field00C][2].target = 1.0f;
                    board->slots[board->field00C][2].rate = 0.3f;
                    if (board->field00C != 0) {
                        board->field00C -= 1;
                    }
                    board->slots[board->field00C][2].rate = 0.3f;

                    if (GetItemActionKind(board->field00C) == 4) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                    board->slots[8][0].target = 211.0f + (board->field00C * 0x43);
                }
                break;
            }
            case 1: {
                f32 pos;

                UseStockedItem(player->stockedItems[board->field00C]);
                player->thrownCount = board->field00C + 1;
                pos = ((board->field00C * 0x43) + 9);
                board->pairs[7][0].target = pos;
                board->pairs[7][0].current = pos;
                board->fades[1].target = 1.0f;
                board->fades[1].rate = 0.3f;

                switch (player->stockedItems[board->field00C]) {
                case 7: case 9: case 12: case 13: case 16:
                    PlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    PlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    PlayUISound(0x157);
                    break;
                case 15:
                    PlayUISound(0x158);
                    break;
                }
                break;
            }
            case 2:
                PlayUISound(0x178);
                UseStockedItem(0);
                player->thrownCount = 0;
                board->fades[1].target = 0.0f;
                board->fades[1].rate = 0.4f;
                break;
            case 3:
                PlayUISound(0x178);
                UseStockedItem(0);
                UseStockedItem(player->stockedItems[board->field00C]);
                player->thrownCount = board->field00C + 1;
                board->pairs[7][0].target = ((board->field00C * 0x43) + 9);
                board->pairs[7][0].rate = 0.4f;

                switch (player->stockedItems[board->field00C]) {
                case 7: case 9: case 12: case 13: case 16:
                    PlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    PlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    PlayUISound(0x157);
                    break;
                case 15:
                    PlayUISound(0x158);
                    break;
                }
                break;
            default:
                PlayUISound(0x17C);
                break;
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (board->field00C != 0) {
                    PlayUISound(0x184);
                    board->slots[board->field00C][2].target = 1.0f;
                    board->slots[board->field00C][2].rate = 0.3f;
                    board->field00C -= 1;
                    board->slots[board->field00C][2].rate = 0.3f;
                    board->slots[8][0].target = 211.0f + (board->field00C * 0x43);

                    if (GetItemActionKind(board->field00C) == 4) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = board->field00C;
                if ((curIdx < 4U) && (player->stockedItems[curIdx + 1] != 0)) {
                    PlayUISound(0x184);
                    board->slots[board->field00C][2].target = 1.0f;
                    board->slots[board->field00C][2].rate = 0.3f;
                    board->field00C += 1;
                    board->slots[board->field00C][2].rate = 0.3f;
                    board->slots[8][0].target = 211.0f + (board->field00C * 0x43);

                    if (GetItemActionKind(board->field00C) == 4) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
        }
        break;

    case 2:
        if (mask & PAD_BUTTON_B) {
            PlayUISound(0x17B);
            board->phase = 0;
            board->pairs[0][0].target = 206.0f;
            board->pairs[0][1].target = 125.0f;
            board->pairs[0][1].rate = 0.1f;
            board->pairs[0][0].rate = 0.1f;
            board->pairs[1][0].target = 244.0f;
            board->pairs[1][1].target = 223.0f;
            board->pairs[1][1].rate = 0.3f;
            board->pairs[1][0].rate = 0.3f;
            board->pairs[2][0].target = 244.0f;
            board->pairs[2][1].target = 276.0f;
            board->pairs[2][1].rate = 0.2f;
            board->pairs[2][0].rate = 0.2f;
            board->slots[8][0].target = 371.0f;
            board->slots[8][1].target = 271.0f + (board->field00B * 0x35);
            board->slots[8][4].target = 255.0f;
            board->pairs[4][0].target = -300.0f;
            board->pairs[4][1].target = 207.0f;
            board->pairs[4][1].rate = 0.3f;
            board->pairs[4][0].rate = 0.3f;
            board->pairs[6][0].target = 650.0f;
            board->pairs[6][1].target = 298.0f;
            board->pairs[6][1].rate = 0.2f;
            board->pairs[6][0].rate = 0.2f;
            board->slots[5][1].target = 400.0f;
            board->slots[5][2].target = 0.0f;

            board->slots[5][1].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
            board->slots[5][2].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
            board->slots[5][4].target = 0.0f;
            board->slots[6][1].target = 400.0f;
            board->slots[6][2].target = 0.0f;
            board->slots[6][1].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
            board->slots[6][2].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
            board->slots[6][4].target = 0.0f;
            board->slots[7][1].target = 400.0f;
            board->slots[7][2].target = 0.0f;
            board->slots[7][1].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
            board->slots[7][2].rate = (9.155553e-06f * (MTRandom() & 0x7FFF)) + 0.1f;
            board->slots[7][4].target = 0.0f;
        } else if (mask & PAD_BUTTON_A) {
            if (board->field00D != player->frogInPlay) {
                PlayUISound(0x178);
                player->frogInPlay = board->field00D;
                SwapActivePlayerActor(player->frogIds[board->field00D] - 1, player->frogs[board->field00D]);
                board->pairs[5][0].target = ((board->field00D * 0x43) + 9);
                board->pairs[5][0].rate = 0.4f;
                if (board->field00D == GetActivePlayerState()->frogInPlay) {
                    board->fades[2].target = 1.0f;
                    board->fades[2].rate = 0.4f;
                } else {
                    board->fades[2].target = 0.0f;
                    board->fades[2].rate = 0.3f;
                }
            } else {
                PlayUISound(0x17C);
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (board->field00D != 0) {
                    PlayUISound(0x184);
                    board->slots[board->field00D + 5][2].target = 1.0f;
                    board->slots[board->field00D + 5][2].rate = 0.3f;
                    board->field00D -= 1;
                    board->slots[board->field00D + 5][2].rate = 0.3f;
                    board->slots[8][0].target = 282.0f + (board->field00D * 0x43);
                    if (board->field00D == GetActivePlayerState()->frogInPlay) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = board->field00D;
                if ((curIdx < 2U) && (player->frogIds[curIdx + 1] != 0)) {
                    PlayUISound(0x184);
                    board->slots[board->field00D + 5][2].target = 1.0f;
                    board->slots[board->field00D + 5][2].rate = 0.3f;
                    board->field00D += 1;
                    board->slots[board->field00D + 5][2].rate = 0.3f;
                    board->slots[8][0].target = 282.0f + (board->field00D * 0x43);
                    if (board->field00D == GetActivePlayerState()->frogInPlay) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
        }
        break;
    }
    return -1;
}

/**
 * @note Address: 0x80069BDC
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Empty in this build. OpApplyCustomizationEntry passes it the player
 * customization block (LevelData + 0x808), a resolved script entry and the
 * level; the arguments are set up but never read.
 */
void ApplyCustomizationEntry(s32 a, void *b, s32 c) {
}
