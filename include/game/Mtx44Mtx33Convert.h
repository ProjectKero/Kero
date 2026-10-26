#ifndef GAME_MTX44MTX33CONVERT_H
#define GAME_MTX44MTX33CONVERT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void Mtx44ToMtx33(Mtx44 src, Mtx33 dst);

/* A second copy of Mtx33ToMtx44: expands a Mtx33 into a Mtx44. The game
 * has two independent copies of this function. */
void Mtx33ToMtx44Alt(Mtx44 dst, Mtx33 src);

#endif
