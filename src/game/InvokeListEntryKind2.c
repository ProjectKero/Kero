#include <dolphin/types.h>
#include "game/fn_801087D0.h"


/**
 * @note Address: 0x801089C8
 * @note Size: 0x28
 *
 * Transparent forwarding wrapper: `a` passes straight through untouched
 * (retail never sets up r3 itself) to fn_801087D0(a, 2, 0). Sibling of
 * fn_80108920/fn_80108984 (both unclaimed, not yet ported), which call
 * the same fn_801087D0 with kind=0/kind=1 pairs instead - fn_801087D0
 * itself dispatches on a 0-3 "kind" selector into one of 4 embedded
 * doubly-linked-list entries at fixed offsets of `a`
 * (game/PersistentGameState.c's lbl_8027E404 0xc-byte-stride table).
 * Real struct/field names beyond that are unconfirmed; no caller found
 * yet.
 *
 * TRUE 100% (2026-09-04). The 0x10-vs-0x8-byte stack frame gap
 * documented here through many source-level attempts (parameter
 * type/count changes, dummy locals, volatile locals, a pre-call
 * dereference, tail-call form - none worked) was never a source bug:
 * this file sits in the "dolphin/si_samplingrate" lib block
 * (GC/1.2.5n) for address-contiguous link-order reasons only, sharing
 * it with real SDK files (SIBios.c/SISamplingRate.c) that genuinely
 * need that version - but this game/ function's own real compile unit
 * used GC/2.7. Fixed via a per-Object `mw_version="GC/2.7"` override in
 * configure.py (confirmed by direct A/B compile of this identical
 * source under both versions - GC/1.2.5n reproduces the documented
 * 0x8-byte frame, GC/2.7 reproduces retail's 0x10-byte frame
 * byte-for-byte). See game/fn_80108F00.c for the sibling case with the
 * same root cause.
 */
void InvokeListEntryKind2(void *a) {
    fn_801087D0(a, 2, 0);
}
