/* Real Dolphin SDK function (dolphin/ai/ai.c), confirmed via __AIRegs[0]
 * (AICR @ 0xCC006C00) bit 6, negated, matching the reference decomps
 * exactly. Its own file rather than dolphin/ai/ai.c because it isn't
 * byte-contiguous with any other confirmed ai.c function yet - a single
 * compiled object can't span non-adjacent DOL addresses. */
#include <dolphin/types.h>
#include "m2c_macros.h"

u32 AIGetDSPSampleRate(void) {
    return (((u32) *(u32 *)0xCC006C00 >> 6U) & 1) ^ 1;
}
