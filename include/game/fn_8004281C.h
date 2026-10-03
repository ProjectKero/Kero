#ifndef GAME_FN_8004281C
#define GAME_FN_8004281C

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* An orthonormal basis looking along `dir`, into rows 0-2 of `out`. */
MtxPtr BuildBasisFromDirection(Vec *dir, Mtx44 out);

#endif
