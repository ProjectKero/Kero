#ifndef _GAME_SETACTORROTFROMMTXCOLUMNS
#define _GAME_SETACTORROTFROMMTXCOLUMNS

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Sets `actor`'s rotation basis from the columns of `m`. */
static inline void SetActorRotFromMtxColumns(Actor *actor, Mtx44 m) {
    actor->rot[0].x = m[0][0];
    actor->rot[0].y = m[1][0];
    actor->rot[0].z = m[2][0];
    actor->rot[1].x = m[0][1];
    actor->rot[1].y = m[1][1];
    actor->rot[1].z = m[2][1];
    actor->rot[2].x = m[0][2];
    actor->rot[2].y = m[1][2];
    actor->rot[2].z = m[2][2];
}

#endif
