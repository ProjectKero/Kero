#ifndef GAME_ACTORCODE3CEXTRADATA_H
#define GAME_ACTORCODE3CEXTRADATA_H

#include <dolphin/types.h>

/* The extra data of a code 0x3C actor, a gadget that reacts to the level
 * player coming near. Only the fields TickActorCode3C uses are named. */
typedef struct ActorCode3CExtraData {
    u8 pad00[0x1C];
    s16 kind;               /* 0x1C: -1 picks the smaller effect table entry */
    u8 state;               /* 0x1E: 0 idle, 1 player away, 2 player near */
    u8 pad1F[5];
} ActorCode3CExtraData;

#endif
