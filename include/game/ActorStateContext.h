#ifndef GAME_ACTORSTATECONTEXT_H
#define GAME_ACTORSTATECONTEXT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* The extra data of the owner of a state handler: its state flags and timer. */
typedef struct OwnerStateExtraData {
    u32 flags;              /* 0x00: 0x40000000 set here, 0x80000000 ends the state */
    u8 pad04[0x94 - 4];
    f32 unk94;              /* 0x94 */
    f32 unk98;              /* 0x98 */
    f32 unk9C;              /* 0x9C */
    u8 padA0[4];
    f32 unkA4;              /* 0xA4 */
    u8 padA8[0xB8 - 0xA8];
    u32 timer;              /* 0xB8: ticks since the state began */
    u8 padBC[4];
    s32 unkC0;              /* 0xC0 */
    f32 unkC4;              /* 0xC4 */
} OwnerStateExtraData;


#endif
