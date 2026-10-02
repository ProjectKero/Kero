#ifndef GAME_ACTORTYPE13EXTRADATA_H
#define GAME_ACTORTYPE13EXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "musyx/musyx.h"

/* Actor.extraData for a type-13 actor: a positioned sound effect's MusyX
 * emitter (see SpawnSfxEmitterActor). */
typedef struct ActorType13ExtraData {
    s32 unk0;             /* 0x00 */
    SND_EMITTER emitter;  /* 0x04 */
    u8 params[0xA];       /* 0x54 - the SND_PARAMETER_INFO of SpawnSfxActor's emitter */
    s16 tag;              /* 0x5E - SpawnSfxActor's tag argument */
    u8 volume;            /* 0x60 - the volume the emitter was started with */
    u8 pad61[7];
    f32 timer;            /* 0x68 - counts down to release; exactly 0 means it never expires */
    Vec lastPos;          /* 0x6C - the emitter's world position last tick */
    Vec velocity;         /* 0x78 - its movement per second */
} ActorType13ExtraData; /* size 0x84 */

#endif
