#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern void fn_801396C0(void *a, void *b);
extern f32 lbl_8029CF98; /* 0.0f, see e.g. ClearChannelFlagAndResetFloat0x48.c */

/**
 * @note Address: 0x80028E24
 * @note Size: 0x60
 *
 * Entry 52 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `inner = ((void*)list[-2])->unk74`. If
 * `list[-1] > 0`, resolves `ResolveRelOffsetEntry(record->ownerPtr,
 * list[-1]) + 4` as the second argument to `fn_801396C0(inner+0x10,
 * arg2)`, else passes NULL. Finally zeroes `inner->unk8`. True 100%.
 */
void fn_80028E24(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-2] + 0x74);
    void *arg2;

    if (args[-1] > 0) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-1]);
        arg2 = (void *) (resolved + 4);
    } else {
        arg2 = NULL;
    }

    fn_801396C0(inner + 0x10, arg2);
    *(f32 *) (inner + 0x8) = lbl_8029CF98;
}
