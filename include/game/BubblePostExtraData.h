#ifndef GAME_BUBBLEPOSTEXTRADATA_H
#define GAME_BUBBLEPOSTEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* BubblePostExtraData.state */
typedef enum BubblePostState {
    BUBBLE_POST_STATE_IDLE = 0,
    BUBBLE_POST_STATE_HIT = 1,      /* runs BUBBLE_POST_EVENT_HIT and flips the shared toggle (TOGGLED_ON or _OFF) */
    BUBBLE_POST_STATE_COOLDOWN = 2, /* non-solid for 1.5 seconds, then BUBBLE_POST_EVENT_REARMED */
    BUBBLE_POST_STATE_REARM = 3     /* back to IDLE (also the state after Init) */
} BubblePostState;

/* The message a bubble post passes its event script (StartKeroEvent's last argument). */
typedef enum BubblePostEvent {
    BUBBLE_POST_EVENT_HIT = 0,         /* it is hit */
    BUBBLE_POST_EVENT_TOGGLED_ON = 1,  /* the shared toggle is now 1 */
    BUBBLE_POST_EVENT_TOGGLED_OFF = 2, /* the shared toggle is now 0 */
    BUBBLE_POST_EVENT_REARMED = 3      /* solid again after 1.5 seconds */
} BubblePostEvent;

/* Actor.extraData of a Bubble Post (ACTOR_CODE_BUBBLE_POST, space2): one of 40 posts,
 * each with a 100-point bonus bubble on top. Hitting any post flips the
 * bubbles of all of them between shown and hidden (TickBubblePost). */
typedef struct BubblePostExtraData {
    AnimBlendState anim;
    struct Actor *mover;   /* 0x1C: the mover that hit it, until BUBBLE_POST_STATE_COOLDOWN ends */
    u8 state;              /* 0x20: a BubblePostState */
    f32 timer;             /* 0x24: seconds in BUBBLE_POST_STATE_COOLDOWN */
} BubblePostExtraData;

#endif
