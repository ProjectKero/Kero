#include <dolphin/types.h>
#include <dolphin/dsp.h>
#include "dsp/GetElapsedTimeUnits.h"

extern void PPCSync(void);
extern void *fn_80115EC0(s32 a, s32 b);
extern u16 lbl_8029C69C;
extern s32 lbl_8029C6A0;
extern s32 lbl_8029C728;

/**
 * @note Address: 0x8011EFFC
 * @note Size: 0x74
 *
 * TRUE 100% match. Sends 2 sequential DSP mailbox commands, each
 * followed by a real DSPCheckMailToDSP() busy-wait for the DSP to
 * consume it - the standard "write mailbox, spin until the ready bit
 * clears" idiom this SDK version also uses in DSPSendMailToDSP's own
 * other callers. Also calls the not-yet-independently-landed
 * fn_80115EC0 (0x21B8 bytes, arg0 passed through plus
 * MaybeGetElapsedTimeUnits()'s return) and clears `lbl_8029C728` before the first
 * send - real logic/call order confirmed via ground-truth disasm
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
 * IntegrateDspParamDeltas.c, SortDspTasksByField1C.c, and the
 * not-yet-landed fn_80115EC0) is grouped under src/dsp/ rather than
 * src/game/ on the theory it's licensed/third-party DSP audio
 * middleware (see kero_undecompiled_leads memory for the supporting
 * evidence - a genuinely isolated -use_lmw_stmw anomaly plus a real
 * JSystem/JAudio precedent in every other reference decomp for this
 * console) rather than in-house game code - not proven, but a
 * reasonable organizational split either way.
 */
void MaybeSendDspCommand(s32 arg0) {
    s32 prevValue;

    fn_80115EC0(arg0, MaybeGetElapsedTimeUnits());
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
