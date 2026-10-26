#ifndef GAME_ACTORSTATECONTEXT_H
#define GAME_ACTORSTATECONTEXT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* The extra data of the owner of a state handler: its state flags and timer.
 * The same layout as RenderSlotExtraData from 0x94 on (rootPos, rootDelta,
 * animTime, pendingAnim, animSpeed). */
typedef struct OwnerStateExtraData {
    u32 flags;              /* 0x00: 0x40000000 set here, 0x80000000 ends the state */
    u8 pad04[0x94 - 4];
    f32 rootPosX;           /* 0x94: the skeleton root's translation when last sampled */
    f32 rootPosY;           /* 0x98 */
    f32 rootPosZ;           /* 0x9C */
    u8 padA0[4];
    f32 rootDeltaY;         /* 0xA4: how far the root moved this frame, y */
    u8 padA8[0xB8 - 0xA8];
    u32 timer;              /* 0xB8: ticks since the state began */
    u8 padBC[4];
    s32 pendingAnim;        /* 0xC0: the animation started when the current one ends */
    f32 animSpeed;          /* 0xC4 */
} OwnerStateExtraData;


#endif
