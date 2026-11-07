#ifndef GAME_BONUSBUBBLEEXTRADATA_H
#define GAME_BONUSBUBBLEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* BonusBubbleExtraData.mode */
#define BONUS_BUBBLE_MODE_UNUSED_1 0x1  /* set on tower bubbles, never read */
#define BONUS_BUBBLE_MODE_UNUSED_2 0x2  /* set on a bubble ghost's bubble, never read */
#define BONUS_BUBBLE_MODE_UNUSED_4 0x4  /* set on tower bubbles, never read */
#define BONUS_BUBBLE_MODE_STILL 0x8     /* keeps the position still */
#define BONUS_BUBBLE_MODE_ONE_SHOT 0x10 /* stays popped after a hit (OpSetBonusBubbleOneShot) */
#define BONUS_BUBBLE_MODE_HIT 0x20      /* has been hit */
#define BONUS_BUBBLE_MODE_ONE_SHOT_HIT (BONUS_BUBBLE_MODE_ONE_SHOT | BONUS_BUBBLE_MODE_HIT)

/* The message a bonus bubble passes its event script (StartKeroEvent's last
 * argument): the points it is worth when hit, or this when a diving frog
 * (ABILITY_FLAG_DIVE or the Scuba Frog item) comes within its radius. */
#define BONUS_BUBBLE_EVENT_DIVER_NEAR (-1)

/* BonusBubbleExtraData.bits */
#define BONUS_BUBBLE_BITS_FLICKER_ODD 0x1 /* set while the flicker is in its odd half */

/* BonusBubbleExtraData.state */
typedef enum BonusBubbleState {
    BONUS_BUBBLE_WAITING = 0,
    BONUS_BUBBLE_POPPING = 1, /* counts `timer` to one second */
    BONUS_BUBBLE_GONE = 2     /* hidden */
} BonusBubbleState;

/* OpInitBonusBubble's second argument: the bubble's points. With this bit set it is a multiplier bubble,
 * and the low 15 bits are its factor (2 or 3): popping it makes the combo (combo + 1) * factor - 1,
 * at most 3, and scores nothing. */
#define BONUS_BUBBLE_MULTIPLIER 0x8000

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
    u8 state;             /* 0x1E: a BonusBubbleState */
    /* A bubble tower's bubble is drawn as a billboard number, which reads
     * this byte as BillboardNumber.flags, so the bits must sit where the
     * GameCube puts them. Clang on a little-endian target allocates bit
     * fields from the low bit, so the port declares them in reverse. */
#ifdef KERO_PORT
    u8 multiplier : 1;    /* 0x1F bit 0: popping it raises the combo by `points` instead of scoring */
    u8 mode : 7;          /* 0x1F, upper seven bits: 8 keeps the position still, 0x10 one-shot (stays
                           * cleared after a hit, OpSetBonusBubbleOneShot), 0x20 has been hit */
#else
    u8 mode : 7;          /* 0x1F, upper seven bits: 8 keeps the position still, 0x10 one-shot (stays
                           * cleared after a hit, OpSetBonusBubbleOneShot), 0x20 has been hit */
    u8 multiplier : 1;    /* 0x1F bit 0: popping it raises the combo by `points` instead of scoring */
#endif
    Vec base;             /* 0x20: the position it started at */
    f32 timer;            /* 0x2C */
    Vec scaleBase;        /* 0x30: the scale it started with */
    f32 *ghostFade;       /* 0x3C: a bubble ghost's bubble (InitBubbleGhost): the remaining amount of its fade */
    struct Actor *ghost;  /* 0x40: and the ghost it belongs to */
    f32 flickerTime;      /* 0x44: seconds the flicker has run */
    f32 flickerAngle;     /* 0x48: a random angle picked in each even half */
} BonusBubbleExtraData;

#endif
