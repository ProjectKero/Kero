#ifndef GAME_TARGETEXTRADATA_H
#define GAME_TARGETEXTRADATA_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/KeroVM.h"
#include "game/AnimBlendState.h"

/* TargetExtraData.flags */
#define TARGET_FLAG_EVENT_OVER 1 /* the event is over */
#define TARGET_FLAG_ARMED 2      /* it raises the current bonus */

/* TargetExtraData.state: a frog landing in the target is pulled in with a bonus bubble raised through it, then let go. */
typedef enum TargetState {
    TARGET_STATE_WAITING = 0,          /* waits for a frog to land in one of its boxes (TickTargetIdle) */
    TARGET_STATE_PULL_IN = 1,          /* pulls the carried actor in for 2.5 seconds while the bubble rises */
    TARGET_STATE_LET_GO = 2,           /* the bubble hits, the player is let go and the actor's event starts */
    TARGET_STATE_WAIT_EVENT = 3,       /* waits for the event and for the player to be gone */
    TARGET_STATE_RESET = 4             /* puts the bonus bubble away (also the state after Init) */
} TargetState;

/* The message a target passes its event script (StartKeroEvent's last argument). */
typedef enum TargetEvent {
    TARGET_EVENT_CATCH_OR_RELEASE = 0, /* a frog lands in one of its boxes (followed by BOX_FIRST + the box), and again when it is let go */
    TARGET_EVENT_BOX_FIRST = 1         /* BOX_FIRST + n: the frog landed in box n */
} TargetEvent;

/* A Target (ACTOR_CODE_TARGET, Hypnotron and Planet Frosticle): a bullseye whose
 * rings (or boxes) score 30/50/70/100 for the frog that lands in them.
 * Only the fields TickTarget and its idle state touch are named. */
typedef struct TargetExtraData {
    AnimBlendState anim;
    Actor *caught;               /* 0x1C: the player it caught */
    f32 timer;                   /* 0x20 */
    u8 state;                    /* 0x24: a TargetState */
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


/* A set of nested boxes: half extents in x and z. */
typedef struct TargetBoxes {
    s32 count;
    f32 halfX[4];
    f32 halfZ[4];
} TargetBoxes;


#endif
