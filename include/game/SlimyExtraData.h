#ifndef GAME_SLIMYEXTRADATA_H
#define GAME_SLIMYEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"

struct Actor;

/* The script data InitSlimy reads: g_actorTable indices (1-based) of the
 * shapes of two poses, then the texture's. */
typedef struct SlimySlots {
    s32 frames[2][7];
    s32 texture;
} SlimySlots;

/* The part of the extra data of code 6 (made by InitSlimy) from +0x1C, which
 * the code also reaches through a pointer of its own. Only the fields it sets
 * are named; offsets in the comments are from the start of the extra data. */
typedef struct SlimyBody {
    u8 state;               /* 0x1C: the state TickSlimy switches on; cleared at the start */
    u8 field01;             /* 0x1D: TickSlimy does nothing while it is set */
    u8 holdingPlayer;       /* 0x1E: set while it has the player; every tick then holds the player's pose at 8 */
    u8 randomizeLaunch;      /* 0x1F: set by SetSlimyLaunchParams: the launch gets random spreads */
    f32 launchDirX;         /* 0x20: the heading the player is launched along */
    f32 launchDirZ;         /* 0x24 */
    f32 launchSpeed;          /* 0x28: ResetWalkerForLaunch's speed argument */
    f32 launchAngle;          /* 0x2C: its angle argument, radians */
    f32 directionSpread;      /* 0x30: random turn of the launch heading, +/- radians */
    f32 speedSpread;          /* 0x34: random +/- added to launchSpeed */
    f32 angleSpread;          /* 0x38: random +/- radians added to launchAngle */
    f32 stateTimer;         /* 0x3C: the countdown most states run, seconds */
    f32 grabVecX;           /* 0x40: the player's offset from the actor when grabbed (its facing when held), */
    f32 grabVecZ;           /* 0x44: turned into pullX/pullZ; x and z */
    f32 pullX;              /* 0x48: the player's pull, across the actor's facing */
    f32 pullZ;              /* 0x4C: and along it */
    f32 heldPlayerX;        /* 0x50: the player's position when held (TickSlimyTryPull); never read */
    f32 heldPlayerZ;        /* 0x54 */
    f32 pullHeight;         /* 0x58: how high above the actor the player holds it */
    f32 bounce;             /* 0x5C: the amplitude of the damped bounce of `pull` in state 13, decaying 0.4 a second */
    f32 pull;               /* 0x60: how far the model bends, up to pullLimit */
    u8 pad48[4];
    f32 unused4C;           /* 0x68: set to 1.5 at a grab, never read */
    u8 pad50[4];
    f32 holdDirX;           /* 0x70: unit direction from the player to the actor when held; never read */
    f32 holdDirZ;           /* 0x74 */
    f32 bounceSpeed;        /* 0x78: ResetWalkerForLaunch speed of the bounce off its top (SetSlimyBounceSpeed) */
    f32 pullLimit;          /* 0x7C: the most `pull` gets; 0.2 once the player is on top */
    struct Actor *copy;     /* 0x80: the duplicate actor made from the owner */
    struct Actor *child;    /* 0x84: its AllocChildActorWithShapeRecordBuffer child */
    u16 frames[2][7];       /* 0x88: shape indices, one row of seven per pose */
    u16 texture;            /* 0xA4: scene texture id */
    u8 pad8A[2];
    s32 eventIndex;         /* 0xA8: the script event its states start */
} SlimyBody;

typedef struct SlimyExtraData {
    AnimBlendState anim;
    SlimyBody body;    /* 0x1C */
} SlimyExtraData;

#endif
