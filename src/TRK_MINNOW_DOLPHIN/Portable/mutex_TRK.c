#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

DSError TRKReleaseMutex(void *arg0) {
    return DS_NoError;
}

DSError TRKAcquireMutex(void *arg0) {
    return DS_NoError;
}

DSError TRKInitializeMutex(void *arg0) {
    return DS_NoError;
}

/* real ac-decomp source (notify.c) declares this as a separate `inline`
 * helper (TRKDoNotifyStopped_Inline) that gets folded into its sole
 * caller below - confirmed via disasm (no separate call, the buffer
 * write/overflow-check is inline in TRKDoNotifyStopped's own body). */
static DSError TRKDoNotifyStopped_Inline(MessageBuffer *msg, MessageCommandID cmd) {
    DSError err;

    if (msg->position >= TRKMSGBUF_SIZE) {
        err = DS_MessageBufferOverflow;
    } else {
        msg->data[msg->position++] = cmd;
        msg->length++;
        err = DS_NoError;
    }

    return err;
}

/**
 * @note Address: 0x800F4F84
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 */
DSError TRKDoNotifyStopped(MessageCommandID cmd) {
    DSError err;
    int reqIdx;
    int bufIdx;
    MessageBuffer *msg;

    err = TRKGetFreeBuffer(&bufIdx, &msg);
    if (err == DS_NoError) {
        err = TRKDoNotifyStopped_Inline(msg, cmd);

        if (err == DS_NoError) {
            if ((u8)cmd == DSMSG_NotifyStopped) {
                TRKTargetAddStopInfo(msg);
            } else {
                TRKTargetAddExceptionInfo(msg);
            }
        }

        err = TRKRequestSend(msg, &reqIdx, 2, 3, 1);
        if (err == DS_NoError) {
            TRKReleaseBuffer(reqIdx);
        }
        TRKReleaseBuffer(bufIdx);
    }

    return err;
}
