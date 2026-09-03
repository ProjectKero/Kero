#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 *lbl_8029C0A8;

/**
 * @note Address: 0x800273A0
 * @note Size: 0x44
 *
 * Entry 332 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: computes a new state (5 if `list[-2]` is
 * non-zero, else 6); if that differs from lbl_8029C0A8's own +0x0 byte,
 * stores `list[-1]` into its own +0x150 field, shifts the old state
 * byte into its own +0x1, writes the new state into +0x0, and clears
 * its own +0x2 byte. Real struct/field names unconfirmed.
 */
void fn_800273A0(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *obj = lbl_8029C0A8;
    s32 newState = (listI[-2] != 0) ? 5 : 6;

    if (newState != obj[0]) {
        *(s32 *) (obj + 0x150) = listI[-1];
        obj[1] = obj[0];
        obj[0] = (u8) newState;
        obj[2] = 0;
    }
}
