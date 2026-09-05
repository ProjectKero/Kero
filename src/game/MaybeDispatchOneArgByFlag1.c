#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/sweep_800CC44C.h"


/**
 * @note Address: 0x8002AC14
 * @note Size: 0x3C
 *
 * Entry 329 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If list[-1] is nonzero, calls fn_800CC488(list[-2]); otherwise calls
 * fn_800CC44C(list[-2]). Neither target independently landed -
 * signatures are working guesses from this call site. TRUE 100%.
 */
void MaybeDispatchOneArgByFlag1(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    if (args[-1] != 0) {
        fn_800CC488(args[-2]);
    } else {
        fn_800CC44C(args[-2]);
    }
}
