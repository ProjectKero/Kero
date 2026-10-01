#ifndef GAME_ACTORCODE1FEXTRADATA_H
#define GAME_ACTORCODE1FEXTRADATA_H

#include <dolphin/types.h>

/* Actor.extraData of code 0x1F (see InitActorExtraDataForCode1F); only the
 * field the orbit ring sparks touch is named. */
typedef struct ActorCode1FExtraData {
    u8 pad00[0x1F];
    u8 mode : 7;          /* 0x1F, upper seven bits */
    u8 unk1F_lo : 1;
} ActorCode1FExtraData;

#endif
