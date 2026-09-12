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

/**
 * @note Address: 0x800DF96C
 * @note Size: 0xD4
 *
 * Real Dolphin SDK function (pikmin2's own static
 * `__AI_set_stream_sample_rate`, 0x800F6B3C) - found by searching this
 * previously fully-unclaimed gap (bounded by the already-landed
 * dolphin/ai/ai_800DF958.c's own AIGetDSPSampleRate and
 * dolphin/ai/ai.c's own AIGetStreamSampleRate, matching pikmin2's exact
 * function order) for a real SDK match via disasm structure.
 * pikmin2's own public `AISetStreamSampleRate` wrapper is dead code
 * there (its own comment marks it "UNUSED FUNCTION") - this is the
 * real internal helper that's actually linked.
 *
 * pikmin2's own real source calls `AIGetStreamPlayState()` here, but
 * that function is defined in the SAME translation unit there (ai.c),
 * so retail's real compiled code has it fully inlined - matching that
 * requires a local static copy here, since Kero's own
 * AIGetStreamPlayState lives in a separate file
 * (dolphin/ai/ai_800DF868.c) that MWCC's `-inline auto` can't reach
 * across translation units.
 */
static u32 GetStreamPlayState(void) {
    return __AIRegs[AI_CONTROL] & AI_CONTROL_PLAY_STATE;
}

void __AI_set_stream_sample_rate(u32 rate) {
    s32 previousInterruptState;
    u32 playState;
    u8 leftVolume;
    u8 rightVolume;
    u32 dspSampleRateState;

    if (rate == AIGetStreamSampleRate()) {
        return;
    }

    playState = GetStreamPlayState();
    leftVolume = AIGetStreamVolLeft();
    rightVolume = AIGetStreamVolRight();

    AISetStreamVolRight(0);
    AISetStreamVolLeft(0);

    dspSampleRateState = __AIRegs[AI_CONTROL] & AI_CONTROL_DSP_SAMPLE_RATE;
    __AIRegs[AI_CONTROL] &= ~AI_CONTROL_DSP_SAMPLE_RATE;

    previousInterruptState = OSDisableInterrupts();
    fn_800DFD94();

    __AIRegs[AI_CONTROL] |= dspSampleRateState;

    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_COUNT) | AI_CONTROL_STREAM_SAMPLE_COUNT;
    __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_RATE) | (rate * 2);

    OSRestoreInterrupts(previousInterruptState);

    AISetStreamPlayState(playState);
    AISetStreamVolLeft(leftVolume);
    AISetStreamVolRight(rightVolume);
}
