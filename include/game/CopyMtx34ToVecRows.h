#ifndef GAME_FN_80042794
#define GAME_FN_80042794

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Copies rows 0-2 of `src` into `dst[0..2]` and normalizes each. */
Vec *CopyMtx34ToVecRows(Vec *dst, Mtx44 src);

#endif
