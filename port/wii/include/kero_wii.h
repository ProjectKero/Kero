/* Force-included into every file of the Wii build, after kero_port.h's
 * shared port definitions. */
#ifndef KERO_WII_H
#define KERO_WII_H

/* The SDK headers mark a few declarations with CodeWarrior's __declspec:
 * weak symbols, and data pinned to a small-data section. GCC has no
 * __declspec, so weak becomes its own attribute and the section is left to
 * the compiler. */
#define __declspec(spec) __kero_declspec_##spec)))
#define __kero_declspec_weak __attribute__((weak, aligned(4
#define __kero_declspec_section __attribute__((unused, kero_section_ignored(

#include "../../include/kero_port.h"

/* CodeWarrior's PowerPC intrinsics, which the SDK's GX code uses to pack
 * register fields. */
static inline u32 __cntlzw(u32 value) { return value == 0 ? 32 : (u32) __builtin_clz(value); }

static inline u32 __rlwimi(u32 into, u32 value, u32 shift, u32 maskBegin, u32 maskEnd) {
    u32 rotated = shift == 0 ? value : (value << shift) | (value >> (32 - shift));
    u32 mask = (0xFFFFFFFFu >> maskBegin) & (0xFFFFFFFFu << (31 - maskEnd));

    if (maskBegin > maskEnd) {
        mask = (0xFFFFFFFFu >> maskBegin) | (0xFFFFFFFFu << (31 - maskEnd));
    }
    return (rotated & mask) | (into & ~mask);
}

#endif
