#include <dolphin/types.h>

extern s32 InitializeUART(u32 baud);            /* still undecompiled */
extern s32 WriteUARTN(s32 buf, s32 len);        /* still undecompiled */
extern s32 __TRK_write_console(s32 handle, s32 buf, s32 *count, s32 devEnv); /* still undecompiled */

/**
 * @note Address: 0x800FC360
 * @note Size: 0xC4
 *
 * This is the MSL C runtime's `__write_console` (a WEAK function
 * replacing the generic stdio device-write handler for UART/debug
 * console output), NOT game code - identified by cross-referencing the
 * 3 local reference decomps (kero_reference_decomps memory):
 * pikmin2's src/Dolphin/MSL_C/PPC_EABI/uart_console_io_gcn.c has this
 * exact function body verbatim (InitializeUART(0xE100) /
 * WriteUARTN(buf, len) / __TRK_write_console(...) in the same order,
 * same "initialized" static-bool guard, same 0/1 return convention) -
 * tww/ac-decomp have the same file under uart_console_io.c (no _gcn
 * suffix, matching this file's own name). Confirmed by data as well:
 * this function's address (0x800FC360) appears 3 times in retail's
 * .data as the `write` function pointer (+0x40) of the MSL `__files[]`
 * table's first 3 entries (stdin/stdout/stderr, 0x8025A598, stride
 * 0x50 - matches FILE's own confirmed 0x50-byte size in every
 * reference decomp) - `__read_console`/`__close_console` (+0x3C/+0x44
 * of the same entries) are fn_800F7538/fn_800F73F8 respectively, still
 * unnamed/undecompiled; `__TRK_write_console` above is fn_800F747C,
 * also still undecompiled. One real, confirmed difference from every
 * reference decomp: none of them have the extra
 * `if ((OSGetConsoleType() & 0x20000000) == 0)` outer guard pikmin2's
 * version wraps the whole body in - this Kero build's real disasm
 * (matching the sweep's own m2c translation, both byte-exact-confirmed)
 * genuinely has no such check, so it is NOT reproduced here even though
 * every reference decomp has it - a real SDK-revision difference, not
 * an oversight.
 */
s32 __write_console(s32 handle, s32 buf, s32 *count, s32 devEnv) {
    extern s32 lbl_8029C538; /* "initialized" static BOOL per every reference decomp */

    s32 result;

    result = 0;

    if (lbl_8029C538 == 0) {
        result = InitializeUART(0xE100);
        if (result == 0) {
            lbl_8029C538 = 1;
        }
    }

    if (result != 0) {
        return 1;
    }

    if (WriteUARTN(buf, *count) != 0) {
        *count = 0;
        return 1;
    }

    __TRK_write_console(handle, buf, count, devEnv);
    return 0;
}
