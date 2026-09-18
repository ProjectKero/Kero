#ifndef GAME_ACTORTYPE8EXTRADATA_H
#define GAME_ACTORTYPE8EXTRADATA_H

#include <dolphin/types.h>

/* Actor.extraData's real shape for Actor.type == 8, allocated via
 * AllocActor(8, ...) -> AllocExtraBuffer(actor, 0x120, 0). Only 3
 * fields are independently confirmed so far (game/AllocActorWithBytes.c,
 * game/AllocRenderSlotEntry.c's OpAllocRenderSlotEntry, game/
 * PoolNodeReleaseHook.c's own type-8 teardown case) - the rest of the
 * 0x120 bytes are unconfirmed and kept as explicit pad, not guessed at. */
typedef struct ActorType8ExtraData {
    u8 pad00[0x4];
    u8 kind;      /* 0x4: game/AllocActorWithBytes.c writes this as s8, but every confirmed read (game/PoolNodeReleaseHook.c) compares unsigned with no extsb/clrlwi - declared u8 here to match the real read-side codegen shape */
    s8 unk5;      /* 0x5: real storage per game/AllocActorWithBytes.c */
    u8 pad06[0x16];
    void *subBuffer; /* 0x1C: freed (not cleared) when kind == 0x12 or 0x13 */
    u8 pad20[0x100];
} ActorType8ExtraData;

#endif
