#ifndef GAME_COPYMTX34TOVECROWS_H
#define GAME_COPYMTX34TOVECROWS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Copies rows 0-2 of `src` into `dst[0..2]` and normalizes each. */
Vec *CopyMtx34ToVecRows(Vec *dst, Mtx44 src);

#endif
