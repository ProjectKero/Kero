#ifndef GAME_ACTORTYPE8EXTRADATA_H
#define GAME_ACTORTYPE8EXTRADATA_H

#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"

/* Actor.extraData's real shape for Actor.type == 8, allocated via
 * AllocActor(8, ...) -> AllocExtraBuffer(actor, 0x120, 0). This is a
 * genuinely POLYMORPHIC sub-shape keyed by `kind` (+0x4) - confirmed
 * kind values so far: 0x11 (game/LinkActorPair.c's marker-actor caller,
 * no extra fields beyond kind/unk5), 0x12 (see ActorType8Kind12Data
 * below), 0x1D (game/SpawnPositionedEmitter.c, a positioned sound-emitter actor -
 * see ActorType8Kind1DData below), and 0x12/0x13 seen generically in
 * game/PoolNodeReleaseHook.c's teardown (frees subBuffer for either).
 * Only fields confirmed common/safe across kinds (or specific to a
 * single cleanly-understood kind) are given real names below - the
 * rest of the 0x120 bytes are unconfirmed and kept as explicit pad,
 * not guessed at. */
typedef struct ActorType8ExtraData {
    u8 pad00[0x4];
    u8 kind;      /* 0x4: game/AllocActorWithBytes.c writes this as s8, but every confirmed read (game/PoolNodeReleaseHook.c) compares unsigned with no extsb/clrlwi - declared u8 here to match the real read-side codegen shape */
    s8 unk5;      /* 0x5: real storage per game/AllocActorWithBytes.c */
    u8 pad06[0x16];
    void *subBuffer; /* 0x1C: freed (not cleared) when kind == 0x12 or 0x13 */
    u8 pad20[0x100];
} ActorType8ExtraData;

/* kind==0x1D's own real data, embedded at ActorType8ExtraData+0x10
 * (game/SpawnPositionedEmitter.c - a positioned sound-emitter actor). A real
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

/* The extra data of a decal actor (AllocActorWithBytes kinds 0x10 and 0x11),
 * as InitFrogLauncher fills it. */
typedef struct ActorType8DecalData {
    u8 pad00[0x52];
    u16 textureId;       /* 0x52: the texture a kind 0x10 decal binds */
    u8 pad54[2];
    u16 flags;           /* 0x56 */
    struct Actor *next;  /* 0x58: the decal it hands over to */
} ActorType8DecalData;

/* kind==0x12's own real data - a full alternative to ActorType8ExtraData
 * (not nested inside it; same kind/unk5 prefix at +4/+5, real fields
 * replace the padding from +0x6 onward). Confirmed by CROSS-CHECKING 2
 * independent callers (game/AllocActorType8Kind12.c, game/
 * AllocChildActorWithShapeRecordBuffer.c) against fresh ground-truth
 * disasm - each writes a different, mostly non-overlapping subset of
 * these fields; the one apparent overlap (+0x28) is the exact same 2
 * bytes zeroed via one `u16` store in one function and 2 separate byte
 * stores in the other, not a real conflict. Fields only one of the 2
 * callers touches are noted below; nothing here was guessed. */
typedef struct ActorType8Kind12Data {
    u8 pad00[0x4];
    u8 kind;    /* 0x4: always 0x12 */
    u8 unk5;    /* 0x5: always 0 */
    u16 unk6;   /* 0x6: always 0x2000 */
    f32 unk8;   /* 0x8: a caller-supplied float param in AllocActorType8Kind12.c; same value as unkC4 in AllocChildActorWithShapeRecordBuffer.c */
    f32 unkC;   /* 0xC: a caller-supplied float param in AllocActorType8Kind12.c */
    u16 unk10;  /* 0x10: an index, AllocChildActorWithShapeRecordBuffer.c only */
    u16 unk12;  /* 0x12: same index repeated, AllocChildActorWithShapeRecordBuffer.c only */
    f32 unk14;  /* 0x14: AllocChildActorWithShapeRecordBuffer.c only */
    u8 pad18[0x4];
    s32 unk1C;  /* 0x1C: always 0, AllocChildActorWithShapeRecordBuffer.c only */
    s32 unk20;  /* 0x20: always 0, AllocChildActorWithShapeRecordBuffer.c only */
    u8 unk24;   /* 0x24: always 0, AllocChildActorWithShapeRecordBuffer.c only */
    u8 unk25;   /* 0x25: always 0, AllocChildActorWithShapeRecordBuffer.c only */
    u8 pad26[0x2];
    union {
        u16 unk28;  /* 0x28: always 0, confirmed by both callers */
        struct {
            u8 unk28Hi; /* 0x28: AllocActorType8Kind12.c clears the two bytes separately */
            u8 unk29;   /* 0x29 */
        };
    };
    u16 unk2A;  /* 0x2A: always 0, AllocActorType8Kind12.c only */
    u8 pad2C[0x98];
    f32 unkC4;  /* 0xC4: same value as unk8, AllocChildActorWithShapeRecordBuffer.c only */
    MotionFrameFn callback; /* 0xC8: MotionFrames.onFrame of the block at 0x10 */
    void *callbackArg; /* 0xCC: its onFrameArg */
    union {
        struct Actor *decal; /* 0xD0: the decal actor InitFrogLauncher hangs on the marker's carrier */
        void *backLink;      /* 0xD0: InitBlackHolePair and InitBubbleGhost point their shape child
                              * back at themselves here (the actor, the extra data) */
    };
    u8 pad_end[0x4C];
} ActorType8Kind12Data; /* size 0x120 */

#endif
