#include <dolphin/types.h>
#include "game/InvokeMarker.h"
#include "game/InvokeMarkerCallbackA.h"

/**
 * @note Address: 0x800CC28C
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * A transparent forwarding wrapper: `flags16`/`pos` pass straight
 * through untouched, with a fixed flags8 value of 0x7F added as the
 * 3rd argument to PlaySfxAtPosition (game/InvokeMarker.c) - a
 * debug/marker-visualization call gated behind a runtime flag,
 * disabled by default in this shipped build. `flags16` is a plain s32
 * parameter here (not u16) - retail never re-masks it before
 * forwarding to PlaySfxAtPosition's own s32 parameter.
 *
 * `extraFloat` is a real, deliberately-loaded argument at every real
 * `bl` call site to this function (ground-truth disasm: `lfs f1,
 * <sda2-offset>(r2)` immediately before the `bl`, never garbage) - this
 * function's own compiled body has zero floating-point instructions
 * because f1 simply survives untouched across the tail call, not
 * because the value is discarded. It threads unchanged through
 * PlaySfxAtPosition/sndAddEmitter down to AddEmitter's own
 * first float parameter (confirmed via that function's own prologue:
 * `fmr f30,f1`, stored to +0x2C of the record it builds). Its exact
 * semantic purpose is unconfirmed.
 */
void PlaySfxAtPositionA(s32 flags16, void *pos, s32 unused, f32 extraFloat) {
    PlaySfxAtPosition(flags16, pos, 0x7F, extraFloat);
}

/**
 * @note Address: 0x800CC2B0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical to PlaySfxAtPositionA - a real
 * duplicate, not a mistake. Extremely widely used (130+ direct `bl`
 * callers scattered across nearly the entire binary). Forwards to
 * PlaySfxAtPosition, a debug/marker-visualization call gated behind a
 * runtime flag, disabled by default in this shipped build. See
 * PlaySfxAtPositionA's own doc comment (this file) for why
 * `extraFloat` is a real, threaded argument rather than dead code.
 */
void PlaySfxAtPositionB(s32 flags16, void *pos, f32 extraFloat) {
    PlaySfxAtPosition(flags16, pos, 0x7F, extraFloat);
}
