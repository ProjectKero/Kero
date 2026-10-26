#ifndef GAME_BUBBLEGHOSTEXTRADATA_H
#define GAME_BUBBLEGHOSTEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a code 0x20 gadget (InitBubbleGhost): a ghost and its
 * bonus bubble, `bubble`, which takes its place every few seconds. The player
 * that steps into range is carried round the gadget (`spin` about `spinAxis`)
 * and let out of `bubble`. */
typedef struct BubbleGhostExtraData {
    AnimBlendState anim;
    struct Actor *carried;  /* 0x1C: the player it has taken hold of, or NULL */
    f32 timer;              /* 0x20: seconds in the current state */
    u16 flags;              /* 0x24: bit 1 cleared each tick, bit 2 the tracker is running, bit 4 the effects are showing, bit 8 built */
    u8 state;               /* 0x26: see TickBubbleGhost */
    u8 pointColumn;         /* 0x27: column of kBubbleGhostPointTable */
    u8 tier;                /* 0x28: row of kBubbleGhostPointTable */
    u8 pad29[3];
    s16 launchYaw;          /* 0x2C: degrees the launch direction is turned about the vertical */
    s16 yawSpread;          /* 0x2E: how far in degrees a random draw may move it */
    f32 maxSpeed;           /* 0x30: launch speed ceiling */
    f32 minSpeed;           /* 0x34: and floor */
    f32 cooldown;           /* 0x38: seconds before it can take hold again; starts as a random 0-4 */
    struct Actor *child;    /* 0x3C */
    struct Actor *bubble;  /* 0x40 */
    struct Actor *effectA;  /* 0x44 */
    struct Actor *effectB;  /* 0x48 */
    f32 liftY;              /* 0x4C: how far the carried player is held above the gadget */
    f32 spin;               /* 0x50: radians the carried player has been turned */
    Vec spinAxis;           /* 0x54: it is turned about this */
    Vec grabPos;            /* 0x60: where the carried player was when it was taken hold of */
    Vec home;               /* 0x6C */
    struct Actor *sfx;      /* 0x78: the looping sound emitter while it spins, or NULL */
} BubbleGhostExtraData;

/* The extra data of the bonus bubble InitBubbleGhost gives a ghost. Only the fields it
 * sets are named. */
typedef struct BubbleGhostBubbleExtraData {
    u8 pad00[0x1F];
    u8 mode : 7;          /* 0x1F, upper seven bits */
    u8 multiplier : 1;    /* 0x1F bit 0: BonusBubbleExtraData.multiplier */
    u8 pad20[0x3C - 0x20];
    void *effectData;     /* 0x3C: the second effect's data (+0x1C) */
    struct Actor *owner;  /* 0x40 */
} BubbleGhostBubbleExtraData;

#endif
