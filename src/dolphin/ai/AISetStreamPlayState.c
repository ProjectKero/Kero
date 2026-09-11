/* Real Dolphin SDK function (dolphin/ai/ai.c). Its own file rather than
 * dolphin/ai/ai.c because it isn't byte-contiguous with any other confirmed
 * ai.c function yet - a single compiled object can't span non-adjacent DOL
 * addresses. Kero links the exact same Dolphin SDK build as pikmin2 (see
 * kero_pikmin2_sdk_match memory), ported directly from pikmin2's own
 * src/Dolphin/ai/ai.c AISetStreamPlayState. */
#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include "dolphin/ai/fn_800DFD94.h"

vu32 __AIRegs[8] AT_ADDRESS(0xCC006C00);

#define AI_CONTROL (0)
#define AI_VOLUME (1)
#define AI_CONTROL_PLAY_STATE (0x1)
#define AI_CONTROL_STREAM_SAMPLE_COUNT (0x20)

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
