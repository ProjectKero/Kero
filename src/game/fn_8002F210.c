#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void fn_80086658(s32 a, f32 b, f32 c);

/**
 * @note Address: 0x8002F210
 * @note Size: 0x40
 *
 * Forwards lbl_80262AD8[list[-3]-1] and list[-2],list[-1] (as floats)
 * to fn_80086658. No result stored.
 */
void fn_8002F210(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80086658(lbl_80262AD8[args[-3] - 1], *(f32 *) &args[-2], *(f32 *) &args[-1]);
}
