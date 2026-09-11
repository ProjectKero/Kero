#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSError.h>
#include <dolphin/os/OSResetSW.h>
#include <dolphin/db.h>
#include <dolphin/dvd.h>
#include <string.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern double ZeroF;
extern double ZeroPS;

ASM void __OSFPRInit(void)
{
#ifdef __MWERKS__
    // clang-format off
    nofralloc

    mfmsr r3
    ori r3, r3, 0x2000
    mtmsr r3

    mfspr r3, 0x398
    rlwinm. r3, r3, 3, 0x1f, 0x1f
    beq skip_ps_init

    lis r3, ZeroPS@ha
    addi r3, r3, ZeroPS@l
    psq_l f0, 0(r3), 0, 0
    ps_mr f1, f0
    ps_mr f2, f0
    ps_mr f3, f0
    ps_mr f4, f0
    ps_mr f5, f0
    ps_mr f6, f0
    ps_mr f7, f0
    ps_mr f8, f0
    ps_mr f9, f0
    ps_mr f10, f0
    ps_mr f11, f0
    ps_mr f12, f0
    ps_mr f13, f0
    ps_mr f14, f0
    ps_mr f15, f0
    ps_mr f16, f0
    ps_mr f17, f0
    ps_mr f18, f0
    ps_mr f19, f0
    ps_mr f20, f0
    ps_mr f21, f0
    ps_mr f22, f0
    ps_mr f23, f0
    ps_mr f24, f0
    ps_mr f25, f0
    ps_mr f26, f0
    ps_mr f27, f0
    ps_mr f28, f0
    ps_mr f29, f0
    ps_mr f30, f0
    ps_mr f31, f0

skip_ps_init:
    lfd f0, ZeroF(r0)
    fmr f1, f0
    fmr f2, f0
    fmr f3, f0
    fmr f4, f0
    fmr f5, f0
    fmr f6, f0
    fmr f7, f0
    fmr f8, f0
    fmr f9, f0
    fmr f10, f0
    fmr f11, f0
    fmr f12, f0
    fmr f13, f0
    fmr f14, f0
    fmr f15, f0
    fmr f16, f0
    fmr f17, f0
    fmr f18, f0
    fmr f19, f0
    fmr f20, f0
    fmr f21, f0
    fmr f22, f0
    fmr f23, f0
    fmr f24, f0
    fmr f25, f0
    fmr f26, f0
    fmr f27, f0
    fmr f28, f0
    fmr f29, f0
    fmr f30, f0
    fmr f31, f0

    mtfsf 0xff, f0
    blr
    // clang-format on
#endif
}

extern OSBootInfo* BootInfo_OS;

u32 OSGetConsoleType(void)
{
    if (BootInfo_OS == 0 || BootInfo_OS->console_type == 0) {
        return OS_CONSOLE_ARTHUR;
    }

    return BootInfo_OS->console_type;
}

extern void* __OSSavedRegionStart;
extern void* __OSSavedRegionEnd;

#define BOOT_REGION_START (*(void**) 0x812FDFF0)
#define BOOT_REGION_END (*(void**) 0x812FDFEC)

