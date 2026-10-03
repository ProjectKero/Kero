#ifndef GAME_INVOKEMARKER_H
#define GAME_INVOKEMARKER_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "musyx/musyx.h"

extern SND_FVECTOR g_positionSfxDir;

void PlaySfxAtPosition(s32 fxId, Vec *pos, s32 volume, f32 maxDistance);

#endif
