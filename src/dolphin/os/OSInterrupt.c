#include <dolphin/types.h>
#include <dolphin/os.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

ASM BOOL OSDisableInterrupts(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    mfmsr r3
    rlwinm r4, r3, 0, 17, 15
    mtmsr r4

    rlwinm r3, r3, 17, 31, 31
    blr
#endif // clang-format on
}

ASM BOOL OSEnableInterrupts(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    mfmsr r3
    ori r4, r3, (1 << 15)
    mtmsr r4

    rlwinm r3, r3, 17, 31, 31
    blr
#endif // clang-format on
}

ASM BOOL OSRestoreInterrupts(register BOOL status)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    cmpwi status, 0
    mfmsr r4
    beq disable

    ori r5, r4, (1 << 15)
    b set_msr

disable:
    rlwinm r5, r4, 0, 17, 15

set_msr:
    mtmsr r5
    rlwinm r3, r4, 17, 31, 31
    blr
#endif // clang-format on
}
