/* Real Dolphin SDK function (dolphin/ai/ai.c). Its own file rather than
 * dolphin/ai/ai.c because it isn't byte-contiguous with any other confirmed
 * ai.c function yet - a single compiled object can't span non-adjacent DOL
 * addresses. Landed as a dependency of __OSReboot. */
#include <dolphin/types.h>

vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define AI_VOLUME (1)

/**
 * @note Address: 0x800F6C4C (pikmin2)
 * @note Size: 0x1C
 */
void AISetStreamVolRight(u8 volume) {
    __AIRegs[AI_VOLUME] = (__AIRegs[AI_VOLUME] & ~0xFF00) | ((volume & 0xFF) << 8);
}
