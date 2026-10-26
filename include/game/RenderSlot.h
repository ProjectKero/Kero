#ifndef _GAME_RENDERSLOT
#define _GAME_RENDERSLOT

#include <dolphin/types.h>

struct Actor;

/* The "render slot" extra data (Actor's `+0x74` extraData) used by
 * LinkRenderSlot/InitLilyPad and their siblings (ResetColorKeyframes, etc.);
 * other actor kinds give that pointer other types. Only the offsets these
 * functions touch are named. `motionSync` is one f32[9] array used two ways:
 * InitLilyPad copies all 9 floats from the actor's +0x44..0x64, while
 * LinkRenderSlot only touches element 0 (a scale) and elements 1-3 (a
 * position copied from the level's target object). */
typedef struct RenderSlot {
    u8 pad00[0x1C];    /* 0x00: unconfirmed */
    struct Actor *link; /* 0x1C: LinkRenderSlot's own `link` arg (may be NULL) */
    struct Actor *sub1; /* 0x20: LinkRenderSlot clears its flags 0x20000040 and moves it to `link`'s position */
    struct Actor *sub2; /* 0x24: also moved to `link`'s position */
    u8 pad28[0x2E - 0x28]; /* 0x28: unconfirmed */
    s8 linked;         /* 0x2E: set to 1 by LinkRenderSlot */
    u8 pad2F[0x34 - 0x2F]; /* 0x2F: unconfirmed */
    s16 state;         /* 0x34: LilyPadExtraData.state; cleared by InitLilyPad */
    u8 pad36[0x38 - 0x36]; /* 0x36: unconfirmed */
    f32 motionA;       /* 0x38 */
    f32 motionC;       /* 0x3C */
    f32 motionD;       /* 0x40 */
    f32 motionB;       /* 0x44: InitLilyPad takes it second, but it lies after motionC/motionD */
    f32 motionSync[9]; /* 0x48-0x68: see top-of-file comment */
} RenderSlot;

#endif
