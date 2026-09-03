#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern s32 fn_800675CC(s32 a);

/**
 * @note Address: 0x8002DE24
 * @note Size: 0x48
 *
 * Forwards lbl_80262AD8[list[-1]-1] to fn_800675CC, storing its return
 * into record->result.
 */
void fn_8002DE24(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_800675CC(lbl_80262AD8[args[-1] - 1]);
}
