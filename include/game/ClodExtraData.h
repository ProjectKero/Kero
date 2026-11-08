#ifndef GAME_CLODEXTRADATA_H
#define GAME_CLODEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/KeroVM.h"
#include "game/AlignedMtx44.h"
#include "game/AnimBlendState.h"

struct Actor;

/* ClodExtraData.state: the clod waits for a frog, crushes it, plays two script events with the frog
 * carried through an animation, and lets it go. */
typedef enum ClodState {
    CLOD_STATE_WAIT_FOR_FROG = 0, /* TickClodWaitForFrog */
    CLOD_STATE_CRUSH = 1,         /* TickClodCrush */
    CLOD_STATE_EVENT_A = 2,       /* runs the trigger's CLOD_EVENT_CRUSH_DONE */
    CLOD_STATE_EVENT_B = 3,       /* runs CLOD_EVENT_CARRY and switches the carried frog to FROG_ANIM_FACEDOWN_RE */
    CLOD_STATE_CARRIED_ANIM = 4,  /* waits for the carried actor's animation to end, then hands it back */
    CLOD_STATE_RESET = 5,         /* restarts at WAIT_FOR_FROG (also the state after Init) */
    CLOD_STATE_LET_GO_WAIT = 6,   /* waits for the trigger's event, then runs CLOD_EVENT_LET_GO and lets the actor go */
    CLOD_STATE_DONE = 7
} ClodState;

/* The message a clod passes its trigger's event script (StartKeroEvent's last argument). */
typedef enum ClodEvent {
    CLOD_EVENT_TAKEN_AT_END_A = 1, /* the resting frog is taken at endA */
    CLOD_EVENT_TAKEN_AT_END_B = 2, /* the resting frog is taken at endB */
    CLOD_EVENT_CRUSH_BEGIN = 3,    /* the crush's first frame */
    CLOD_EVENT_CRUSH_1S = 4,       /* 1.057 seconds into the crush */
    CLOD_EVENT_CRUSH_2S = 5,       /* 2.057 seconds in: the exit animation starts */
    CLOD_EVENT_EXIT_RELEASE = 6,   /* exit frame 0x421: the frog is released (with the release sound) */
    CLOD_EVENT_EXIT_AT_END_A = 7,  /* exit frame 0x44C, when the frog was taken at endA */
    CLOD_EVENT_EXIT_AT_END_B = 8,  /* exit frame 0x44C, when the frog was taken at endB */
    CLOD_EVENT_EXIT_LAUNCH = 9,    /* exit frame 0x514 (with the launch sound) */
    CLOD_EVENT_CRUSH_DONE = 0xA,   /* the trigger animation is over (CLOD_STATE_EVENT_A) */
    CLOD_EVENT_CARRY = 0xB,        /* the carried frog's animation starts (CLOD_STATE_EVENT_B) */
    CLOD_EVENT_LET_GO = 0xC        /* the frog is let go (CLOD_STATE_LET_GO_WAIT) */
} ClodEvent;

/* Actor.extraData of a Clod (extra data ACTOR_CODE_CLOD; its two ends are the two potholes it jumps between): built by
 * InitClod and stepped by TickClod. The trigger can be taken at
 * either end of a line; `basis` faces across that line and sits at `home`. */
typedef struct ClodExtraData {
    AnimBlendState anim;
/* ClodExtraData.flags */
#define CLOD_FLAG_SECOND_END 1            /* the player was at the second end */
#define CLOD_FLAG_EXITING 2               /* the exit sequence is playing */
#define CLOD_FLAG_LET_GO 4                /* the player was let go */
#define CLOD_FLAG_EVENT_5_RAN 8           /* CLOD_EVENT_CRUSH_2S has run, 2.057 seconds in */
#define CLOD_FLAG_EVENT_4_RAN 0x10        /* CLOD_EVENT_CRUSH_1S has run, 1.057 seconds in */
#define CLOD_FLAG_EVENT_3_RAN 0x20        /* CLOD_EVENT_CRUSH_BEGIN has run, at the start */
#define CLOD_FLAG_EVENT_6_RAN 0x40        /* CLOD_EVENT_EXIT_RELEASE has run */
#define CLOD_FLAG_EVENT_9_RAN 0x80        /* CLOD_EVENT_EXIT_LAUNCH has run */
#define CLOD_FLAG_EVENT_7_8_RAN 0x100     /* CLOD_EVENT_EXIT_AT_END_A or CLOD_EVENT_EXIT_AT_END_B has run */
#define CLOD_FLAG_LAND_SOUND_PLAYED 0x200 /* the landing sound has played */

    struct Actor *carried;  /* 0x1C */
    f32 stateTimer;         /* 0x20: seconds in the current state */
    u8 state;               /* 0x24: a ClodState */
    u8 unused25;            /* 0x25: set by SetClodField25, never read */
    u16 flags;              /* 0x26: CLOD_FLAG_* */
    Vec endA;               /* 0x28: where the trigger can be taken (flag 1 clear is the other end) */
    Vec endB;               /* 0x34 */
    Vec home;               /* 0x40: where the trigger rests: row 3 of basis */
    struct Actor *trigger;  /* 0x4C: its event runs at the state changes */
    KeroFiber *event; /* 0x50: the last event it started */
    AlignedMtx44 basis;     /* 0x60: the trigger orientation, across the line from endB to endA */
    s32 unusedA0;           /* 0xA0: zeroed when built, never read */
    s32 linkedActor;        /* 0xA4: SetClodLinkedActor; never read, probably an actor handle */
    s32 unusedA8;           /* 0xA8: zeroed when built, never read */
    u8 padAC[0x14];
} ClodExtraData;

#endif
