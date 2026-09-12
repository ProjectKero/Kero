#include <dolphin/types.h>

/**
 * @note Address: 0x8002F544
 * @note Size: 0x44
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * signature `(void *actor, s16 a, s8 b, f32 c)` confirmed via m2c/
 * ground-truth disasm - disagrees with BOTH pre-existing guesses at
 * this address: the shared include/game/fn_8002F544.h header guessed
 * `(s32, u16, f32, s32)` and game/fn_8004C3F4.c's own local extern
 * guessed `(s32, u16, s32, f32)` (that file's own comment already
 * flagged the two guesses disagreeing on the 3rd/4th argument order -
 * neither matches this confirmed real order). Both headers/callers
 * need re-auditing against this real signature - not done in this
 * pass, flagged here for a follow-up.
 *
 * Writes into 3 parallel arrays inside `actor`'s own +0x74 extra-data
 * substruct's own +0x10 sub-block: a s16 array at +0x30 indexed by the
 * SUBSTRUCT's own +0x25 byte counter (not the same counter used below),
 * a f32 array at +0x5C and an s8 array at +0x1A both indexed by the
 * sub-block's own +0x15 byte counter (shared, incremented once at the
 * end) - a 3-parallel-array circular log/history buffer whose real
 * field names, counter roles, and array capacities are unconfirmed.
 *
 * NonMatching: real logic 100% confirmed (every field/offset/counter
 * matches ground-truth disasm - the first array write, +0x25-indexed,
 * is byte-identical). Remaining 6/17 real word diffs are the same
 * add-then-displacement-store vs offset-then-indexed-store register/
 * instruction-selection tie this project's own MaybeShowSaveScreenMessage.c/
 * fn_8009E96C.c already document for a table lookup, here on the 2
 * writes sharing the +0x15 counter (read more than once in the
 * function) - tried a shared pointer local, 3 separately-named pointer
 * locals, and block-scoped index locals; none closed it. Not chased
 * further.
 */
void MaybeAppendActorHistoryEntry(void *actor, s16 a, s8 b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 *block = extraData + 0x10;
    u8 *p;

    p = block + extraData[0x25] * 2;
    *(s16 *) (p + 0x30) = a;

    p = block + block[0x15] * 4;
    *(f32 *) (p + 0x5C) = c;

    p = block + block[0x15];
    *(s8 *) (p + 0x1A) = b;

    block[0x15] = block[0x15] + 1;
}
