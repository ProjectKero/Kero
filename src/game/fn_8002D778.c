#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern s32 fn_80077F6C(s32 a, s32 b, void *tmpl, Vec *pos);

/**
 * @note Address: 0x8002D778
 * @note Size: 0x70
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3 from
 * list[-3]/list[-2]/list[-1], resolves a template via
 * ResolveRelOffsetEntry(record->ownerPtr, list[-4]), and forwards
 * list[-6], list[-5], the resolved template, and the Vec3 to
 * fn_80077F6C (target not independently landed - signature a working
 * guess from this call site), storing the returned value into
 * record->result.
 */
void fn_8002D778(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    Vec pos;

    pos.x = *(f32 *) &args[-3];
    pos.y = *(f32 *) &args[-2];
    pos.z = *(f32 *) &args[-1];

    record->result = fn_80077F6C(args[-6], args[-5],
                                  (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, args[-4]), &pos);
}
