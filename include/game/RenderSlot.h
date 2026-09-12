#ifndef _GAME_RENDERSLOT
#define _GAME_RENDERSLOT

#include <dolphin/types.h>

/* Nested sub-struct reachable via a generic actor's `ctx+0x74` extraData
 * pointer (that field is a game-wide void* extension point whose real
 * type varies by actor kind - this is only the "render slot" shape used
 * by MaybeLinkRenderSlot/MaybeInitRenderSlotMotion and their siblings
 * (MaybeConfigureRenderSlot, MaybeResetActorSubStateAt0x10, etc.), not a
 * universal actor-extraData type). Field layout only confirmed for the
 * offsets these two functions touch; everything else is an unconfirmed
 * gap. `motionSync` is genuinely ONE real f32[9] array used two ways at
 * different call sites: MaybeInitRenderSlotMotion syncs the whole 9-float
 * run from ctx's own +0x44..0x64 in one shot, while MaybeLinkRenderSlot
 * only ever touches element 0 (as a scale) and elements 1-3 (as a
 * position copied from the level's target object) - same memory, same
 * type (f32), just accessed at different granularity, not two competing
 * interpretations needing separate storage. */
typedef struct RenderSlot {
    u8 pad00[0x1C];    /* 0x00: unconfirmed */
    void *link;        /* 0x1C: MaybeLinkRenderSlot's own `link` arg (may be NULL) */
    void *sub1;        /* 0x20: sub-object; +0x10 low bits 0x20000040 cleared by MaybeLinkRenderSlot; own +0x38/+0x3C/+0x40 synced from `link` */
    void *sub2;        /* 0x24: sub-object; own +0x38/+0x3C/+0x40 synced from `link`, same as sub1 */
    u8 pad28[0x2E - 0x28]; /* 0x28: unconfirmed */
    s8 linked;         /* 0x2E: set to 1 by MaybeLinkRenderSlot */
    u8 pad2F[0x34 - 0x2F]; /* 0x2F: unconfirmed */
    s16 unk34;         /* 0x34: cleared by MaybeInitRenderSlotMotion */
    u8 pad36[0x38 - 0x36]; /* 0x36: unconfirmed */
    f32 motionA;       /* 0x38 */
    f32 motionC;       /* 0x3C */
    f32 motionD;       /* 0x40 */
    f32 motionB;       /* 0x44: real arg order is a/c/d/b, not a/b/c/d - confirmed via disasm */
    f32 motionSync[9]; /* 0x48-0x68: see top-of-file comment */
} RenderSlot;

#endif
