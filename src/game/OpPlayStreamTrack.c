#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/PlayStreamTrack.h"
#include "game/OpPlayStreamTrack.h"


/**
 * @note Address: 0x8002AC14
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 329 of the 508-entry g_keroNatives dispatch table
 * (.data:0x80166C58, see game/KeroVM.h). `record` unused.
 * If stack[-1] is nonzero, calls PlayStreamTrackAsBgm(stack[-2]); otherwise
 * calls PlayStreamTrackAsSe(stack[-2]).
 */
void OpPlayStreamTrack(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-1] != 0) {
        PlayStreamTrackAsBgm(argStack[-2]);
    } else {
        PlayStreamTrackAsSe(argStack[-2]);
    }
}
