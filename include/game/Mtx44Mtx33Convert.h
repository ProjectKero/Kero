#ifndef GAME_MTX44MTX33CONVERT_H
#define GAME_MTX44MTX33CONVERT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void Mtx44ToMtx33(Mtx44 src, Mtx33 dst);

/* Distinct name from game/Mtx33ToMtx44.c's own `Mtx33ToMtx44` (real
 * address 0x80042724) - this is a SEPARATE retail function at a
 * different address (0x80069B6C) doing the same logical operation
 * (expand a Mtx33 into a Mtx44), each with its own pooled 0.0f/1.0f - the
 * game genuinely has 2 independent copies. */
void Mtx33ToMtx44Alt(Mtx44 dst, Mtx33 src);

#endif
