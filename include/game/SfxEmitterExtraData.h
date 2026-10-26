#ifndef GAME_SFXEMITTEREXTRADATA_H
#define GAME_SFXEMITTEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "musyx/musyx.h"

/* Actor.extraData for a sound-emitter actor: a positioned sound effect's MusyX
 * emitter (see SpawnSfxEmitterActor). */
typedef struct SfxEmitterExtraData {
    s32 maxDistance;       /* 0x00 - the maximum distance in hundredths, set at spawn; never read */
    SND_EMITTER emitter;  /* 0x04 */
    u8 params[0xA];       /* 0x54 - the SND_PARAMETER_INFO of SpawnSfxActor's emitter */
    s16 tag;              /* 0x5E - SpawnSfxActor's tag argument */
    u8 volume;            /* 0x60 - the volume the emitter was started with */
    u8 pad61[7];
    f32 timer;            /* 0x68 - counts down to release; exactly 0 means it never expires */
    Vec lastPos;          /* 0x6C - the emitter's world position last tick */
    Vec velocity;         /* 0x78 - its movement per second */
} SfxEmitterExtraData; /* size 0x84 */

#endif
