#ifndef _GAME_SWITCHANIMCHANNEL
#define _GAME_SWITCHANIMCHANNEL

#include <dolphin/types.h>
#include "game/Actor.h"

/*
 * Real 2-arg signature confirmed by 4 existing callers
 * (game/SetTargetIdAndFlag.c, game/AllocRenderSlotFromKey.c,
 * game/InitRenderSlotFromTemplate.c, game/fn_800ABFE0.c - the first via
 * a byte-identical TRUE 100% match, `SwitchAnimChannel(ctx, 0)`).
 * `ctx`'s own +0x74 dereference matches `Actor.extraData` exactly.
 * `a` (an s32 stored/compared against directly, no float use).
 */
void SwitchAnimChannel(Actor *ctx, s32 a);

#endif
