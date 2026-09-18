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

/* Real struct/field names unconfirmed beyond the shape below - every
 * confirmed field is set exactly once here and the rest of the block is
 * always zeroed via memset, consistent with a freshly-constructed UI
 * state object. Both known real callers (game/AdvanceHolePreviewPendingAction.c,
 * game/GetGlobalStateField.c) always pass the same literal box
 * (0x18B, 0x280, 0x1A4, 0x280) for a/b/c/d. */
typedef struct TextWindowState {
    u8 unk0[8];
    void *msgTablePtr; /* 0x8: lbl_802572A0.entries[msgSet].langSlotPtr[language - 2] */
    u16 a; /* 0xC */
    u16 c; /* 0xE */
    u16 b; /* 0x10 */
    u16 d; /* 0x12 */
    u8 unk14[0x334 - 0x14];
} TextWindowState;

/**
 * @note Address: 0x800CEC48
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Allocates and zero-initializes a 0x334-byte text-window state object.
 * On successful allocation, stores the 4 caller-supplied box parameters
 * at +0xC/+0xE/+0x10/+0x12 and a per-(msgSet, language) resource pointer
 * from lbl_802572A0 at +0x8. Returns NULL untouched on allocation
 * failure. Real caller not yet found beyond the 2 already-known bare
 * `extern` references (game/AdvanceHolePreviewPendingAction.c,
 * game/GetGlobalStateField.c); a 3rd real call site at 0x800C5F58 is
 * documented (but not yet decompiled) in lbl_802572A0's own comment.
 */
u32 CreateTextWindow(s32 msgSet, s32 language, s32 a, s32 b, s32 c, s32 d) {
    TextWindowState *state = GameHeapAlloc(sizeof(TextWindowState));

    if (state != NULL) {
        memset(state, 0, sizeof(TextWindowState));
        state->a = (u16) a;
        state->b = (u16) b;
        state->c = (u16) c;
        state->d = (u16) d;
        state->msgTablePtr = lbl_802572A0.entries[msgSet].langSlotPtr[language - 2];
    }
    return (u32) state;
}
