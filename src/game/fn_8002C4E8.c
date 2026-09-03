#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern void fn_8008C890(s32 a, s32 b, Vec *pos);

/**
 * @note Address: 0x8002C4E8
 * @note Size: 0x44
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Builds a Vec3 from list[-3]/list[-2]/list[-1] and forwards it plus
 * list[-5]/list[-4] to fn_8008C890 (target not independently landed -
 * signature a working guess from this call site).
 */
void fn_8002C4E8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    Vec pos;

    pos.x = *(f32 *) &args[-3];
    pos.y = *(f32 *) &args[-2];
    pos.z = *(f32 *) &args[-1];

    fn_8008C890(args[-5], args[-4], &pos);
}
