#include <dolphin/types.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>

/* real SDK global, verbatim (pikmin2 Dolphin/hw_regs.h) - matches this
 * project's established per-TU AT_ADDRESS pattern for DSP registers (see
 * OSAudioSystem.c/OSError.c/OSInterrupt.c). */
vu16 __DSPRegs[32] AT_ADDRESS(0xCC005000);

#define DSP_MAILBOX_IN_HI (0)
#define DSP_MAILBOX_IN_LO (1)
#define DSP_MAILBOX_OUT_HI (2)
#define DSP_MAILBOX_OUT_LO (3)
#define DSP_CONTROL_STATUS (5)

/**
 * @note Address: 0x800DACB0 (pikmin2)
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 */
u32 DSPCheckMailToDSP(void) {
    return __DSPRegs[DSP_MAILBOX_IN_HI] >> 0xF & 1;
}

/**
 * @note Address: 0x800DACC0 (pikmin2)
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 */
u32 DSPCheckMailFromDSP(void) {
    return __DSPRegs[DSP_MAILBOX_OUT_HI] >> 0xF & 1;
}

/**
 * @note Address: 0x800DACD0 (pikmin2), Kero real address 0x800E1DA8, size 0x18
 * @note Match: 100% (fuzzy)
 */
u32 DSPReadMailFromDSP(void) {
    return (__DSPRegs[DSP_MAILBOX_OUT_HI] << 0x10) | __DSPRegs[DSP_MAILBOX_OUT_LO];
}

/**
 * @note Address: 0x800DACE8 (pikmin2), Kero real address 0x800E1DC0, size 0x14
 * @note Match: 100% (fuzzy)
 */
void DSPSendMailToDSP(u32 mail) {
    __DSPRegs[DSP_MAILBOX_IN_HI] = mail >> 0x10;
    __DSPRegs[DSP_MAILBOX_IN_LO] = mail;
}

/* real SDK data blob, verbatim (pikmin2 Dolphin/dsp/dsp.c) - one 0x80-byte
 * .data object holding, back to back: __DSPVersion's own string ("<<
 * Dolphin SDK - DSP\trelease build: Apr 17 2003 12:34:16 (0x2301) >>" at
 * +0x0), then DSPInit's own debug-printf format string ("DSPInit(): Build
 * Date: %s %s\n" at +0x48) and its 2 %s args ("Apr 17 2003" at +0x68,
 * "12:34:16" at +0x74) - all 4 strings confirmed byte-identical to
 * pikmin2's own source text via direct rodata inspection. Referenced by
 * offset (not split into 4 separate symbols.txt entries) to match retail's
 * own relocation shape exactly - see DSPInit below. Initializer is the
 * exact retail byte content (octal-escaped so embedded NULs between the
 * pooled strings + alignment padding survive verbatim; the array's own
 * trailing NUL comes from the C string literal's own implicit terminator,
 * one byte short of 0x80 on purpose) - confirmed via raw DOL bytes at
 * 0x80259910. See kero_data_gap_sweep_2026_09_12 memory. */
char lbl_80259910[0x80] = "\074\074\040\104\157\154\160\150\151\156\040\123\104\113\040\055\040\104\123\120\011\162\145\154\145\141\163\145\040\142\165\151\154\144\072\040\101\160\162\040\061\067\040\062\060\060\063\040\061\062\072\063\064\072\061\066\040\050\060\170\062\063\060\061\051\040\076\076\000\000\000\000\104\123\120\111\156\151\164\050\051\072\040\102\165\151\154\144\040\104\141\164\145\072\040\045\163\040\045\163\012\000\000\000\101\160\162\040\061\067\040\062\060\060\063\000\061\062\072\063\064\072\061\066\000\000\000";

/* == __DSPVersion (pikmin2 Dolphin/dsp/dsp.c: `char* __DSPVersion = "...";`)
 * - kept under its dtk auto-name and `static` (matches this project's own
 * established pattern, see dolphin/ai/ai_800E1AF0.c's own __ARQVersion)
 * since nothing else needs to reference it by name. This static
 * initializer is what produces this word's own real .sdata claim
 * (0x8029BEC0-0x8029BEC8, dtk's own real 8-byte symbol size for
 * lbl_8029BEC0 - the pointer plus its trailing null word), even though
 * the backing string data itself (lbl_80259910, above) stays in the
 * still-unclaimed shared AI/AR/ARQ/DSP/CARD version-string .data blob.
 * See kero_data_gap_sweep_2026_09_12 memory. */
static char *lbl_8029BEC0 = lbl_80259910;

/* real name __DSP_init_flag (dolphin/dsp.h has no extern for it - it's
 * SDK-internal, not part of the public API) - first 4 bytes of
 * __DSP_init_flag's 8-byte merged .sbss gap (game/OSInternalStateGap4b.c); the
 * trailing 4 bytes are a separate, still-unidentified field, so this isn't
 * graduated out of that catch-all yet and keeps its lbl_ name here. */
static BOOL __DSP_init_flag;

/**
 * @note Address: 0x800DAD3C (pikmin2), Kero real address 0x800E1DD4, size 0xC4
 * @note Match: 100% (fuzzy)
 *
 * TRUE 100% match. Direct pikmin2 port - confirmed via the exact byte
 * content of its own debug-printf format string and both %s args
 * ("DSPInit(): Build Date: %s %s\n", "Apr 17 2003", "12:34:16") at Kero's
 * 0x80259958/0x80259978/0x80259984, byte-identical to pikmin2's own
 * __DSPVersion string. __DSP_debug_printf is a real linked function here
 * (unlike pikmin2/tww where it's DEBUG-only and compiled out) - see its
 * own definition in dolphin/dsp/dsp_task.c for why it's still a no-op in
 * this NDEBUG retail build.
 */
void DSPInit(void) {
    BOOL old;
    u16 tmp;

    __DSP_debug_printf(lbl_80259910 + 0x48, lbl_80259910 + 0x68, lbl_80259910 + 0x74);
    if (__DSP_init_flag == TRUE) {
        return;
    }
    OSRegisterVersion(lbl_8029BEC0);
    old = OSDisableInterrupts();
    __OSSetInterruptHandler(7, __DSPHandler);
    __OSUnmaskInterrupts(0x80000000U >> 7);

    tmp = __DSPRegs[DSP_CONTROL_STATUS];
    __DSPRegs[DSP_CONTROL_STATUS] = (tmp & ~0xA8) | 0x800;

    tmp = __DSPRegs[DSP_CONTROL_STATUS];
    __DSPRegs[DSP_CONTROL_STATUS] = (tmp & ~0xAC);

    __DSP_tmp_task = NULL;
    __DSP_curr_task = NULL;
    __DSP_last_task = NULL;
    __DSP_first_task = NULL;
    __DSP_init_flag = TRUE;
    OSRestoreInterrupts(old);
}
