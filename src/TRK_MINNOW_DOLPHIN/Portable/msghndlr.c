#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/DispatchCommands.h>
#include "TRK_MINNOW_DOLPHIN/Portable/fn_800053E0.h"

/*
 * The 16 real dispatch-table handlers (dispatch.c's own lbl_8025A448) plus
 * the 2 real "not in the standard DSMSG_ enum but genuinely wired into
 * this build's own table" handlers (TRKDoCPUType at command 6,
 * TRKDoFlushCache at command 0x16), plus the real standalone
 * TRKStandardACK - all landed together in one file since their real
 * addresses (0x800F1E4C-0x800F4690) are perfectly contiguous, matching
 * BOTH reference decomps' own single "msghndlr.c" translation unit
 * exactly. ac-decomp's build (GAFE01_00) is the primary reference here:
 * every one of these 17 functions' real Kero size matches ac-decomp's own
 * compiled size BYTE FOR BYTE (e.g. TRKDoStep 0x530, TRKDoWriteMemory
 * 0x420, TRKDoReadRegisters 0x3CC, TRKDoConnect 0xBC, TRKStandardACK
 * 0xB8 - all 17, no exceptions), and the address ORDER within this file
 * is the exact reverse of ac-decomp's own source declaration order
 * (SetOption/Stop/Step/Continue/FlushCache/WriteRegisters/ReadRegisters/
 * WriteMemory/ReadMemory/CPUType/SupportMask/Versions/Reset/Disconnect/
 * Connect/Unsupported) - overwhelming evidence Kero links the literal
 * same real MetroTRK msghndlr.c source ac-decomp does, just compiled
 * with the functions laid out bottom-to-top relative to that source
 * (same real-address-vs-source-order relationship already documented for
 * other shared-SDK clusters in this project, e.g. msgbuf.c's own file
 * comment). pikmin2's own msghndlr.c is a materially SMALLER/older
 * MetroTRK build (different sizes throughout) - kept only as a
 * secondary cross-check for intent, not as the primary port source.
 *
 * TRKMessageIntoReply/TRKSendACK: real SDK functions, verbatim (matches
 * ac-decomp's own trk.h/msghndlr.c exactly), but BOTH fully inlined at
 * every real call site in this file - confirmed via disasm, there is no
 * standalone symbol for either anywhere in retail (unlike TRKStandardACK,
 * which keeps a real compiled body - see its own comment below). Kept as
 * `static` here (a small, confirmed-via-disasm divergence from
 * ac-decomp's own non-static declarations) since that's the only source
 * shape consistent with them never being emitted as standalone symbols.
 */
static void TRKMessageIntoReply(MessageBuffer *msg, MessageCommandID commandID, DSReplyError replyError) {
    TRKResetBuffer(msg, TRUE);
    TRKAppendBuffer1_ui8(msg, commandID);
    TRKAppendBuffer1_ui8(msg, replyError);
}

static DSError TRKSendACK(MessageBuffer *msg) {
    DSError err;
    int tries;

    tries = 3;
    do {
        err = TRKMessageSend(msg);
        tries--;
    } while (err != DS_NoError && tries > 0);

    return err;
}

/**
 * @note Address: 0x800F45D8
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Formats a standard command/reply-error ACK into `msg` via
 * TRKMessageIntoReply, then sends it (with up to 3 retries) via
 * TRKSendACK. The only one of this file's 3 ACK-related static helpers
 * that keeps a real standalone compiled body in retail rather than being
 * fully inlined.
 */
