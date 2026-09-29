#ifndef _GAME_BUILDLOOKATMTX44
#define _GAME_BUILDLOOKATMTX44

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A view matrix at `eye` looking at `target`, with `up` as the up hint;
 * FALSE (and `m` untouched) if eye and target coincide. */
BOOL BuildLookAtMtx44(Mtx44 m, Vec *eye, Vec *target, Vec *up);

#endif
