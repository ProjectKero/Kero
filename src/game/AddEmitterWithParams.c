#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AddEmitterWithParams.h"
#include "game/SoundBankState.h"
#include "musyx/musyx.h"

/* An all-zero direction: the emitter faces nowhere. */
extern const SND_FVECTOR lbl_8014CC20;

/**
 * @note Address: 0x800CD200
 * @note Size: 0x90
 *
 * Adds the 3D sound `fxid` to `emitter` at `pos`, with its y negated, no
 * facing (an all-zero direction), all flags set (0xF), volume `maxVol`, the
 * game's emitter compensation and the parameters `para`; `maxDis` is its
 * range. Returns the voice id. Nothing calls it.
 *
 * NonMatching: first cut; retail interleaves the two vectors' stores and the
 * argument setup differently.
 */
SND_VOICEID AddEmitterWithParams(u16 fxid, SND_EMITTER *emitter, Vec *pos, u8 maxVol, SND_PARAMETER_INFO *para, f32 maxDis) {
    SND_FVECTOR position;
    SND_FVECTOR direction;

    direction = lbl_8014CC20;
    position.x = pos->x;
    position.y = -pos->y;
    position.z = pos->z;
    return sndAddEmitterPara(emitter, &position, &direction, maxDis, g_songBankState.emitterComp, 0xF, fxid, maxVol, 0, NULL, para);
}
