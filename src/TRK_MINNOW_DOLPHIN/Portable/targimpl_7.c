#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>

extern u8 gTRKCPUState[0x430];

/* TRKTargetEnableTrace/TRKTargetStepDone/TRKTargetDoStep/TRKTargetCheckStep
 * (pikmin2, all Address: N/A) have no real address of their own - fully
 * inlined into TRKTargetInterrupt here too, confirmed structurally via
 * m2c before writing (control flow, DSSTEP_* comparisons including the
 * real 0x10 value for DSSTEP_OverCount, matched exactly). Written as their
 * own functions matching pikmin2's source so -inline auto folds them
 * identically to retail, per this project's established N/A-function
 * pattern - not hand-flattened. */
static DSError TRKTargetEnableTrace(BOOL val) {
    if (val) {
        *(u32 *)(gTRKCPUState + 0x1f8) = (*(u32 *)(gTRKCPUState + 0x1f8) | 0x400);
    } else {
        *(u32 *)(gTRKCPUState + 0x1f8) = (*(u32 *)(gTRKCPUState + 0x1f8) & ~0x400);
    }
    return DS_NoError;
}

static BOOL TRKTargetStepDone(void) {
    BOOL result = TRUE;

    if (gTRKStepStatus.active && ((u16)(*(u32 *)(gTRKCPUState + 0x2f8))) == 0xd00) {
        switch (gTRKStepStatus.type) {
        case DSSTEP_IntoCount:
            if (gTRKStepStatus.count > 0) {
                result = FALSE;
            }
            break;
        case DSSTEP_IntoRange:
            if (*(u32 *)(gTRKCPUState + 0x80) >= gTRKStepStatus.rangeStart && *(u32 *)(gTRKCPUState + 0x80) <= gTRKStepStatus.rangeEnd) {
                result = FALSE;
            }
            break;
        default:
            break;
        }
    }

    return result;
}

static DSError TRKTargetDoStep(void) {
    gTRKStepStatus.active = TRUE;
    TRKTargetEnableTrace(TRUE);

    if (gTRKStepStatus.type == DSSTEP_IntoCount || gTRKStepStatus.type == DSSTEP_OverCount) {
        gTRKStepStatus.count--;
    }

    /* real Kero disasm: gTRKState.isStopped set directly here, not via a
     * TRKTargetSetStopped() call - that function lives in a different
     * translation unit (targimpl_3.c) so -inline auto can't fold a call
     * to it here even though it's trivial; retail's real source must
     * assign the field directly instead. Confirmed via disasm, not
     * guessed. */
    gTRKState.isStopped = FALSE;
    return DS_NoError;
}

static BOOL TRKTargetCheckStep(void) {
    if (gTRKStepStatus.active) {
        TRKTargetEnableTrace(FALSE);

        if (TRKTargetStepDone()) {
            gTRKStepStatus.active = FALSE;
        } else {
            TRKTargetDoStep();
        }
    }

    return gTRKStepStatus.active;
}

/**
 * @note Address: 0x800BE814 (pikmin2)
 * @note Size: 0x190 (pikmin2) / 0x15C (real Kero)
 * @note Match: 100% (fuzzy)
 */
DSError TRKTargetInterrupt(TRKEvent *event) {
    DSError error = DS_NoError;
    switch (event->eventType) {
    case NUBEVENT_Breakpoint:
    case NUBEVENT_Exception:
        if (TRKTargetCheckStep() == FALSE) {
            gTRKState.isStopped = TRUE;
            error = TRKDoNotifyStopped(DSMSG_NotifyStopped);
        }
        break;
    default:
        break;
    }

    return error;
}

/* real pikmin2 address 0x800BF5F8/size 0x4C - kept as its own function
 * (matching pikmin2's source) so -inline auto folds it at this call site
 * exactly like retail, rather than hand-inlining TRKTargetAccessMemory's
 * call here (see kero_pikmin2_port_worklist memory: this is the
 * N/A/inline-static folding pattern used throughout this project). */
static DSError TRKTargetReadInstruction(void *data, u32 start) {
    DSError error;
    u32 registersLength = 4;

    error = TRKTargetAccessMemory(data, start, &registersLength, MEMACCESS_UserMemory, TRUE);

    if (error == DS_NoError && registersLength != 4) {
        error = DS_InvalidMemory;
    }

    return error;
}

/**
 * @note Address: 0x800BE9A4 (pikmin2)
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 */
void TRKPostInterruptEvent(void) {
    s8 eventType;
    int local_14;
    TRKEvent event;

    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = FALSE;
    } else {
        switch (*(u32 *)(gTRKCPUState + 0x2f8) & 0xFFFF) {
        case 0xd00:
        case 0x700:
            TRKTargetReadInstruction(&local_14, *(u32 *)(gTRKCPUState + 0x80));

            if (local_14 == 0xfe00000) {
                eventType = NUBEVENT_Support;
            } else {
                eventType = NUBEVENT_Breakpoint;
            }
            break;
        default:
            eventType = NUBEVENT_Exception;
            break;
        }

        TRKConstructEvent(&event, eventType);
        TRKPostEvent(&event);
    }
}
