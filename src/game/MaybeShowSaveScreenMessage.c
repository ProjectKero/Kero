#include <dolphin/types.h>
#include "game/sweep/fn_800BA768.h"
#include "game/StoreDualSlotValue.h"

extern void *lbl_80169B4C[6]; /* per-language message-pointer-table base array, see game/MaybeUpdateSaveScreenState.c's own extern comment */

/* fn_800BA768's own real signature is `void fn_800BA768(void *widget)`
 * (include/game/sweep/fn_800BA768.h) - but its real compiled body's LAST
 * store is to `widget+0x2C`, leaving whatever value that store used in
 * r3 at return, which THIS caller's very next instruction (a `bl` to
 * MaybeGetLanguage with no intervening r3 load) genuinely relies on
 * being left alone - same technique already used by
 * game/MaybeUpdateSaveScreenState.c for this exact fn_800BA768-then-
 * MaybeGetLanguage call pair. */
extern s32 MaybeGetLanguage(void);

/**
 * @note Address: 0x8009C40C
 * @note Size: 0x80
 *
 * Shared "immediately show a localized save-screen message" helper -
 * called from several `g_saveScreenStateHandlers` entries
 * (game/fn_8009E2E8.c/game/fn_8009E868.c/game/fn_8009DE74.c/
 * game/fn_8009E0C4.c) as `MaybeShowSaveScreenMessage(state, code)` right before each
 * one's own `fn_80099F2C` "open" call, with a different constant `code`
 * per site (2/0x11/0xF/3). Real logic: flushes the state's own widget
 * at `+0x10` via `fn_800BA768`, then does the EXACT SAME
 * `MaybeStoreDualSlotValue(widget, lbl_80169B4C[MaybeGetLanguage()]
 * [code-1])` 1-based per-language message lookup
 * `MaybeUpdateSaveScreenState`'s own polled `messageKind`-driven path
 * already established (game/MaybeUpdateSaveScreenState.c) - this is
 * the same mechanism as a direct, immediate one-shot call instead of
 * going through `state->unk72`. Clears the widget's own `+0x20` bit
 * 0x4 (same "message shown" flag every sibling site toggles) and
 * resets `state->unk6D`/`state->unk72` to 0 (the polled-messageKind
 * tracking fields, matching a "message already displayed, nothing
 * pending" state). Real disasm also confirms retail never caches
 * `state->unk10` into a register across this function - it re-reads
 * the widget pointer fresh at each of the 3 use sites, same pattern
 * game/MaybeExitMovieState.c's own comment already documents for this
 * cluster.
 *
 * NonMatching: real logic 100% confirmed (every call/global matches
 * ground-truth disasm instruction-for-instruction). Remaining 8/33 real
 * word diffs are the table[lang][code-1] lookup's own pointer-arithmetic
 * shape (`add+lwz -4` vs `subi+lwzx`) - the SAME confirmed -O4 register/
 * instruction-selection tie game/fn_8009E96C.c/game/fn_8009E0C4.c
 * already document for this exact table (tried an equivalent
 * pointer-then-`[-1]`-index rewrite; MWCC normalized it back to the
 * identical shape) - not chased further.
 */
void MaybeShowSaveScreenMessage(void *state, s32 code) {
    s32 lang;

    fn_800BA768(*(void **) ((u8 *) state + 0x10));
    lang = MaybeGetLanguage();
    MaybeStoreDualSlotValue(*(void **) ((u8 *) state + 0x10),
        ((u32 *) lbl_80169B4C[lang])[code - 1]);
    *(u16 *) (*(u8 **) ((u8 *) state + 0x10) + 0x20) &= ~4;
    *(u8 *) ((u8 *) state + 0x6D) = 0;
    *(u16 *) ((u8 *) state + 0x72) = 0;
}
