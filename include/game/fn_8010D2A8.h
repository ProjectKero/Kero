#ifndef GAME_FN_8010D2A8
#define GAME_FN_8010D2A8

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed returns a u32 "stop
 * the loop" flag (game/macHandleActive.c's own disasm audit: `mr r30, r3`
 * immediately after the `bl`, same convention as mcmdWait/
 * mcmdAddKey). */
u32 mcmdGosub(void *ctx, void *event);

#endif
