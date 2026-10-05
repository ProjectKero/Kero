#ifndef GAME_ACTORSWITCHEXTRADATA_H
#define GAME_ACTORSWITCHEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of the switch built by InitSwitch and worked on by the
 * mover-hit handler HitSwitch. Only the fields those functions touch are named. */
typedef struct ActorSwitchExtraData {
    u8 pad00[0x1C];
    struct Actor *presser;   /* 0x1C: the mover that pressed it */
    u8 state;                /* 0x20: 0 idle, 7 pressed */
    u8 flags;                /* 0x21: 1 pressed, 4 touched */
    s16 unk22;               /* 0x22 */
    u8 pad24[8];
    struct Actor *button;    /* 0x2C */
    struct Actor *partA;     /* 0x30: this and partB get flag 0x40 when pressed */
    struct Actor *partB;     /* 0x34 */
    struct Actor *partC;     /* 0x38: an optional third part (with its own extra data, code 0x3D) */
    Vec goal;                /* 0x3C */
    f32 unk48;               /* 0x48 */
    f32 unk4C;               /* 0x4C */
    f32 unk50;               /* 0x50 */
    u8 pad54[0x60 - 0x54];
    f32 unk60;               /* 0x60 */
    u8 pad64[0x6C - 0x64];
    struct Actor *nodeA;     /* 0x6C: pool nodes released when pressed */
    u8 pad70[4];
    struct Actor *nodeB;     /* 0x74: set by the script (SetActorExtraDataIntField0x74); the switch's
                              * glow (TickActorCode3D) keeps it in front of partA, toward the camera */
} ActorSwitchExtraData;

#endif
