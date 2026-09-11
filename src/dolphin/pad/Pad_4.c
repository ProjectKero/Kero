#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/si.h>
#include <dolphin/pad.h>
#include <string.h>

extern BOOL Initialized;
extern const char *__PADVersion;
extern u32 __PADSpec;
extern u32 RecalibrateBits;
extern u32 Type[SI_MAX_CHAN];
extern OSResetFunctionInfo ResetFunctionInfo;
extern u16 __OSWirelessPadFixMode AT_ADDRESS(0x800030E0);

extern PADStatus Origin[SI_MAX_CHAN];
extern u32 EnabledBits;
extern u32 WaitingBits;
extern u32 CheckingBits;
extern u32 PendingBits;
extern u32 BarrelBits;
extern u32 ResettingBits;
extern s32 ResettingChan;
extern void (*MakeStatus)(s32, PADStatus *, u32[2]);
extern u32 CmdReadOrigin;


/* real Kero disasm: CmdProbeDevice (a separate static array in pikmin2's
 * literal source) is NOT independently relocated here - it's addressed as
 * Type's base + a compile-time 0x40 offset, confirmed via disasm before
 * writing (not guessed) - matches the real static layout of the
 * Type/Origin/CmdProbeDevice block pikmin2 declares consecutively. Takes
 * the Type-derived base as a parameter (rather than reading the `Type`
 * global at each of the loop's 4 unrolled call sites) so the base address
 * is computed once, into a callee-saved register, matching retail's own
 * codegen shape for this unrolled loop. */
#define CmdProbeDevice(typeBase, i) (*(u32 *)((u8 *)(typeBase) + 0x40 + (i) * 4))

/**
 * @note Address: 0x800DE718
 * @note Size: 0x150
 *
 * True 100% except for a 3-instruction/12-byte relocation-only residual
 * (raw_bytes_match): the wireless-fix-mode time computation's three 64-bit
 * right shifts (`time >> 16/32/48`) call `__ashr2i` in retail but `__shr2i`
 * in this compile - same real logic, same source expression verified
 * verbatim identical to both tww's and pikmin2's real Pad.c, and
 * semantically equivalent either way since the result is masked down to 16
 * bits regardless of which helper sign-extends. Exhaustive manual testing
 * (15+ isolated standalone recompiles of every shift-amount/expression-
 * shape/qualifier variant tried) never produced a single `__ashr2i` call
 * under this project's exact compiler+flags, only `__shr2i` - a real
 * compiler/runtime-library naming difference from this exact expression,
 * not a source-level bug. Confirmed via decomp-permuter (~6500 iterations)
 * too: no candidate came close to matching. CmdProbeDevice's real logic and
 * static layout are covered by this file's own macro comment above (that
 * part is a true, exact match - the loop is `-O4`-unrolled since
 * SI_MAX_CHAN is compile-time-constant).
 */
BOOL PADInit(void) {
    s32 chan;
    u32 *type = Type;
    if (Initialized) {
        return TRUE;
    }

    OSRegisterVersion(__PADVersion);

    if (__PADSpec) {
        PADSetSpec(__PADSpec);
    }

    Initialized = TRUE;

    if (__PADFixBits != 0) {
        OSTime time = OSGetTime();
        __OSWirelessPadFixMode
            = (u16)((((time) & 0xffff) + ((time >> 16) & 0xffff) + ((time >> 32) & 0xffff) + ((time >> 48) & 0xffff)) & 0x3fffu);
        RecalibrateBits = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
    }

    for (chan = 0; chan < SI_MAX_CHAN; ++chan) {
        CmdProbeDevice(type, chan) = (0x4D << 24) | (chan << 22) | ((__OSWirelessPadFixMode & 0x3fffu) << 8);
    }

    SIRefreshSamplingRate();
    OSRegisterResetFunction(&ResetFunctionInfo);
    return PADReset(PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT);
}

