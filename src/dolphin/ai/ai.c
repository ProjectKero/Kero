/* Real Dolphin SDK functions (dolphin/ai/ai.c), all TRUE 100% and
 * byte-contiguous with each other (0x800DF6D4-0x800DFAA8) - fused from 7
 * one-function(s)-per-file splits (AIInitDMA.c, ai_800DF75C.c,
 * AISetStreamPlayState.c, ai_800DF868.c, ai_800DF958.c,
 * __AI_set_stream_sample_rate.c, plus this file's own earlier 5-function
 * fusion) into one file, matching pikmin2's own real single-file layout
 * (see kero_pikmin2_sdk_match memory) - per this project's standing
 * "aggressively fuse SDK/OS code back into its real peer-decomp file
 * shape once its gaps are filled" policy (fusing has historically also
 * fixed hidden register-allocation/scheduling ties by restoring the
 * real -inline auto same-translation-unit visibility the split files
 * couldn't provide - see kero_sdk_gap_lifting_technique memory). */
#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/hw_regs.h>
#include "dolphin/ai/fn_800DFD94.h"

/* Declared locally rather than pulling in <dolphin/os.h> - that header's
 * own OSInterrupt.h re-declares __PIRegs (already declared by this
 * file's own <dolphin/hw_regs.h>) with a 2nd AT_ADDRESS attribute,
 * which MWCC rejects with a cryptic parse error rather than a clear
 * redeclaration diagnostic. */
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL enable);

vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define AI_CONTROL (0)
#define AI_VOLUME (1)
#define AI_CONTROL_PLAY_STATE (0x1)
#define AI_CONTROL_STREAM_SAMPLE_RATE (0x2)
#define AI_CONTROL_STREAM_SAMPLE_COUNT (0x20)
#define AI_CONTROL_DSP_SAMPLE_RATE (0x40)

/**
 * @note Address: 0x800DF6D4
 * @note Size: 0x88
 */
void AIInitDMA(u32 address, u32 length) {
    s32 previousInterruptState;

    previousInterruptState = OSDisableInterrupts();

    __DSPRegs[DSP_DMA_START_HI] = (u16) ((__DSPRegs[DSP_DMA_START_HI] & ~0x3FF) | (address >> 16));
    __DSPRegs[DSP_DMA_START_LO] = (u16) ((__DSPRegs[DSP_DMA_START_LO] & ~0xFFE0) | (address & 0xFFFF));
    __DSPRegs[DSP_DMA_CONTROL_LEN] = (u16) ((__DSPRegs[DSP_DMA_CONTROL_LEN] & ~0x7FFF) | ((length >> 5) & 0xFFFF));

    OSRestoreInterrupts(previousInterruptState);
}

/**
 * @note Address: 0x800DF75C
 * @note Size: 0x18
 */
void AIStartDMA(void) {
    __DSPRegs[DSP_DMA_CONTROL_LEN] |= DSP_DMA_START_FLAG;
}

/**
 * @note Address: 0x800DF774
 * @note Size: 0x1C
 */
u32 AIGetDMAStartAddr(void) {
    const u32 startAddressHigh = (__DSPRegs[DSP_DMA_START_HI] & 0x03FF) << 16;
    const u32 startAddressLow = __DSPRegs[DSP_DMA_START_LO] & 0xFFE0;

    return startAddressHigh | startAddressLow;
}

/**
 * @note Address: 0x800DF790
 * @note Size: 0xD8
 */
void AISetStreamPlayState(u32 playState) {
    s32 previousInterruptState;
    u8 rightVolume;
    u8 leftVolume;

    if (playState == AIGetStreamPlayState()) {
        return;
    }

    if (AIGetStreamSampleRate() == 0 && playState == TRUE) {
        rightVolume = AIGetStreamVolRight();
        leftVolume = AIGetStreamVolLeft();

        AISetStreamVolRight(0);
        AISetStreamVolLeft(0);

        previousInterruptState = OSDisableInterrupts();
        fn_800DFD94(); /* __AI_SRC_INIT - real 0x1E4-byte function, still not independently decompiled anywhere in this project */

        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_STREAM_SAMPLE_COUNT) | AI_CONTROL_STREAM_SAMPLE_COUNT;
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_PLAY_STATE) | AI_CONTROL_PLAY_STATE;

        OSRestoreInterrupts(previousInterruptState);

        AISetStreamVolLeft(rightVolume);
        AISetStreamVolRight(leftVolume);
    } else {
        __AIRegs[AI_CONTROL] = (__AIRegs[AI_CONTROL] & ~AI_CONTROL_PLAY_STATE) | playState;
    }
}

/**
 * @note Address: 0x800DF868 (0x800F6A38 pikmin2)
 * @note Size: 0x10
 */
u32 AIGetStreamPlayState(void) {
    return __AIRegs[AI_CONTROL] & AI_CONTROL_PLAY_STATE;
}

/**
 * @note Address: 0x800DF878 (0x800F6A48 pikmin2)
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

/**
 * @note Address: 0x800DF958 (0x800F6B28 pikmin2)
 * @note Size: 0x14
 */
u32 AIGetDSPSampleRate(void) {
    return ((__AIRegs[AI_CONTROL] >> 6) & 1) ^ 1;
}

/* Only the Newton-Raphson rsqrt refinement itself needs real Gekko
 * paired-single SIMD - N/A here, this is __AI_set_stream_sample_rate,
 * a plain scalar hardware-register function. */

/**
 * @note Address: 0x800DF96C
 * @note Size: 0xD4
 *
 * Real Dolphin SDK function (pikmin2's own static
 * `__AI_set_stream_sample_rate`, 0x800F6B3C). pikmin2's own public
 * `AISetStreamSampleRate` wrapper is dead code there (its own comment
 * marks it "UNUSED FUNCTION") - this is the real internal helper
 * that's actually linked. Now fused into the same translation unit as
 * AIGetStreamPlayState (this file), so the real function can call it
 * directly instead of needing a local static copy.
 */
void __AI_set_stream_sample_rate(u32 rate) {
    s32 previousInterruptState;
    u32 playState;
    u8 leftVolume;
    u8 rightVolume;
    u32 dspSampleRateState;

    if (rate == AIGetStreamSampleRate()) {
        return;
    }

    playState = AIGetStreamPlayState();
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
