#ifndef _METROTRK_TRKENUM_H
#define _METROTRK_TRKENUM_H

#include <dolphin/types.h>

// DS Error returns.
typedef enum {
    DS_NoError        = 0x0,
    DS_StepError      = 0x1,
    DS_ParameterError = 0x2,

    DS_EventQueueFull = 0x100,

    DS_NoMessageBufferAvailable = 0x300,
    DS_MessageBufferOverflow    = 0x301,
    DS_MessageBufferReadError   = 0x302,

    DS_DispatchError = 0x500,

    DS_InvalidMemory    = 0x700,
    DS_InvalidRegister  = 0x701,
    DS_CWDSException    = 0x702,
    DS_UnsupportedError = 0x703,
    DS_InvalidProcessID = 0x704,
    DS_InvalidThreadID  = 0x705,
    DS_OSError          = 0x706,

    DS_Error800 = 0x800,
} DSError;

typedef int MessageBufferID;

/* real SDK typedef (ac-decomp trktypes.h): just a plain int, used as the
 * UART-poll/read/write helpers' return type. */
typedef int UARTError;

typedef enum {
    DS_IONoError = 0,
    DS_IOError   = 1,
} DSIOResult;

/* real SDK struct, verbatim (ac-decomp trkenum.h) - a 7-byte TRK
 * target-descriptor filled in by TRKTargetCPUType (InitTRKTargetInfo.c). */
typedef struct DSCPUType {
    u8 cpuMajor;
    u8 cpuMinor;
    u8 bigEndian;
    u8 defaultTypeSize;
    u8 fpTypeSize;
    u8 extended1TypeSize;
    u8 extended2TypeSize;
} DSCPUType;

typedef enum {
    DSRECV_Wait          = 0,
    DSRECV_Found         = 1,
    DSRECV_InFrame       = 2,
    DSRECV_FrameOverflow = 3,
} ReceiverState;

/* real SDK enum, only the value(s) actually needed so far - extend as more
 * are confirmed via disasm (pikmin2's own trkenum.h has the full set). */
typedef enum {
    DSMSG_WriteFile    = 0xD0,
    DSMSG_ReadFile     = 0xD1,
    DSMSG_OpenFile     = 0xD2,
    DSMSG_CloseFile    = 0xD3,
    DSMSG_PositionFile = 0xD4,
    DSMSG_NotifyStopped = 0x90,
    DSMSG_ReplyNAK      = 0xFF,
} MessageCommandID;

/* real SDK enum, only the value(s) actually needed so far (confirmed via
 * disasm of the packet-framing state machine - see serpoll.c) - extend as more are
 * confirmed (pikmin2/ac-decomp's own trkenum.h has the full set). */
typedef enum {
    DSREPLY_PacketSizeError = 0x2,
    DSREPLY_EscapeError     = 0x4,
} DSReplyError;

typedef enum {
    DSSTEP_IntoCount = 0x0,
    DSSTEP_IntoRange = 0x1,
    DSSTEP_OverCount = 0x10,
    DSSTEP_OverRange = 0x11,
} DSStepOptions;

typedef struct memRange {
    u8 *start;
    u8 *end;
    BOOL readable;
    BOOL writeable;
} memRange;

typedef enum {
    VALIDMEM_Readable  = 0,
    VALIDMEM_Writeable = 1,
} ValidMemoryOptions;

typedef enum {
    MEMACCESS_UserMemory     = 0,
    MEMACCESS_DebuggerMemory = 1,
} MemoryAccessOptions;

typedef enum {
    NUBEVENT_Null       = 0,
    NUBEVENT_Shutdown   = 1,
    NUBEVENT_Request    = 2,
    NUBEVENT_Breakpoint = 3,
    NUBEVENT_Exception  = 4,
    NUBEVENT_Support    = 5,
} NubEventType;

#endif
