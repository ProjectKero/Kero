#ifndef GAME_CLODEXTRADATA_H
#define GAME_CLODEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/KeroVM.h"
#include "game/AlignedMtx44.h"
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a Clod (extra data code 0x21; its two ends are the two potholes it jumps between): built by
 * InitClod and stepped by TickClod. The trigger can be taken at
 * either end of a line; `basis` faces across that line and sits at `home`. */
typedef struct ClodExtraData {
    AnimBlendState anim;
    struct Actor *carried;  /* 0x1C */
    f32 stateTimer;         /* 0x20: seconds in the current state */
    u8 state;               /* 0x24: 0-7; 5 when built */
    u8 field25;             /* 0x25: SetClodField25 */
    u16 flags;              /* 0x26: 1 the second end was taken, 4 set once let go */
    Vec endA;               /* 0x28: where the trigger can be taken (flag 1 clear is the other end) */
    Vec endB;               /* 0x34 */
    Vec home;               /* 0x40: where the trigger rests: row 3 of basis */
    struct Actor *trigger;  /* 0x4C: its event runs at the state changes */
    KeroFiber *event; /* 0x50: the last event it started */
    u8 pad54[0x60 - 0x54];
    AlignedMtx44 basis;     /* 0x60: the trigger orientation, across the line from endB to endA */
    s32 unusedA0;           /* 0xA0: zeroed when built, never read */
    s32 linkedActor;        /* 0xA4: SetClodLinkedActor; never read, probably an actor handle */
    s32 unusedA8;           /* 0xA8: zeroed when built, never read */
    u8 padAC[0x14];
} ClodExtraData;

#endif
