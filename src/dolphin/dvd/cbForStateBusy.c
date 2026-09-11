#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>
#include <dolphin/dvd/dvdstate.h>
#include <dolphin/hw_regs.h>

/* dvd.c's own state-machine globals - same subset dvd_2.c's own
 * stateReady/stateBusy already declare (see that file's own comment for
 * the full BB2/DummyCommandBlock address-arithmetic derivation). */
extern DVDBB2 BB2;
#define TheDummyCommandBlock(base) (*(DVDCommandBlock *) ((u8 *) (base) + 0x40))
extern vu32 CurrCommand;
extern volatile BOOL AutoFinishing;
extern u32 ResetRequired;
extern void cbForStateMotorStopped(u32 p1); /* dvd_2.c */

/* Command IDs beyond ac-decomp/pikmin2's own known fixed set (1/2/3/4/5/6/
 * 7/8/9/10/11/12/13/14/15 - see dvd_2.c's own stateBusy for the confirmed
 * mapping) - real Kero-specific extension, not independently traced. Both
 * read via m2c as plain scalar globals (not the checkOptionalCommand
 * function-pointer slot itself, which sits 0xC bytes before the first
 * one), compared directly against CurrCommand alongside the fixed literal
 * ranges below. */
extern s32 lbl_8029BE5C;
extern s32 lbl_80258EF0[]; /* real 0x50-byte object per symbols.txt - only its first 3 words (all -1 in retail, confirmed via direct DOL read - unregistered sentinel slots) are read here, at consecutive offsets 0/4/8 (confirmed via disasm: lwzu/lwzu/lwz, not any larger stride) */

/**
 * @note Address: 0x800D9DDC
 * @note Size: 0x638
 *
 * The DVDLow* completion callback every dvd_2.c stateBusy case registers
 * (see that file's own comment on the register-allocation gap this
 * creates for stateBusy itself). Real Dolphin SDK function - same shape
 * as ac-decomp's own dolphin/dvd/dvd.c cbForStateBusy (Kero's MetroTRK/
 * SDK build otherwise matches ac-decomp byte-for-byte per
 * kero_trk_ac_decomp_is_real_reference memory), cross-checked against
 * m2c's own reconstruction of this function's real ground-truth disasm
 * and adapted to this project's own already-established field/macro
 * names (TheDummyCommandBlock, DVD_STATE_*, etc. - see dvd_2.c).
 *
 * `p1` is the DI interrupt-type bitmask (bit 0x10 = fatal/reset, 0x8 =
 * cancel, 0x2 = DE/error [only checked for the seek/stop-motor family],
 * 0x1 = TC/transfer-complete). Dispatches on `CurrCommand`:
 *   - 3 (seek) / 15: DE-error -> fatal reset; else clears the internal
 *     retry counter (setting ResetRequired for command 15), honors a
 *     pending cancel, and falls through to stateMotorStopped (via
 *     cbForStateMotorStopped/DVDLowWaitCoverClose).
 *   - every other command: accumulates `transferred_size` for the
 *     read-family commands (1/4/5/14, or the still-unidentified
 *     `lbl_8029BE5C` extension) from the DMA-length-remaining register
 *     (__DIRegs[DI_DMA_LENGTH]) before checking cancel/completion;
 *     read-family commands re-issue via stateBusy() if not yet fully
 *     transferred; the 4 REQUEST_* commands (9-12, or 2 more
 *     `lbl_80258EF0`-table extensions) finish immediately with a result
 *     read from __DIRegs[DI_MM_BUF] (x4 for START/PLAY addr); command 6
 *     (audio-stream init) either finishes as ignored/ended or kicks off
 *     the real stream via DVDLowAudioStream; on error (no TC bit),
 *     command 14 is a hard fatal reset, commands 1/4/5/14 with a
 *     matching transferred_size/length re-check the cancel path before
 *     completing, and everything else falls through to
 *     DVDLowRequestError(cbForStateGettingError) (inlined exactly as
 *     ac-decomp's own stateGettingError, matching dvd.c's own
 *     DVD_FATAL_RESET_CHECK-adjacent comment on this same inlining
 *     pattern).
 *
 * NonMatching - logic/field-offsets/callees confirmed via m2c against
 * ground-truth disasm, but not byte-matched: this is the callback for
 * dvd_2.c's own stateBusy, which that file's own comment already
 * documents as stuck at 58% fuzzy on a genuinely unresolved -O4
 * register-allocation/switch-codegen pattern (cbForStateBusy's own
 * address computes differently per call site than this compile
 * produces, and the switch doesn't land at the real jumptable_80258EB0
 * data address) - this function shares the exact same accepted gap
 * class and wasn't pursued further given that precedent.
 */