/**
 * 99.59% fuzzy (was 94.32%). The `start`/`end` locals were originally
 * written as one compound assignment per line
 * (`__OSSavedRegionStart = start = BOOT_REGION_START;`), which made MWCC
 * store each value to its global immediately after computing it
 * (load1/store1/compare1/load2/store2) - real retail loads BOTH
 * BOOT_REGION_START/BOOT_REGION_END values first, THEN does the
 * `start == NULL` compare, THEN stores both globals. Splitting into plain
 * sequential statements (load both locals, store both globals, then
 * compare) reproduces that real instruction order exactly, closing 12 of
 * the 18 raw mismatches (and fixing a real misplaced-relocation bug where
 * __OSSavedRegionStart's store had landed on the wrong instruction
 * relative to the compare). The remaining 5-byte gap is a pure register
 * tie-break: retail assigns r4 to the `lis 0x8130` base-address
 * materialization and r3 to the loaded `start` value; this compile picks
 * the opposite (r3=base, r4=start value) - tried swapping local
 * declaration order (start/end and end/start) and computation order, both
 * closed an earlier variant of this same gap partway but neither moves
 * this specific r3/r4 assignment; a pointer-array rewrite
 * (`void **regionPtr = ...; start = regionPtr[0]; end = regionPtr[-1];`)
 * made it strictly worse (10 diffs) and was reverted. Not chased further
 * with the permuter given the size of this residual.
 *
 * 2026-09-10: ran a dedicated isolated decomp-permuter scaffold (genetic
 * mode, -j 18, ~103,500 iterations, stalled with no further improvement
 * over base score 1030). Every candidate it found better than base
 * (925/950/985/...) extracted the final `memset`'s size expression into
 * either a named local or a small `inline` helper function - but EVERY
 * one of them, hand-applied verbatim and rebuilt for real, actually
 * REGRESSED the match badly (22-31 raw diffs and the object growing 4-8
 * bytes, vs. the real baseline's 5 diffs/296 bytes) - a confirmed
 * instance of the isolated-permuter-compile-diverges-from-the-real-build
 * trap (this file's own surrounding sibling functions/TU context change
 * MWCC's real inlining/register decisions in a way the single-function
 * isolated scaffold can't reproduce, so its own internal score is not
 * trustworthy here even before considering correctness). All hand-applied
 * variants reverted, confirmed back to the original 5-diff baseline via
 * real ninja rebuild + rawdiff. Confirmed plateau; not chased further.
 */
void ClearArena(void)
{
    void* end;
    void* start;

    if (OSGetResetCode() != 0x80000000) {
        __OSSavedRegionStart = 0;
        __OSSavedRegionEnd = 0;
        memset(OSGetArenaLo(), 0, (u32) OSGetArenaHi() - (u32) OSGetArenaLo());
        return;
    }

    start = BOOT_REGION_START;
    end = BOOT_REGION_END;
    __OSSavedRegionStart = start;
    __OSSavedRegionEnd = end;
    if (start == NULL) {
        memset(OSGetArenaLo(), 0, (u32) OSGetArenaHi() - (u32) OSGetArenaLo());
        return;
    }

    if ((u32) OSGetArenaLo() < (u32) __OSSavedRegionStart) {
        if ((u32) OSGetArenaHi() <= (u32) __OSSavedRegionStart) {
            memset(OSGetArenaLo(), 0, (u32) OSGetArenaHi() - (u32) OSGetArenaLo());
            return;
        }

        memset(OSGetArenaLo(), 0, (u32) __OSSavedRegionStart - (u32) OSGetArenaLo());

        if ((u32) OSGetArenaHi() > (u32) __OSSavedRegionEnd) {
            memset(__OSSavedRegionEnd, 0, (u8*) OSGetArenaHi() - (u8*) __OSSavedRegionEnd);
        }
    }
}

extern DVDDriveInfo DriveInfo;

/* Real hardware-mapped global (bitfield-at-absolute-address idiom), shared
 * by InquiryCallback below and OSInit's own direct write further down -
 * a single definition once this file's own OS_1.c/OS.c fragments merged
 * (2026-09-02): both used to independently define this exact symbol at
 * this exact address as separate TUs, which worked fine (same hardware
 * address, never actually conflicting at runtime) but became a real
 * redefinition compile error once merged into one translation unit. */
volatile u16 __OSDeviceCode : 0x800030E6;

void InquiryCallback(s32 result, DVDCommandBlock* block)
{
    switch (block->state) {
    case 0:
        __OSDeviceCode = (u16) (0x8000 | DriveInfo.device_code);
        break;
    default:
        __OSDeviceCode = 1;
        break;
    }
}