DSError TRKStandardACK(MessageBuffer *msg, MessageCommandID commandID, DSReplyError replyError) {
    TRKMessageIntoReply(msg, commandID, replyError);
    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F1E4C
 * @note Size: 0x1A4
 * @note Match: 100% (fuzzy)
 *
 * TRKDoSetOption (command 0x17/DSMSG_SetOption, matches ac-decomp's real
 * TRKDoSetOption exactly, same size). Real logic: reads 3 raw bytes
 * (command/enable-flag/newValue); on any read error, manually pushes back
 * a 0x80/0x01 reply pair and sends it (matching ac-decomp's own literal
 * fallback path, not the usual TRKMessageIntoReply/append-0/append-error
 * shape); on success, if the enable-flag byte is exactly 1, calls
 * SetUseSerialIO(newValue); either way finishes with a standard
 * ReplyACK/NoError ACK.
 */
DSError TRKDoSetOption(MessageBuffer *msg) {
    DSError error;
    u8 spA = 0, sp9 = 0, sp8 = 0;

    TRKSetBufferPosition(msg, 0);
    error = TRKReadBuffer1_ui8(msg, &spA);
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &sp9);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &sp8);
    }

    if (error != DS_NoError) {
        TRKResetBuffer(msg, TRUE);
        TRKAppendBuffer1_ui8(msg, DSMSG_ReplyACK);
        TRKAppendBuffer1_ui8(msg, 1);
        TRKSendACK(msg);
    } else if (sp9 == 1) {
        SetUseSerialIO(sp8);
    }

    TRKResetBuffer(msg, TRUE);
    TRKAppendBuffer1_ui8(msg, DSMSG_ReplyACK);
    TRKAppendBuffer1_ui8(msg, DSREPLY_NoError);
    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F1FF0
 * @note Size: 0x100
 * @note Match: 100% (fuzzy)
 *
 * TRKDoStop (command 0x1A/DSMSG_Stop, matches ac-decomp's real TRKDoStop
 * exactly, same size). Maps TRKTargetStop()'s DSError result to a
 * DSReplyError and sends a standard ACK with it.
 */
DSError TRKDoStop(MessageBuffer *msg) {
    DSReplyError replyError;

    switch (TRKTargetStop()) {
    case DS_NoError:
        replyError = DSREPLY_NoError;
        break;
    case DS_InvalidProcessID:
        replyError = DSREPLY_InvalidProcessID;
        break;
    case DS_InvalidThreadID:
        replyError = DSREPLY_InvalidThreadID;
        break;
    case DS_OSError:
        replyError = DSREPLY_OSError;
        break;
    default:
        replyError = DSREPLY_Error;
        break;
    }

    return TRKStandardACK(msg, DSMSG_ReplyACK, replyError);
}

/**
 * @note Address: 0x800F20F0
 * @note Size: 0x530
 * @note Match: 100% (fuzzy)
 *
 * TRKDoStep (command 0x19/DSMSG_Step, matches ac-decomp's real TRKDoStep
 * exactly, same size). Real logic: PacketSizeError if length<3; reads
 * command+options, then either a single-step count (DSSTEP_IntoCount/
 * OverCount) or a step-out-of-range pair (DSSTEP_IntoRange/OverRange,
 * PacketSizeError if length!=10, validated against TRKTargetGetPC());
 * NotStopped if the target isn't halted; otherwise ACKs NoError and
 * performs the real step via TRKTargetSingleStep/TRKTargetStepOutOfRange.
 */
