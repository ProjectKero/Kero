#ifndef GAME_ADDEMITTERWITHPARAMS_H
#define GAME_ADDEMITTERWITHPARAMS_H

#include <dolphin/types.h>
#include "musyx/musyx.h"

/* Adds a 3D sound `fxid` at `pos` (its y negated) to `emitter`, with no
 * facing, at volume `maxVol`, the game's emitter compensation and the
 * parameters `para`; `maxDis` is its range. Returns the voice id. */
/* The (zero) direction AddEmitterWithParams gives every emitter. */
extern SND_FVECTOR g_paraEmitterSfxDir;

SND_VOICEID AddEmitterWithParams(s32 fxid, SND_EMITTER *emitter, Vec *pos, s32 maxVol, SND_PARAMETER_INFO *para, f32 maxDis);

#endif