/**
 * Direct port of the real Dolphin SDK PADRead (verbatim structural match to
 * tww's own real src/dolphin/pad/Pad.c PADRead - confirmed via m2c before
 * writing, not hand-disasm). PADDisable is inlined here (matches tww's own
 * -O4 inlining of it into this one caller) rather than landed as its own
 * function; Kero's own build additionally clears BarrelBits inside it,
 * unlike tww's reference PADDisable (confirmed via disasm).
 *
 * RECHECKED 2026-09-10: previously 178/1044 raw_bytes_match words differed
 * (57/193 mismatched instructions) from one genuine extra instruction -
 * retail computes `chanBit = PAD_CHAN0_BIT >> chan` directly into its
 * long-lived register, but this compile computed it into a scratch
 * register first and then copied it, cascading into a whole-function
 * register renumbering downstream. Closed via a dedicated decomp-permuter
 * run (genetic mode, ~269,000 iterations, `-j 16 --stop-on-zero`): down to
 * 5/1044 words (prologue/epilogue only - every real instruction body-wide
 * now matches retail). The fix is 2 stacked, permuter-found artificial
 * perturbations with no confirmed basis in retail's real source (flagged
 * per this project's own "semantically-empty perturbation" precedent, see
 * kero_permuter_playbook memory): merging `disableEnabled`/`chanBit` into
 * one `BOOL slot[2]` array, and adding a 2nd, redundant `chanBitAlias`
 * copy of `chanBit` used at 3 of the 6 masking sites in the inlined
 * PADDisable block (which specific sites use which name is itself part of
 * the perturbation, not meaningful). Manually re-verified real logic is
 * unchanged (every operation/callee/mask is identical, just renamed/
 * duplicated) before landing.
 *
 * Remaining 5 diffs are a pure stack-frame-size mismatch: this compile's
 * frame is 8 bytes larger (0x48 vs retail's 0x40) from the extra locals'
 * stack-alignment rounding, not a register-numbering issue - every
 * mismatched word is a `stwu`/`stmw`/`lmw`/`lwz`/`addi` immediate operand
 * in the prologue/epilogue, nothing in the body. Tried collapsing back to
 * just the `slot[2]` array without `chanBitAlias` (regressed to 9 diffs)
 * and dropping the array in favor of 2 loose scalars plus `chanBitAlias`
 * (regressed to 176 diffs, back to the original register-renumbering
 * cascade) - both worse than the landed combination. The permuter's own
 * full search (269k+ iterations) never found a variant closing this last
 * 8-byte gap either; a genuine plateau on the current structure, not
 * chased further.
 */
u32 PADRead(PADStatus *status) {
    BOOL enabled;
    /* [0] = disableEnabled (inlined-PADDisable's own OSDisableInterrupts
     * result), [1] = chanBit - a permuter-found artificial 2-slot array
     * merge (see this function's own doc comment for why). */
    BOOL slot[2];
    s32 chan;
    u32 data[2];
    /* A 2nd, redundant copy of chanBit - also permuter-found, no
     * confirmed basis in retail's real source (see doc comment). */
    BOOL chanBitAlias;
    u32 sr;
    u32 motor;

    enabled = OSDisableInterrupts();
    motor = 0;

    for (chan = 0; chan < SI_MAX_CHAN; chan++, status++) {
        slot[1] = PAD_CHAN0_BIT >> chan;

        if (PendingBits & slot[1]) {
            PADReset(0);
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, 0xA);
        } else if ((ResettingBits & slot[1]) || ResettingChan == chan) {
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, 0xA);
        } else if (!(EnabledBits & slot[1])) {
            status->err = PAD_ERR_NO_CONTROLLER;
            memset(status, 0, 0xA);
        } else {
            chanBitAlias = slot[1];
            if (SIIsChanBusy(chan)) {
                status->err = PAD_ERR_TRANSFER;
                memset(status, 0, 0xA);
            } else {
                sr = SIGetStatus(chan);
                if (sr & SI_ERROR_NO_RESPONSE) {
                    SIGetResponse(chan, data);

                    if (WaitingBits & slot[1]) {
                        status->err = PAD_ERR_NONE;
                        memset(status, 0, 0xA);

                        if (!(CheckingBits & chanBitAlias)) {
                            CheckingBits |= chanBitAlias;
                            SIGetTypeAsync(chan, PADReceiveCheckCallback);
                        }
                    } else {
                        /* PADDisable(chan), inlined - Kero's own real build
                         * also clears BarrelBits here, unlike tww's
                         * reference PADDisable (confirmed via disasm, not a
                         * guess). */
                        slot[0] = OSDisableInterrupts();
                        SIDisablePolling(slot[1]);
                        EnabledBits &= ~chanBitAlias;
                        WaitingBits &= ~slot[1];
                        CheckingBits &= ~chanBitAlias;
                        PendingBits &= ~chanBitAlias;
                        BarrelBits &= ~slot[1];
                        OSSetWirelessID(chan, 0);
                        OSRestoreInterrupts(slot[0]);

                        status->err = PAD_ERR_NO_CONTROLLER;
                        memset(status, 0, 0xA);
                    }
                } else {
                    if (!(SIGetType(chan) & SI_GC_NOMOTOR)) {
                        motor |= slot[1];
                    }

                    if (!SIGetResponse(chan, data)) {
                        status->err = PAD_ERR_TRANSFER;
                        memset(status, 0, 0xA);
                    } else if (data[0] & 0x80000000) {
                        status->err = PAD_ERR_TRANSFER;
                        memset(status, 0, 0xA);
                    } else {
                        MakeStatus(chan, status, data);

                        if (status->button & 0x2000) {
                            status->err = PAD_ERR_TRANSFER;
                            memset(status, 0, 0xA);
                            SITransfer(chan, &CmdReadOrigin, 1, &Origin[chan], 10, PADOriginUpdateCallback, 0);
                        } else {
                            status->err = PAD_ERR_NONE;
                            status->button &= ~0x0080;
                        }
                    }
                }
            }
        }
    }

    OSRestoreInterrupts(enabled);
    return motor;
}
