#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 *lbl_8029C0D8;

/**
 * @note Address: 0x80026E54
 * @note Size: 0x28
 *
 * Entry 421 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: 2D-indexes a table at lbl_8029C0D8
 * (`list[-2]*0xC + list[-1]*4`) and copies its own +0x1C field into
 * dest->result. Real table/field layout unconfirmed.
 */
void OpReadTableField(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *elem = lbl_8029C0D8 + listI[-2] * 0xC;

    elem += listI[-1] * 4;
    record->result = *(s32 *) (elem + 0x1C);
}
