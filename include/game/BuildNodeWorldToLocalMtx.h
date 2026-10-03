#ifndef _GAME_BUILDNODEWORLDTOLOCALMTX
#define _GAME_BUILDNODEWORLDTOLOCALMTX

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Builds a Actor's own world-to-local inverse-transform Mtx44 -
 * see game/BuildNodeWorldToLocalMtx.c's own doc comment. Shared by 8 real
 * callers that used to each hand-copy their own separate extern for it. */
struct Actor;

void BuildNodeWorldToLocalMtx(Mtx44 out, struct Actor *node);

#endif
