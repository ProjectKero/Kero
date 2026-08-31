/* Real Dolphin SDK function (dolphin/ai/ai.c). Its own file rather than
 * dolphin/ai/ai.c because it isn't byte-contiguous with any other confirmed
 * ai.c function yet - a single compiled object can't span non-adjacent DOL
 * addresses. */
#include <dolphin/types.h>

vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define AI_CONTROL (0)

/**
 * @note Address: 0x800F6C10 (pikmin2)
 * @note Size: 0x10
 */
u32 AIGetStreamSampleRate(void) {
    return (__AIRegs[AI_CONTROL] >> 1) & 1;
}
