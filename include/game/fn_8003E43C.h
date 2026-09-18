#ifndef GAME_FN_8003E43C
#define GAME_FN_8003E43C

#include <dolphin/types.h>

/*
 * Not yet decompiled (still an evidenced-extern gap). Ground-truth disasm
 * (build/orig_main.dol @ 0x8003E43C-0x8003E518) shows a byte-field dispatch:
 * reads a[0x17], range-checks against 0x42, then indexes a jump table of
 * `bl <handler>; b <epilogue>` pairs via ctr; out-of-range falls through to
 * `li r3, 0`. All 12 real call sites (DispatchActorMovementState.c and
 * sibling UpdateXxxMovementState.c files) agree exactly on
 * `s32 fn_8003E43C(void *a, void *b)`, consistent with this shape (r3/r4
 * are untouched before the dispatch, so they pass straight through to
 * whichever case handler runs; the fallthrough sets r3=0 for the
 * out-of-range case).
 *
 * sweep_data_80167448.c's own dispatch table (an unrelated, sibling
 * mechanism) never calls this function at all - it only takes its address
 * and adds fixed byte offsets (`(u8*)fn_8003E43C + 0xNN`) to reach specific
 * `bl` instructions *inside* this function's own body as raw code pointers.
 * Those offsets (0x30, 0x38, 0x58, ...) land exactly on the individual
 * `bl <handler>` case entries seen in the disasm above. This is the
 * project's known "dispatch-table address-only, never called" pattern -
 * the declared prototype below is used there purely for its address value.
 */
s32 fn_8003E43C(void *a, void *b);

#endif
