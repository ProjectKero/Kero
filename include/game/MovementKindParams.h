#ifndef GAME_MOVEMENTKINDPARAMS_H
#define GAME_MOVEMENTKINDPARAMS_H

#include <dolphin/types.h>

/* Per-kind movement tuning, indexed by the movement object's u16 at +0x78.
 * The u16 fields are frame thresholds compared against the object's +0xB8
 * frame counter; 0xFFFF means never. */
typedef struct MovementKindParams {
    f32 splashDownReach;  /* 0x00: how far ahead FindGroundReachFraction/FindSteppableNodeAhead look for ground to hop out onto after splashing down */
    f32 swimReach;        /* 0x04: the same while swimming; 1.5 times it is the hop-out launch radius */
    f32 minBounceDist;    /* 0x08: a landing bounce is rejected unless it carries further than this in XZ;
                           * also the margin FindGroundReachFraction probes past the reach */
    u16 swimRippleFrame;   /* 0x0C: the swim stroke's first spark burst starts at this frame */
    u16 swimRippleFrame2;  /* 0x0E: and its second at this one */
    u16 hopOutRippleFrame; /* 0x10: the hop out (FROG_ANIM_SWIM_UP) starts its spark burst at this frame */
    u16 hopOutLaunchFrame; /* 0x12: and launches the hop onto the ground at this one */
} MovementKindParams;

extern MovementKindParams g_frogKindMovementParams[15];

#endif
