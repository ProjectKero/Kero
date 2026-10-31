#ifndef GAME_LILYPADEXTRADATA_H
#define GAME_LILYPADEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a Lily Pad (code 0x04): it dips and swings under the
 * frog that lands on it and flings it (TickLilyPad; TickLilyPadSwingOut and
 * TickLilyPadWobble are its states 1 and 4). Only the fields those touch are
 * named. */
typedef struct LilyPadExtraData {
    AnimBlendState anim;
/* LilyPadExtraData.flags */
#define LILY_PAD_FLAG_RIDER_ATTACHED 1  /* the rider is still attached */

    struct Actor *rider;   /* 0x1C: the mover it swings */
    f32 timer;             /* 0x20 */
    f32 turn;              /* 0x24: total turn about Y */
    Vec axis;              /* 0x28: the swing axis */
    u16 state;             /* 0x34: set to 4 once the swing is done */
    u16 flags;             /* 0x36: LILY_PAD_FLAG_* */
    f32 launchSpeed;       /* 0x38: the fling's ResetWalkerForLaunch speed when the rider is let go (InitLilyPad's first float) */
    f32 duration;          /* 0x3C: seconds the swing lasts */
    f32 settleDuration;    /* 0x40: seconds the swing back lasts */
    f32 swingAngle;        /* 0x44: total turn about the axis */
    Vec baseRot[3];        /* 0x48: the actor's basis rows when the swing began */
    Vec riderStartRot[3];  /* 0x6C: and the rider's, as the swing turns them */
    Vec riderRot[3];       /* 0x90: the rider's basis rows to copy at the end */
    Vec riderOffset;       /* 0xB4: the rider's start offset from the actor */
} LilyPadExtraData;

#endif
