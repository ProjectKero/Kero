#ifndef GAME_ACTORTYPE13EXTRADATA_H
#define GAME_ACTORTYPE13EXTRADATA_H

#include <dolphin/types.h>
#include "musyx/musyx.h"

/* Actor.extraData for a type-13 actor: a positioned sound effect's MusyX
 * emitter (see SpawnSfxEmitterActor). */
typedef struct ActorType13ExtraData {
    s32 unk0;             /* 0x00 */
    SND_EMITTER emitter;  /* 0x04 */
    u8 params[0xA];       /* 0x54 - the SND_PARAMETER_INFO of fn_800CBF34's emitter */
    s16 tag;              /* 0x5E - fn_800CBF34's tag argument */
    u8 volume;            /* 0x60 - the volume the emitter was started with */
    u8 pad61[0x23];
} ActorType13ExtraData; /* size 0x84 */

#endif