DSError TRKDoStep(MessageBuffer *msg) {
    DSError error;
    u8 msg_command;
    u8 msg_options;
    u8 msg_count;
    u32 msg_rangeStart;
    u32 msg_rangeEnd;
    u32 pc;

    if (msg->length < 3) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKSetBufferPosition(msg, 0);
    error = TRKReadBuffer1_ui8(msg, &msg_command);
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &msg_options);
    }

    switch (msg_options) {
    case DSSTEP_IntoCount:
    case DSSTEP_OverCount:
        if (error == DS_NoError) {
            error = TRKReadBuffer1_ui8(msg, &msg_count);
        }
        if (msg_count < 1) {
            return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_ParameterError);
        }
        break;
    case DSSTEP_IntoRange:
    case DSSTEP_OverRange:
        if (msg->length != 10) {
            return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
        }
        if (error == DS_NoError) {
            error = TRKReadBuffer1_ui32(msg, &msg_rangeStart);
        }
        if (error == DS_NoError) {
            error = TRKReadBuffer1_ui32(msg, &msg_rangeEnd);
        }
        pc = TRKTargetGetPC();
        if (pc < msg_rangeStart || pc > msg_rangeEnd) {
            return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_ParameterError);
        }
        break;
    default:
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_UnsupportedOptionError);
    }

    if (!TRKTargetStopped()) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_NotStopped);
    }

    error = TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    if (error == DS_NoError) {
        switch (msg_options) {
        case DSSTEP_IntoCount:
        case DSSTEP_OverCount:
            error = TRKTargetSingleStep(msg_count, (BOOL)(msg_options == DSSTEP_OverCount));
            break;
        case DSSTEP_IntoRange:
        case DSSTEP_OverRange:
            error = TRKTargetStepOutOfRange(msg_rangeStart, msg_rangeEnd, (BOOL)(msg_options == DSSTEP_OverRange));
            break;
        }
    }

    return error;
}

/**
 * @note Address: 0x800F2620
 * @note Size: 0x154
 * @note Match: 100% (fuzzy)
 *
 * TRKDoContinue (command 0x18/DSMSG_Continue, matches ac-decomp's real
 * TRKDoContinue exactly, same size). NotStopped ACK if the target isn't
 * halted; otherwise ACKs NoError and, if the ACK itself sent cleanly,
 * calls TRKTargetContinue().
 */
DSError TRKDoContinue(MessageBuffer *msg) {
    DSError error;

    if (!TRKTargetStopped()) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_NotStopped);
    }

    error = TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    if (error == DS_NoError) {
        error = TRKTargetContinue();
    }

    return error;
}

/**
 * @note Address: 0x800F2774
 * @note Size: 0x2F8
 * @note Match: 100% (fuzzy)
 *
 * TRKDoFlushCache (real command 0x16 in this build's own dispatch table -
 * NOT in the standard DSMSG_ enum in either reference decomp, both of
 * which compile this as real, unused/unwired dead code; Kero's own table
 * genuinely wires it in here). Matches ac-decomp's real TRKDoFlushCache
 * exactly, same size. PacketSizeError if length!=0xA; InvalidMemoryRange
 * if start>end; otherwise flushes via TRKTargetFlushCache and ACKs.
 */
