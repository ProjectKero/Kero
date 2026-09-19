#ifndef GAME_FN_801133DC
#define GAME_FN_801133DC

#include <dolphin/types.h>

/* Confirmed 1-arg (ctx) via game/macHandleActive.c's own disasm audit
 * (`mr r3,r31` immediately before the `bl`). See game/
 * SlotResourceClaimCluster_80113368.c's own doc comment for the real
 * claim-table body. */
void voiceSetLastStarted(void *ctx);

#endif
