#ifndef GAME_BLIZZARDMONSTEREXTRADATA_H
#define GAME_BLIZZARDMONSTEREXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

/* BlizzardMonsterBody.state */
typedef enum BlizzardMonsterState {
    BLIZZARD_STATE_WAIT = 0,   /* waits for the player to come within the cone (TickBlizzardMonsterIdle) */
    BLIZZARD_STATE_WOBBLE = 1, /* noticed the player: wobbles and gets close (UpdateWobbleSpring) */
    BLIZZARD_STATE_SWIRL = 2,  /* swirls the player around until it wiggles free */
    BLIZZARD_STATE_BLOW = 3,   /* blows the player away; waits until it is out of range */
    BLIZZARD_STATE_REST = 4    /* rests five seconds, back to WAIT */
} BlizzardMonsterState;

/* The message a blizzard monster passes its event script (StartKeroFiberAt's last argument). */
typedef enum BlizzardMonsterEvent {
    BLIZZARD_EVENT_GRAB = 1,  /* it takes the player and picks the launch direction */
    BLIZZARD_EVENT_SWIRL = 2, /* the swirl starts */
    BLIZZARD_EVENT_BLOW = 3,  /* it blows the player away */
    BLIZZARD_EVENT_REST = 4   /* the five-second rest starts */
} BlizzardMonsterEvent;

/* BlizzardMonsterBody.mode: which animation the parts play. */
typedef enum BlizzardMonsterMode {
    BLIZZARD_MODE_CALM = 0,
    BLIZZARD_MODE_NOTICE = 1,
    BLIZZARD_MODE_SWIRL = 2,
    BLIZZARD_MODE_BLOW = 3 /* ends by itself and drops back to CALM */
} BlizzardMonsterMode;

struct BlizzardMonsterBody;

/* One animated piece of a Blizzard Monster: a copy of the owner with a shape
 * record buffer child, whose callback (TickBlizzardMonster*) picks the next
 * shape index every frame. */
typedef struct BlizzardMonsterPart {
    struct BlizzardMonsterBody *body; /* 0x00 */
    Actor *copy;                  /* 0x04: the duplicate of the owner */
    Actor *child;                 /* 0x08: its AllocShapeFramesAnimation child */
    u16 shape;                    /* 0x0C: the shape index shown now */
    u16 step;                     /* 0x0E: where in the current animation it is */
} BlizzardMonsterPart;

/* The part of the extra data of ACTOR_CODE_BLIZZARD_MONSTER (made by InitBlizzardMonster) from
 * +0x1C. Only the fields the code sets are named; offsets in the comments
 * are from the start of the body. */
/* One row of launch parameters the script can leave in the body. */
typedef struct BlizzardMonsterLaunch {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} BlizzardMonsterLaunch;

typedef struct BlizzardMonsterBody {
    u8 state;               /* 0x00: a BlizzardMonsterState */
    u8 paused;              /* 0x01: nonzero freezes the state machine */
    u8 hit;                 /* 0x02: set by HitBlizzardMonster, cleared at the end of every tick; nothing reads it */
    u8 mode;                /* 0x03: a BlizzardMonsterMode */
    u8 escaped;             /* 0x04: the player wiggled free of the swirl */
    u8 pose;                /* 0x05: which of its four sizes the first funnel layer last showed (0-3) */
    u8 prevPose;            /* 0x06: the one before */
    u8 launchCount;         /* 0x07: rows of `launch` in use */
    u8 holdingPlayer;       /* 0x08: set at the grab, cleared at the fling; while set the player's pose is held at 8 */
    BlizzardMonsterLaunch launch[4]; /* 0x0C */
    u8 pad4C[8];
    f32 launchDirX;         /* 0x54: the direction the swirl starts from (x); it ends a whole number of turns later, so the fling leaves along its tangent */
    f32 launchDirZ;         /* 0x58: (z) */
    f32 launchSpeed;        /* 0x5C: LaunchFrogAlong speed of the fling */
    f32 launchAngle;        /* 0x60: LaunchFrogAlong angle of the fling, radians */
    f32 aimSpread;          /* 0x64: random spread of the launch direction, radians */
    f32 speedSpread;        /* 0x68 */
    f32 angleSpread;        /* 0x6C: radians */
    BlizzardMonsterPart face;   /* 0x70 */
    BlizzardMonsterPart funnelB; /* 0x80 */
    BlizzardMonsterPart funnelA; /* 0x90 */
    Actor *sfx;             /* 0xA0: the sound emitter's actor */
    f32 dirX;               /* 0xA4: unit direction from the monster to the player (x) */
    f32 dirZ;               /* 0xA8: (z) */
    f32 dist;               /* 0xAC: its distance */
    f32 riseRate;           /* 0xB0 */
    f32 invDist;            /* 0xB4 */
    f32 swirlTurns;         /* 0xB8: turns swirled so far; the fling comes after 20 at most */
    f32 pullSpeed;          /* 0xBC: how fast the wobble pulls the player in, growing every frame */
    f32 wobbleSpinSpeed;    /* 0xC0: how fast the wobble turns the player round, growing every frame */
    f32 blowTimer;          /* 0xC4: seconds BLIZZARD_STATE_BLOW blows before checking the player's range */
    f32 wigglePhase;        /* 0xC8: swirl turns fed to the stick-wiggle stage; once the player escapes, the fling waits for a whole turn */
    f32 restTimer;          /* 0xCC: seconds BLIZZARD_STATE_REST rests */
    u16 shapes[19];         /* 0xD0: shape index of each of the 19 poses the script names */
    s32 eventIndex;         /* 0xF8: the script event its states start */
} BlizzardMonsterBody;

/* Actor.extraData of ACTOR_CODE_BLIZZARD_MONSTER (InitBlizzardMonster). */
typedef struct BlizzardMonsterExtraData {
    AnimBlendState anim;
    BlizzardMonsterBody body; /* 0x1C */
} BlizzardMonsterExtraData;

/* Slots (1-based g_actorTable indices) InitBlizzardMonster turns into body->shapes. */
typedef struct BlizzardMonsterSlots {
    s32 shapes[19];
} BlizzardMonsterSlots;

#endif
