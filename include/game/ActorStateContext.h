#ifndef GAME_ACTORSTATECONTEXT_H
#define GAME_ACTORSTATECONTEXT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* The state block of a state handler such as fn_8008D69C. Only the fields
 * those handlers touch are named. */
typedef struct ActorStateContext {
    u8 pad00[0x1C];
    struct Actor *child;    /* 0x1C: the actor it is carrying, or NULL */
    u8 state;               /* 0x20 */
    u8 pad21;
    u16 flags;              /* 0x22: 2 carrying, 4 sound played */
    u8 pad24[0x4C - 0x24];
    f32 unk4C;              /* 0x4C */
    u8 pad50[8];
    struct Actor *owner;    /* 0x58 */
} ActorStateContext;

/* The extra data of the owner: its state flags and timer. */
typedef struct OwnerStateExtraData {
    u32 flags;              /* 0x00: 0x40000000 set here, 0x80000000 ends the state */
    u8 pad04[0xB4];
    u32 timer;              /* 0xB8: ticks since the state began */
} OwnerStateExtraData;

/* The extra data of a carried actor: the part at +0x110 that holds the drop point. */
typedef struct CarriedPart {
    u8 pad00[0xC];
    f32 unkC;               /* 0x0C */
    u8 pad10[0x14];
    Vec dropPoint;          /* 0x24 */
} CarriedPart;

typedef struct CarriedExtraData0x110 {
    u8 pad00[0x110];
    CarriedPart *part;      /* 0x110 */
} CarriedExtraData0x110;

#endif
