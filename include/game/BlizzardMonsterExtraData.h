#ifndef GAME_BLIZZARDMONSTEREXTRADATA_H
#define GAME_BLIZZARDMONSTEREXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AnimBlendState.h"

struct BlizzardMonsterBody;

/* One animated piece of a Blizzard Monster: a copy of the owner with a shape
 * record buffer child, whose callback (TickBlizzardMonster*) picks the next
 * shape index every frame. */
typedef struct BlizzardMonsterPart {
    struct BlizzardMonsterBody *body; /* 0x00 */
    Actor *copy;                  /* 0x04: the duplicate of the owner */
    Actor *child;                 /* 0x08: its AllocChildActorWithShapeRecordBuffer child */
    u16 shape;                    /* 0x0C: the shape index shown now */
    u16 step;                     /* 0x0E: where in the current animation it is */
} BlizzardMonsterPart;

/* The part of the extra data of code 0x1C (made by InitBlizzardMonster) from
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
    u8 state;               /* 0x00: the state TickBlizzardMonster switches on */
    u8 paused;              /* 0x01: nonzero freezes the state machine */
    u8 unk02;
    u8 mode;                /* 0x03: which animation the parts play, 0-3; 3 ends by itself and drops back to 0 */
    u8 escaped;             /* 0x04: the player wiggled free of the swirl */
    u8 pose;                /* 0x05: which of its four sizes the first funnel layer last showed (0-3) */
    u8 prevPose;            /* 0x06: the one before */
    u8 launchCount;         /* 0x07: rows of `launch` in use */
    u8 unk08;
    u8 pad09[3];
    BlizzardMonsterLaunch launch[4]; /* 0x0C */
    u8 pad4C[8];
    f32 unk54;              /* 0x54 */
    f32 unk58;              /* 0x58 */
    f32 unk5C;              /* 0x5C */
    f32 unk60;              /* 0x60 */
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
    f32 unkB8;              /* 0xB8 */
    f32 unkBC;              /* 0xBC */
    f32 unkC0;              /* 0xC0 */
    f32 unkC4;              /* 0xC4 */
    f32 unkC8;              /* 0xC8 */
    f32 unkCC;              /* 0xCC */
    u16 shapes[19];         /* 0xD0: shape index of each of the 19 poses the script names */
    u8 padF6[2];
    s32 eventIndex;         /* 0xF8: the script event its states start */
} BlizzardMonsterBody;

/* Actor.extraData of code 0x1C (InitBlizzardMonster). */
typedef struct BlizzardMonsterExtraData {
    AnimBlendState anim;
    BlizzardMonsterBody body; /* 0x1C */
} BlizzardMonsterExtraData;

/* Slots (1-based g_actorTable indices) InitBlizzardMonster turns into body->shapes. */
typedef struct BlizzardMonsterSlots {
    s32 shapes[19];
} BlizzardMonsterSlots;

#endif
