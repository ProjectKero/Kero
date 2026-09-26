#ifndef GAME_SETCHANNELMTX_H
#define GAME_SETCHANNELMTX_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void GetChannelMtx(s32 chan, Mtx44 out);

s32 SetChannelMtx(s32 chan, Mtx44 mtx);

s32 SetChannelMtxMirrored(s32 chan, Mtx44 mtx, s32 mirrored);

#endif
