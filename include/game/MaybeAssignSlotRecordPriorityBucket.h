#ifndef GAME_MAYBEASSIGNSLOTRECORDPRIORITYBUCKET
#define GAME_MAYBEASSIGNSLOTRECORDPRIORITYBUCKET

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Real signature ground-truth-confirmed via game/macHandleActive.c's own disasm audit of this, its sole confirmed call site. */
void voiceSetPriority(void *ctx, u8 arg1);

#endif
