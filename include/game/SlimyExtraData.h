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
    u8 unk02;               /* 0x1E */
    u8 randomizeLaunch;      /* 0x1F: set by SetSlimyLaunchParams: the launch gets random spreads */
    f32 launchDirX;         /* 0x20: the heading the player is launched along */
    f32 launchDirZ;         /* 0x24 */
    f32 launchSpeed;          /* 0x28: ResetWalkerForLaunch's speed argument */
    f32 launchAngle;          /* 0x2C: its angle argument, radians */
    f32 directionSpread;      /* 0x30: random turn of the launch heading, +/- radians */
    f32 speedSpread;          /* 0x34: random +/- added to launchSpeed */
    f32 angleSpread;          /* 0x38: random +/- radians added to launchAngle */
    f32 unk20;              /* 0x3C: a countdown */
    f32 unk24;              /* 0x40 */
    f32 unk28;              /* 0x44 */
    f32 pullX;              /* 0x48: the player's pull, across the actor's facing */
    f32 pullZ;              /* 0x4C: and along it */
    f32 unk34;              /* 0x50 */
    f32 unk38;              /* 0x54 */
    f32 pullHeight;         /* 0x58: how high above the actor the player holds it */
    f32 unk40;              /* 0x5C */
    f32 pull;               /* 0x60: how far the model bends, up to unk60 */
    u8 pad48[4];
    f32 unk4C;              /* 0x68 */
    u8 pad50[4];
    f32 unk54;              /* 0x70 */
    f32 unk58;              /* 0x74 */
    f32 unk5C;              /* 0x78 */
    f32 unk60;              /* 0x7C */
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
