#ifndef GAME_TRANSPOSEMTX44INPLACE_H
#define GAME_TRANSPOSEMTX44INPLACE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Real 2nd-vs-1st-arg question doesn't apply - only ever called with a
 * single Mtx44 argument, right after GetChannelMtx(1, mtx) - see
 * game/GetInverseViewRotation.c's own sibling call sequence and game/DrawPlayerMarkerBillboard.c's
 * own top comment. */
void TransposeMtx44InPlace(Mtx44 mtx);

#endif
