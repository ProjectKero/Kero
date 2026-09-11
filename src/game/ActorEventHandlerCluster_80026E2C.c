#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/ForwardActorResultFromGameStateSaveScreen.h"
#include "game/ForwardActorResultFromGameStateResults.h"
#include "game/fn_8006FF98.h"

extern void *lbl_8029C0D8;

/**
 * @note Address: 0x80026E2C
 * @note Size: 0x28
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Defaults
 * `dest->result` to -1; if `list[-1]`'s own +0x16 field (the same
 * ActorEventRecord-adjacent state field read elsewhere in this cluster)
 * equals 4, instead reads its extra-data buffer's (+0x74) own +0x78 u16
 * field. Graduated out of the sweep pile - shape confirmed against the
 * same extra-data-buffer cluster as game/GetActorExtraDataField.c.
 */
void MaybeForwardConditionalExtraDataField0x78(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];

    dest->result = -1;
    if ((s32) *((u8 *) actor + 0x16) == 4) {
        void *extraData = *(void **) ((u8 *) actor + 0x74);
        dest->result = *(u16 *) ((u8 *) extraData + 0x78);
    }
}

/**
 * @note Address: 0x80026E54
 * @note Size: 0x28
 *
 * Entry 421 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: 2D-indexes a table at lbl_8029C0D8
 * (`list[-2]*0xC + list[-1]*4`) and copies its own +0x1C field into
 * dest->result. Real table/field layout unconfirmed. lbl_8029C0D8 is
 * declared `void *` here (matching the project-wide majority
 * declaration, e.g. game/fn_8006F690.c) and cast locally, rather than
 * the file-local `u8 *` this function used before merging - avoids a
 * real extern-type mismatch against game/SetGlobalStateFlagByte.c's own
 * `void *` declaration of the same global now that both are in one TU.
 */
void OpReadTableField(ActorEventRecord *record, void *list) {
    u8 *elem = (u8 *) lbl_8029C0D8 + ARG(s32, 2) * 0xC;

    elem += ARG(s32, 1) * 4;
    record->result = *(s32 *) (elem + 0x1C);
}

/**
 * @note Address: 0x80026E7C
 * @note Size: 0x50
 *
 * Real logic 100% confirmed via ground-truth disasm. Only uses `dest`
 * (writes its own `result` field), never touches `list`. Dispatches on
 * the current g_gameStateIndex: state 7 stores Thunk_8006F76C()'s
 * return value into `dest->result`, state 10 stores Thunk_8009DB04()'s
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
void OpSetActorResultFromGameStateThunk(ActorEventRecord *dest, s32 *list) {
    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        dest->result = Thunk_8006F76C();
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        dest->result = Thunk_8009DB04();
    }
}

/**
 * @note Address: 0x80026ECC
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead - truncates the s32 at `end`-4 (a
 * stack-relative request block field) into lbl_8029C0D8's own +2 byte
 * field. No direct bl callers found - likely function-pointer-table
 * referenced. Real struct/field names unconfirmed.
 */
void MaybeSetGlobalStateFlagByte(s32 unused, u8 *end) {
    *(s8 *) ((u8 *) lbl_8029C0D8 + 2) = (s8) *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80026EDC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8006FF98 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers
 * (0x80166C58, 508 entries)), no direct `bl` callers found.
 */
void MaybeForwardActorInitValue2(s32 unused, void *ctx) {
    fn_8006FF98(*(s32 *) ((u8 *) ctx - 4));
}
