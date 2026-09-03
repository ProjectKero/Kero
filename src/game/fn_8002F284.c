#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void fn_8004D9A8(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002F284
 * @note Size: 0x44
 *
 * Forwards lbl_80262AD8[list[-3]-1], list[-2], list[-1] (all raw ints)
 * to fn_8004D9A8. No result stored.
 */
void fn_8002F284(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8004D9A8(lbl_80262AD8[args[-3] - 1], args[-2], args[-1]);
}
