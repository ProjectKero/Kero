#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSError.h>
#include <dolphin/db.h>
#include <string.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

typedef u8 __OSException;
typedef struct OSContext OSContext;
typedef void (*OSExceptionHandler)(__OSException exception, OSContext* context);

extern OSExceptionHandler* OSExceptionTable;
extern void OSDefaultExceptionHandler(__OSException exception, OSContext *context);
extern OSExceptionHandler __OSSetExceptionHandler(__OSException exception, OSExceptionHandler handler);

void __OSDBINTSTART(void);
void __OSDBINTEND(void);
void __OSDBJUMPSTART(void);
void __OSDBJUMPEND(void);
void __OSEVStart(void);
void __DBVECTOR(void);
void __OSEVSetNumber(void);
void __OSEVEnd(void);

#define OS_BI2_DEBUG_ADDRESS 0x800000F4
#define DEBUGFLAG_ADDR 0x800030E8
#define OS_DEBUG_ADDRESS_2 0x800030E9
#define OS_DBJUMPPOINT_ADDR 0x60
#define OS_EXCEPTIONTABLE_ADDR 0x3000

typedef struct BI2Debug {
    int debugMonSize;  /* 0x00 */
    int simMemSize;    /* 0x04 */
    u32 argOffset;      /* 0x08 */
    u32 debugFlag;      /* 0x0C */
    int trackLocation;  /* 0x10 */
    int trackSize;      /* 0x14 */
    u32 countryCode;    /* 0x18 */
    u8 _1C[0x8];         /* 0x1C */
    u32 padSpec;         /* 0x24 */
} BI2Debug;

extern u32 AreWeInitialized;
extern void *BootInfo_OS;
extern u32 *BI2DebugFlag;
extern u32 BI2DebugFlagHolder;
extern u32 __OSIsGcam;
extern u32 __PADSpec;
extern u32 __DVDLongFileNameFlag;
extern OSTime __OSStartTime;
extern u8 __ArenaLo[];
extern u8 __ArenaHi[];
extern u8 _stack_addr[];
extern const char *__OSVersion;
extern DVDDriveInfo DriveInfo;
extern DVDCommandBlock DriveBlock;

void InquiryCallback(s32 result, DVDCommandBlock *block);
extern void __OSResetSWInterruptHandler(__OSInterrupt interrupt, OSContext *context);
volatile u16 __OSDeviceCode : 0x800030E6;

void OSExceptionInit(void);

void OSInit(void) {
    BI2Debug *DebugInfo;
    void *debugArenaLo;
    u32 inputConsoleType;
    u32 tdev;

    if ((BOOL)AreWeInitialized == FALSE) {
        AreWeInitialized = TRUE;

        __OSStartTime = __OSGetSystemTime();
        OSDisableInterrupts();

        PPCMtmmcr0(0);
        PPCMtmmcr1(0);
        PPCMtpmc1(0);
        PPCMtpmc2(0);
        PPCMtpmc3(0);
        PPCMtpmc4(0);
        PPCDisableSpeculation();
        PPCSetFpNonIEEEMode();

        BI2DebugFlag = 0;
        BootInfo_OS = (void *)OS_BASE_CACHED;

        __DVDLongFileNameFlag = 0;

        DebugInfo = (BI2Debug *)*((u32 *)OS_BI2_DEBUG_ADDRESS);

        if (DebugInfo != NULL) {
            BI2DebugFlag = &DebugInfo->debugFlag;
            __PADSpec = (u32)DebugInfo->padSpec;
            *((u8 *)DEBUGFLAG_ADDR) = (u8)*BI2DebugFlag;
            *((u8 *)OS_DEBUG_ADDRESS_2) = (u8)__PADSpec;
        } else if (((OSBootInfo *)BootInfo_OS)->arena_hi) {
            BI2DebugFlagHolder = *((u8 *)DEBUGFLAG_ADDR);
            BI2DebugFlag = &BI2DebugFlagHolder;
            __PADSpec = *((u8 *)OS_DEBUG_ADDRESS_2);
        }

        __DVDLongFileNameFlag = 1;

        OSSetArenaLo((((OSBootInfo *)BootInfo_OS)->arena_lo == NULL) ? __ArenaLo : ((OSBootInfo *)BootInfo_OS)->arena_lo);

        if ((((OSBootInfo *)BootInfo_OS)->arena_lo == NULL) && (BI2DebugFlag != 0) && (*BI2DebugFlag < 2)) {
            debugArenaLo = (char *)(((u32)_stack_addr + 0x1f) & ~0x1f);
            OSSetArenaLo(debugArenaLo);
        }

        OSSetArenaHi((((OSBootInfo *)BootInfo_OS)->arena_hi == NULL) ? __ArenaHi : ((OSBootInfo *)BootInfo_OS)->arena_hi);

        OSExceptionInit();
        __OSInitSystemCall();
        OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSSetInterruptHandler(__OS_INTERRUPT_PI_RSW, (void *)__OSResetSWInterruptHandler);
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        __OSThreadInit();
        __OSInitAudioSystem();
        PPCMthid2(PPCMfhid2() & 0xBFFFFFFF);
        if ((BOOL)__OSInIPL == FALSE) {
            __OSInitMemoryProtection();
        }

        OSReport("\nDolphin OS\n");
        OSReport("Kernel built : %s %s\n", "Nov 26 2003", "05:18:37");
        OSReport("Console Type : ");

        if (BootInfo_OS == NULL || (inputConsoleType = ((OSBootInfo *)BootInfo_OS)->console_type) == 0) {
            inputConsoleType = OS_CONSOLE_ARTHUR;
        } else {
            inputConsoleType = ((OSBootInfo *)BootInfo_OS)->console_type;
        }

        switch (inputConsoleType & 0xF0000000) {
        case OS_CONSOLE_RETAIL:
            OSReport("Retail %d\n", inputConsoleType);
            break;
        case OS_CONSOLE_DEVELOPMENT:
        case OS_CONSOLE_TDEVKIT:
            switch (inputConsoleType & 0x0FFFFFFF) {
            case OS_CONSOLE_EMULATOR:
                OSReport("Mac Emulator\n");
                break;
            case OS_CONSOLE_PC_EMULATOR:
                OSReport("PC Emulator\n");
                break;
            case OS_CONSOLE_ARTHUR:
                OSReport("EPPC Arthur\n");
                break;
            case OS_CONSOLE_MINNOW:
                OSReport("EPPC Minnow\n");
                break;
            default:
                tdev = (u32)inputConsoleType & 0x0FFFFFFF;
                OSReport("Development HW%d (%08x)\n", tdev - 3, inputConsoleType);
                break;
            }
            break;
        default:
            OSReport("%08x\n", inputConsoleType);
            break;
        }

        OSReport("Memory %d MB\n", (u32)((OSBootInfo *)BootInfo_OS)->memory_size >> 0x14U);
        OSReport("Arena : 0x%x - 0x%x\n", OSGetArenaLo(), OSGetArenaHi());
        OSRegisterVersion(__OSVersion);

        if (BI2DebugFlag && ((*BI2DebugFlag) >= 2)) {
            EnableMetroTRKInterrupts();
        }

        ClearArena();
        OSEnableInterrupts();

        if ((BOOL)__OSInIPL == FALSE) {
            DVDInit();
            if ((BOOL)__OSIsGcam) {
                __OSDeviceCode = 0x9000;
                return;
            }
            DCInvalidateRange(&DriveInfo, sizeof(DriveInfo));
            DVDInquiryAsync(&DriveBlock, &DriveInfo, InquiryCallback);
        }
    }
}

