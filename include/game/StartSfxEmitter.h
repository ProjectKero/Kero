#ifndef GAME_STARTSFXEMITTER_H
#define GAME_STARTSFXEMITTER_H

#include <dolphin/types.h>
#include "musyx/musyx.h"

extern SND_FVECTOR g_emitterSfxDir;

void StartSfxEmitter(s32 fxId, SND_EMITTER *emitter, Vec *pos, s32 volume, f32 maxDistance);

#endif
