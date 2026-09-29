#ifndef GAME_ACTORSWITCHEXTRADATA_H
#define GAME_ACTORSWITCHEXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData of the switch the mover-hit handler fn_80078C4C works on.
 * Only the fields that function touches are named. */
typedef struct ActorSwitchExtraData {
    u8 pad00[0x1C];
    struct Actor *presser;   /* 0x1C: the mover that pressed it */
    u8 state;                /* 0x20: 0 idle, 7 pressed */
    u8 flags;                /* 0x21: 1 pressed, 4 touched */
    u8 pad22[0xA];
    struct Actor *button;    /* 0x2C */
    struct Actor *partA;     /* 0x30: this and partB are hidden flags 0x40 when pressed */
    struct Actor *partB;     /* 0x34 */
    u8 pad38[0x6C - 0x38];
    struct Actor *nodeA;     /* 0x6C: pool nodes released when pressed */
    u8 pad70[4];
    struct Actor *nodeB;     /* 0x74 */
} ActorSwitchExtraData;

#endif
