#include "game/MaybeAdvanceViewportTextScrollStatus.h"

/**
 * @note Address: 0x800BECD8
 * @note Size: 0x50
 * @note Match: 63.5%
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
 *
 * Was falsely flagged Matching in configure.py despite this file's own
 * comment already stating a real percentage - fixed via the periodic
 * audit. `arg0`'s real type is `u32*` not `s32*` (retail's `*arg0 != 2`
 * check compiles as unsigned `cmplwi`, not signed `cmpwi`) - fixing that
 * closed 1 of 14 diffs (both real call sites needed an explicit cast to
 * match). Retail's `kind == 2` check uses a signed `cmpwi` while `*arg0`'s
 * check uses unsigned `cmplwi` in the SAME function - tried an `(s8)`
 * cast on `kind` specifically (regressed further) and a real `switch`
 * for the kind-1/3/4/5 dispatch (also regressed - produced a duplicate
 * kind==2 compare). Remaining 13 diffs: retail's real shape for the
 * kind>=2 branch is structurally 2 instructions longer than any C form
 * tried here reproduces (our object is a real 8 bytes shorter than
 * retail's true 0x50 size) - not chased further this pass.
 */
void MaybeAdvanceViewportTextScrollStatus(u32 *arg0) {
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
