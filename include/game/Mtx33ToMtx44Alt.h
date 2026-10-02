#ifndef GAME_MTX33TOMTX44ALT_H
#define GAME_MTX33TOMTX44ALT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Distinct name from game/Mtx33ToMtx44.c's own `Mtx33ToMtx44` (real
 * address 0x80042724) - this is a SEPARATE retail function at a
 * different address (0x80069B6C) doing the same logical operation
 * (expand a Mtx33 into a Mtx44) with different padding constants
 * (lbl_8029DE80/lbl_8029DE84 vs that file's kMtxExpandZero/
 * kMtxExpandOne) - the game genuinely has 2 independent copies. */
void Mtx33ToMtx44Alt(Mtx44 dst, Vec src[3]);

#endif
