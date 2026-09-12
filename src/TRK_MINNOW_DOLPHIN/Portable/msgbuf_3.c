#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern BOOL gTRKBigEndian;

/* TRKReadBuffer has a real standalone address elsewhere (msgbuf_2.c), but
 * confirmed via disasm/raw_bytes_match: within THIS translation unit,
 * retail's real compiled TRKReadBuffer1_ui32/16/8 do NOT `bl` it - they
 * call TRK_memcpy and read gTRKBigEndian directly, the same "separate TU
 * needs its own static copy for -inline auto to fold away" pattern used
 * throughout this project (e.g. TRKTargetReadInstruction in
 * targimpl_7.c/targimpl_9.c). Named differently from the real
 * TRKReadBuffer to avoid an extern/static redeclaration clash with
 * trk.h's own prototype.
 */
static DSError ReadBufferLocal(MessageBuffer *msg, void *data, u32 length) {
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

/**
 * @note Address: 0x800F0F2C
 * @note Size: 0xF0
 *
 * Fills the previously-unclaimed gap right after msg.c's own end
 * (extending this file's own range backward - this is genuinely
 * TRKReadBuffer_ui32, TRKAppendBuffer_ui32's read-side counterpart).
 * Real ac-decomp/pikmin2 source, confirmed via exact 0xF0-byte size
 * match plus 2 already-existing real callers (targimpl_6.c/support.c,
 * both referencing this address by its own fn_800F0F2C placeholder name
 * with a comment already suspecting this identity). Calls this file's
 * own TRKReadBuffer1_ui32 (below) - same-TU visibility lets -inline
 * auto fold it away here even though it also has other, real cross-TU
 * callers elsewhere that keep a genuine `bl`.
 */
DSError TRKReadBuffer_ui32(MessageBuffer *msg, u32 *data, u32 count) {
    DSError err;
    s32 i;

    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        err = TRKReadBuffer1_ui32(msg, &data[i]);
    }

    return err;
}

/**
 * @note Address: 0x800F101C
 * @note Size: 0x98
 *
 * Fills the previously-unclaimed gap right after msg.c's own end,
 * appended contiguous with TRKReadBuffer_ui32 above. Real ac-decomp/
 * pikmin2 source, confirmed via exact 0x98-byte size match plus an
 * already-existing real caller (support.c, referencing this address by
 * its own fn_800F101C placeholder name with a comment already
 * suspecting this identity). Calls this file's own TRKReadBuffer1_ui8
 * (below), same same-TU inlining as TRKReadBuffer_ui32 above.
 */
DSError TRKReadBuffer_ui8(MessageBuffer *msg, u8 *data, u32 count) {
    DSError err;
    s32 i;

    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        err = TRKReadBuffer1_ui8(msg, &data[i]);
    }

    return err;
}

/**
 * @note Address: 0x800F10B4
 * @note Size: 0xE8
 *
 * Fills the previously-unclaimed gap right after msg.c's own end,
 * appended contiguous with TRKReadBuffer_ui8 above. Real ac-decomp/
 * pikmin2 source, confirmed via exact 0xE8-byte size match plus an
 * already-existing real caller (targimpl_6.c, referencing this address
 * by its own fn_800F10B4 placeholder name with a comment already
 * suspecting this identity). Inlines this file's own ReadBufferLocal
 * (same cross-TU-inline pattern as TRKReadBuffer1_ui32/16/8 below).
 */
DSError TRKReadBuffer1_ui64(MessageBuffer *msg, u64 *data) {
    DSError err;
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[8];

    if (gTRKBigEndian) {
        bigEndianData = (u8 *) data;
    } else {
        bigEndianData = swapBuffer;
    }

    err = ReadBufferLocal(msg, (void *) bigEndianData, sizeof(*data));

    if (!gTRKBigEndian && err == DS_NoError) {
        byteData = (u8 *) data;

        byteData[0] = bigEndianData[7];
        byteData[1] = bigEndianData[6];
        byteData[2] = bigEndianData[5];
        byteData[3] = bigEndianData[4];
        byteData[4] = bigEndianData[3];
        byteData[5] = bigEndianData[2];
        byteData[6] = bigEndianData[1];
        byteData[7] = bigEndianData[0];
    }

    return err;
}

/**
 * @note Address: 0x800F119C
 * @note Size: 0xC8
 *
 * Landed against ac-decomp's real source (msgbuf.c) - own file (not
 * contiguous with any already-claimed neighbor on either side - a real
 * unclaimed gap remains before it, and another ~0x110-byte gap after
 * TRKReadBuffer1_ui8 below before TRKAppendBuffer1_ui64). Real Kero link
 * order places these 3 in descending-size order (ui32/ui16/ui8), the
 * REVERSE of ac-decomp's own ascending declaration order (ui8/ui16/ui32)
 * - same "real link order differs from ac-decomp's own file order"
 * pattern already documented at msgbuf_2.c. NonMatching: 48/50
 * instructions match (2 real diffs) - `length` arrives at ReadBufferLocal
 * as a compile-time constant (sizeof(*data)) at every one of this file's
 * 3 call sites, and MWCC's inliner constant-propagates it into a
 * `cmplwi ..,4` immediate compare; retail's real compiled body keeps a
 * genuine register-vs-register `cmplw` there instead. Tried reordering
 * the comparison operands and routing the constant through an
 * intermediate local - neither changed the fold. Same tie affects
 * TRKReadBuffer1_ui16/TRKReadBuffer1_ui8 below (49/51, 27/33
 * respectively) - not chased further, low-priority cluster.
 */
