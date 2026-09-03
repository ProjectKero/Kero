#include <dolphin/types.h>

extern void fn_800A5F68(s32 a);

/**
 * @note Address: 0x800A5F44
 * @note Size: 0x24
 *
 * Forwards its own argument directly to fn_800A5F68. True 100%.
 *
 * Retail has one extra `mr r10, r3` (a dead register copy, never read
 * again) right before the `bl`. No plain-C construct was found that
 * reproduces it: extra unused int/pointer parameters get dropped with
 * zero code (matches game/ForwardSimpleEvent2.c's own clean drop), and
 * widening the parameter to s64/u64 only gets 1 instruction away (the
 * compiler moves the wrong half of the pair into r3 instead of directly
 * reusing r3 and preserving a dead copy in r10). Hand-transcribed as a
 * full `asm` function instead (verified byte-for-byte via ground-truth
 * disasm), the same technique already used for tiny SDK leaf wrappers
 * like game/fabsf.c and dolphin/base/PPCArch.c.
 */
asm void MaybeForwardSimpleEvent1(register s32 a) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r10, r3
    stw r0, 0x14(r1)
    bl fn_800A5F68
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
