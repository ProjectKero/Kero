/* Real Dolphin SDK function (dolphin/ai/ai.c). Its own file rather than
 * dolphin/ai/ai.c because it isn't byte-contiguous with any other confirmed
 * ai.c function yet - a single compiled object can't span non-adjacent DOL
 * addresses. */
#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include "dolphin/ai/fn_800DFD94.h"

vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define AI_CONTROL (0)
#define AI_CONTROL_PLAY_STATE (0x1)
#define AI_CONTROL_STREAM_SAMPLE_RATE (0x2)
#define AI_CONTROL_STREAM_SAMPLE_COUNT (0x20)
#define AI_CONTROL_DSP_SAMPLE_RATE (0x40)

/* __AI_SRC_INIT, not yet decompiled */

/**
 * @note Address: 0x800F6A38 (pikmin2)
 * @note Size: 0x10
 */
u32 AIGetStreamPlayState(void) {
    return __AIRegs[AI_CONTROL] & AI_CONTROL_PLAY_STATE;
}

/**
 * @note Address: 0x800F6A48 (pikmin2)
 * @note Size: 0xE0
 */
void AISetDSPSampleRate(u32 rate) {
    u32 playState;
    s32 previousInterruptState;
    u8 leftVolume;
    u8 rightVolume;
    u32 streamSampleRate;

    if (rate == AIGetDSPSampleRate()) {
        return;
    }

    __AIRegs[AI_CONTROL] &= ~AI_CONTROL_DSP_SAMPLE_RATE;

    if (rate == 0) {
        leftVolume = AIGetStreamVolLeft();
        rightVolume = AIGetStreamVolRight();
        playState = AIGetStreamPlayState();
        streamSampleRate = AIGetStreamSampleRate();

        AISetStreamVolLeft(0);
        AISetStreamVolRight(0);

        previousInterruptState = OSDisableInterrupts();
        fn_800DFD94();

        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_COUNT) | AI_CONTROL_STREAM_SAMPLE_COUNT;
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_RATE) | (streamSampleRate * 2);
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_PLAY_STATE) | playState;

        __AIRegs[AI_CONTROL] |= AI_CONTROL_DSP_SAMPLE_RATE;

        OSRestoreInterrupts(previousInterruptState);

        AISetStreamVolLeft(leftVolume);
        AISetStreamVolRight(rightVolume);
    }
}
