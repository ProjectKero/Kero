#ifndef GAME_CRANEARMEXTRADATA_H
#define GAME_CRANEARMEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Actor.extraData of a crane arm (code 0x32), the robotic bird that holds a
 * Mystery Space. */
typedef struct CraneArmExtraData {
    u8 pad00[0x20];
    u8 mode;          /* 0x20: 1 turning, 2 stopped */
    u8 pad21[3];
    f32 elapsed;      /* 0x24: seconds turning */
    Vec savedBasis[3]; /* 0x28: the orientation to turn from */
    Vec savedPos;     /* 0x4C */
} CraneArmExtraData;

#endif
