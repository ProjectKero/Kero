#ifndef GAME_QUADPARTICLETASK_H
#define GAME_QUADPARTICLETASK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One particle of a QuadParticleTask (0x5C bytes), drawn as a camera-facing
 * quad. A negative age means the slot is free. */
typedef struct QuadParticle {
    f32 age;            /* 0x00 */
    f32 lifetime;       /* 0x04 */
    f32 size;           /* 0x08: half the quad's side */
    f32 sizeRate;       /* 0x0C */
    Vec prevPos;        /* 0x10 */
    Vec pos;            /* 0x1C */
    u8 pad28[0x3C - 0x28];
    f32 alpha;          /* 0x3C: 0-1, drawn as a byte over white */
    u8 pad40[6];
    s16 frame;          /* 0x46: which cell of the texture-coordinate table the quad shows */
    u8 pad48[0x54 - 0x48];
    f32 angle;          /* 0x54: radians the quad is turned by; 0 draws it square */
    u8 pad58[4];
} QuadParticle;

/* The task body of particles AllocTask makes 0x5C bytes each. Only the
 * fields DrawParticleQuads reads are named. */
typedef struct QuadParticleTask {
    u8 pad00[0xE];
    s16 count;          /* 0x0E */
    u8 pad10[8];
    u16 flags;          /* 0x18: 0x20 puts the particles in the node's own space */
    u8 pad1A[0x38 - 0x1A];
    s32 liveCount;      /* 0x38 */
    u8 pad3C[0x98 - 0x3C];
    Vec pos;            /* 0x98: where every particle is drawn while `drawFlags` bit 2 is set */
    u8 padA4[0x100 - 0xA4];
    s16 table;          /* 0x100: 3 picks the second texture-coordinate table */
    u16 drawFlags;      /* 0x102 */
    u8 pad104[0x10C - 0x104];
    QuadParticle particles[1]; /* 0x10C: really `count` */
} QuadParticleTask;

#endif
