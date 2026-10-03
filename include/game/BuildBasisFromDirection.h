#ifndef GAME_BUILDBASISFROMDIRECTION_H
#define GAME_BUILDBASISFROMDIRECTION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* An orthonormal basis looking along `dir`, into rows 0-2 of `out`. */
MtxPtr BuildBasisFromDirection(Vec *dir, Mtx44 out);

#endif