DSError TRKDoFlushCache(MessageBuffer *msg) {
    DSError error;
    DSReplyError replyErr;
    u32 msg_start;
    u32 msg_end;
    u8 msg_command;
    u8 msg_options;

    if (msg->length != 0xA) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKSetBufferPosition(msg, 0);
    error = TRKReadBuffer1_ui8(msg, &msg_command);
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &msg_options);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui32(msg, &msg_start);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui32(msg, &msg_end);
    }

    if (msg_start > msg_end) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_InvalidMemoryRange);
    }

    if (error == DS_NoError) {
        error = TRKTargetFlushCache(msg_options, (void *)msg_start, (void *)msg_end);
    }

    if (error == DS_NoError) {
        TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    }

    if (error != DS_NoError) {
        switch (error) {
        case DS_UnsupportedError:
            replyErr = DSREPLY_UnsupportedOptionError;
            break;
        default:
            replyErr = DSREPLY_CWDSError;
            break;
        }
        return TRKStandardACK(msg, DSMSG_ReplyACK, replyErr);
    }

    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F2A6C
 * @note Size: 0x3C8
 * @note Match: 100% (fuzzy)
 *
 * TRKDoWriteRegisters (command 0x13/DSMSG_WriteRegisters, matches
 * ac-decomp's real TRKDoWriteRegisters exactly, same size).
 * PacketSizeError if length<=6; InvalidRegisterRange if
 * firstRegister>lastRegister; dispatches on the raw options byte
 * (DSREG_Default/FP/Extended1/Extended2) to the matching
 * TRKTargetAccess* writer, then ACKs.
 */
DSError TRKDoWriteRegisters(MessageBuffer *msg) {
    DSError error;
    DSReplyError replyError;
    u32 registerDataLength;
    u8 msg_command;
    u8 msg_options;
    u16 msg_firstRegister;
    u16 msg_lastRegister;

    if (msg->length <= 6) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKSetBufferPosition(msg, 0);
    error = TRKReadBuffer1_ui8(msg, &msg_command);
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &msg_options);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui16(msg, &msg_firstRegister);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui16(msg, &msg_lastRegister);
    }

    if (msg_firstRegister > msg_lastRegister) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_InvalidRegisterRange);
    }

    switch (msg_options) {
    case DSREG_Default:
        error = TRKTargetAccessDefault(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, FALSE);
        break;
    case DSREG_FP:
        error = TRKTargetAccessFP(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, FALSE);
        break;
    case DSREG_Extended1:
        error = TRKTargetAccessExtended1(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, FALSE);
        break;
    case DSREG_Extended2:
        error = TRKTargetAccessExtended2(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, FALSE);
        break;
    default:
        error = DS_UnsupportedError;
        break;
    }

    if (error == DS_NoError) {
        TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    }

    if (error != DS_NoError) {
        switch (error) {
        case DS_UnsupportedError:
            replyError = DSREPLY_UnsupportedOptionError;
            break;
        case DS_InvalidRegister:
            replyError = DSREPLY_InvalidRegisterRange;
            break;
        case DS_MessageBufferReadError:
            replyError = DSREPLY_PacketSizeError;
            break;
        case DS_CWDSException:
            replyError = DSREPLY_CWDSException;
            break;
        case DS_InvalidProcessID:
            replyError = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = DSREPLY_InvalidThreadID;
            break;
        case DS_OSError:
            replyError = DSREPLY_OSError;
            break;
        default:
            replyError = DSREPLY_CWDSError;
            break;
        }
        return TRKStandardACK(msg, DSMSG_ReplyACK, replyError);
    }

    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F2E34
 * @note Size: 0x3CC
 * @note Match: 100% (fuzzy)
 *
 * TRKDoReadRegisters (command 0x12/DSMSG_ReadRegisters, matches
 * ac-decomp's real TRKDoReadRegisters exactly, same size).
 * PacketSizeError if length!=6; InvalidRegisterRange if
 * firstRegister>lastRegister; dispatches on options&7
 * (DSREG_Default/FP/Extended1/Extended2) to the matching
 * TRKTargetAccess* reader, then ACKs.
 */
DSError TRKDoReadRegisters(MessageBuffer *msg) {
    DSError error;
    DSReplyError replyError;
    DSMessageRegisterOptions options;
    u32 registerDataLength;
    u8 msg_command;
    u8 msg_options;
    u16 msg_firstRegister;
    u16 msg_lastRegister;

    if (msg->length != 6) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKSetBufferPosition(msg, 0);
    error = TRKReadBuffer1_ui8(msg, &msg_command);
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &msg_options);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui16(msg, &msg_firstRegister);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui16(msg, &msg_lastRegister);
    }

    if (msg_firstRegister > msg_lastRegister) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_InvalidRegisterRange);
    }

    if (error == DS_NoError) {
        TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    }

    options = (DSMessageRegisterOptions)(msg_options & 7);
    switch (options) {
    case DSREG_Default:
        error = TRKTargetAccessDefault(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, TRUE);
        break;
    case DSREG_FP:
        error = TRKTargetAccessFP(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, TRUE);
        break;
    case DSREG_Extended1:
        error = TRKTargetAccessExtended1(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, TRUE);
        break;
    case DSREG_Extended2:
        error = TRKTargetAccessExtended2(msg_firstRegister, msg_lastRegister, msg, &registerDataLength, TRUE);
        break;
    default:
        error = DS_UnsupportedError;
        break;
    }

    if (error != DS_NoError) {
        switch (error) {
        case DS_UnsupportedError:
            replyError = DSREPLY_UnsupportedOptionError;
            break;
        case DS_InvalidRegister:
            replyError = DSREPLY_InvalidRegisterRange;
            break;
        case DS_CWDSException:
            replyError = DSREPLY_CWDSException;
            break;
        case DS_InvalidProcessID:
            replyError = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyError = DSREPLY_InvalidThreadID;
            break;
        case DS_OSError:
            replyError = DSREPLY_OSError;
            break;
        default:
            replyError = DSREPLY_CWDSError;
            break;
        }
        return TRKStandardACK(msg, DSMSG_ReplyACK, replyError);
    }

    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F3200
 * @note Size: 0x420
 * @note Match: 100.00% (fuzzy)
 *
 * TRKDoWriteMemory (command 0x11/DSMSG_WriteMemory, matches ac-decomp's
 * real TRKDoWriteMemory exactly, same size). PacketSizeError if
 * length<=8; UnsupportedOptionError if the Extended option bit is set;
 * ParameterError if length!=msg_length+8 or msg_length>0x800; otherwise
 * reads msg_length raw bytes and writes them via TRKTargetAccessMemory.
 */
