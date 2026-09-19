#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/nubevent.h>

/* Retail puts gTRKInputPendingPtr at .bss+0 and gTRKFramingState at +4.
 * MWCC emits variables referenced in this unit first (by first use), so
 * since only gTRKFramingState is referenced here it lands first. Every
 * function is IDENTICAL, but that swap keeps the unit NonMatching. */
static TRKFramingState gTRKFramingState;
void *gTRKInputPendingPtr;

/**
 * @note Address: 0x800F1958
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 */
DSError TRKTerminateSerialHandler(void) {
    return DS_NoError;
}

/**
 * @note Address: 0x800F1960
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 */
DSError TRKInitializeSerialHandler(void) {
    gTRKFramingState.msgBufID = -1;
    gTRKFramingState.receiveState = DSRECV_Wait;
    gTRKFramingState.isEscape = FALSE;
    return DS_NoError;
}

/**
 * @note Address: 0x800F1984
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 */
void TRKProcessInput(int bufferIdx) {
    TRKEvent event;

    TRKConstructEvent(&event, NUBEVENT_Request);
    event.msgBufID = bufferIdx;
    gTRKFramingState.msgBufID = -1;
    TRKPostEvent(&event);
}

/**
 * @note Address: 0x800F19D4
 * @note Size: 0x98
 * @note Match: 100% (fuzzy)
 */
void TRKGetInput(void) {
    TRKEvent event;
    MessageBuffer *msg;
    int id;
    u8 byte;

    id = TRKTestForPacket();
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

/* real ac-decomp source (serpoll.c) declares this as a separate `static
 * inline` helper (serpoll_inline_00) that gets folded into its sole
 * caller below - confirmed via disasm (no separate call, the
 * position/length-vs-2 check is inline in TRKTestForPacket's own body). Its
 * real name is unconfirmed (ac-decomp itself doesn't name it), kept as
 * a static helper matching the real behavior. */
static BOOL serpoll_CheckMinLength(MessageBuffer *buffer) {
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

/* real ac-decomp source (trk.h's own `static inline` USEFUL STATICS
 * section) - confirmed via disasm to be fully folded into its sole
 * caller below (direct buffer->data[position++] store, no call). */
static DSError serpoll_AppendBuffer1_ui8(MessageBuffer *buffer, u8 data) {
    if (buffer->position >= TRKMSGBUF_SIZE) {
        return DS_MessageBufferOverflow;
    }
    buffer->data[buffer->position++] = data;
    buffer->length++;
    return DS_NoError;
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
                if (serpoll_CheckMinLength(gTRKFramingState.buffer)) {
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
                result = serpoll_AppendBuffer1_ui8(gTRKFramingState.buffer, byte);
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
