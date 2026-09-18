extern void (*_ctors[])(void);

static void __init_cpp(void);

/* Fused 2026-09-12 from 3 address-contiguous split files (sweep_800D6EA8.c,
 * this file's own former content, sweep_800D6F1C.c) spanning
 * 0x800D6EA8-0x800D6F3C - real MSL/runtime functions, not game-specific,
 * confirmed against pikmin2's own src/Dolphin/os/__ppc_eabi_init.cpp
 * (Kero links the exact same Dolphin SDK build as pikmin2, see
 * kero_pikmin2_sdk_match memory): __init_user calls __init_cpp exactly as
 * pikmin2's own real source does; __init_cpp is `static` there with only
 * this one caller, now restorable to `static` here too since both are
 * back in the same real TU (previously needed external linkage only
 * because the split scattered them across separate files). __fini_cpp
 * (pikmin2's own real sibling) is a genuinely unused function there
 * ("UNUSED FUNCTION" per its own doc comment) with no address of its
 * own - correctly absent here. */

/**
 * @note Address: 0x800D6EA8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 */
void __init_user(void) {
    __init_cpp();
}

/**
 * @note Address: 0x800D6EC8
 * @note Size: 0x54
 * @note Match: 71.19% (fuzzy)
 *
 * Walks the `.ctors` table (real address 0x80143600, confirmed via direct
 * DOL disasm of this function's own `lis/addi` setup) calling every
 * static C++ constructor until the NULL sentinel entry.
 *
 * NonMatching, logic 100% confirmed (real 23-instruction loop, every
 * relocation/branch condition matches retail): MWCC schedules the
 * `_ctors` address computation (`lis`/`addi`) right after the function's
 * `mflr`/first `stw`, ahead of the remaining prologue stores, regardless
 * of whether it's written as an initializer or a separate first
 * statement (tried both, identical codegen either way) - a real -O4
 * scheduling quirk, not something this source shape controls. Retail's
 * loop-entry also has 2 extra redundant `b next_instr` no-ops before the
 * real "jump to condition check" branch (84 vs our 76 bytes) that this
 * port doesn't reproduce; not chased further.
 */
static void __init_cpp(void) {
    void (**constructor)(void);

    constructor = _ctors;
    while (*constructor) {
        (*constructor)();
        constructor++;
    }
}

/**
 * @note Address: 0x800D6F1C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 */
void _ExitProcess(void) {
    PPCHalt();
}