void cbForStateBusy(u32 p1) {
    DVDBB2 *bb2 = &BB2;
    DVDCommandBlock *finished;

    if (p1 == 0x10) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234568);
        DVDReset();
        cbForStateError(0);
        return;
    }

    if (CurrCommand == 3 || CurrCommand == 15) {
        if (p1 & 2) {
            executing->state = DVD_STATE_FATAL_ERROR;
            __DVDStoreErrorCode(0x01234567);
            DVDLowStopMotor(cbForStateError);
            return;
        }

        NumInternalRetry = 0;
        if (CurrCommand == 15) {
            ResetRequired = TRUE;
        }

        if (Canceling) {
            ResumeFromHere = 7;
            Canceling = FALSE;
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_CANCELED;
            if (finished->callback) {
                finished->callback(-3, finished);
            }
            if (CancelCallback) {
                CancelCallback(0, finished);
            }
            stateReady();
            return;
        }

        executing->state = DVD_STATE_MOTOR_STOPPED;
        DVDLowWaitCoverClose(cbForStateMotorStopped);
        return;
    }

    if (CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 14 || CurrCommand == lbl_8029BE5C) {
        executing->transferred_size += executing->current_transfer_size - __DIRegs[DI_DMA_LENGTH];
    }

    if (p1 & 8) {
        Canceling = FALSE;
        finished = executing;
        executing = &TheDummyCommandBlock(bb2);
        finished->state = DVD_STATE_CANCELED;
        if (finished->callback) {
            finished->callback(-3, finished);
        }
        if (CancelCallback) {
            CancelCallback(0, finished);
        }
        stateReady();
        return;
    }

    if (p1 & 1) {
        NumInternalRetry = 0;

        if (Canceling) {
            ResumeFromHere = 0;
            Canceling = FALSE;
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_CANCELED;
            if (finished->callback) {
                finished->callback(-3, finished);
            }
            if (CancelCallback) {
                CancelCallback(0, finished);
            }
            stateReady();
            return;
        }

        if (CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 14 || CurrCommand == lbl_8029BE5C) {
            if (executing->transferred_size != executing->length) {
                stateBusy(executing);
                return;
            }
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback((s32) finished->transferred_size, finished);
            }
            stateReady();
            return;
        }

        if ((CurrCommand - 9) <= 3 || CurrCommand == lbl_80258EF0[0] || CurrCommand == lbl_80258EF0[1] || CurrCommand == lbl_80258EF0[2]) {
            s32 result;

            if (CurrCommand == 10 || CurrCommand == 11) {
                result = __DIRegs[DI_MM_BUF] * 4;
            } else {
                result = __DIRegs[DI_MM_BUF];
            }

            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(result, finished);
            }
            stateReady();
            return;
        }

        if (CurrCommand == 6) {
            if (executing->current_transfer_size == 0) {
                if (__DIRegs[DI_MM_BUF] & 1) {
                    finished = executing;
                    executing = &TheDummyCommandBlock(bb2);
                    finished->state = DVD_STATE_IGNORED;
                    if (finished->callback) {
                        finished->callback(-2, finished);
                    }
                    stateReady();
                    return;
                }
                AutoFinishing = FALSE;
                executing->current_transfer_size = 1;
                DVDLowAudioStream(0, executing->length, executing->offset, cbForStateBusy);
                return;
            }
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_END;
            if (finished->callback) {
                finished->callback(0, finished);
            }
            stateReady();
            return;
        }

        finished = executing;
        executing = &TheDummyCommandBlock(bb2);
        finished->state = DVD_STATE_END;
        if (finished->callback) {
            finished->callback(0, finished);
        }
        stateReady();
        return;
    }

    if (CurrCommand == 14) {
        executing->state = DVD_STATE_FATAL_ERROR;
        __DVDStoreErrorCode(0x01234567);
        DVDLowStopMotor(cbForStateError);
        return;
    }

    if ((CurrCommand == 1 || CurrCommand == 4 || CurrCommand == 5 || CurrCommand == 14) && executing->transferred_size == executing->length) {
        if (Canceling) {
            ResumeFromHere = 0;
            Canceling = FALSE;
            finished = executing;
            executing = &TheDummyCommandBlock(bb2);
            finished->state = DVD_STATE_CANCELED;
            if (finished->callback) {
                finished->callback(-3, finished);
            }
            if (CancelCallback) {
                CancelCallback(0, finished);
            }
            stateReady();
            return;
        }

        finished = executing;
        executing = &TheDummyCommandBlock(bb2);
        finished->state = DVD_STATE_END;
        if (finished->callback) {
            finished->callback((s32) finished->transferred_size, finished);
        }
        stateReady();
        return;
    }

    DVDLowRequestError(cbForStateGettingError);
}
