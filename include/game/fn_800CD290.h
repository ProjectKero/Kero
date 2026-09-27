#ifndef GAME_FN_800CD290
#define GAME_FN_800CD290

#include <dolphin/types.h>
#include "musyx/musyx.h"

extern SND_FVECTOR g_emitterSfxDir;

void StartSfxEmitter(s32 fxId, SND_EMITTER *emitter, f32 *pos, s32 volume, f32 maxDistance);

#endif
