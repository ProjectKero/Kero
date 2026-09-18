#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/sweep_800CC44C.h"


/**
 * @note Address: 0x8002AC14
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 329 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If stack[-1] is nonzero, calls fn_800CC488(stack[-2]); otherwise
 * calls fn_800CC44C(stack[-2]).
 */
void OpDispatchOneArgByFlag1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-1] != 0) {
        fn_800CC488(argStack[-2]);
    } else {
        fn_800CC44C(argStack[-2]);
    }
}
