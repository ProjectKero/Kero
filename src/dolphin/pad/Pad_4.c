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

extern void PADOriginUpdateCallback(s32 chan, u32 error, OSContext *context); /* real body not yet ported */
extern void PADReceiveCheckCallback(s32 chan, u32 type); /* real body not yet ported */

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
 * 98.5% - direct port of the real Dolphin SDK PADRead (verbatim structural
 * match to tww's own real src/dolphin/pad/Pad.c PADRead - confirmed via m2c
 * before writing, not hand-disasm). PADDisable is inlined here (matches
 * tww's own -O4 inlining of it into this one caller) rather than landed as
 * its own function; Kero's own build additionally clears BarrelBits inside
 * it, unlike tww's reference PADDisable (confirmed via disasm). Remaining
 * gap is the same -O4 register-preference class documented elsewhere in
 * this project (kero_mwcc_typedef_register_alloc memory) - not chased
 * further.
 */
u32 PADRead(PADStatus *status) {
    BOOL enabled;
    BOOL disableEnabled;
    s32 chan;
    u32 data[2];
    u32 chanBit;
    u32 sr;
    u32 motor;

    enabled = OSDisableInterrupts();
    motor = 0;

    for (chan = 0; chan < SI_MAX_CHAN; chan++, status++) {
        chanBit = PAD_CHAN0_BIT >> chan;

        if (PendingBits & chanBit) {
            PADReset(0);
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, 0xA);
        } else if ((ResettingBits & chanBit) || ResettingChan == chan) {
            status->err = PAD_ERR_NOT_READY;
            memset(status, 0, 0xA);
        } else if (!(EnabledBits & chanBit)) {
            status->err = PAD_ERR_NO_CONTROLLER;
            memset(status, 0, 0xA);
        } else if (SIIsChanBusy(chan)) {
            status->err = PAD_ERR_TRANSFER;
            memset(status, 0, 0xA);
        } else {
            sr = SIGetStatus(chan);
            if (sr & SI_ERROR_NO_RESPONSE) {
                SIGetResponse(chan, data);

                if (WaitingBits & chanBit) {
                    status->err = PAD_ERR_NONE;
                    memset(status, 0, 0xA);

                    if (!(CheckingBits & chanBit)) {
                        CheckingBits |= chanBit;
                        SIGetTypeAsync(chan, PADReceiveCheckCallback);
                    }
                } else {
                    /* PADDisable(chan), inlined - Kero's own real build also
                     * clears BarrelBits here, unlike tww's reference
                     * PADDisable (confirmed via disasm, not a guess). */
                    disableEnabled = OSDisableInterrupts();
                    SIDisablePolling(chanBit);
                    EnabledBits &= ~chanBit;
                    WaitingBits &= ~chanBit;
                    CheckingBits &= ~chanBit;
                    PendingBits &= ~chanBit;
                    BarrelBits &= ~chanBit;
                    OSSetWirelessID(chan, 0);
                    OSRestoreInterrupts(disableEnabled);

                    status->err = PAD_ERR_NO_CONTROLLER;
                    memset(status, 0, 0xA);
                }
            } else {
                if (!(SIGetType(chan) & SI_GC_NOMOTOR)) {
                    motor |= chanBit;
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

    OSRestoreInterrupts(enabled);
    return motor;
}
