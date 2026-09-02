#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

ASM u32 __TRK_get_MSR(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    mfmsr r3
    blr
#endif // clang-format on
}

ASM void __TRK_set_MSR(register u32 v) {
#ifdef __MWERKS__ // clang-format off
    mtmsr v
    blr
#endif // clang-format on
}
