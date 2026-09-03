#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern s32 fn_8005AC24(s32 a);

/**
 * @note Address: 0x8002E400
 * @note Size: 0x48
 *
 * Forwards lbl_80262AD8[list[-1]-1] to fn_8005AC24, storing its return
 * into record->result.
 */
void fn_8002E400(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_8005AC24(lbl_80262AD8[args[-1] - 1]);
}
