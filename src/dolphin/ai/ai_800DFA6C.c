/* Real Dolphin SDK function (dolphin/ai/ai.c), confirmed via __AIRegs[1]
 * (@ 0xCC006C04) bits [7:0] matching the reference decomps exactly. Its
 * own file rather than dolphin/ai/ai.c because it isn't byte-contiguous
 * with any other confirmed ai.c function yet - a single compiled object
 * can't span non-adjacent DOL addresses. */
#include <dolphin/types.h>
#include "m2c_macros.h"

u8 AIGetStreamVolLeft(void) {
    return (u8) *(s32 *)0xCC006C04;
}
