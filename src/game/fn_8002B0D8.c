#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *fn_800CBDD4(s32 a, s32 b, f32 c, f32 d, f32 e, f32 f, s32 g, s32 h);

/**
 * @note Address: 0x8002B0D8
 * @note Size: 0x54
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards 8 argSlots
 * values (2 int, 4 float, 2 int, in that order) to fn_800CBDD4 (see
 * game/fn_8002AF60.c for the same target) and stores the returned
 * pointer into record->result.
 */
void fn_8002B0D8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = (s32) fn_800CBDD4(args[-8], args[-7], *(f32 *) &args[-6], *(f32 *) &args[-5],
                                        *(f32 *) &args[-4], *(f32 *) &args[-3], args[-2], args[-1]);
}
