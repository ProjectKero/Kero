#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern void *lbl_80167448[];
extern u16 lbl_8029C070;

/**
 * @note Address: 0x80027340
 * @note Size: 0x38
 *
 * Entry 136 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if `lbl_80167448[list[-1]]` is non-NULL,
 * stashes `list[-1]` into lbl_8029C070, sets g_gameStateFlags' pending-
 * transition bit (0x1000, see include/game/GameState.h), and requests a
 * transition to game state index 1 via g_nextGameStateIndex. Real
 * table/global names unconfirmed.
 */
void OpRequestGameStateTransition(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    s32 idx = listI[-1];

    if (lbl_80167448[idx] != NULL) {
        lbl_8029C070 = (u16) idx;
        g_gameStateFlags |= 0x1000;
        g_nextGameStateIndex = 1;
    }
}