DSError TRKDoWriteMemory(MessageBuffer *msg) {
    DSError error;
    DSReplyError replyErr;
    u8 tmpBuffer[0x800];
    u32 msg_start;
    u32 length;
    u16 msg_length;
    u8 msg_command;
    u8 msg_options;

    if (msg->length <= 8) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKSetBufferPosition(msg, 0);
    error = TRKReadBuffer1_ui8(msg, &msg_command);
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &msg_options);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui16(msg, &msg_length);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui32(msg, &msg_start);
    }

    if (msg_options & DSMSGMEMORY_Extended) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_UnsupportedOptionError);
    }

    if (msg->length != (u32)msg_length + 8 || msg_length > 0x800) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_ParameterError);
    }

    if (error == DS_NoError) {
        length = msg_length;
        error = TRKReadBuffer(msg, tmpBuffer, length);
        if (error == DS_NoError) {
            error = TRKTargetAccessMemory(tmpBuffer, msg_start, &length,
                                           (msg_options & DSMSGMEMORY_Userview) ? MEMACCESS_UserMemory : MEMACCESS_DebuggerMemory,
                                           FALSE);
        }
        msg_length = (u16)length;
    }

    if (error == DS_NoError) {
        TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui16(msg, msg_length);
    }

    if (error != DS_NoError) {
        switch (error) {
        case DS_CWDSException:
            replyErr = DSREPLY_CWDSException;
            break;
        case DS_InvalidMemory:
            replyErr = DSREPLY_InvalidMemoryRange;
            break;
        case DS_InvalidProcessID:
            replyErr = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyErr = DSREPLY_InvalidThreadID;
            break;
        case DS_OSError:
            replyErr = DSREPLY_OSError;
            break;
        default:
            replyErr = DSREPLY_CWDSError;
            break;
        }
        return TRKStandardACK(msg, DSMSG_ReplyACK, replyErr);
    }

    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F3620
 * @note Size: 0x410
 * @note Match: 100.00% (fuzzy)
 *
 * TRKDoReadMemory (command 0x10/DSMSG_ReadMemory, matches ac-decomp's
 * real TRKDoReadMemory exactly, same size). PacketSizeError if length!=8;
 * UnsupportedOptionError if the Extended option bit is set;
 * ParameterError if msg_length>0x800; otherwise reads msg_length bytes
 * via TRKTargetAccessMemory and appends them to the reply.
 */
