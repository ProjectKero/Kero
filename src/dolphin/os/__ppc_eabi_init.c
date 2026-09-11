extern void (*_ctors[])(void);

/**
 * @note Address: 0x800D6EC8
 * @note Size: 0x54
 *
 * Real MSL/runtime function, not game-specific - same as pikmin2's own
 * src/Dolphin/os/__ppc_eabi_init.cpp (Kero links the exact same Dolphin
 * SDK build as pikmin2, see kero_pikmin2_sdk_match memory). Walks the
 * `.ctors` table (real address 0x80143600, confirmed via direct DOL
 * disasm of this function's own `lis/addi` setup) calling every static
 * C++ constructor until the NULL sentinel entry.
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
void __init_cpp(void) {
    void (**constructor)(void);

    constructor = _ctors;
    while (*constructor) {
        (*constructor)();
        constructor++;
    }
}
