#ifndef GAME_CORNERSHOT_H
#define GAME_CORNERSHOT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The fixed-corner camera shot (camera mode 11): the eye sits at `base`,
 * moved by `spread` toward one of eight corners chosen by `corner`. */
typedef struct CornerShot {
    u8 corner;    /* 0..7: bit 2 clear raises the eye by `spread`; bits 0..1 pick the x/z signs */
    u8 pad1[3];
    f32 field4;   /* set by SetSharedFloatField0x4; starts at 8.0f */
    f32 spread;   /* set by SetSharedFloatField0x8; starts at 6.0f */
    Vec base;     /* set by SetSharedBlobFieldTriple */
} CornerShot;

extern CornerShot g_cornerShot;

#endif
