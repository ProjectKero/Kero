#ifndef GAME_FADEORBITEXTRADATA_H
#define GAME_FADEORBITEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Actor.extraData of the fade-in orbit effect ticked by TickFadeInOrbitEffect. Only the
 * fields that function touches are named. */
typedef struct FadeOrbitExtraData {
    u8 mode;          /* 0x00: set to 4 once the fade completes */
    u8 pad01[0xB];
    Actor *follower;  /* 0x0C: actor whose extra data trails the player, or NULL */
    u8 pad10[0xC];
    s32 eventIndex;   /* 0x1C: event started when the fade completes */
    u8 pad20[8];
    f32 dirX;         /* 0x28: unit offset direction from the anchor, turned each tick */
    f32 dirZ;         /* 0x2C */
    u8 pad30[4];
    f32 radius;       /* 0x34: orbit distance at the start of the fade */
    f32 progress;     /* 0x38: fade progress, eased toward its limit */
    u8 pad3C[0xC];
    f32 spinAngle;    /* 0x48: accumulated angle turning the player's basis */
} FadeOrbitExtraData;

#endif
