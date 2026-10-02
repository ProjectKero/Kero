#ifndef GAME_PROXIMITYGADGETCONTEXT_H
#define GAME_PROXIMITYGADGETCONTEXT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* The state block of a gadget that closes on the level player when it comes
 * near (UpdateProximityGadgetState). Only the fields that handler touches are
 * named. */
typedef struct ProximityGadgetContext {
    u8 pad00[0x1C];
    Actor *player;          /* 0x1C: the player it has caught */
    u8 pad20[4];
    u8 state;               /* 0x24 */
    u8 pad25;
    u16 flags;              /* 0x26: bit 1 cleared when it catches */
    f32 x;                  /* 0x28: where the gadget sits on the ground */
    u8 pad2C[4];
    f32 z;                  /* 0x30 */
    Actor *visual;          /* 0x34: the actor that is drawn */
    u8 pad38[2];
    u8 tierValue;           /* 0x3A: the value of the tier the player is in */
    u8 tier;                /* 0x3B: how close the player is, 0 outermost to 2 innermost */
    Vec caughtPos;          /* 0x3C: where the player was caught */
    u8 pad48[0xC0 - 0x48];
    Vec caughtPos2;         /* 0xC0: a second copy */
    u8 padCC[0xD8 - 0xCC];
    Vec lookAt;             /* 0xD8: the point the visual faces */
    u8 padE4[0x248 - 0xE4];
    u8 tierValues[3];       /* 0x248: set per tier by StoreIndexedRingEntryAndField */
    u8 pad24B;
    f32 soundTimer;         /* 0x24C */
} ProximityGadgetContext;

/* How close the player has to be, per tier (set by StoreIndexedRingEntryAndField). */
extern f32 g_proximityTierRadii[4];

#endif