DSError TRKReadBuffer1_ui32(MessageBuffer *buffer, u32 *data) {
    DSError err;
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[4];

    if (gTRKBigEndian) {
        bigEndianData = (u8 *) data;
    } else {
        bigEndianData = swapBuffer;
    }

    err = ReadBufferLocal(buffer, (void *) bigEndianData, sizeof(*data));

    if (!gTRKBigEndian && err == DS_NoError) {
        byteData = (u8 *) data;

        byteData[0] = bigEndianData[3];
        byteData[1] = bigEndianData[2];
        byteData[2] = bigEndianData[1];
        byteData[3] = bigEndianData[0];
    }

    return err;
}

/**
 * @note Address: 0x800F1264
 * @note Size: 0xB8
 *
 * Landed against ac-decomp's real source (msgbuf.c) - appended, exactly
 * contiguous with TRKReadBuffer1_ui32 above.
 */
DSError TRKReadBuffer1_ui16(MessageBuffer *buffer, u16 *data) {
    DSError err;
    u8 *bigEndianData;
    u8 *byteData;
    u8 swapBuffer[2];

    if (gTRKBigEndian) {
        bigEndianData = (u8 *) data;
    } else {
        bigEndianData = swapBuffer;
    }

    err = ReadBufferLocal(buffer, (void *) bigEndianData, sizeof(*data));

    if (!gTRKBigEndian && err == DS_NoError) {
        byteData = (u8 *) data;

        byteData[0] = bigEndianData[1];
        byteData[1] = bigEndianData[0];
    }

    return err;
}

/**
 * @note Address: 0x800F131C
 * @note Size: 0x80
 *
 * Landed against ac-decomp's real source (msgbuf.c) - appended, exactly
 * contiguous with TRKReadBuffer1_ui16 above. ac-decomp's own copy of this
 * function IS the trivial 1-line forward (`return TRKReadBuffer(buffer,
 * data, 1);`) - unlike ui16/ui32 above, there is no big-endian swap step
 * at all (a 1-byte swap is a genuine no-op, confirmed via disasm: no
 * gTRKBigEndian load anywhere in this function's real compiled body).
 * Kero's real size (0x80) is far larger than ac-decomp's own un-inlined
 * 0x24 because TRKReadBuffer gets fully inlined here too (same local-copy
 * pattern as ReadBufferLocal above, reused directly).
 */
DSError TRKReadBuffer1_ui8(MessageBuffer *buffer, u8 *data) {
    return ReadBufferLocal(buffer, (void *) data, sizeof(*data));
}

/**
 * @note Address: 0x800F139C
 * @note Size: 0xA8
 *
 * Fills the previously-unclaimed gap right after this file's own
 * original end. Real Dolphin/TRK source (ac-decomp's msgbuf.c) -
 * TRKAppendBuffer_ui32, the count-taking loop wrapper (distinct from
 * the scalar TRKAppendBuffer1_ui32 already landed separately in
 * msgbuf_2.c). Fully inlines its own single-callsite
 * TRKAppendBuffer1_ui32 (real address N/A there too), confirmed via
 * exact 0xA8-byte size match and disasm cross-check (byte-swap-into-
 * stack-scratch shape identical to TRKAppendBuffer1_ui32's own real
 * body, looped `count` times).
 */
DSError TRKAppendBuffer_ui32(MessageBuffer *buffer, const u32 *data, int count) {
    DSError err;
    int i;

    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        u8 *bigEndianData;
        u8 *byteData;
        u8 swapBuffer[sizeof(*data)];

        if (gTRKBigEndian) {
            bigEndianData = (u8 *) &data[i];
        } else {
            byteData = (u8 *) &data[i];
            bigEndianData = swapBuffer;

            bigEndianData[0] = byteData[3];
            bigEndianData[1] = byteData[2];
            bigEndianData[2] = byteData[1];
            bigEndianData[3] = byteData[0];
        }

        err = TRKAppendBuffer(buffer, (const void *) bigEndianData, sizeof(*data));
    }

    return err;
}

/**
 * @note Address: 0x800F1444
 * @note Size: 0x68
 *
 * Fills the previously-unclaimed gap right after this file's own
 * original end, appended contiguous with TRKAppendBuffer_ui32 above.
 * Real Dolphin/TRK source (ac-decomp's msgbuf.c) - TRKAppendBuffer_ui8,
 * confirmed via exact 0x68-byte size match against ac-decomp's own
 * TRKAppendBuffer_ui8. Fully inlines trk.h's own static inline
 * TRKAppendBuffer1_ui8 at its single call site (same pattern trk.h's
 * own comment documents for this project).
 */
DSError TRKAppendBuffer_ui8(MessageBuffer *buffer, const u8 *data, int count) {
    DSError err;
    int i;

    for (i = 0, err = DS_NoError; err == DS_NoError && i < count; i++) {
        err = TRKAppendBuffer1_ui8(buffer, data[i]);
    }

    return err;
}
