#ifndef GAME_MOVEMENTKINDPARAMS_H
#define GAME_MOVEMENTKINDPARAMS_H

#include <dolphin/types.h>

/* Per-kind movement tuning, indexed by the movement object's u16 at +0x78.
 * The u16 fields are frame thresholds compared against the object's +0xB8
 * frame counter; 0xFFFF means never. */
typedef struct MovementKindParams {
    f32 pose17Reach;      /* 0x00: probe reach for FindGroundReachFraction/FindSteppableNodeAhead in pose 17 (UpdateYBlendMovementState) */
    f32 pose19Reach;      /* 0x04: the same in pose 19 (UpdateSwingRotationMovementState); 1.5 times it is the pose-20 launch radius */
    f32 minBounceDist;    /* 0x08: a landing bounce is rejected unless it carries further than this in XZ;
                           * also the margin FindGroundReachFraction probes past the reach */
    u16 pose19SparkFrame; /* 0x0C: pose 19 starts its first spark burst at this frame */
    u16 pose19SparkFrame2; /* 0x0E: and its second at this one */
    u16 pose20SparkFrame; /* 0x10: pose 20 (anim 15) starts its spark burst at this frame */
    u16 pose20LaunchFrame; /* 0x12: and launches the swing sweep at this one */
} MovementKindParams;

extern MovementKindParams g_frogKindMovementParams[15];

#endif
