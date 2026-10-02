#ifndef GAME_MTX33TOMTX44_H
#define GAME_MTX33TOMTX44_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Expands the three basis rows `src` into the upper-left 3x3 of a 4x4. */
void Mtx33ToMtx44(Mtx44 dst, Vec src[3]);

#endif
