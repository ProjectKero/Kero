#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;
extern u8 *lbl_8029C0D8;

/**
 * @note Address: 0x80026A30
 * @note Size: 0x5C
 *
 * Entry 446 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if g_soundEngineState's own +0x70 field plus
 * lbl_8029C0D8's own +0x13D8 field is less than `list[-1]`, dest->result
 * is 0. Otherwise stores `(lbl_8029C0D8's own +0x13D8) - list[-1]` into
 * lbl_8029C0D8's own +0x13E0 field, clamps it to 999999 if it exceeds
 * that, and dest->result is 1. Real struct/field names unconfirmed.
 */
void fn_80026A30(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u32 total = *(u32 *) ((u8 *) g_soundEngineState + 0x70) + *(u32 *) (lbl_8029C0D8 + 0x13D8);
    u32 arg = (u32) listI[-1];

    if (total >= arg) {
        *(s32 *) (lbl_8029C0D8 + 0x13E0) = *(s32 *) (lbl_8029C0D8 + 0x13D8) - arg;

        if (*(s32 *) (lbl_8029C0D8 + 0x13E0) > 999999) {
            *(s32 *) (lbl_8029C0D8 + 0x13E0) = 999999;
        }
        record->result = 1;
    } else {
        record->result = 0;
    }
}
