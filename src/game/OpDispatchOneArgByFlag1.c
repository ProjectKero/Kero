#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/PlayStreamTrack.h"
#include "game/OpDispatchOneArgByFlag1.h"


/**
 * @note Address: 0x8002AC14
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 329 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If stack[-1] is nonzero, calls PlayStreamTrackAsBgm(stack[-2]); otherwise
 * calls PlayStreamTrackAsSe(stack[-2]).
 */
void OpDispatchOneArgByFlag1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-1] != 0) {
        PlayStreamTrackAsBgm(argStack[-2]);
    } else {
        PlayStreamTrackAsSe(argStack[-2]);
    }
}
