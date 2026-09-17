#ifndef GAME_FN_8010D2A8
#define GAME_FN_8010D2A8

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed returns a u32 "stop
 * the loop" flag (game/fn_801101C0.c's own disasm audit: `mr r30, r3`
 * immediately after the `bl`, same convention as fn_8010CFB8/
 * MaybeAdjustClampedFieldFromEvent). */
u32 fn_8010D2A8(void *ctx, void *event);

#endif
