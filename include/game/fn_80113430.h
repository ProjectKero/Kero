#ifndef GAME_FN_80113430
#define GAME_FN_80113430

#include <dolphin/types.h>

/* `selfIndex` is a real, confirmed-but-unused second parameter: game/
 * SlotRecordFreeListCluster_80111BEC.c's own caller passes ctx->0xF4
 * (r4 freshly set right before the `bl`, not a leftover), but this
 * function's own body re-reads ctx->0xF4 itself and never touches the
 * incoming r4 register at all (overwritten on the very first
 * instruction) - a genuinely dead parameter, not a caller mis-guess.
 * Declaring it here (rather than dropping it) costs zero bytes either
 * way since MWCC never emits code for an unread parameter, and matches
 * the real caller-side evidence for its existence. */
void voiceResetLastStarted(void *ctx, s32 selfIndex);

#endif
