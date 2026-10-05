#ifndef GAME_GADGETSTATEEXTRADATA_H
#define GAME_GADGETSTATEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorEventRecord.h"
#include "game/AlignedMtx44.h"

struct Actor;

/* Actor.extraData of a Clod (extra data code 0x21; its two ends are the two potholes it jumps between): built by
 * InitClod and stepped by TickClod. The trigger can be taken at
 * either end of a line; `basis` faces across that line and sits at `home`. */
typedef struct ClodExtraData {
    u8 pad00[0x1C];
    struct Actor *carried;  /* 0x1C */
    f32 unk20;              /* 0x20 */
    u8 state;               /* 0x24: 0-7; 5 when built */
    u8 field25;             /* 0x25: SetActorExtraDataByteField0x25 */
    u16 flags;              /* 0x26: 1 the second end was taken, 4 set once let go */
    Vec endA;               /* 0x28: where the trigger can be taken (flag 1 clear is the other end) */
    Vec endB;               /* 0x34 */
    Vec home;               /* 0x40: where the trigger rests: row 3 of basis */
    struct Actor *trigger;  /* 0x4C: its event runs at the state changes */
    ActorEventRecord *event; /* 0x50: the last event it started */
    u8 pad54[0x60 - 0x54];
    AlignedMtx44 basis;     /* 0x60: the trigger orientation, across the line from endB to endA */
    s32 unkA0;              /* 0xA0 */
    s32 unkA4;              /* 0xA4: SetActorExtraDataIntField0xA4 */
    s32 unkA8;              /* 0xA8 */
} ClodExtraData;

#endif