DSError TRKDoReadMemory(MessageBuffer *msg) {
    DSError error;
    DSReplyError replyErr;
    u8 tmpBuffer[0x800];
    u32 msg_start;
    u32 length;
    u16 msg_length;
    u8 msg_command;
    u8 msg_options;

    if (msg->length != 8) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKSetBufferPosition(msg, 0);
    error = TRKReadBuffer1_ui8(msg, &msg_command);
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui8(msg, &msg_options);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui16(msg, &msg_length);
    }
    if (error == DS_NoError) {
        error = TRKReadBuffer1_ui32(msg, &msg_start);
    }

    if (msg_options & DSMSGMEMORY_Extended) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_UnsupportedOptionError);
    }

    if (msg_length > 0x800) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_ParameterError);
    }

    TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);

    if (error == DS_NoError) {
        length = msg_length;
        error = TRKTargetAccessMemory(tmpBuffer, msg_start, &length,
                                       (msg_options & DSMSGMEMORY_Userview) ? MEMACCESS_UserMemory : MEMACCESS_DebuggerMemory,
                                       TRUE);
        msg_length = (u16)length;
        if (error == DS_NoError) {
            error = TRKAppendBuffer1_ui16(msg, msg_length);
        }
        if (error == DS_NoError) {
            error = TRKAppendBuffer(msg, tmpBuffer, length);
        }
    }

    if (error != DS_NoError) {
        switch (error) {
        case DS_CWDSException:
            replyErr = DSREPLY_CWDSException;
            break;
        case DS_InvalidMemory:
            replyErr = DSREPLY_InvalidMemoryRange;
            break;
        case DS_InvalidProcessID:
            replyErr = DSREPLY_InvalidProcessID;
            break;
        case DS_InvalidThreadID:
            replyErr = DSREPLY_InvalidThreadID;
            break;
        case DS_OSError:
            replyErr = DSREPLY_OSError;
            break;
        default:
            replyErr = DSREPLY_CWDSError;
            break;
        }
        return TRKStandardACK(msg, DSMSG_ReplyACK, replyErr);
    }

    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F3A30
 * @note Size: 0x398
 * @note Match: 100% (fuzzy)
 *
 * TRKDoCPUType (real command 6 in this build's own dispatch table - NOT
 * in the standard DSMSG_ enum in either reference decomp, both of which
 * compile this as real, unused/unwired dead code; Kero's own table
 * genuinely wires it in here, at the slot pikmin2/ac-decomp would use for
 * DSMSG_Override=7 minus one). Matches ac-decomp's real TRKDoCPUType
 * exactly, same size. PacketSizeError if length!=1; otherwise fills and
 * appends a DSCPUType via TRKTargetCPUType.
 */
DSError TRKDoCPUType(MessageBuffer *msg) {
    DSError error;
    DSCPUType cputype;

    if (msg->length != 1) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    error = TRKTargetCPUType(&cputype);

    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, cputype.cpuMajor);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, cputype.cpuMinor);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, cputype.bigEndian);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, cputype.defaultTypeSize);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, cputype.fpTypeSize);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, cputype.extended1TypeSize);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, cputype.extended2TypeSize);
    }

    if (error != DS_NoError) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_CWDSError);
    }

    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F3DC8
 * @note Size: 0x230
 * @note Match: 100% (fuzzy)
 *
 * TRKDoSupportMask (command 5/DSMSG_SupportMask, matches ac-decomp's real
 * TRKDoSupportMask exactly, same size). PacketSizeError if length!=1;
 * otherwise fills and appends the 32-byte support mask via
 * TRKTargetSupportMask, plus a trailing protocol-version byte (2).
 */
DSError TRKDoSupportMask(MessageBuffer *msg) {
    DSError error;
    u8 mask[32];

    if (msg->length != 1) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    error = TRKTargetSupportMask(mask);

    if (error == DS_NoError) {
        error = TRKAppendBuffer(msg, mask, 32);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, 2);
    }

    if (error != DS_NoError) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_CWDSError);
    }

    return TRKSendACK(msg);
}

