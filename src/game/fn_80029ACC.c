#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];

/**
 * @note Address: 0x80029ACC
 * @note Size: 0x34
 *
 * Entry 17 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. The read-counterpart of fn_80029964.c's write:
 * `record->result = (list[-1] <= 0x280) ? lbl_80262AD8[list[-1] - 1]
 * : 0`. True 100%.
 */
void fn_80029ACC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    if ((u32) args[-1] <= 0x280) {
        record->result = lbl_80262AD8[args[-1] - 1];
    } else {
        record->result = 0;
    }
}
