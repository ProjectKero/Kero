#ifndef GAME_ACTORTYPE8EXTRADATA_H
#define GAME_ACTORTYPE8EXTRADATA_H

#include <dolphin/types.h>

/* Actor.extraData's real shape for Actor.type == 8, allocated via
 * AllocActor(8, ...) -> AllocExtraBuffer(actor, 0x120, 0). This is a
 * genuinely POLYMORPHIC sub-shape keyed by `kind` (+0x4) - confirmed
 * kind values so far: 0x11 (game/fn_8004F478.c's marker-actor caller,
 * no extra fields beyond kind/unk5), 0x12 (game/fn_8002F4D0.c/game/
 * AllocChildActorWithShapeRecordBuffer.c - a much bigger field set,
 * NOT yet added here: the 2 files' own field offsets past +0x20
 * disagree with each other in a way not yet reconciled, needs more
 * investigation before adding), 0x1D (game/fn_8008787C.c, a positioned
 * sound-emitter actor - see ActorType8Kind1DData below), and 0x12/0x13
 * seen generically in game/PoolNodeReleaseHook.c's teardown (frees
 * subBuffer for either). Only fields confirmed common/safe across
 * kinds (or specific to a single cleanly-understood kind) are given
 * real names below - the rest of the 0x120 bytes are unconfirmed and
 * kept as explicit pad, not guessed at. */
typedef struct ActorType8ExtraData {
    u8 pad00[0x4];
    u8 kind;      /* 0x4: game/AllocActorWithBytes.c writes this as s8, but every confirmed read (game/PoolNodeReleaseHook.c) compares unsigned with no extsb/clrlwi - declared u8 here to match the real read-side codegen shape */
    s8 unk5;      /* 0x5: real storage per game/AllocActorWithBytes.c */
    u8 pad06[0x16];
    void *subBuffer; /* 0x1C: freed (not cleared) when kind == 0x12 or 0x13 */
    u8 pad20[0x100];
} ActorType8ExtraData;

/* kind==0x1D's own real data, embedded at ActorType8ExtraData+0x10
 * (game/fn_8008787C.c - a positioned sound-emitter actor). A real
 * nested type, not a raw offset into the outer struct: the outer
 * struct's own +0x10 region is genuinely polymorphic by kind (like the
 * rest of the struct past +0x1C), so this is its own separate type
 * rather than named fields on ActorType8ExtraData itself. */
typedef struct ActorType8Kind1DData {
    u8 pad00[0x18];
    f32 posX; /* 0x18 */
    f32 posY; /* 0x1C */
    f32 posZ; /* 0x20 */
} ActorType8Kind1DData; /* size 0x24 */

#endif
