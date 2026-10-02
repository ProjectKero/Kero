#include <dolphin/types.h>
#include "game/AppendActorHistoryEntry.h"

/**
 * @note Address: 0x8002F544
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * argument order `(void *actor, a, b, f32 c)` confirmed via m2c/
 * ground-truth disasm - disagreed with BOTH pre-existing guesses at
 * this address (the former include/game/fn_8002F544.h and game/
 * DispatchChampionBallMarker.c's own local extern, which disagreed with each other on
 * the 3rd/4th argument order too). All 4 real call sites (game/
 * DispatchChampionBallMarker.c, game/TickActorCode06.c, game/ActorEventHandlerCluster_
 * 8002C040.c, and this file's own header) re-audited against this real
 * order and fixed. Declared with wider caller-side types (`u16 a, s32 b`
 * rather than this function's own narrower `s16`/`s8` storage - see
 * include/game/AppendActorHistoryEntry.h's own comment for why).
 *
 * Writes into 3 parallel arrays inside `actor`'s own +0x74 extra-data
 * substruct's own +0x10 sub-block: a s16 array at +0x30 indexed by the
 * SUBSTRUCT's own +0x25 byte counter (not the same counter used below),
 * a f32 array at +0x5C and an s8 array at +0x1A both indexed by the
 * sub-block's own +0x15 byte counter (shared, incremented once at the
 * end) - a 3-parallel-array circular log/history buffer whose real
 * field names, counter roles, and array capacities are unconfirmed.
 *
 * Each array is indexed from a base that already has its offset added,
 * `((s16 *) (block + 0x30))[index]`; that gives retail's `add` then
 * displacement store where `*(T *) (block + index * size + off)` gives an
 * offset-then-indexed store.
 *
 * Declared here with wider `u16`/`s32` parameter types (not the `s16`/
 * `s8` these values are semantically truncated to) - see include/game/
 * AppendActorHistoryEntry.h's own comment for why: every confirmed
 * caller's real disasm has no sign-extension instruction, and the
 * `sth`/`stb` stores below truncate regardless of the incoming
 * register's declared width.
 */
void AppendActorHistoryEntry(void *actor, u16 a, s32 b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 *block = extraData + 0x10;

    ((s16 *) (block + 0x30))[extraData[0x25]] = a;

    ((f32 *) (block + 0x5C))[block[0x15]] = c;
    ((s8 *) (block + 0x1A))[block[0x15]] = b;

    block[0x15] = block[0x15] + 1;
}
