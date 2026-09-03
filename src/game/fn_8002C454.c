#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CFE0;
extern void *fn_8009987C(s32 a, Vec *pos, f32 b, s32 c);

/**
 * @note Address: 0x8002C454
 * @note Size: 0x5C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3
 * {list[-4], lbl_8029CFE0 (a constant), list[-3]} and forwards it plus
 * list[-5] (int), list[-2] (float), and list[-1] (int) to fn_8009987C
 * (target not independently landed - signature a working guess from
 * this call site), storing the returned value into record->result.
 *
 * NOT byte-matched (7/24 words differ): retail loads the lbl_8029CFE0
 * constant one instruction earlier than this compile - a pure MWCC
 * -O4 load-scheduling tie-break, not a logic difference; every other
 * instruction matches byte-for-byte.
 */
void fn_8002C454(ActorEventRecord *record, void *list) {
    f32 y = lbl_8029CFE0;
    s32 *args = (s32 *) list;
    Vec pos;

    pos.x = *(f32 *) &args[-4];
    pos.y = y;
    pos.z = *(f32 *) &args[-3];

    record->result = (s32) fn_8009987C(args[-5], &pos, *(f32 *) &args[-2], args[-1]);
}
