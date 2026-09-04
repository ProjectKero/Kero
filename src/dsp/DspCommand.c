#include <dolphin/types.h>
#include <dolphin/dsp.h>
#include <dolphin/base/PPCArch.h>
#include "dsp/GetElapsedTimeUnits.h"
#include "dsp/BuildDspCommandBuffer.h"
#include "dsp/DspCommand.h"
#include "dsp/DspRingBufferState.h"

extern s32 lbl_8029C728;

/**
 * @note Address: 0x8011EFFC
 * @note Size: 0x74
 *
 * TRUE 100% match. Sends 2 sequential DSP mailbox commands, each
 * followed by a real DSPCheckMailToDSP() busy-wait for the DSP to
 * consume it - the standard "write mailbox, spin until the ready bit
 * clears" idiom this SDK version also uses in DSPSendMailToDSP's own
 * other callers. Also calls MaybeBuildDspCommandBuffer (0x21B8 bytes,
 * dsp/BuildDspCommandBuffer.c - now landed NonMatching at 84% fuzzy
 * match, the real DSP command-buffer builder this whole cluster exists
 * to feed) with arg0 passed through plus MaybeGetElapsedTimeUnits()'s
 * return, and clears `lbl_8029C728` before the first send - real logic/
 * call order confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8011EF10_text.s). First mail value is
 * `lbl_8029C69C | 0xBABE0000`; second is whatever `lbl_8029C6A0` held
 * before the first send. Checked `0xBABE` against a "heap-debug free-
 * chunk marker" theory - refuted: pikmin2's real `OSAlloc.c` (this
 * project's byte-identical-SDK reference) uses a plain doubly-linked
 * free-list with no magic-cookie constants at all, and a full grep of
 * its whole Dolphin SDK tree for `0xBABE` in any form finds nothing.
 * The tag's real meaning is still unidentified. Sole caller is
 * `MaybeRunDebugMarkerCallback` (game/DebugMarker.c, landed 2026-09-02) -
 * a debug/test routine, not core gameplay. This whole cluster
 * (this file, GetElapsedTimeUnits.c, QuantizeDspAccumulatorStep.c,
 * IntegrateDspParamDeltas.c, SortDspTasksByField1C.c,
 * BuildDspCommandBuffer.c) is grouped under src/dsp/ rather than
 * src/game/ on the theory it's licensed/third-party DSP audio code -
 * NOT JAudio specifically (that's ruled out structurally: pikmin2's
 * real JAudio is C++ with vtables/mangling, this cluster has neither),
 * more likely a thin wrapper on raw AX/DSP mailbox calls or a fully
 * custom driver (see kero_undecompiled_leads memory for the full
 * evidence trail) - not proven, but a reasonable organizational split
 * either way.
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
