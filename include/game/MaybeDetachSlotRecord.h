#ifndef GAME_MAYBEDETACHSLOTRECORD
#define GAME_MAYBEDETACHSLOTRECORD

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed 1-arg (ctx) via game/
 * macHandleActive.c's own disasm audit: 3 identical call sites there all show
 * r3=ctx, never reassigned, immediately before each `bl`. */
void voiceFree(void *ctx);

#endif
