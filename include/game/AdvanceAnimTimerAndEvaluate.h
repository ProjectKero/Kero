#ifndef GAME_ADVANCEANIMTIMERANDEVALUATE_H
#define GAME_ADVANCEANIMTIMERANDEVALUATE_H

#include <dolphin/types.h>

/*
 * Real body now confirmed (see game/AdvanceAnimTimerAndEvaluate.c's own doc comment for
 * the full field-by-field writeup) via direct disasm
 * (build/GKREB2/asm/auto_01_8012B5C0_text.s, 0x8012BF64-0x8012C17C) plus
 * the 3 keyframe helpers it depends on: MaybeGetAnimChannelDuration
 * (was fn_8012AD28), MaybeEvaluateAnimChannel (was fn_8012A8F0), and
 * MaybeCacheAnimChannelOrigin (was fn_8012AB2C) - all landed alongside
 * this pass. In short: advances `ctx`'s own +0x74 "anim" substruct's
 * running timer by `delta * anim->0xC4` (scaled by a shared frame-timing
 * constant), handles segment-end (either finishing, switching to a
 * newly-requested channel, or looping the current one), evaluates the
 * active channel via MaybeEvaluateAnimChannel, and writes the resulting
 * frame-to-frame POSITION DELTA (new blended position minus last frame's,
 * optionally scaled by a per-`ctx` mirror-flag vector) into `anim`'s own
 * +0xA0/+0xA4/+0xA8 fields - confirming this is a looping, root-motion-
 * style keyframe animation advance, not a plain "blend 2 positions"
 * helper as an earlier pass's guess assumed.
 *
 * `ctx` is `renderCtx` at game/ShopMenuGrid.c's own call site
 * (`AdvanceAnimTimerAndEvaluate(M2C_FIELD(arg0, void **, 0x700), lbl_8029DD88)`); `delta`
 * is NOT a real per-frame timestep there (that call site passes a
 * constant, `lbl_8029DD88` - see that file's own comment), though this
 * function treats it internally exactly like one.
 */
f32 AdvanceAnimTimerAndEvaluate(void *ctx, f32 delta);

#endif