extern OSExceptionHandler* OSExceptionTable;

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
extern u32 *BI2DebugFlag;
extern u32 BI2DebugFlagHolder;
extern BOOL __OSIsGcam;
extern u32 __PADSpec;
extern u32 __DVDLongFileNameFlag;
extern OSTime __OSStartTime;
extern u8 __ArenaLo[];
extern u8 __ArenaHi[];
extern u8 _stack_addr[];
/* Real SDK version banner, same convention as __GXVersion/__VIVersion/
 * __EXIVersion/__SIVersion in their own files. Confirmed against retail's
 * literal at .data:0x80257520 (symbols.txt local symbol "@1", size 0x44 -
 * exactly this string's length). Previously left as a plain `extern`
 * declaration with no definition anywhere in the project, which silently
 * dropped this string from OS.c's local literal pool and left every later
 * string offset in OSExceptionInit short by 0x44 bytes (see that function's
 * own doc comment). */
char *__OSVersion = "<< Dolphin SDK - OS\trelease build: Nov 26 2003 05:18:37 (0x2301) >>";
extern DVDCommandBlock DriveBlock;

void OSExceptionInit(void);

/**
 * 96.07% fuzzy (was 95.83%). `__OSIsGcam`'s local `extern u32` declaration
 * made `if ((BOOL)__OSIsGcam)` near the end of this function compile to an
 * unsigned `cmplwi`; retail emits a signed `cmpwi` there. Redeclaring it
 * `extern BOOL __OSIsGcam` (matching pikmin2's real declaration, and
 * OSReboot.c's own local extern - see that file's own comment on the same
 * global) fixed the mnemonic with zero other change. Remaining gap:
 * retail keeps `&DriveInfo` resident in a genuine callee-saved register
 * (r30, alongside a separately-used r29 for the `OSGetArenaHi()` value
 * cached across the "Arena : 0x%x - 0x%x" OSReport call) all the way from
 * somewhere earlier in the function through to the DCInvalidateRange/
 * DVDInquiryAsync calls at the very end - our compile only ever reserves 2
 * long-lived registers (r30/r31) here and recomputes `&DriveInfo` fresh at
 * its point of use. pikmin2's real OSInit source has the exact same
 * structure (no earlier use of DriveInfo either), so this isn't a missing
 * statement - it's this build's own register-allocator choosing a
 * different live-range/coloring for a 3rd long-lived value than Kero's
 * retail build did. Tried explicitly hoisting `driveInfo = &DriveInfo;`
 * to the top of the function and referencing it at both later call sites
 * - regressed (992 bytes vs retail's 984, worse than the 980-vs-984
 * baseline), reverted. Not chased further given the size of this
 * function.
 */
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

/* TRUE 100% per dtk's own report.json fuzzy_match_percent (confirmed via
 * `python tools/elfutil.py diff --full` against the retail .o split too -
 * every instruction, including all DBPrintf string-pool offsets, lines up
 * exactly). The residual that got this from 99.96875% to 100%: __OSVersion
 * (used by OSInit, not this function) was declared `extern` with no
 * definition anywhere in the project, so its 0x44-byte string literal never
 * got emitted into this file's local per-TU literal pool - every DBPrintf
 * string offset used by this function's own body (all of which come later
 * in that same pool) was short by exactly 0x44 bytes as a result. Fixed by
 * defining __OSVersion in this file (see its own doc comment above).
 * `elfutil.py rawdiff` still flags 2 "relocation differs" entries (the
 * @1_80257520 -> ...data.0 lis/addi pair establishing this file's literal
 * pool base) - this is the same documented false positive as every other
 * confirmed-100%-but-flagged case in this project (see
 * raw_bytes_match's own KNOWN RESIDUAL LIMITATION docstring): our
 * compiler-anonymous local data symbol has no symbols.txt entry to resolve
 * against retail's dtk-auto-suffixed name for the same address, so the
 * checker's name-equality fallback can't confirm they're the same target
 * even though they are - not a real difference. */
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

/* __OSGetDIConfig: real address 0x800CF9B4, size 0x14, true 100%. Reads
 * bits 0-7 of __DIRegs[9] (the DI CONFIG register). Direct port of
 * pikmin2's real OS.c body - confirmed via disasm. */
extern vu32 __DIRegs[16] AT_ADDRESS(0xCC006000);

u32 __OSGetDIConfig(void) {
    return __DIRegs[9] & 0xFF;
}
