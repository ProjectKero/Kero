#ifndef GAME_TARGETEXTRADATA_H
#define GAME_TARGETEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"

/* A Target (code 0x2A, Hypnotron and Planet Frosticle): a bullseye whose
 * rings (or boxes) score 30/50/70/100 for the frog that lands in them.
 * Only the fields TickTarget and its idle state touch are named. */
typedef struct TargetExtraData {
    u8 pad00[0x1C];
    Actor *caught;               /* 0x1C: the player it caught */
    f32 timer;                   /* 0x20 */
    u8 state;                    /* 0x24: 0 waiting, 1 pulling in, 2 let go, 3 wait for the event, 4 reset */
    s8 zoneIndex;                /* 0x25: which ring or box it was reached through */
    u8 flags;                    /* 0x26: bit 0 the event is over, bit 1 it raises the current bonus
                                  * bubble for the caught frog and pops it (ArmCurrentBonusBubble) */
    s8 table;                    /* 0x27: >= 0 picks a ring set, < 0 a box set */
    KeroFiber *event;            /* 0x28: the fiber running its event */
} TargetExtraData;

/* A set of nested rings: the player is in ring i when its squared distance
 * is below radiusSq[i]. */
typedef struct TargetRings {
    s32 count;
    f32 radiusSq[4];
} TargetRings;

/* The ring sets targets pick by their table index (AddTargetRingRadius0/1). */
typedef struct TargetRingSets {
    TargetRings sets[2];
    u8 pad28[4]; /* never referenced */
} TargetRingSets;

extern TargetRingSets g_targetRings;

/* A set of nested boxes: half extents in x and z. */
typedef struct TargetBoxes {
    s32 count;
    f32 halfX[4];
    f32 halfZ[4];
} TargetBoxes;

/* The boxes targets pick by their table index; AddTargetBox
 * fills them and ResetSpawnParamRecordCluster clears them. */
extern TargetBoxes g_targetBoxes[1];

#endif
