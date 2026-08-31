#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os/OSCache.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

void __OSDBINTSTART(void);
void __OSDBINTEND(void);
void __OSDBJUMPSTART(void);
void __OSDBJUMPEND(void);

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

ASM void fn_800CF838(void)
{
#ifdef __MWERKS__
    // clang-format off
    nofralloc
    bla 0x60
entry __OSDBJUMPEND
    // clang-format on
#endif
}

typedef u8 __OSException;
typedef struct OSContext OSContext;
typedef void (*OSExceptionHandler)(__OSException exception, OSContext* context);

extern OSExceptionHandler* OSExceptionTable;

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

extern void OSDefaultExceptionHandler(void);
extern void __OSUnhandledException(void);
void __OSEVStart(void);
void __DBVECTOR(void);
void __OSEVSetNumber(void);
void __OSEVEnd(void);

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

ASM void OSDefaultExceptionHandler(void)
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
