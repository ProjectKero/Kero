#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *fn_800CBDD4(s32 a, s32 b, f32 c, f32 d, f32 e, f32 f, s32 g, s32 h);
extern void Nop_800CBA50(void *a, f32 b);

/**
 * @note Address: 0x8002AF60
 * @note Size: 0x68
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards 8 argSlots
 * values (2 int, 4 float, 2 int, in that order) to fn_800CBDD4 (target
 * not independently landed - signature a working guess from this call
 * site), then calls Nop_800CBA50 (an empty stub per symbols.txt) with
 * the returned pointer and list[-1]. Stores the returned pointer into
 * record->result.
 */
void fn_8002AF60(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *obj = fn_800CBDD4(args[-9], args[-8], *(f32 *) &args[-7], *(f32 *) &args[-6], *(f32 *) &args[-5],
                             *(f32 *) &args[-4], args[-3], args[-2]);

    Nop_800CBA50(obj, *(f32 *) &args[-1]);
    record->result = (s32) obj;
}
