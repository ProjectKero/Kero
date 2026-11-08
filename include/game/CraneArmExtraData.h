#ifndef GAME_CRANEARMEXTRADATA_H
#define GAME_CRANEARMEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* CraneArmExtraData.mode */
typedef enum CraneArmMode {
    CRANE_ARM_MODE_IDLE = 0,    /* at its saved orientation */
    CRANE_ARM_MODE_TURNING = 1, /* turns a quarter turn over two seconds */
    CRANE_ARM_MODE_STOPPED = 2  /* done turning */
} CraneArmMode;

/* Actor.extraData of a crane arm (ACTOR_CODE_CRANE_ARM), the robotic bird that holds a
 * Mystery Space. */
typedef struct CraneArmExtraData {
    u8 pad00[0x20];
    u8 mode;          /* 0x20: a CraneArmMode */
    f32 elapsed;      /* 0x24: seconds turning */
    Vec savedBasis[3]; /* 0x28: the orientation to turn from */
    Vec savedPos;     /* 0x4C */
} CraneArmExtraData;

#endif
