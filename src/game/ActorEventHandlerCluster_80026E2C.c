#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/ForwardActorResultFromGameStateSaveScreen.h"
#include "game/ForwardActorResultFromGameStateResults.h"
#include "game/ShiftAndStoreHistoryByte.h"
#include "game/OpForwardActorInitValue2.h"
#include "game/OpForwardConditionalExtraDataField0x78.h"
#include "game/OpSetActorResultFromGameStateThunk.h"
#include "game/OpSetGlobalStateFlagByte.h"

extern void *lbl_8029C0D8;

/**
 * @note Address: 0x80026E2C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Defaults
 * `dest->result` to -1; if `stack[-1]`'s own +0x16 field (the same
 * ActorEventRecord-adjacent state field read elsewhere in this
 * cluster) equals 4, instead reads its extra-data buffer's (+0x74)
 * own +0x78 u16 field.
 */
void OpForwardConditionalExtraDataField0x78(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];

    dest->result = -1;
    if ((s32) *((u8 *) actor + 0x16) == 4) {
        void *extraData = *(void **) ((u8 *) actor + 0x74);
        dest->result = *(u16 *) ((u8 *) extraData + 0x78);
    }
}

/**
 * @note Address: 0x80026E54
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Entry 421 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: 2D-indexes a table at lbl_8029C0D8
 * (`stack[-2]*0xC + stack[-1]*4`) and copies its own +0x1C field into
 * dest->result. Real table/field layout unconfirmed. lbl_8029C0D8 is
 * declared `void *` here (matching the project-wide majority
 * declaration, e.g. game/fn_8006F690.c) and cast locally, rather than
 * the file-local `u8 *` this function used before merging - avoids a
 * real extern-type mismatch against game/SetGlobalStateFlagByte.c's own
 * `void *` declaration of the same global now that both are in one TU.
 */
void OpReadTableField(ActorEventRecord *record, void *stack) {
    u8 *elem = (u8 *) lbl_8029C0D8 + ((s32 *) stack)[-2] * 0xC;

    elem += ((s32 *) stack)[-1] * 4;
    record->result = *(s32 *) (elem + 0x1C);
}

/**
 * @note Address: 0x80026E7C
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Real logic 100% confirmed via ground-truth disasm. Only uses `dest`
 * (writes its own `result` field), never touches `stack`. Dispatches on
 * the current g_gameStateIndex: state 7 stores ForwardToMaybeTestFlagBit1ForGameStateResults()'s
 * return value into `dest->result`, state 10 stores ForwardToMaybeTestFlagBit1ForGameStateSaveScreen()'s
 * instead; any other state leaves `dest->result` untouched. Both
 * thunks are now landed (game/ForwardActorResultFromGameStateResults.c,
 * game/ForwardActorResultFromGameStateSaveScreen.c) - each is a genuine
 * tail call forwarding MaybeTestFlagBit1's (game/TestFlagBit1.c) real
 * s32 return value. Both were previously mis-declared `void` in their
 * auto-integrated m2c-sweep files even though each really returns a
 * value - fixed both to `s32`/`return` (byte-identical either way, but
 * the void declaration was UB for any caller reading the result, per
 * this project's kero_never_accept_mismatched_externs standing
 * lesson).
 */
void OpSetActorResultFromGameStateThunk(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        dest->result = ForwardToMaybeTestFlagBit1ForGameStateResults();
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        dest->result = ForwardToMaybeTestFlagBit1ForGameStateSaveScreen();
    }
}

/**
 * @note Address: 0x80026ECC
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - truncates the s32 at `end`-4 (a
 * stack-relative request block field) into lbl_8029C0D8's own +2 byte
 * field. Reached only through g_actorEventOpcodeTable, entry 444 (no
 * direct `bl` callers found anywhere else in the project). Real
 * struct/field names unconfirmed.
 */
void OpSetGlobalStateFlagByte(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(s8 *) ((u8 *) lbl_8029C0D8 + 2) = (s8) *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80026EDC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to ShiftAndStoreHistoryByte (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue2(ActorEventRecord *unused, void *ctx) {
    ShiftAndStoreHistoryByte(*(s32 *) ((u8 *) ctx - 4));
}
