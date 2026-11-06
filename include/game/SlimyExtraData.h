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

/* SlimyBody.state: the first form catches a player landing on it; the second form pulls in or
 * swallows a player that comes within reach, holds it for a countdown and launches it. */
typedef enum SlimyState {
    SLIMY_STATE_WAIT_ON_TOP = 0, /* a player on top is taken: PRESSED when its pose has no repeats left, else SINKING */
    SLIMY_STATE_SINKING = 1, /* the player is lowered into it for half a second */
    SLIMY_STATE_HELD = 2, /* holds the player while it stays on the slimy */
    SLIMY_STATE_WAIT_ON_TOP_RESTING = 3, /* like WAIT_ON_TOP, for a resting player */
    SLIMY_STATE_PRESSED = 4, /* the player is pressed down to `pullLimit`, then bounced off */
    SLIMY_STATE_SETTLING = 5, /* the pull decays */
    SLIMY_STATE_WAIT_ON_TOP_AGAIN = 6, /* like WAIT_ON_TOP */
    SLIMY_STATE_WAIT_REACH = 7, /* waits for the player to come within pull or hold reach (second form) */
    SLIMY_STATE_PULLING_IN = 8, /* a player in pull reach is pulled in for half a second, then launched back */
    SLIMY_STATE_PULLED = 9, /* waits while the player stays in pull reach */
    SLIMY_STATE_WAIT_REACH_AGAIN = 10, /* like WAIT_REACH */
    SLIMY_STATE_UNUSED_11 = 11, /* handled, never entered */
    SLIMY_STATE_SWALLOW = 12, /* a player in hold reach is taken: hidden, the swallow animation starts */
    SLIMY_STATE_BOUNCE = 13, /* the pull bounces and decays; when the player is out of hold reach, SLIMY_EVENT_OUT_OF_HOLD_REACH */
    SLIMY_STATE_WAIT_REACH_BOUNCED = 14, /* like WAIT_REACH */
    SLIMY_STATE_SWALLOW_ANIM = 15, /* handled, nothing to do */
    SLIMY_STATE_DIGEST_3 = 16, /* 3 seconds on the timer: SLIMY_EVENT_DIGEST_2S at 2 */
    SLIMY_STATE_DIGEST_2 = 17, /* SLIMY_EVENT_DIGEST_1S at 1 */
    SLIMY_STATE_DIGEST_1 = 18, /* SLIMY_EVENT_SPIT at 0 */
    SLIMY_STATE_SPIT = 19, /* puts the player above the slimy and launches it */
    SLIMY_STATE_SPIT_WAIT = 20, /* waits for the player to be gone, back to WAIT_REACH */
    SLIMY_STATE_UNUSED_21 = 21 /* handled, never entered */
} SlimyState;

/* The message a slimy passes its event script (StartKeroFiberAt's last argument). */
typedef enum SlimyEvent {
    SLIMY_EVENT_SINK = 1,                  /* a player on top starts sinking into it */
    SLIMY_EVENT_LET_OUT = 2,               /* the sunk player is launched back out */
    SLIMY_EVENT_RESTING_ON_TOP = 3,        /* it settles under a resting player (with the appear sound) */
    SLIMY_EVENT_PRESS = 4,                 /* it grabs the player and presses it down */
    SLIMY_EVENT_BOUNCE_OFF = 5,            /* the pressed player is bounced off */
    SLIMY_EVENT_SETTLED = 6,               /* the pull has decayed */
    SLIMY_EVENT_SWALLOW = 7,               /* a player in hold reach is swallowed (with the pull sound) */
    SLIMY_EVENT_OUT_OF_HOLD_REACH = 9,     /* after the bounce the player is out of hold reach */
    SLIMY_EVENT_PULL_IN = 0xA,             /* a player in pull reach is grabbed and pulled in */
    SLIMY_EVENT_PULLED_BACK = 0xB,         /* the pulled player is launched back */
    SLIMY_EVENT_OUT_OF_PULL_REACH = 0xC,   /* the player is out of pull reach */
    SLIMY_EVENT_DIGEST = 0xD,              /* the swallowed frog is lifted onto it: three seconds of digesting */
    SLIMY_EVENT_DIGEST_2S = 0xE,           /* two seconds of digesting left */
    SLIMY_EVENT_DIGEST_1S = 0xF,           /* one second left */
    SLIMY_EVENT_SPIT = 0x10,               /* it spits the player out */
    SLIMY_EVENT_SPIT_DONE = 0x11,          /* the spat player is gone */
    SLIMY_EVENT_RESET = 0x12,              /* no player: back to WAIT_ON_TOP */
    SLIMY_EVENT_RESET_AFTER_SETTLE = 0x13, /* no player after the settle: back to WAIT_ON_TOP */
    SLIMY_EVENT_RESET_AFTER_BOUNCE = 0x14, /* no player after the bounce: back to WAIT_REACH */
    SLIMY_EVENT_RESET_AFTER_PULL = 0x15    /* no player after the pull: back to WAIT_REACH */
} SlimyEvent;

/* The part of the extra data of code 6 (made by InitSlimy) from +0x1C, which
 * the code also reaches through a pointer of its own. Only the fields it sets
 * are named; offsets in the comments are from the start of the extra data. */
typedef struct SlimyBody {
    u8 state;               /* 0x1C: a SlimyState; TickSlimy switches on it */
    u8 pauseCount;          /* 0x1D: TickSlimy does nothing while it is nonzero */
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
    struct Actor *child;    /* 0x84: its AllocShapeFramesAnimation child */
    u16 frames[2][7];       /* 0x88: shape indices, one row of seven per pose */
    u16 texture;            /* 0xA4: scene texture id */
    s32 eventIndex;         /* 0xA8: the script event its states start */
} SlimyBody;

typedef struct SlimyExtraData {
    AnimBlendState anim;
    SlimyBody body;    /* 0x1C */
} SlimyExtraData;

#endif
