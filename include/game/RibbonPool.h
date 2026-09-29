#ifndef GAME_RIBBONPOOL_H
#define GAME_RIBBONPOOL_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* One particle of a RibbonPool (0x80 bytes); only its age is written here. A
 * negative age means unused. */
typedef struct RibbonParticle {
    f32 age;         /* 0x00 */
    u8 pad04[0x7C];
} RibbonParticle;

/* The pool fn_8003CC90 builds (a task; fn_8003D300 is its callback): `count`
 * particles from +0x110. Only the fields that function writes are named. */
typedef struct RibbonPool {
    CollisionNode *bounds; /* 0x00: the actor that owns it */
    u8 pad04[6];
    s16 unkA;              /* 0x0A */
    s16 state;             /* 0x0C: 5 once built */
    s16 count;             /* 0x0E */
    u8 pad10[8];
    s16 unk18;             /* 0x18 */
    u8 pad1A[0x34 - 0x1A];
    s32 unk34;             /* 0x34 */
    u8 pad38[8];
    f32 unk40;             /* 0x40 */
    f32 unk44;             /* 0x44 */
    f32 unk48;             /* 0x48 */
    f32 unk4C;             /* 0x4C */
    f32 unk50;             /* 0x50 */
    f32 unk54;             /* 0x54 */
    f32 unk58;             /* 0x58 */
    f32 unk5C;             /* 0x5C */
    f32 unk60;             /* 0x60 */
    f32 unk64;             /* 0x64 */
    u8 pad68[0x80 - 0x68];
    f32 color[6][4];       /* 0x80: six colors as floats, 0 to 1 (laid out 0, 3, 1, 4, 2, 5 by 0x10) */
    u8 padE0[0x110 - 0xE0];
    RibbonParticle particles[1]; /* 0x110 */
} RibbonPool;

#endif
