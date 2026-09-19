#ifndef _GAME_INVOKEDEBUGMARKERWRAPPER
#define _GAME_INVOKEDEBUGMARKERWRAPPER

#include <dolphin/types.h>

/* MusyX sndAddEmitter (src/musyx/runtime/snd3d.c) with Kero types. The real
 * order is (em, pos, dir, maxDis, comp, flags, fxid, maxVol, minVol, room);
 * the two floats go in FPRs, so listing them last calls it identically. */
s32 sndAddEmitter(s32 em, f32 *pos, s32 *dir, s32 flags, u16 fxid, u8 maxVol, s32 minVol, s32 room, f32 maxDis, f32 comp);

#endif
