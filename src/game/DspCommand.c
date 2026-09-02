#include <dolphin/types.h>
#include <dolphin/dsp.h>

extern void PPCSync(void);
extern void *fn_80115EC0(s32 a, s32 b);
extern s32 fn_8011F070(void);
extern u16 lbl_8029C69C;
extern s32 lbl_8029C6A0;
extern s32 lbl_8029C728;

/**
 * @note Address: 0x8011EFFC
 * @note Size: 0x74
 *
 * Sends 2 sequential DSP mailbox commands, each followed by a real
 * DSPCheckMailToDSP() busy-wait for the DSP to consume it - the
 * standard "write mailbox, spin until the ready bit clears" idiom this
 * SDK version also uses in the already-landed DSPSendMailToDSP's own
 * callers. Also calls the not-yet-independently-landed fn_80115EC0
 * (0x21B8 bytes, arg0 passed through plus fn_8011F070()'s return) and
 * clears `lbl_8029C728` before the first send - real logic/call order
 * confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8011EF10_text.s), not yet independently
 * byte-diffed against retail. First mail value is `lbl_8029C69C |
 * 0xBABE0000` (a magic tag, not otherwise identified); second is
 * whatever `lbl_8029C6A0` held before the first send. Sole caller
 * (fn_8011D32C, itself unnamed) not yet investigated - exact purpose
 * of this whole cluster (looks like an audio-task/stream-position
 * command pair) not confirmed, hence the Maybe prefix.
 */
void MaybeSendDspCommand(s32 arg0) {
    s32 prevValue;

    fn_80115EC0(arg0, fn_8011F070());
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
