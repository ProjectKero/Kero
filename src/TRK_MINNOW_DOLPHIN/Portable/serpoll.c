#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>

static TRKFramingState gTRKFramingState;

void* gTRKInputPendingPtr;

/* Rejects a frame shorter than 2 bytes (NAK + reset); otherwise rewinds it
 * and drops the trailing checksum byte. */
static inline BOOL CheckPacketLength(MessageBuffer* buffer) {
    if (buffer->length < 2) {
        TRKStandardACK(buffer, DSMSG_ReplyNAK, DSREPLY_PacketSizeError);
        if (gTRKFramingState.msgBufID != -1) {
            TRKReleaseBuffer(gTRKFramingState.msgBufID);
            gTRKFramingState.msgBufID = -1;
        }
        gTRKFramingState.buffer = NULL;
        gTRKFramingState.receiveState = DSRECV_Wait;
        return FALSE;
    }
    buffer->position = 0;
    buffer->length--;
    return TRUE;
}

/**
 * @note Address: 0x800F1A6C
 * @note Size: 0x2B8
 * @note Match: 100% (fuzzy)
 */
s32 TRKTestForPacket(void) {
    s32 result;
    s32 uartErr;
    s8 byte;
    s32 msgBufID;

    result = 0;
    uartErr = TRKReadUARTPoll((u8 *)&byte);
    while (uartErr == 0 && result == 0) {
        if (gTRKFramingState.receiveState != DSRECV_InFrame) {
            gTRKFramingState.isEscape = FALSE;
        }
        switch (gTRKFramingState.receiveState) {
            case DSRECV_Wait:
                if (byte == 0x7E) {
                    result = TRKGetFreeBuffer(&gTRKFramingState.msgBufID, &gTRKFramingState.buffer);
                    gTRKFramingState.fcsType = 0;
                    gTRKFramingState.receiveState = DSRECV_Found;
                }
                break;
            case DSRECV_Found:
                if (byte == 0x7E) {
                    break;
                }
                gTRKFramingState.receiveState = DSRECV_InFrame;
                /* fallthrough */
            case DSRECV_InFrame:
                if (byte == 0x7E) {
                    if (gTRKFramingState.isEscape) {
                        TRKStandardACK(gTRKFramingState.buffer, DSMSG_ReplyNAK, DSREPLY_EscapeError);
                        if (gTRKFramingState.msgBufID != -1) {
                            TRKReleaseBuffer(gTRKFramingState.msgBufID);
                            gTRKFramingState.msgBufID = -1;
                        }
                        gTRKFramingState.buffer = NULL;
                        gTRKFramingState.receiveState = DSRECV_Wait;
                        break;
                    }
                    if (CheckPacketLength(gTRKFramingState.buffer)) {
                        msgBufID = gTRKFramingState.msgBufID;
                        gTRKFramingState.msgBufID = -1;
                        gTRKFramingState.buffer = NULL;
                        gTRKFramingState.receiveState = DSRECV_Wait;
                        return msgBufID;
                    }
                    gTRKFramingState.receiveState = DSRECV_Wait;
                } else {
                    if (gTRKFramingState.isEscape) {
                        byte ^= 0x20;
                        gTRKFramingState.isEscape = FALSE;
                    } else if (byte == 0x7D) {
                        gTRKFramingState.isEscape = TRUE;
                        break;
                    }
                    result = TRKAppendBuffer1_ui8(gTRKFramingState.buffer, byte);
                    gTRKFramingState.fcsType += byte;
                }
                break;
            case DSRECV_FrameOverflow:
                if (byte == 0x7E) {
                    if (gTRKFramingState.msgBufID != -1) {
                        TRKReleaseBuffer(gTRKFramingState.msgBufID);
                        gTRKFramingState.msgBufID = -1;
                    }
                    gTRKFramingState.buffer = NULL;
                    gTRKFramingState.receiveState = DSRECV_Wait;
                }
                break;
        }
        uartErr = TRKReadUARTPoll((u8 *)&byte);
    }
    return -1;
}

/**
 * @note Address: 0x800F19D4
 * @note Size: 0x98
 * @note Match: 100% (fuzzy)
 */
void TRKGetInput(void)
{
    MessageBuffer* msgBuffer;
    int id;
    u8 command;

    id = TRKTestForPacket();
    if (id == -1)
        return;

    msgBuffer = TRKGetBuffer(id);
    TRKSetBufferPosition(msgBuffer, 0);
    TRKReadBuffer1_ui8(msgBuffer, &command);
    if (command < DSMSG_ReplyACK) {
        TRKProcessInput(id);
    } else {
        TRKReleaseBuffer(id);
    }
}

/**
 * @note Address: 0x800F1984
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 */
void TRKProcessInput(int bufferIdx)
{
    TRKEvent event;

    TRKConstructEvent(&event, NUBEVENT_Request);
    gTRKFramingState.msgBufID = -1;
    event.msgBufID            = bufferIdx;
    TRKPostEvent(&event);
}

/**
 * @note Address: 0x800F1960
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 */
DSError TRKInitializeSerialHandler(void)
{
    gTRKFramingState.msgBufID     = -1;
    gTRKFramingState.receiveState = DSRECV_Wait;
    gTRKFramingState.isEscape     = FALSE;

    return DS_NoError;
}

/**
 * @note Address: 0x800F1958
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 */
DSError TRKTerminateSerialHandler(void) { return DS_NoError; }
