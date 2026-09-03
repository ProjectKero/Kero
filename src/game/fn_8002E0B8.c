#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern s32 fn_80060BEC(s32 a, s32 b);

/**
 * @note Address: 0x8002E0B8
 * @note Size: 0x54
 *
 * Forwards lbl_80262AD8[list[-2]-1] and lbl_80262AD8[list[-1]-1] to
 * fn_80060BEC, storing its return into record->result.
 */
void fn_8002E0B8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_80060BEC(lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}
