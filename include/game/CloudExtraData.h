#ifndef GAME_CLOUDEXTRADATA_H
#define GAME_CLOUDEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a Cloud (code 0x09, InitCloud). Only the fields that
 * function writes are named. */
typedef struct CloudExtraData {
    AnimBlendState anim;
    u8 phase;              /* 0x1C: 0 waiting, 1 and 3 the grab, 2 the launch, 4 and 5 the release */
    u8 pad1D;
    u8 busy;               /* 0x1E: nonzero freezes the machine */
    u8 order;              /* 0x1F: 0-2, the order the three entries are queued in (and the kind of grab: 2 is the special one) */
    u8 held;               /* 0x20: nonzero keeps the player in pose 7 */
    u8 pad21[3];
    struct Actor *actor;   /* 0x24 */
    struct Actor *child;   /* 0x28 */
    s32 eventCode;         /* 0x2C: the script event the phases start */
} CloudExtraData;

#endif
