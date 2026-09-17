#include <dolphin/types.h>
#include <dolphin/dsp.h>
#include <dolphin/base/PPCArch.h>
#include "dsp/GetElapsedTimeUnits.h"
#include "dsp/BuildDspCommandBuffer.h"
#include "dsp/DspCommand.h"
#include "dsp/DspRingBufferState.h"

extern u32 lbl_8029C728;

/**
 * @note Address: 0x8011EFFC
 * @note Size: 0x74
 * @note Match: 100%
 *
 * Sends 2 sequential DSP mailbox commands, each followed by a
 * DSPCheckMailToDSP() busy-wait for the DSP to consume it. First
 * builds the command buffer via MaybeBuildDspCommandBuffer(arg0,
 * MaybeGetElapsedTimeUnits()), then clears `lbl_8029C728` and sends
 * `lbl_8029C69C | 0xBABE0000` as the first mail value, followed by
 * whatever `lbl_8029C6A0` held before the first send.
 */
void MaybeSendDspCommand(s32 arg0) {
    s32 prevValue;

    MaybeBuildDspCommandBuffer(arg0, MaybeGetElapsedTimeUnits());
    prevValue = lbl_8029C6A0;
    lbl_8029C728 = 0;
    PPCSync();
    DSPSendMailToDSP(lbl_8029C69C | 0xBABE0000);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(prevValue);
    while (DSPCheckMailToDSP() != 0) {
    }
}
