#ifndef _GAME_FN_8012C2B0
#define _GAME_FN_8012C2B0

#include <dolphin/types.h>

/* Real signature (void *ctx, s32 a) - confirmed by 4 agreeing callers
 * (game/AllocRenderSlotFromKey.c, game/InitRenderSlotFromTemplate.c,
 * game/SetTargetIdAndFlag.c, game/fn_800ABFE0.c), all finishing a
 * render-slot init with fn_8012C2B0(ctx, 0). Still auto-blob
 * passthrough, not independently landed itself. */
void fn_8012C2B0(void *ctx, s32 a);

#endif
