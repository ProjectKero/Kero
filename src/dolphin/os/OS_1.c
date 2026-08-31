#include <dolphin/types.h>
#include <dolphin/os.h>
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
    lfd f0, ZeroF(r13)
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

void ClearArena(void)
{
    void* start;
    void* end;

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
    if ((u32) start == 0) {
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
