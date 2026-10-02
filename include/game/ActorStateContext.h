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

/* The extra data of a carried actor: the part at +0x110 that holds the launch
 * speed and angle and the drop point. */
/* A track of nodes a walker follows. */
typedef struct WalkerTrack {
    u8 pad00[8];
    s32 count;              /* 0x08: nodes */
    u8 pad0C[8];
    Vec *nodes;             /* 0x14 */
} WalkerTrack;

typedef struct CarriedPart {
    f32 speed;              /* 0x00: launch speed, at least lbl_8029CB4C */
    u8 pad04[8];
    f32 angle;              /* 0x0C: launch angle, negative upward */
    f32 unk10;              /* 0x10 */
    u8 pad14[4];
    Vec startPos;           /* 0x18: where the actor was when the launch began */
    Vec dropPoint;          /* 0x24 */
    u8 pad30[0x78 - 0x30];
    struct WalkerTrack *track; /* 0x78: the track the walker is following */
    u8 pad7C[2];
    u16 trackCursor;        /* 0x7E: the node it is at */
    u8 pad80[0x8C - 0x80];
    f32 unk8C;              /* 0x8C */
} CarriedPart;

typedef struct CarriedExtraData0x110 {
    u8 pad00[4];
    struct Actor *target;   /* 0x04: the actor a launch aims at */
    struct Actor *ground;   /* 0x08: the ground record the actor stands on, or NULL */
    u8 pad0C[4];
    f32 unk10;              /* 0x10 */
    f32 unk14;              /* 0x14 */
    u8 pad18[0x44 - 0x18];
    u8 unk44;               /* 0x44 */
    u8 unk45;               /* 0x45 */
    u8 pad46[0x110 - 0x46];
    CarriedPart *part;      /* 0x110 */
} CarriedExtraData0x110;

#endif
