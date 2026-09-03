#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CFE0;
extern void *fn_80099744(s32 a, Vec *pos, f32 b, f32 c, f32 d, f32 e, s32 f);

/**
 * @note Address: 0x8002C3EC
 * @note Size: 0x68
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3
 * {list[-7], lbl_8029CFE0 (a constant), list[-6]} and forwards it plus
 * list[-8] (int), list[-5..-2] (4 floats), and list[-1] (int) to
 * fn_80099744 (target not independently landed - signature a working
 * guess from this call site), storing the returned value into
 * record->result.
 *
 * NOT byte-matched (4/27 words differ): retail loads the lbl_8029CFE0
 * constant before the 4 forwarded floats, this compile loads it just
 * after them - a pure MWCC -O4 load-scheduling tie-break, not a logic
 * difference; every other instruction matches byte-for-byte.
 */
void fn_8002C3EC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    Vec pos;
    f32 b = *(f32 *) &args[-5];
    f32 c = *(f32 *) &args[-4];
    f32 d = *(f32 *) &args[-3];
    f32 e = *(f32 *) &args[-2];

    pos.x = *(f32 *) &args[-7];
    pos.y = lbl_8029CFE0;
    pos.z = *(f32 *) &args[-6];

    record->result = (s32) fn_80099744(args[-8], &pos, b, c, d, e, args[-1]);
}
