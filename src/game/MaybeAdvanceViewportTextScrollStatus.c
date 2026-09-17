#include "game/MaybeAdvanceViewportTextScrollStatus.h"

/**
 * @note Address: 0x800BECD8
 * @note Size: 0x50
 * @note Match: 60.5%
 *
 * First-time decompile of a previously fully-unclaimed gap. Real callers
 * (game/AdvanceHolePreviewPendingAction.c, game/MaybeUpdateSaveScreenState.c)
 * call this on a viewport (`arg0`) immediately before, and separately from,
 * the real MaybeUpdateTextScrollTimer(textWindow, viewport) call on that
 * same viewport's own text window - not the same function despite an
 * earlier, since-corrected doc comment conflating the two. Ticks the
 * viewport's own +0 status word based on its text window's scroll state:
 * `arg0`'s own +0 status word must read 2 ("still active") or this is a
 * no-op; `arg0`'s own +0xC field is the text window pointer, and that
 * window's own +0x6C byte is its scroll/kind state - 0 and 2 are left
 * alone, 1 flips the viewport's own +0 status word to 1, values 3-5 flip
 * it to 4, and 6+ is left alone. Real struct/field names beyond this
 * confirmed shape are unconfirmed.
 */
void MaybeAdvanceViewportTextScrollStatus(s32 *arg0) {
    void *textWindow;
    u8 kind;

    if (*arg0 != 2) {
        return;
    }

    textWindow = *(void **) ((u8 *) arg0 + 0xC);
    kind = *((u8 *) textWindow + 0x6C);

    if (kind == 2) {
        return;
    }
    if (kind < 2) {
        if (kind >= 1) {
            *arg0 = 1;
        }
        return;
    }
    if (kind < 6) {
        *arg0 = 4;
    }
}
