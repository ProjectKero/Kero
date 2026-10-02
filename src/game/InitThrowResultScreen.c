#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/LanguageStringTables.h"
#include "game/LayoutGlyphCells.h"
#include "game/LevelTransitionParams.h"
#include "game/SaveSlotState.h"
#include "game/InitThrowResultScreen.h"
#include "game/ResetThrowResultBoardLayout.h"

/**
 * @note Address: 0x8006D57C
 * @note Size: 0x190
 * @note Match: 98.0% (fuzzy)
 *
 * Sets up the throw-result screen's record `sub` (the one at ctx+0x808):
 * lays out the seven action prompts of the language's VS-setup string table
 * (the five item actions, then the two frog actions; strings 13 to 19) into
 * its seven glyph blocks of 0xC0 bytes from +0x18, keeping each block's cell
 * count at +0xE. Every player record (four, 0xA0 bytes apart from
 * g_levelData+0x14) then has its thrown count (+0x77) and score (+0x7C)
 * cleared, and the first free one (its +3 byte zero) gets the current save
 * slot's look bytes and its three preset bytes when the level was left for
 * reason 0, 1 or 3. Finally runs ResetThrowResultBoardLayout on `sub` and clears its first
 * two words.
 *
 * NonMatching: two independent register moves (the label cursor and the free
 * record's zero) come in the opposite order; nothing else differs.
 */
void InitThrowResultScreen(void *sub) {
    u8 *record;
    u8 *freeRecord = NULL;
    SaveSlotData *slot = g_currentSaveSlot;
    u8 *board = sub;
    u8 *label = board;
    s32 i;

    /* the five item prompts are followed directly by the two frog prompts */
    for (i = 0; i < 7; i++, label += 0xC0) {
        board[0xE + i] = LayoutGlyphCells((GlyphCell *) (label + 0x18), (char *) g_activeVsSetupStringTable->itemActionPrompt[i], 0x42, 0x14);
    }
    record = (u8 *) g_levelData + 0x14;
    for (i = 0; i < 4; i++, record += 0xA0) {
        if (freeRecord == NULL && record[3] == 0) {
            freeRecord = record;
        }
        record[0x77] = 0;
        record[0x7C] = 0;
    }
    switch (g_levelTransitionParams.exitReason) {
    case 2:
        break;
    case 0:
    case 1:
    case 3:
        if (freeRecord != NULL) {
            freeRecord[0x71] = slot->look[0];
            freeRecord[0x72] = slot->look[1];
            freeRecord[0x73] = slot->look[2];
            freeRecord[0x74] = slot->look[3];
            freeRecord[0x75] = slot->look[4];
            freeRecord[0x78] = slot->unk6;
            freeRecord[0x79] = slot->companionPresets[0];
            freeRecord[0x7A] = slot->companionPresets[1];
        }
        break;
    }
    ResetThrowResultBoardLayout(sub);
    *(s32 *) (board + 4) = 0;
    *(s32 *) board = 0;
}
