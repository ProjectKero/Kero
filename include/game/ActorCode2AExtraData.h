#ifndef GAME_ACTORCODE2AEXTRADATA_H
#define GAME_ACTORCODE2AEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorEventRecord.h"

/* The extra data of a code 0x2A actor. Only the fields TickActorCode2A and
 * its idle state touch are named. */
typedef struct ActorCode2AExtraData {
    u8 pad00[0x1C];
    Actor *caught;               /* 0x1C: the player it caught */
    f32 timer;                   /* 0x20 */
    u8 state;                    /* 0x24: 0 waiting, 1 pulling in, 2 let go, 3 wait for the event, 4 reset */
    s8 zoneIndex;                /* 0x25: which ring or box it was reached through */
    u8 flags;                    /* 0x26: bit 0 the event is over, bit 1 the player is carried */
    s8 table;                    /* 0x27: >= 0 picks a ring set, < 0 a box set */
    ActorEventRecord *event;     /* 0x28: the record StartActorEvent bound  */
} ActorCode2AExtraData;

/* A set of nested rings: the player is in ring i when its squared distance
 * is below radiusSq[i]. */
typedef struct ActorCode2ARings {
    s32 count;
    f32 radiusSq[4];
} ActorCode2ARings;

/* The ring sets ActorCode2A actors pick by their table index; the
 * AppendSquaredValueTo*List ops fill them. */
typedef struct ActorCode2ARingSets {
    ActorCode2ARings sets[2];
    u8 pad28[4]; /* never referenced */
} ActorCode2ARingSets;

extern ActorCode2ARingSets g_actorCode2ARings;

/* A set of nested boxes: half extents in x and z. */
typedef struct ActorCode2ABoxes {
    s32 count;
    f32 halfX[4];
    f32 halfZ[4];
} ActorCode2ABoxes;

/* The boxes ActorCode2A actors pick by their table index; AppendActorCode2ABox
 * fills them and ResetSpawnParamRecordCluster clears them. */
extern ActorCode2ABoxes g_actorCode2ABoxes[1];

#endif
