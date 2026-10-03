#ifndef GAME_ROTATINGTEXMTX_H
#define GAME_ROTATINGTEXMTX_H

#include <dolphin/mtx.h>

/* The shared texture matrix (channel 6) game/UpdateRotatingTexMatrix.c
 * rebuilds every frame; defined as u8[0x40] in game/DolphinRuntimeState.c. */
extern Mtx44 g_rotatingTexMtx;

#endif
