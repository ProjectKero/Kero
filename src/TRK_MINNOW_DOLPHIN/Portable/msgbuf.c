#include <dolphin/types.h>
#include <string.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern void usr_puts_serial(char* str); /* not independently landed yet (no confirmed Kero address) */
extern void *TRK_memset(void *dest, int val, u32 count); /* real SDK's own dedicated memset, distinct from libc memset (both real, separate addresses) */

MessageBuffer gTRKMsgBufs[3];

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

void TRKResetBuffer(MessageBuffer* msg, BOOL keepData) {
    msg->length = 0;
    msg->position = 0;

    if (!keepData) {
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
