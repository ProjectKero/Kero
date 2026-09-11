#include <dolphin/types.h>
#include <MSL/uart_console_io.h>

extern s32 MaybeGetTrkDispatchWord(void); /* game/SetTrkDispatchWord.c - real IsTRKConnected getter */
extern u8 MaybeTrkUnimplementedTrap3(s32 code, s32 handle); /* TRK_MINNOW_DOLPHIN/Portable/targimpl_6.c - real ASM trap, own comment there already names this as __close_console's real caller/args (r3=0xd3, r4=handle). Intentional divergence from the real definition's own void(void): the asm body is an unconditional `twi 31,r0,0` that never reads any register, so void(void) is the correct signature for what the trap ITSELF does, while this richer prototype documents the calling convention this target would need if the trap were ever implemented for real - confirmed Matching (100%) either way, since the linker only resolves the symbol address. */

/**
 * __close_console (was fn_800F73F8) - the MSL C runtime's `close` handler
 * for the UART/TRK debug console device, sibling of MSL/uart_console_io.c's
 * __write_console (see that file's own comment: this address was already
 * identified there as __close_console by data cross-reference against the
 * __files[] table's `close` function-pointer slot, +0x44 of each of the 3
 * stdin/stdout/stderr entries - just not independently landed until now).
 * Not address-contiguous with uart_console_io.c's own claimed range, own
 * file. Real logic: issues MaybeTrkUnimplementedTrap3(DSMSG_CloseFile=0xD3,
 * handle) - a real DSError-returning TRK protocol trap this target doesn't
 * implement (see targimpl_6.c's own comment on MaybeTrkUnimplementedTrap3)
 * - and classifies the result byte, matching the shape of ac-decomp's real
 * TRK_MINNOW_DOLPHIN/mslsupp.c __access_file (GetTRKConnected check, trap
 * call, switch on result byte).
 */
s32 __close_console(s32 handle) {
    u8 result;

    if (MaybeGetTrkDispatchWord() == 0) {
        return 1;
    }

    result = MaybeTrkUnimplementedTrap3(0xD3, handle);
    switch (result) {
    case 0:
        return 0;
    case 2:
        return 2;
    case 1:
    default:
        return 1;
    }
}
