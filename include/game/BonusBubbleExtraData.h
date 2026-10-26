#ifndef GAME_BONUSBUBBLEEXTRADATA_H
#define GAME_BONUSBUBBLEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* Actor.extraData of a bonus bubble (codes 0x1F, 0x25 and 0x42; InitBonusBubble):
 * a soap bubble worth points that wobbles round the position and scale it
 * started with and pops when the frog hits it. Only the fields the code
 * touches are named. */
typedef struct BonusBubbleExtraData {
    u8 pad00[0x14];
    u32 bits;             /* 0x14: bit 0 is set while the flicker is in its odd half */
    u8 pad18[4];
    s16 points;           /* 0x1C: what popping it awards: HitBonusBubble scales it by the combo and passes
                           * it to the bubble's event (SetBonusBubblePoints); a random 0-70 by default */
    u8 state;             /* 0x1E: 0 waiting, 1 popping (counts `timer` out), 2 gone */
    u8 mode : 7;          /* 0x1F, upper seven bits: 8 keeps the position still, 0x10 one-shot (stays
                           * cleared after a hit, OpSetBonusBubbleOneShot), 0x20 has been hit */
    u8 multiplier : 1;    /* 0x1F bit 0: popping it raises the combo by `points` instead of scoring */
    Vec base;             /* 0x20: the position it started at */
    f32 timer;            /* 0x2C */
    Vec scaleBase;        /* 0x30: the scale it started with */
    f32 *ghostFade;       /* 0x3C: a bubble ghost's bubble (InitBubbleGhost): the remaining amount of its fade */
    struct Actor *ghost;  /* 0x40: and the ghost it belongs to */
    f32 flickerTime;      /* 0x44: seconds the flicker has run */
    f32 flickerAngle;     /* 0x48: a random angle picked in each even half */
} BonusBubbleExtraData;

#endif