static u32 __OSExceptionLocations[] = {
    0x00000100, /* 0  System reset */
    0x00000200, /* 1  Machine check */
    0x00000300, /* 2  DSI */
    0x00000400, /* 3  ISI */
    0x00000500, /* 4  External interrupt */
    0x00000600, /* 5  Alignment */
    0x00000700, /* 6  Program */
    0x00000800, /* 7  FP Unavailable */
    0x00000900, /* 8  Decrementer */
    0x00000C00, /* 9  System call */
    0x00000D00, /* 10 Trace */
    0x00000F00, /* 11 Performance monitor */
    0x00001300, /* 12 Instruction address breakpoint */
    0x00001400, /* 13 System management interrupt */
    0x00001700, /* 14 Thermal interrupt */
};

#define NOP 0x60000000

void OSExceptionInit(void) {
    u8 exception;
    void *destAddr;
    u32 *opCodeAddr;
    u32 oldOpCode;
    u8 *handlerStart;
    u32 handlerSize;

    opCodeAddr = (u32 *)__OSEVSetNumber;
    oldOpCode = *opCodeAddr;
    handlerStart = (u8 *)__OSEVStart;
    handlerSize = (u32)((u8 *)__OSEVEnd - (u8 *)__OSEVStart);

    destAddr = (void *)OSPhysicalToCached(OS_DBJUMPPOINT_ADDR);
    if (*(u32 *)destAddr == 0) {
        DBPrintf("Installing OSDBIntegrator\n");
        memcpy(destAddr, (void *)__OSDBINTSTART, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        DCFlushRangeNoSync(destAddr, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        __sync();
        ICInvalidateRange(destAddr, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
    }

    for (exception = 0; exception < __OS_EXCEPTION_MAX; exception++) {
        if (BI2DebugFlag && (*BI2DebugFlag >= 2) && __DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", exception);
            continue;
        }

        *opCodeAddr = oldOpCode | exception;

        if (__DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", exception);
            memcpy((void *)__DBVECTOR, (void *)__OSDBJUMPSTART, (u32)__OSDBJUMPEND - (u32)__OSDBJUMPSTART);
        } else {
            u32 *ops = (u32 *)__DBVECTOR;
            int cb;

            for (cb = 0; cb < (u32)__OSDBJUMPEND - (u32)__OSDBJUMPSTART; cb += sizeof(u32)) {
                *ops++ = NOP;
            }
        }

        destAddr = (void *)OSPhysicalToCached(__OSExceptionLocations[(u32)exception]);
        memcpy(destAddr, handlerStart, handlerSize);
        DCFlushRangeNoSync(destAddr, handlerSize);
        __sync();
        ICInvalidateRange(destAddr, handlerSize);
    }

    OSExceptionTable = (OSExceptionHandler *)OSPhysicalToCached(OS_EXCEPTIONTABLE_ADDR);

    for (exception = 0; exception < __OS_EXCEPTION_MAX; exception++) {
        __OSSetExceptionHandler(exception, OSDefaultExceptionHandler);
    }

    *opCodeAddr = oldOpCode;

    DBPrintf("Exceptions initialized...\n");
}

ASM void __OSDBIntegrator(void)
{
#ifdef __MWERKS__
    // clang-format off
    nofralloc

entry __OSDBINTSTART
    li r5, 0x40
    mflr r3
    stw r3, 0xc(r5)
    lwz r3, 0x8(r5)
    oris r3, r3, 0x8000
    mtlr r3
    li r3, 0x30
    mtmsr r3
    blr
entry __OSDBINTEND
    // clang-format on
#endif
}

ASM void __OSDBJUMPSTART(void)
{
#ifdef __MWERKS__
    // clang-format off
    nofralloc
    bla 0x60
entry __OSDBJUMPEND
    // clang-format on
#endif
}

OSExceptionHandler __OSSetExceptionHandler(__OSException exception, OSExceptionHandler handler)
{
    OSExceptionHandler old = OSExceptionTable[exception];
    OSExceptionTable[exception] = handler;
    return old;
}

OSExceptionHandler __OSGetExceptionHandler(__OSException exception)
{
    return OSExceptionTable[exception];
}

#define GQR1 913
#define GQR2 914
#define GQR3 915
#define GQR4 916
#define GQR5 917
#define GQR6 918
#define GQR7 919

ASM void OSExceptionVector(void)
{
#ifdef __MWERKS__
    // clang-format off
    nofralloc

entry __OSEVStart
    mtsprg 0, r4
    lwz r4, 0xc0(r0)
    stw r3, 0xc(r4)
    mfsprg r3, 0
    stw r3, 0x10(r4)
    stw r5, 0x14(r4)
    lhz r3, 0x1a2(r4)
    ori r3, r3, 0x2
    sth r3, 0x1a2(r4)
    mfcr r3
    stw r3, 0x80(r4)
    mflr r3
    stw r3, 0x84(r4)
    mfctr r3
    stw r3, 0x88(r4)
    mfxer r3
    stw r3, 0x8c(r4)
    mfsrr0 r3
    stw r3, 0x198(r4)
    mfsrr1 r3
    stw r3, 0x19c(r4)
    mr r5, r3
entry __DBVECTOR
    nop
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
entry __OSEVSetNumber
    li r3, 0
    lwz r4, 0xd4(r0)
    rlwinm. r5, r5, 0, 30, 30
    bne skip_default
    lis r5, OSDefaultExceptionHandler@ha
    addi r5, r5, OSDefaultExceptionHandler@l
    mtsrr0 r5
    rfi
skip_default:
    clrlslwi r5, r3, 24, 2
    lwz r5, 0x3000(r5)
    mtsrr0 r5
    rfi
entry __OSEVEnd
    nop
    // clang-format on
#endif
}

ASM void OSDefaultExceptionHandler(__OSException exception, OSContext *context)
{
#ifdef __MWERKS__
    // clang-format off
    nofralloc
    stw r0, 0x0(r4)
    stw r1, 0x4(r4)
    stw r2, 0x8(r4)
    stmw r6, 0x18(r4)
    mfspr r0, GQR1
    stw r0, 0x1a8(r4)
    mfspr r0, GQR2
    stw r0, 0x1ac(r4)
    mfspr r0, GQR3
    stw r0, 0x1b0(r4)
    mfspr r0, GQR4
    stw r0, 0x1b4(r4)
    mfspr r0, GQR5
    stw r0, 0x1b8(r4)
    mfspr r0, GQR6
    stw r0, 0x1bc(r4)
    mfspr r0, GQR7
    stw r0, 0x1c0(r4)
    mfdsisr r5
    mfdar r6
    stwu r1, -0x8(r1)
    b __OSUnhandledException
    // clang-format on
#endif
}


ASM void __OSPSInit(void)
{
#ifdef __MWERKS__
    // clang-format off
    nofralloc

    mflr r0
    stw r0, 4(r1)
    stwu r1, -8(r1)
    bl PPCMfhid2
    oris r3, r3, 0xa000
    bl PPCMthid2
    bl ICFlashInvalidate
    sync

    li r3, 0
    mtspr GQR0, r3
    mtspr GQR1, r3
    mtspr GQR2, r3
    mtspr GQR3, r3
    mtspr GQR4, r3
    mtspr GQR5, r3
    mtspr GQR6, r3
    mtspr GQR7, r3

    lwz r0, 0xc(r1)
    addi r1, r1, 8
    mtlr r0
    blr
    // clang-format on
#endif
}
