#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/CreateTextWindow.h"

/* Per-message-set, per-language resource-pointer table. Real layout and
 * field names fully documented at its own definition in
 * game/sweep_data/sweep_data_802530E8.c (lbl_802572A0's own top comment) -
 * mirrored here (not moved) since that file owns the table's actual byte
 * content; this is the same linked object, just declared with a
 * type-compatible extern so it can be indexed by real field name instead
 * of raw offsets. */
typedef struct MessageBankEntry {
    void *langSlotPtr[4];
    u8 unk10[4];
} MessageBankEntry;

typedef struct MessageBankTable {
    u8 unk0[4];
    MessageBankEntry entries[21];
    void *defaultLangSlotPtr[4];
    u8 unk11C[200];
} MessageBankTable;

extern MessageBankTable lbl_802572A0;

/**
 * @note Address: 0x800CEC48
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Allocates a zeroed subtitle window with the given line positions and
 * widths, playing subtitle script `msgSet` in `language` (NULL if the
 * allocation fails).
 */
TextWindowState *CreateTextWindow(s32 msgSet, s32 language, s32 line1Y, s32 line1Width, s32 line2Y, s32 line2Width) {
    TextWindowState *window = GameHeapAlloc(sizeof(TextWindowState));

    if (window != NULL) {
        memset(window, 0, sizeof(TextWindowState));
        window->line1Y = line1Y;
        window->line1Width = line1Width;
        window->line2Y = line2Y;
        window->line2Width = line2Width;
        window->script = lbl_802572A0.entries[msgSet].langSlotPtr[language - 2];
    }
    return window;
}
