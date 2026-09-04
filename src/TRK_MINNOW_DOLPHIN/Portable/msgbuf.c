#include <dolphin/types.h>
#include <string.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>


MessageBuffer gTRKMsgBufs[3];

/**
 * @note Address: 0x800F1678
 * @note Size: 0xA4
 *
 * Landed 2026-09-04 against ac-decomp's real source (msgbuf.c) - true 100%
 * (raw_bytes_match confirmed). Prepended (exactly contiguous with this
 * file's existing start, TRKSetBufferPosition). `#pragma dont_inline on`
 * matches ac-decomp's own source (this function is otherwise a small
 * single-call-site candidate for -inline auto to fold away, same class of
 * fix as TRKValidMemory32 elsewhere in this project).
 */
#pragma dont_inline on
DSError TRKAppendBuffer(MessageBuffer *msg, const void *data, u32 length) {
    DSError error = DS_NoError;
    u32 bytesLeft;

    if (length == 0) {
        return DS_NoError;
    }

    bytesLeft = 0x880 - msg->position;

    if (bytesLeft < length) {
        error = DS_MessageBufferOverflow;
        length = bytesLeft;
    }

    if (length == 1) {
        msg->data[msg->position] = ((const u8 *) data)[0];
    } else {
        TRK_memcpy(msg->data + msg->position, data, length);
    }

    msg->position += length;
    msg->length = msg->position;

    return error;
}
#pragma dont_inline reset

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/TRK_MINNOW_DOLPHIN/msgbuf.c).
 * Kero's real link order for this cluster differs from pikmin2's source
 * declaration order (TRKResetBuffer/TRKReleaseBuffer/TRKGetBuffer/
 * TRKGetFreeBuffer/TRKInitializeMessageBuffers, confirmed via exact size
 * match against every gap here) - functions below are ordered to match. */
DSError TRKSetBufferPosition(MessageBuffer* msg, u32 pos) {
    DSError error = DS_NoError;

    if (pos > 0x880) {
        error = DS_MessageBufferOverflow;
    } else {
        msg->position = pos;
        if (pos > msg->length) {
            msg->length = pos;
        }
    }

    return error;
}

/* keepData is really u8 here (confirmed via disasm: retail masks it with
 * `clrlwi.` before testing, not a full-word `cmpwi` like a BOOL/int param
 * would get) - matches ac-decomp's real signature exactly (trk.h declares
 * BOOL/u8 the same way pikmin2 does not distinguish this parameter).
 * `doClear` is hoisted into its own local, matching retail's real
 * instruction schedule (the clrlwi. test happens immediately after the
 * prologue, before the length/position stores) - true 100% once both the
 * type and this evaluation-order match. */
void TRKResetBuffer(MessageBuffer* msg, u8 keepData) {
    BOOL doClear = !keepData;
    msg->length = 0;
    msg->position = 0;

    if (doClear) {
        TRK_memset(msg->data, 0, 0x880);
    }
}

void TRKReleaseBuffer(int idx) {
    MessageBuffer* msg;
    if (idx != -1 && idx >= 0 && idx < 3) {
        msg = &gTRKMsgBufs[idx];
        TRKAcquireMutex(msg);
        msg->isInUse = FALSE;
        TRKReleaseMutex(msg);
    }
}

void* TRKGetBuffer(int idx) {
    MessageBuffer* buf = NULL;
    if (idx >= 0 && idx < 3) {
        buf = &gTRKMsgBufs[idx];
    }

    return buf;
}

/* Callee-saved-register codegen gap fixed - needed -use_lmw_stmw on
 * (file-level extra_cflags in configure.py) to get retail's inline
 * stmw/lmw prologue/epilogue for r27-r31 instead of MWCC's default
 * _savegpr_27/_restgpr_27 runtime-helper calls. Only remaining gap (2
 * instructions, raw_bytes_match confirmed) is the usr_puts_serial error
 * string's relocation target: our anonymous string-pool literal vs
 * retail's named lbl_801638F8 - a whole-project rodata link-order effect
 * (pikmin2's reference source uses the same bare string-literal call), not
 * a per-function bug. */
DSError TRKGetFreeBuffer(int* msgID, MessageBuffer** outMsg) {
    MessageBuffer* buf;
    DSError error = DS_NoMessageBufferAvailable;
    int i;

    *outMsg = NULL;

    for (i = 0; i < 3; i++) {
        buf = TRKGetBuffer(i);

        TRKAcquireMutex(buf);
        if (!buf->isInUse) {
            TRKResetBuffer(buf, TRUE);
            buf->isInUse = TRUE;
            error = DS_NoError;
            *outMsg = buf;
            *msgID = i;
            i = 3;
        }
        TRKReleaseMutex(buf);
    }

    if (error == DS_NoMessageBufferAvailable) {
        usr_puts_serial("ERROR : No buffer available\n");
    }

    return error;
}

DSError TRKInitializeMessageBuffers(void) {
    int i;
    for (i = 0; i < 3; i++) {
        TRKInitializeMutex(&gTRKMsgBufs[i]);
        TRKAcquireMutex(&gTRKMsgBufs[i]);
        gTRKMsgBufs[i].isInUse = FALSE;
        TRKReleaseMutex(&gTRKMsgBufs[i]);
    }

    return DS_NoError;
}
