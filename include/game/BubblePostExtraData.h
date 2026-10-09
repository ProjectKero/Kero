#ifndef GAME_BUBBLEPOSTEXTRADATA_H
#define GAME_BUBBLEPOSTEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a Bubble Post (code 0x35, space2): one of 40 posts,
 * each with a 100-point bonus bubble on top. Hitting any post flips the
 * bubbles of all of them between shown and hidden (TickBubblePost). */
typedef struct BubblePostExtraData {
    AnimBlendState anim;
    struct Actor *mover;   /* 0x1C: the mover that hit it, until state 2 ends */
    u8 state;              /* 0x20: 0 idle, 1 hit, 2 counting, 3 reset */
    u8 pad21[3];
    f32 timer;             /* 0x24: seconds in state 2 */
} BubblePostExtraData;

#endif
