#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/fn_80137F1C.h"
#include "game/fn_80137FA0.h"

extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */

/**
 * @note Address: 0x800294B4
 * @note Size: 0x9C
 *
 * Entry 30 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `inner = ((void*)list[-3])->unk74`. Same
 * ResolveRelOffsetEntry-or-NULL forwarding shape as MaybeForwardResolvedOffsetToHelper0x10.c,
 * applied twice: `list[-2]` gates the arg to `fn_80137F1C(inner+0x10,
 * arg)`, `list[-1]` gates the arg to `fn_80137FA0(inner+0x10, arg2)`.
 * Finally zeroes `inner->unk8`. True 100%.
 */
void OpSetInnerRecordCallbacksAndClearField0x8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-3] + 0x74);
    void *arg;

    if (args[-2] > 0) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-2]);
        arg = (void *) (resolved + 4);
    } else {
        arg = NULL;
    }
    fn_80137F1C(inner + 0x10, arg);

    if (args[-1] > 0) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-1]);
        arg = (void *) (resolved + 4);
    } else {
        arg = NULL;
    }
    fn_80137FA0(inner + 0x10, arg);

    *(f32 *) (inner + 0x8) = kActorEventFloatZero;
}
