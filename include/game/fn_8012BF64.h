#ifndef GAME_FN_8012BF64_H
#define GAME_FN_8012BF64_H

#include <dolphin/types.h>

/*
 * Purpose only partially confirmed - NOT the "paired-single position
 * blend" a prior pass guessed from its game/ShopMenuGrid.c call site.
 * Real disasm (build/GKREB2/asm/auto_01_8012B5C0_text.s, 0x8012BF64-
 * 0x8012C17C) shows only 2 real incoming parameters are ever read:
 * `ctx` (r3, immediately dereferenced at ctx+0x74 to reach an
 * animation-channel-style substruct - same +0x74 convention as
 * fn_8012C2B0) and a float `delta` (f1, used once as a multiplier).
 * The other 2 "arguments" a prior pass's game/ShopMenuGrid.c call site
 * guessed (`target`, `blended`) are m2c misattributions - dead live
 * registers at the call site, never read inside this function's real
 * body. `delta` is used internally like a per-frame timestep (scaled
 * by a ctx-local rate field and accumulated into a running timer), but
 * game/ShopMenuGrid.c's own real call site passes it the CONSTANT
 * `lbl_8029DD88` (a highlight-quantize scale used elsewhere in that
 * same function, confirmed via direct disasm's register residency -
 * no fresh load happens right before that particular `bl`), not an
 * actual frame delta - so the parameter's real general-purpose role
 * may be broader than "timestep".
 *
 * The body itself advances a keyframe-driven animation-channel timer
 * (ctx->0x74's own +0xB8/+0xC0/+0xC4/+0xC8/+0xD0/+0xD4 fields), looks
 * up keyframe table entries via 3 more still-unclaimed helpers
 * (fn_8012AD28/fn_8012A8F0/fn_8012AB2C), and blends a position via
 * real paired-single ps_sub/ps_mul ops into ctx->0x74's own +0xA0/+0xA8
 * fields - genuinely too large/dependent on those 3 unclaimed helpers
 * to fully decompile in this pass. Signature-only landing: confirms
 * the real 2-arg shape so callers stop passing bogus extra arguments.
 */
void fn_8012BF64(void *ctx, f32 delta);

#endif
