#include <dolphin/types.h>
#include "game/fn_80113708.h"

/**
 * @note Address: 0x80113708
 * @note Size: 0x58
 * @note Match: 90.64%
 *
 * NonMatching, accepted - same known-limitation class as
 * game/FloatSplitUtil.c's own documented residual (see that file's
 * comment). `(u32)someDouble` makes MWCC auto-generate the
 * double-to-unsigned bias constant into ITS OWN per-TU constant pool
 * (an anonymous `@N` label), but retail's real object references a
 * genuine named global (lbl_8029FC00, confirmed real via symbols.txt:
 * .sdata2:0x8029FC00, 8-byte double) instead - a compiler
 * constant-pooling choice not controllable from this source level.
 * FloatSplitUtil.c's own comment documents trying the equivalent manual
 * bit-trick construction for its own (different) bias constant and
 * finding it REGRESSES the match (breaks MWCC's fp_contract fusion of
 * the double-subtract-then-narrow into a single instruction) - not
 * repeated here. raw_bytes_match: 5/23 words differ, all either this
 * constant-pool naming or a 1-instruction-pair scheduling swap
 * entangled with it. RE-TRIED 2026-09-04: named temps for
 * lbl_8029FBF0/lbl_8029FBF8 (both declaration orders tried) to try to
 * influence the load/store interleaving around the `(f32)arg0`
 * int-to-float conversion boilerplate - zero effect on codegen either
 * way, consistent with the scheduling swap being downstream of the
 * constant-pool naming choice (once MWCC picks its own `@7` pool entry
 * instead of the real `lbl_8029FC00` global, everything after is fixed
 * by that, not by source-level argument shape).
 */
f64 Thunk_800FE9AC(f64, f32, f32);                  /* extern */
extern f64 lbl_8029FBF0;
extern f32 lbl_8029FBF8;
extern f32 lbl_8029FBFC;

u32 fn_80113708(s32 arg0) {
    return (u32) (lbl_8029FBFC * (f32) Thunk_800FE9AC(lbl_8029FBF0, lbl_8029FBF8 * (f32) arg0, lbl_8029FBF8));
}
