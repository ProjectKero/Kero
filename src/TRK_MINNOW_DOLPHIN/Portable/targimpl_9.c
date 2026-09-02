#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x800F69E0
 * @note Size: 0x8
 *
 * TRK glue, real body: `twi 31, r0, 0` (unconditional trap) then `blr`.
 * Sandwiched between TRKValidMemory32 and InitMetroTRK; called (per
 * ground-truth disasm) as if it were a normal function returning a
 * DSError-style value, but its body always traps - almost certainly an
 * "unimplemented on this target" TRK protocol stub that's dead in
 * practice (TRK's message dispatch is only reachable with a debugger
 * actually attached). Real name/semantics unconfirmed - 4 byte-identical
 * siblings at 0x800F69E8/F0/F8.
 */
ASM void MaybeTrkUnimplementedTrap1(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    twi 31, r0, 0
    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800F69E8
 * @note Size: 0x8
 *
 * Byte-identical sibling of MaybeTrkUnimplementedTrap1.
 */
ASM void MaybeTrkUnimplementedTrap2(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    twi 31, r0, 0
    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800F69F0
 * @note Size: 0x8
 *
 * Byte-identical sibling of MaybeTrkUnimplementedTrap1. Called from
 * fn_800F73F8 with r3=0xd3 (a message/SPR-like code) and r4=a pointer,
 * with the return value classified into 0-3 afterward - consistent with
 * a DSError-returning TRK protocol handler that this target doesn't
 * implement.
 */
ASM void MaybeTrkUnimplementedTrap3(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    twi 31, r0, 0
    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800F69F8
 * @note Size: 0x8
 *
 * Byte-identical sibling of MaybeTrkUnimplementedTrap1.
 */
ASM void MaybeTrkUnimplementedTrap4(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    twi 31, r0, 0
    blr
#endif // clang-format on
}
