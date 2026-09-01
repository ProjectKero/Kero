/* Real Dolphin SDK functions (dolphin/ai/ai.c), all true 100% and
 * byte-contiguous with each other (0x800DFA40-0x800DFAA8) - previously 5
 * separate one-function-per-file splits (from being landed incrementally,
 * before their mutual contiguity was noticed), fused back into one file. */
#include <dolphin/types.h>
#include <dolphin/ai.h>

vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define AI_CONTROL (0)
#define AI_VOLUME (1)

/**
 * @note Address: 0x800F6C10 (pikmin2)
 * @note Size: 0x10
 */
u32 AIGetStreamSampleRate(void) {
    return (__AIRegs[AI_CONTROL] >> 1) & 1;
}

/**
 * @note Address: 0x800F6C20 (pikmin2)
 * @note Size: 0x1C
 */
void AISetStreamVolLeft(u8 volume) {
    __AIRegs[AI_VOLUME] = (__AIRegs[AI_VOLUME] & ~0xFF) | (volume & 0xFF);
}

/**
 * @note Address: 0x800F6C3C (pikmin2)
 * @note Size: 0x10
 */
u8 AIGetStreamVolLeft(void) {
    return __AIRegs[AI_VOLUME];
}

/**
 * @note Address: 0x800F6C4C (pikmin2)
 * @note Size: 0x1C
 */
void AISetStreamVolRight(u8 volume) {
    __AIRegs[AI_VOLUME] = (__AIRegs[AI_VOLUME] & ~0xFF00) | ((volume & 0xFF) << 8);
}

/**
 * @note Address: 0x800F6C68 (pikmin2)
 * @note Size: 0x10
 */
u8 AIGetStreamVolRight(void) {
    return __AIRegs[AI_VOLUME] >> 8;
}
