#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>

TRKFramingState gTRKFramingState;

DSError TRKTerminateSerialHandler(void) {
    return DS_NoError;
}

DSError TRKInitializeSerialHandler(void) {
    gTRKFramingState.msgBufID = -1;
    gTRKFramingState.receiveState = DSRECV_Wait;
    gTRKFramingState.isEscape = FALSE;
    return DS_NoError;
}

void TRKProcessInput(int bufferIdx) {
    TRKEvent event;

    TRKConstructEvent(&event, NUBEVENT_Request);
    event.msgBufID = bufferIdx;
    gTRKFramingState.msgBufID = -1;
    TRKPostEvent(&event);
}

/* likely TRKTestForPacket (pikmin2) by call-graph position, not yet
 * independently decompiled/verified - kept under its raw name until then. */
extern s32 fn_800F1A6C(void);
extern DSError TRKReadBuffer1_ui8(MessageBuffer *buffer, u8 *data);

void TRKGetInput(void) {
    TRKEvent event;
    MessageBuffer *msg;
    int id;
    u8 byte;

    id = fn_800F1A6C();
    if (id != -1) {
        msg = TRKGetBuffer(id);
        TRKSetBufferPosition(msg, 0);
        TRKReadBuffer1_ui8(msg, &byte);
        if (byte < 0x80) {
            TRKConstructEvent(&event, NUBEVENT_Request);
            event.msgBufID = id;
            gTRKFramingState.msgBufID = -1;
            TRKPostEvent(&event);
            return;
        }
        TRKReleaseBuffer(id);
    }
}