/**
 * @note Address: 0x800F3FF8
 * @note Size: 0x2D8
 * @note Match: 100% (fuzzy)
 *
 * TRKDoVersions (command 4/DSMSG_Versions, matches ac-decomp's real
 * TRKDoVersions exactly, same size). PacketSizeError if length!=1;
 * otherwise fills and appends a DSVersions via TRKTargetVersions.
 */
DSError TRKDoVersions(MessageBuffer *msg) {
    DSError error;
    DSVersions versions;

    if (msg->length != 1) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_PacketSizeError);
    }

    TRKMessageIntoReply(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    error = TRKTargetVersions(&versions);

    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, versions.kernelMajor);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, versions.kernelMinor);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, versions.protocolMajor);
    }
    if (error == DS_NoError) {
        error = TRKAppendBuffer1_ui8(msg, versions.protocolMinor);
    }

    if (error != DS_NoError) {
        return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_CWDSError);
    }

    return TRKSendACK(msg);
}

/* __TRK_reset: real body at 0x800053E0 (.init section, part of the boot
 * vector-table region) - inspects a GameCube reset-switch-style state
 * word (compares against 0x44/0x4044 and a second flags word), NOT a
 * tight vector-table copy loop like pikmin2's __TRK_copy_vectors (this
 * build's dispatch table has no distinct Override handler - see
 * dispatch.c's own file comment). Out of scope for this handler cluster;
 * referenced here by real address only. */

/**
 * @note Address: 0x800F42D0
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * TRKDoReset (command 3/DSMSG_Reset). Sends a standard NoError ACK then
 * calls the real reset handler (fn_800053E0, see above) - matches
 * ac-decomp's real `TRKStandardACK(...); __TRK_reset(); return
 * DS_NoError;` shape (not pikmin2's `__TRK_copy_vectors()`).
 */
DSError TRKDoReset(MessageBuffer *msg) {
    TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    fn_800053E0();
    return DS_NoError;
}

/**
 * @note Address: 0x800F4388
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * TRKDoDisconnect (command 2/DSMSG_Disconnect). Writes
 * MaybeIsTRKConnected=FALSE directly (inline, not via a wrapper call),
 * sends a standard NoError ACK, and on success posts a shutdown event
 * (TRKConstructEvent(&event,1) + TRKPostEvent) - matches ac-decomp's real
 * `SetTRKConnected(FALSE); error=TRKStandardACK(...); if (error==NoError)
 * { TRKConstructEvent(&event,1); TRKPostEvent(&event); } return error;`
 * (propagates the real ACK error, unlike pikmin2's hardcoded
 * `return DS_NoError`).
 */
DSError TRKDoDisconnect(MessageBuffer *msg) {
    DSError error;
    TRKEvent event;

    MaybeIsTRKConnected = 0;
    error = TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_NoError);
    if (error == DS_NoError) {
        TRKConstructEvent(&event, 1);
        TRKPostEvent(&event);
    }

    return error;
}

/**
 * @note Address: 0x800F446C
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * TRKDoConnect (command 1/DSMSG_Connect). Writes MaybeIsTRKConnected=TRUE
 * directly (inline, not via a wrapper call), then sends a standard
 * NoError ACK.
 */
DSError TRKDoConnect(MessageBuffer *msg) {
    MaybeIsTRKConnected = 1;
    return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_NoError);
}

/**
 * @note Address: 0x800F4528
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * TRKDoUnsupported (command 0/default fallback - every unassigned
 * dispatch-table slot, see dispatch.c's own lbl_8025A448). Sends a
 * standard ACK with DSREPLY_UnsupportedCommandError, matching
 * ac-decomp's real `TRKDoUnsupported` exactly (Kero's default handler
 * DOES reply over the wire, unlike pikmin2's silent no-op TRKDoUnsupported).
 */
DSError TRKDoUnsupported(MessageBuffer *msg) {
    return TRKStandardACK(msg, DSMSG_ReplyACK, DSREPLY_UnsupportedCommandError);
}
