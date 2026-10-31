#ifndef GAME_CARRYEXTRADATA_H
#define GAME_CARRYEXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData of an actor that can pick another actor up (see
 * TryPickUpItem). Only the fields that function touches are named. */
typedef struct CarrierExtraData {
    u8 pad00[0x1C];
    struct Actor *carried;   /* 0x1C: the actor it holds */
    u8 pad20[8];
    u8 holding;              /* 0x28: set once it has picked something up */
    struct Actor *target;    /* 0x2C: the actor whose position the pickup range is measured from */
} CarrierExtraData;

/* CarryExtraData.flags */
#define CARRIED_FLAG_NO_PICKUP 0x80  /* the player cannot be picked up (the rewound-player bit) */

/* Actor.extraData of an actor that can be picked up. */
typedef struct CarriedExtraData {
    u32 flags;               /* 0x00: CARRIED_FLAG_* */
    u8 pad04[4];
    struct Actor *carrier;   /* 0x08 */
    u8 pad0C[0x7A - 0xC];
    u8 kind;                 /* 0x7A: 6 for the kind HitSwitch picks up */
} CarriedExtraData;

#endif
