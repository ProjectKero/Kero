#ifndef GAME_ACTORTYPE61EXTRADATA_H
#define GAME_ACTORTYPE61EXTRADATA_H

#include <dolphin/types.h>

struct ActorSwitchExtraData;

/* Actor.extraData set up by fn_800798E0 (InitCtxSubtypeAndAllocExtraData
 * code 0x3D) for a switch's third part. Only the fields that function writes
 * are named. */
typedef struct ActorType61ExtraData {
    u8 pad00[0x24];
    u8 unk24;                        /* 0x24 */
    u8 pad25[3];
    struct ActorSwitchExtraData *owner; /* 0x28: the switch */
    s32 texture[3];                  /* 0x2C: the same texture binding word three times */
} ActorType61ExtraData;

#endif
