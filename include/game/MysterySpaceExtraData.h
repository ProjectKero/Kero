#ifndef GAME_MYSTERYSPACEEXTRADATA_H
#define GAME_MYSTERYSPACEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a Mystery Space (actor code 0x31), the red ? balloon
 * hovering over a spot the player can land on: it bobs about `home` until the
 * level's player lands inside its radius, then pops and shows one of the
 * g_gimmickModelActors prizes. */
typedef struct MysterySpaceExtraData {
    AnimBlendState anim;
/* MysterySpaceExtraData.flags */
#define MYSTERY_SPACE_FLAG_ARMED 1 /* the balloon is armed */
#define MYSTERY_SPACE_FLAG_POP_SOUND_PLAYED 0x2 /* the pop sound has played */

    struct Actor *target;    /* 0x1C: the player that landed */
    u8 state;                /* 0x20: see TickMysterySpace */
    s8 kind;                 /* 0x21: row (plus one) of kGimmickModelOffsets, -1 for none */
    u8 flags;                /* 0x22: MYSTERY_SPACE_FLAG_* */
    u8 mode;                 /* 0x23: 1 or 2 makes it bob */
    struct Actor *model;     /* 0x24: the gimmick model actor that bursts */
    f32 timer;               /* 0x28: seconds in the current state */
    f32 radius;              /* 0x2C: how close the player must land */
    f32 unused30;            /* 0x30: zeroed when the space rearms (state 10), never read */
    Vec home;                /* 0x34 */
    f32 groundY;             /* 0x40: the height of the nearest ground node below */
    u8 pad44[4];
    struct Actor *link;      /* 0x48 */
    KeroFiber *event; /* 0x4C: the event it is waiting for, or NULL */
} MysterySpaceExtraData;

#endif
