#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

ASM void __div2u(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc
    cmpwi   cr0,r3,0
    cntlzw  r0,r3
    cntlzw  r9,r4
    bne     cr0,lab1
    addi    r0,r9,32
lab1:
    cmpwi   cr0,r5,0
    cntlzw  r9,r5
    cntlzw  r10,r6
    bne     cr0,lab2
    addi    r9,r10,32
lab2:
    cmpw    cr0,r0,r9
    subfic  r10,r0,64
    bgt     cr0,lab9
    addi    r9,r9,1
    subfic  r9,r9,64
    add     r0,r0,r9
    subf    r9,r9,r10
    mtctr   r9
    cmpwi   cr0,r9,32
    addi    r7,r9,-32
    blt     cr0,lab3
    srw     r8,r3,r7
    li      r7,0
    b       lab4
lab3:
    srw     r8,r4,r9
    subfic  r7,r9,32
    slw     r7,r3,r7
    or      r8,r8,r7
    srw     r7,r3,r9
lab4:
    cmpwi   cr0,r0,32
    addic   r9,r0,-32
    blt     cr0,lab5
    slw     r3,r4,r9
    li      r4,0
    b       lab6
lab5:
    slw     r3,r3,r0
    subfic  r9,r0,32
    srw     r9,r4,r9
    or      r3,r3,r9
    slw     r4,r4,r0
lab6:
    li      r10,-1
    addic   r7,r7,0
lab7:
    adde    r4,r4,r4
    adde    r3,r3,r3
    adde    r8,r8,r8
    adde    r7,r7,r7
    subfc   r0,r6,r8
    subfe.  r9,r5,r7
    blt     cr0,lab8
    mr      r8,r0
    mr      r7,r9
    addic   r0,r10,1
lab8:
    bdnz    lab7
    adde    r4,r4,r4
    adde    r3,r3,r3
    blr
lab9:
    li      r4,0
    li      r3,0
    blr
#endif // clang-format on
}

#ifdef MUST_MATCH
#pragma push
#pragma optimization_level 0
#pragma optimizewithasm off
#endif

ASM void __div2i(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc
    stwu     r1,-16(r1)
    rlwinm.  r9,r3,0,0,0
    beq      cr0,positive1
    subfic   r4,r4,0
    subfze   r3,r3
positive1:
    stw      r9,8(r1)
    rlwinm.  r10,r5,0,0,0
    beq      cr0,positive2
    subfic   r6,r6,0
    subfze   r5,r5
positive2:
    stw      r10,12(r1)
    cmpwi    cr0,r3,0
    cntlzw   r0,r3
    cntlzw   r9,r4
    bne      cr0,lab1
    addi     r0,r9,32
lab1:
    cmpwi    cr0,r5,0
    cntlzw   r9,r5
    cntlzw   r10,r6
    bne      cr0,lab2
    addi     r9,r10,32
lab2:
    cmpw     cr0,r0,r9
    subfic   r10,r0,64
    bgt      cr0,lab9
    addi     r9,r9,1
    subfic   r9,r9,64
    add      r0,r0,r9
    subf     r9,r9,r10
    mtctr    r9
    cmpwi    cr0,r9,32
    addi     r7,r9,-32
    blt      cr0,lab3
    srw      r8,r3,r7
    li       r7,0
    b        lab4
lab3:
    srw      r8,r4,r9
    subfic   r7,r9,32
    slw      r7,r3,r7
    or       r8,r8,r7
    srw      r7,r3,r9
lab4:
    cmpwi    cr0,r0,32
    addic    r9,r0,-32
    blt      cr0,lab5
    slw      r3,r4,r9
    li       r4,0
    b        lab6
lab5:
    slw      r3,r3,r0
    subfic   r9,r0,32
    srw      r9,r4,r9
    or       r3,r3,r9
    slw      r4,r4,r0
lab6:
    li       r10,-1
    addic    r7,r7,0
lab7:
    adde     r4,r4,r4
    adde     r3,r3,r3
    adde     r8,r8,r8
    adde     r7,r7,r7
    subfc    r0,r6,r8
    subfe.   r9,r5,r7
    blt      cr0,lab8
    mr       r8,r0
    mr       r7,r9
    addic    r0,r10,1
lab8:
    bdnz     lab7
    adde     r4,r4,r4
    adde     r3,r3,r3
    lwz      r9,8(r1)
    lwz      r10,12(r1)
    xor.     r7,r9,r10
    beq      no_adjust
    cmpwi    cr0,r9,0
    subfic   r4,r4,0
    subfze   r3,r3

no_adjust:
    b        func_end

lab9:
    li        r4,0
    li        r3,0
func_end:
    addi      r1,r1,16
    blr
#endif // clang-format on
}

#ifdef MUST_MATCH
#pragma pop
#pragma push
#pragma optimization_level 0
#pragma optimizewithasm off
#endif

