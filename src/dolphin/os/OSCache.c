#include <dolphin/types.h>
#include <dolphin/os.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

ASM void DCEnable(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    sync
    mfspr r3, 0x3F0
    ori r3, r3, 0x4000
    mtspr 0x3F0, r3

    blr
#endif // clang-format on
}

ASM void DCInvalidateRange(register void* start, register u32 nBytes)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmplwi nBytes, 0
    blelr

    clrlwi r5, start, 0x1B
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 0x1F
    srwi nBytes, nBytes, 5
    mtctr nBytes

do_invalidate:
    dcbi 0, start
    addi start, start, 0x20
    bdnz do_invalidate

    blr
#endif // clang-format on
}

ASM void DCFlushRange(register void* start, register u32 nBytes)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmplwi nBytes, 0
    blelr

    clrlwi r5, start, 0x1B
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 0x1F
    srwi nBytes, nBytes, 5
    mtctr nBytes

do_flush:
    dcbf 0, start
    addi start, start, 0x20
    bdnz do_flush
    sc

    blr
#endif // clang-format on
}

ASM void DCStoreRange(register void* start, register u32 nBytes)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmplwi nBytes, 0
    blelr

    clrlwi r5, start, 0x1B
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 0x1F
    srwi nBytes, nBytes, 5
    mtctr nBytes

do_store:
    dcbst 0, start
    addi start, start, 0x20
    bdnz do_store
    sc

    blr
#endif // clang-format on
}

ASM void DCFlushRangeNoSync(register void* start, register u32 nBytes)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmplwi nBytes, 0
    blelr

    clrlwi r5, start, 0x1B
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 0x1F
    srwi nBytes, nBytes, 5
    mtctr nBytes

do_flush:
    dcbf 0, start
    addi start, start, 0x20
    bdnz do_flush

    blr
#endif // clang-format on
}

ASM void DCStoreRangeNoSync(register void* start, register u32 nBytes)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmplwi nBytes, 0
    blelr

    clrlwi r5, start, 0x1B
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 0x1F
    srwi nBytes, nBytes, 5
    mtctr nBytes

do_store:
    dcbst 0, start
    addi start, start, 0x20
    bdnz do_store

    blr
#endif // clang-format on
}

ASM void DCZeroRange(register void* start, register u32 nBytes)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmplwi nBytes, 0
    blelr

    clrlwi r5, start, 0x1B
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 0x1F
    srwi nBytes, nBytes, 5
    mtctr nBytes

do_zero:
    dcbz 0, start
    addi start, start, 0x20
    bdnz do_zero

    blr
#endif // clang-format on
}

ASM void ICInvalidateRange(register void* start, register u32 nBytes)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmplwi nBytes, 0
    blelr

    clrlwi r5, start, 0x1B
    add nBytes, nBytes, r5
    addi nBytes, nBytes, 0x1F
    srwi nBytes, nBytes, 5
    mtctr nBytes

do_invalidate:
    icbi 0, start
    addi start, start, 0x20
    bdnz do_invalidate

    sync
    isync

    blr
#endif // clang-format on
}

ASM void ICFlashInvalidate(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    mfspr r3, 0x3F0
    ori r3, r3, 0x800
    mtspr 0x3F0, r3

    blr
#endif // clang-format on
}

ASM void ICEnable(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    isync
    mfspr r3, 0x3F0
    ori r3, r3, 0x8000
    mtspr 0x3F0, r3

    blr
#endif // clang-format on
}

ASM void __LCEnable(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    mfmsr r5
    ori r5, r5, 0x1000
    mtmsr r5

    lis r3, 0x8000
    li r4, 0x400
    mtctr r4

do_store:
    dcbt 0, r3
    dcbst 0, r3
    addi r3, r3, 0x20
    bdnz do_store

    mfspr r4, 0x398
    oris r4, r4, 0x100F
    mtspr 0x398, r4

    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop

    lis r3, 0xE000
    ori r3, r3, 0x0002
    mtdbatl 3, r3
    ori r3, r3, 0x1FE
    mtdbatu 3, r3
    isync

    lis r3, 0xE000
    li r6, 0x200
    mtctr r6
    li r6, 0
do_load:
    dcbz_l r6, r3
    addi r3, r3, 0x0020
    bdnz do_load

    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop

    blr
#endif // clang-format on
}

void LCEnable(void) {
    BOOL interrupt = OSDisableInterrupts();
    __LCEnable();
    OSRestoreInterrupts(interrupt);
}

ASM void LCDisable(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    lis r3, 0xE000
    li r4, 0x200
    mtctr r4
do_invalidate:
    dcbi 0, r3
    addi r3, r3, 0x20
    bdnz do_invalidate

    mfspr r4, 0x398
    rlwinm r4, r4, 0, 4, 2
    mtspr 0x398, r4

    blr
#endif // clang-format on
}

static ASM void LCStoreBlocks(register void* destAddr, register void* srcAddr,
                              register u32 blockNum)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    rlwinm r6, blockNum, 0x1E, 0x1B, 0x1F
    clrlwi destAddr, destAddr, 4
    or r6, r6, destAddr
    mtspr 0x39A, r6
    rlwinm r6, blockNum, 2, 0x1C, 0x1D
    or r6, r6, srcAddr
    ori r6, r6, 2
    mtspr 0x39B, r6

    blr
#endif // clang-format on
}

u32 LCStoreData(void* destAddr, void* srcAddr, u32 nBytes) {
    u32 blocks = (nBytes + 31) / 32;
    u32 ret = (blocks + 127) / 128;

    while (blocks > 0) {
        if (blocks < 128) {
            LCStoreBlocks(destAddr, srcAddr, blocks);
            blocks = 0;
        } else {
            LCStoreBlocks(destAddr, srcAddr, 0);
            blocks -= 128;

            destAddr = (char*) destAddr + 0x1000;
            srcAddr = (char*) srcAddr + 0x1000;
        }
    }

    return ret;
}

ASM void LCQueueWait(register u32 len)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

LCQueueWait_top:
    mfspr r4, 0x398
    rlwinm r4, r4, 8, 28, 31
    cmpw r4, len
    bgt LCQueueWait_top

    blr
#endif // clang-format on
}
