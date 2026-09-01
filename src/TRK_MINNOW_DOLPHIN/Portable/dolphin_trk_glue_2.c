#include <dolphin/types.h>
#include <dolphin/os.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* True 100%, prepended (contiguous with TRK_board_display below) - was its
 * own file (TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_glue.c) before this
 * contiguity was confirmed. */
void TRKUARTInterruptHandler(void) {
}

/* real Kero disasm confirms msg is passed straight through as OSReport's own
 * format string (no wrapping "%s\n"), unlike pikmin2's OSReport("%s\n", str) */
void TRK_board_display(char *msg) {
    OSReport(msg);
}

void UnreserveEXI2Port(void) {
    gDBCommTable.pre_continue_func();
}

void ReserveEXI2Port(void) {
    gDBCommTable.post_stop_func();
}