ASM void __mod2u(void)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc
    cmpwi    cr0,r3,0
    cntlzw   r0,r3
    cntlzw   r9,r4
    bne      cr0,lab1
    addi     r0,r9,32
lab1:
    cmpwi    cr0,r5,0
    cntlzw   r9,r5
    cntlzw   r10,r6
    bne      cr0,lab2
    addi     r9,r10,32
lab2:
    cmpw     cr0,r0,r9
    subfic   r10,r0,64
    bgt      cr0,lab9
    addi     r9,r9,1
    subfic   r9,r9,64
    add      r0,r0,r9
    subf     r9,r9,r10
    mtctr    r9
    cmpwi    cr0,r9,32
    addi     r7,r9,-32
    blt      cr0,lab3
    srw      r8,r3,r7
    li       r7,0
    b        lab4
lab3:
    srw      r8,r4,r9
    subfic   r7,r9,32
    slw      r7,r3,r7
    or       r8,r8,r7
    srw      r7,r3,r9
lab4:
    cmpwi    cr0,r0,32
    addic    r9,r0,-32
    blt      cr0,lab5
    slw      r3,r4,r9
    li       r4,0
    b        lab6
lab5:
    slw      r3,r3,r0
    subfic   r9,r0,32
    srw      r9,r4,r9
    or       r3,r3,r9
    slw      r4,r4,r0
lab6:
    li       r10,-1
    addic    r7,r7,0
lab7:
    adde     r4,r4,r4
    adde     r3,r3,r3
    adde     r8,r8,r8
    adde     r7,r7,r7
    subfc    r0,r6,r8
    subfe.   r9,r5,r7
    blt      cr0,lab8
    mr       r8,r0
    mr       r7,r9
    addic    r0,r10,1
lab8:
    bdnz     lab7
    mr       r4,r8
    mr       r3,r7
    blr
lab9:
    blr
#endif // clang-format on
}

ASM void __shl2i(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    subfic  r8, r5, 0x20
    addic   r9, r5, -0x20
    slw     r3, r3, r5
    srw     r10, r4, r8
    or      r3, r3, r10
    slw     r10, r4, r9
    or      r3, r3, r10
    slw     r4, r4, r5
    blr
#endif // clang-format on
}

ASM void __shr2u(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    subfic  r8, r5, 0x20
    addic   r9, r5, -0x20
    srw     r4, r4, r5
    slw     r10, r3, r8
    or      r4, r4, r10
    srw     r10, r3, r9
    or      r4, r4, r10
    srw     r3, r3, r5
    blr
#endif // clang-format on
}

ASM void __ashr2i(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    subfic  r8, r5, 0x20
    addic.  r9, r5, -0x20
    srw     r4, r4, r5
    slw     r10, r3, r8
    or      r4, r4, r10
    sraw    r10, r3, r9
    ble     lab1
    or      r4, r4, r10
lab1:
    sraw    r3, r3, r5
    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800F7C08
 * @note Size: 0xCC
 *
 * Real verbatim MSL/Dolphin SDK runtime helper - source confirmed
 * byte-identical against pikmin2's own src/Dolphin/Runtime/runtime.c
 * (same 0xCC size at its own real address 0x800C21F8).
 */
ASM void __cvt_dbl_usll(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    stwu    r1,-16(r1)
    stfd    f1,8(r1)
    lwz     r3,8(r1)
    lwz     r4,12(r1)
    rlwinm  r5,r3,12,21,31
    cmpli   cr0,0,r5,1023
    bge     cr0,not_fraction
    li      r3,0
    li      r4,0
    b       func_end
not_fraction:
    mr      r6,r3
    rlwinm  r3,r3,0,12,31
    oris    r3,r3,0x0010
    addi    r5,r5,-1075
    cmpwi   cr0,r5,0
    bge     cr0,left
    neg     r5,r5
    subfic  r8,r5,32
    subic   r9,r5,32
    srw     r4,r4,r5
    slw     r10,r3,r8
    or      r4,r4,r10
    srw     r10,r3,r9
    or      r4,r4,r10
    srw     r3,r3,r5
    b       around
left:
    cmpwi   cr0,r5,10
    ble+    no_overflow
    rlwinm. r6,r6,0,0,0
    beq     cr0,max_positive
    lis     r3,0x8000
    li      r4,0
    b       func_end
max_positive:
    lis     r3,0x7FFF
    ori     r3,r3,0xFFFF
    li      r4,-1
    b       func_end
no_overflow:
    subfic  r8,r5,32
    subic   r9,r5,32
    slw     r3,r3,r5
    srw     r10,r4,r8
    or      r3,r3,r10
    slw     r10,r4,r9
    or      r3,r3,r10
    slw     r4,r4,r5
around:
    rlwinm. r6,r6,0,0,0
    beq     cr0,positive
    subfic  r4,r4,0
    subfze  r3,r3
positive:
func_end:
    addi    r1,r1,16
    blr
#endif // clang-format on
}
