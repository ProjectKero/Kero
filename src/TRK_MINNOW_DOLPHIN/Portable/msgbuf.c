/* Real ac-decomp/pikmin2 msgbuf.c file, fused from 3 address-contiguous
 * split files (msgbuf_3.c, msgbuf_2.c, this file's own former content)
 * into the canonical msgbuf.c name spanning the whole byte-contiguous
 * 0x800F0F2C-0x800F1958 range, matching ac-decomp's own real single-file
 * layout - per this project's standing "aggressively fuse SDK/OS code
 * back into its real peer-decomp file shape once its gaps are filled"
 * policy. Real Kero link order for this cluster differs from ac-decomp's
 * own source declaration order throughout (confirmed via exact size
 * match against every gap here) - functions below are kept in their own
 * real compiled address order, not ac-decomp's declaration order. */
#include <dolphin/types.h>
#include <string.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* TRKReadBuffer has a real standalone address elsewhere in this same
 * fused file (below), but confirmed via disasm/raw_bytes_match: at
 * TRKReadBuffer1_ui32/16/8's own call sites, retail's real compiled body
 * does NOT `bl` it - it calls TRK_memcpy and reads gTRKBigEndian
 * directly, the same "separate TU needs its own static copy for
 * -inline auto to fold away" pattern used throughout this project
 * (e.g. TRKTargetReadInstruction in targimpl_7.c/targimpl_9.c) - kept as
 * its own static copy even after fusion since ReadBufferLocal's 3 call
 * sites already fold it away and reproducing that exact inlined shape
 * (rather than a real `bl TRKReadBuffer`) is what makes those 3
 * functions byte-match. Named differently from the real TRKReadBuffer
 * to avoid an extern/static redeclaration clash with trk.h's own
 * prototype.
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
 * @note Match: 20.97% (fuzzy)
 *
 * Real ac-decomp/pikmin2 source - TRKReadBuffer_ui32,
 * TRKAppendBuffer_ui32's read-side counterpart. Confirmed via exact
 * 0xF0-byte size match plus 2 already-existing real callers
 * (targimpl_6.c/support.c, both referencing this address by its own
 * fn_800F0F2C placeholder name with a comment already suspecting this
 * identity). Calls this file's own TRKReadBuffer1_ui32 (below) - same-TU
 * visibility lets -inline auto fold it away here even though it also
 * has other, real cross-TU callers elsewhere that keep a genuine `bl`.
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
 * @note Match: 29.34% (fuzzy)
 *
 * Real ac-decomp/pikmin2 source, appended contiguous with
 * TRKReadBuffer_ui32 above. Confirmed via exact 0x98-byte size match
 * plus an already-existing real caller (support.c, referencing this
 * address by its own fn_800F101C placeholder name with a comment
 * already suspecting this identity). Calls this file's own
 * TRKReadBuffer1_ui8 (below), same same-TU inlining as
 * TRKReadBuffer_ui32 above.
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
 * @note Match: 98.88% (fuzzy)
 *
 * Real ac-decomp/pikmin2 source, appended contiguous with
 * TRKReadBuffer_ui8 above. Confirmed via exact 0xE8-byte size match plus
 * an already-existing real caller (targimpl_6.c, referencing this
 * address by its own fn_800F10B4 placeholder name with a comment
 * already suspecting this identity). Inlines this file's own
 * ReadBufferLocal (same cross-TU-inline pattern as
 * TRKReadBuffer1_ui32/16/8 below).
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
 * @note Match: 98.70% (fuzzy)
 *
 * Real Kero link order places these 3 in descending-size order
 * (ui32/ui16/ui8), the REVERSE of ac-decomp's own ascending declaration
 * order (ui8/ui16/ui32). NonMatching: 48/50 instructions match (2 real
 * diffs) - `length` arrives at ReadBufferLocal as a compile-time
 * constant (sizeof(*data)) at every one of this file's 3 call sites,
 * and MWCC's inliner constant-propagates it into a `cmplwi ..,4`
 * immediate compare; retail's real compiled body keeps a genuine
 * register-vs-register `cmplw` there instead. Tried reordering the
 * comparison operands and routing the constant through an intermediate
 * local - neither changed the fold. Same tie affects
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
 * @note Match: 98.59% (fuzzy)
 *
 * Appended, exactly contiguous with TRKReadBuffer1_ui32 above.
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
 * @note Match: 91.09% (fuzzy)
 *
 * Appended, exactly contiguous with TRKReadBuffer1_ui16 above.
 * ac-decomp's own copy of this function IS the trivial 1-line forward
 * (`return TRKReadBuffer(buffer, data, 1);`) - unlike ui16/ui32 above,
 * there is no big-endian swap step at all (a 1-byte swap is a genuine
 * no-op, confirmed via disasm: no gTRKBigEndian load anywhere in this
 * function's real compiled body). Kero's real size (0x80) is far larger
 * than ac-decomp's own un-inlined 0x24 because TRKReadBuffer gets fully
 * inlined here too (same local-copy pattern as ReadBufferLocal above,
 * reused directly).
 */
DSError TRKReadBuffer1_ui8(MessageBuffer *buffer, u8 *data) {
    return ReadBufferLocal(buffer, (void *) data, sizeof(*data));
}

/**
 * @note Address: 0x800F139C
 * @note Size: 0xA8
 * @note Match: 92.60% (fuzzy)
 *
 * TRKAppendBuffer_ui32, the count-taking loop wrapper (distinct from
 * the scalar TRKAppendBuffer1_ui32 below). Fully inlines its own
 * single-callsite TRKAppendBuffer1_ui32 (real address N/A there too),
 * confirmed via exact 0xA8-byte size match and disasm cross-check
 * (byte-swap-into-stack-scratch shape identical to
 * TRKAppendBuffer1_ui32's own real body, looped `count` times).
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
 * @note Match: 100% (fuzzy)
 *
 * TRKAppendBuffer_ui8, appended contiguous with TRKAppendBuffer_ui32
 * above. Confirmed via exact 0x68-byte size match against ac-decomp's
 * own TRKAppendBuffer_ui8. Fully inlines trk.h's own static inline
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

/**
 * @note Address: 0x800F14AC
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Appended, exactly contiguous with TRKAppendBuffer_ui8 above.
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
 * @note Match: 100% (fuzzy)
 *
 * Byte-swaps `data` into big-endian order when gTRKBigEndian is false,
 * then appends it as 4 bytes via TRKAppendBuffer.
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
 * @note Match: 100% (fuzzy)
 *
 * Byte-swaps `data` into big-endian order when gTRKBigEndian is false,
 * then appends it as 2 bytes via TRKAppendBuffer.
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
 * @note Match: 100% (fuzzy)
 *
 * Appended, exactly contiguous with TRKAppendBuffer1_ui16 above AND
 * with TRKAppendBuffer's own start below - kept here rather than a 3rd
 * file/prepended below since it's sandwiched between 2 already-claimed
 * clusters either way.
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

MessageBuffer gTRKMsgBufs[3];

/**
 * @note Address: 0x800F1678
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Appends `length` bytes from `data` into `msg`'s buffer at the current
 * position, truncating (and returning DS_MessageBufferOverflow) if it
 * would exceed the 0x880-byte buffer. `#pragma dont_inline on` matches
 * ac-decomp's own source, needed to keep this a real call now that its
 * callers share a TU with it.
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
