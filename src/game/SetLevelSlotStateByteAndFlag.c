#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/SetLevelSlotStateByteAndFlag.h"

/**
 * @note Address: 0x800512A8
 * @note Size: 0x28
 * @note Match: 96.5% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Same ctx/level substruct shape as
 * game/CheckAndMarkSlotFlag.c's own MaybeCheckAndMarkSlotFlag (`ctx+0x74`
 * for the caller's own substruct, `g_levelData+0x294`'s own `+0x74`
 * substruct for the shared level-slot state byte at `+0x7A`) - but where
 * that sibling only READS `+0x7A` (checking for state 6) before setting
 * its own ctx substruct's `+0x1F` flag, this one unconditionally WRITES
 * `+0x7A` to 7 (no NULL check on the level substruct) and sets a
 * different ctx substruct byte, `+0x1D`, likely advancing the same
 * state machine to its next step. Sole caller (game/ActorEventHandlerCluster_8002B608.c's
 * own OpForwardOneValue2) discards the return value, byte-for-byte
 * identical call shape to OpForwardOneValue1's own call into
 * MaybeCheckAndMarkSlotFlag (2 always-zero unused trailing args).
 *
 * NonMatching: logic and structure fully confirmed (0 raw byte-length
 * difference, identical instruction count/types), but retail allocates
 * `ctxSub` to r3 (reusing the incoming `ctx` parameter register in
 * place) and threads the level/levelSub chain through r5, while this
 * compiles `ctxSub` into r6 and the level chain into r3 instead - tried
 * multiple declaration orders and expression shapes, including m2c's own
 * independently-generated candidate (which inlines the level/levelSub
 * chain directly into the store statement with no named temp - compiles
 * WORSE, 11 mismatches, than this version's 6) - all real variants tried
 * compile either byte-identical to this or worse; a pure -O4 register-
 * allocation tie not controllable from C source, matching this session's
 * other documented instances of the same class (SetSharedBlobFieldTriple,
 * StoreIndexedRingEntryAndField, UpdateActivePadTriggerPopupRecords).
 */
s32 SetLevelSlotStateByteAndFlag(void *ctx, s32 unused1, s32 unused2) {
    u8 *ctxSub = *(u8 **) ((u8 *) ctx + 0x74);
    u8 *levelSub = *(u8 **) (*(u8 **) ((u8 *) g_levelData + 0x294) + 0x74);

    ctxSub[0x1D] = 1;
    levelSub[0x7A] = 7;
    return ctxSub[0x1D];
}
