#ifndef GAME_GADGETSTATEEXTRADATA_H
#define GAME_GADGETSTATEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorEventRecord.h"
#include "game/AlignedMtx44.h"

struct Actor;

/* Actor.extraData of the gadget state machine TickGadget steps. Only the
 * fields the state machine touches are named. */
typedef struct GadgetStateExtraData {
    u8 pad00[0x1C];
    struct Actor *carried;  /* 0x1C */
    f32 unk20;              /* 0x20 */
    u8 state;               /* 0x24: 0-7 */
    u8 pad25;
    u16 flags;              /* 0x26: 1 the second end was taken, 4 set once let go */
    Vec endA;               /* 0x28: where the trigger can be taken (flag 1 clear is the other end) */
    Vec endB;               /* 0x34 */
    u8 pad40[0x4C - 0x40];
    struct Actor *trigger;  /* 0x4C: its event runs at the state changes */
    ActorEventRecord *event; /* 0x50: the last event it started */
    u8 pad54[0x60 - 0x54];
    AlignedMtx44 basis;     /* 0x60: the trigger orientation */
} GadgetStateExtraData;

#endif
