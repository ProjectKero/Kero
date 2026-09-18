#ifndef _GAME_SWITCHANIMCHANNEL
#define _GAME_SWITCHANIMCHANNEL

#include <dolphin/types.h>

/*
 * Confirmed via direct disasm (build/GKREB2/asm/auto_01_8012B5C0_text.s,
 * 0x8012C2B0-0x8012C38C) to take exactly 2 arguments: `ctx` (r3, then
 * dereferences ctx+0x74 to reach an animation-channel-style substruct -
 * same +0x74 convention as AdvanceAnimTimerAndEvaluate, see game/ShopMenuGrid.c) and
 * `a` (r4, an s32 stored/compared against directly, no float use).
 * Real 2-arg signature already independently confirmed by 4 existing
 * callers (game/SetTargetIdAndFlag.c, game/AllocRenderSlotFromKey.c,
 * game/InitRenderSlotFromTemplate.c, game/fn_800ABFE0.c - the first via
 * a byte-identical TRUE 100% match, `SwitchAnimChannel(ctx, 0)`).
 * game/ShopMenuGrid.c's own call site previously guessed a bogus 5-arg
 * signature (an m2c misattribution reusing 3 unrelated live registers
 * as fake extra parameters) - fixed to match this real signature.
 */
void SwitchAnimChannel(void *ctx, s32 a);

#endif
