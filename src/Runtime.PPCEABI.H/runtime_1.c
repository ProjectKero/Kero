#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

static const u32 __constants[] = {
    0x00000000, 0x00000000, 0x41F00000, 0x00000000, 0x41E00000, 0x00000000,
};

ASM u32 __cvt_fp2unsigned(register f64 d) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    stwu    r1,-16(r1)
    lis     r4, __constants@h
    ori     r4, r4, __constants@l
    li      r3,0
    lfd     fp0,0(r4)
    lfd     fp3,8(r4)
    lfd     fp4,16(r4)
    fcmpu   cr0,fp1,fp0
    fcmpu   cr6,fp1,fp3
    blt     cr0, @exit
    addi    r3,r3,-1
    bge     cr6,@exit
    fcmpu   cr7,fp1,fp4
    fmr     fp2,fp1
    blt     cr7,@1
    fsub    fp2,fp1,fp4
@1  fctiwz  fp2,fp2
    stfd    fp2,8(r1)
    lwz     r3,12(r1)
    blt     cr7,@exit
    addis   r3,r3,-0x8000
@exit:
    addi    r1,r1,16
    blr
#endif // clang-format on
}
