#ifndef GAME_ACTORCODE1FEXTRADATA_H
#define GAME_ACTORCODE1FEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Actor.extraData of code 0x1F (see InitActorExtraDataForCode1F): a flickering
 * billboard that jitters round the position and scale it started with. Only
 * the fields the code touches are named. */
typedef struct ActorCode1FExtraData {
    u8 pad00[0x14];
    u32 bits;             /* 0x14: bit 0 is set while the flicker is in its odd half */
    u8 pad18[4];
    s16 phase;            /* 0x1C: random start phase; HitComboTarget scales it as a stride and forwards it to StartActorEvent */
    u8 state;             /* 0x1E: 0 jitters, 1 counts `timer` out, 2 is done */
    u8 mode : 7;          /* 0x1F, upper seven bits: 8 keeps the position still */
    u8 unk1F_lo : 1;      /* 0x1F bit 0: HitComboTarget's stride-into-field77B path */
    Vec base;             /* 0x20: the position it started at */
    f32 timer;            /* 0x2C */
    Vec scaleBase;        /* 0x30: the scale it started with */
    u8 pad3C[8];
    f32 flickerTime;      /* 0x44: seconds the flicker has run */
    f32 flickerAngle;     /* 0x48: a random angle picked in each even half */
} ActorCode1FExtraData;

#endif
