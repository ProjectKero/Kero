#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern BOOL gTRKBigEndian;

/**
 * @note Address: 0x800F14AC
 * @note Size: 0x88
 *
 * Landed against ac-decomp's real source (msgbuf.c) - prepended, exactly
 * contiguous with TRKAppendBuffer1_ui32 below (this file's own former
 * start).
 */
DSError TRKAppendBuffer1_ui64(MessageBuffer *buffer, u64 data) {
    const u8 *byteData;
    const u8 *bigEndianData;
    u8 swapBuffer[8];

    if (gTRKBigEndian) {
        bigEndianData = (const u8 *) &data;
    } else {
        byteData = (const u8 *) &data;
        bigEndianData = swapBuffer;

        swapBuffer[0] = byteData[7];
        swapBuffer[1] = byteData[6];
        swapBuffer[2] = byteData[5];
        swapBuffer[3] = byteData[4];
        swapBuffer[4] = byteData[3];
        swapBuffer[5] = byteData[2];
        swapBuffer[6] = byteData[1];
        swapBuffer[7] = byteData[0];
    }

    return TRKAppendBuffer(buffer, bigEndianData, 8);
}

/**
 * @note Address: 0x800F1534
 * @note Size: 0x64
 *
 * Landed 2026-09-04 against ac-decomp's real source (msgbuf.c) - true 100%
 * (raw_bytes_match confirmed). Real Kero link order puts this (and
 * TRKAppendBuffer1_ui16 below) BEFORE TRKAppendBuffer despite ac-decomp's
 * own file declaring TRKAppendBuffer first - own file since not
 * contiguous with msgbuf.c (an unclaimed ~0x8C-byte gap, likely
 * TRKReadBuffer by size, separates this from TRKAppendBuffer's own real
 * address).
 */
DSError TRKAppendBuffer1_ui32(MessageBuffer *buffer, u32 data) {
    const u8 *byteData;
    const u8 *bigEndianData;
    u8 swapBuffer[4];

    if (gTRKBigEndian) {
        bigEndianData = (const u8 *) &data;
    } else {
        byteData = (const u8 *) &data;
        bigEndianData = swapBuffer;

        swapBuffer[0] = byteData[3];
        swapBuffer[1] = byteData[2];
        swapBuffer[2] = byteData[1];
        swapBuffer[3] = byteData[0];
    }

    return TRKAppendBuffer(buffer, bigEndianData, 4);
}

/**
 * @note Address: 0x800F1598
 * @note Size: 0x54
 *
 * True 100% (raw_bytes_match confirmed), appended (exactly contiguous
 * with TRKAppendBuffer1_ui32 above).
 */
DSError TRKAppendBuffer1_ui16(MessageBuffer *buffer, u16 data) {
    const u8 *byteData;
    const u8 *bigEndianData;
    u8 swapBuffer[2];

    if (gTRKBigEndian) {
        bigEndianData = (const u8 *) &data;
    } else {
        byteData = (const u8 *) &data;
        bigEndianData = swapBuffer;

        swapBuffer[0] = byteData[1];
        swapBuffer[1] = byteData[0];
    }

    return TRKAppendBuffer(buffer, bigEndianData, 2);
}

/**
 * @note Address: 0x800F15EC
 * @note Size: 0x8C
 *
 * Landed against ac-decomp's real source (msgbuf.c) - appended, exactly
 * contiguous with TRKAppendBuffer1_ui16 above AND with msgbuf.c's own
 * start (TRKAppendBuffer) on the right - kept here rather than a 3rd
 * file/prepended into msgbuf.c since it's sandwiched between 2 already-
 * claimed files either way.
 */
DSError TRKReadBuffer(MessageBuffer *msg, void *data, u32 length) {
    DSError error = DS_NoError;
    u32 bytesLeft;

    if (length == 0) {
        return DS_NoError;
    }

    bytesLeft = msg->length - msg->position;

    if (length > bytesLeft) {
        error = DS_MessageBufferReadError;
        length = bytesLeft;
    }

    TRK_memcpy(data, msg->data + msg->position, length);
    msg->position += length;
    return error;
}
