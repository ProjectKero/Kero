#ifndef _GAME_FN_80131F4C
#define _GAME_FN_80131F4C

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* real 2nd param is a Mtx44 out-param, not a 6-float rect - confirmed via
 * game/LevelStateUpdate.c's real call site: the retail bl immediately
 * after this call targets 0x8014257C (game/AxisAngleToMtx44.c's confirmed
 * Mtx44 affine-invert), and the stack gap between the two buffers there is
 * exactly 0x40 bytes (sizeof(Mtx44)). Also called from game/fn_800ABD74.c
 * as fn_80131F4C(1, arg2) where arg2 is built up via Mtx44Identity/
 * SetChannelMtx just before - consistent with a Mtx44, not a rect. */
void fn_80131F4C(s32 mode, Mtx44 mtx);

#endif
