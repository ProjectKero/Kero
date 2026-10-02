#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/RenderSlotExtraData.h"
#include "game/SetLevelSlotStateByteAndFlag.h"

/**
 * @note Address: 0x800512A8
 * @note Size: 0x28
 * @note Match: 96.5% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Same ctx/level substruct shape as
 * game/CheckAndMarkSlotFlag.c's own CheckAndMarkSlotFlag (`ctx+0x74`
 * for the caller's own substruct, `g_levelData+0x294`'s own `+0x74`
 * substruct for the shared level-slot state byte at `+0x7A`) - but where
 * that sibling only READS `+0x7A` (checking for state 6) before setting
 * its own ctx substruct's `+0x1F` flag, this one unconditionally WRITES
 * `+0x7A` to 7 (no NULL check on the level substruct) and sets a
 * different ctx substruct byte, `+0x1D`, likely advancing the same
 * state machine to its next step. Also a DispatchActorHit hit handler, so it
 * takes (target, mover, moverPos) and reads only the target;
 * OpSetLevelSlotStateByteAndFlag calls it with no mover.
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
s32 SetLevelSlotStateByteAndFlag(Actor *target, Actor *mover, Vec *moverPos) {
    u8 *ctxSub = target->extraData;
    RenderSlotExtraData *levelSub = g_levelData->player->extraData;

    ctxSub[0x1D] = 1;
    levelSub->pose = 7;
    return ctxSub[0x1D];
}
