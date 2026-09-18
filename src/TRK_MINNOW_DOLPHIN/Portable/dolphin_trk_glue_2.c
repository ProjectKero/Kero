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

/* game/PersistentGameStateHead.c's own raw .bss blobs - real ac-decomp
 * globals gWritePos/gReadPos/gReadCount/gReadBuf (dolphin_trk_glue.c)
 * live inside lbl_8026D808, gWriteBuf inside lbl_8026E924. Accessed below
 * via raw-offset casts from these 2 blob symbols (matching this
 * project's own gTRKCPUState convention elsewhere in this cluster)
 * rather than as 5 separate cross-TU extern globals: confirmed via
 * disasm that retail's real code computes ONE shared base address per
 * blob and adds constant offsets to reach gWritePos@+0x0/gReadPos@+0x4/
 * gReadCount@+0x8/gReadBuf@+0x10 - reproducing that needs the compiler to
 * see repeated references to the SAME symbol (so it can reuse one
 * lis/addi computation), which 5 independently-relocated extern globals
 * can never produce regardless of how they're written. The 4 bytes at
 * lbl_8026D808+0xC are unconfirmed (likely ac-decomp's own
 * `_MetroTRK_Has_Framing`, but no landed function here ever touches it).
 * Moving the real names' storage into this file instead (so they could
 * be declared as ordinary same-TU globals) isn't possible either: it
 * would split PersistentGameStateHead.c's single contiguous .bss claim
 * into 2 pieces sandwiching this file's own claim, a genuine cyclic
 * link-order dependency (confirmed via a real `dtk dol split` failure
 * attempting exactly that - same architectural class as
 * dolphin_trk_impl.c's own documented lc_base gap). */
extern u8 lbl_8026D808[0x111C];
extern u8 lbl_8026E924[0x110C];

/* real struct overlay for lbl_8026D808, so a single base-pointer local can
 * be computed once per function (matching retail's real r30/r31 shape,
 * which computes this blob's address exactly once per function and reuses
 * it for every field - see TRKReadUARTPoll/WriteUARTFlush's own comments)
 * instead of each field-access macro re-deriving lis/addi independently. */
typedef struct TRKUartRxState {
    s32 writePos;
    s32 readPos;
    s32 readCount;
    s32 unk0xC; /* unconfirmed, likely ac-decomp's _MetroTRK_Has_Framing */
    u8 readBuf[0x110C];
} TRKUartRxState;

#define gWriteBuf lbl_8026E924

/**
 * @note Address: 0x800F700C
 * @note Size: 0xF0
 * @note Match: 100% (fuzzy)
 *
 * Real TRKReadUARTPoll, ported from ac-decomp's dolphin_trk_glue.c.
 * Refills the UART read buffer via gDBCommTable.poll_func()/read_func()
 * when exhausted (inlining ac-decomp's separate TRKPollUART/TRKReadUARTN,
 * which retail always inlines at every call site), then pops one byte
 * into *arg0.
 */
UARTError TRKReadUARTPoll(u8 *arg0) {
    TRKUartRxState *rx = (TRKUartRxState *) lbl_8026D808;
    UARTError readErr = 4;
    s32 cnt;

    if (rx->readPos >= rx->readCount) {
        rx->readPos = 0;
        cnt = rx->readCount = ((s32 (*)(void)) gDBCommTable.poll_func)();
        if (cnt > 0) {
            if (cnt > 0x110A) {
                rx->readCount = 0x110A;
            }
            readErr = ((s32 (*)(void *, u32)) gDBCommTable.read_func)(rx->readBuf, rx->readCount) == 0 ? 0 : -1;
            if (readErr != 0) {
                rx->readCount = 0;
            }
        }
    }
    if (rx->readPos < rx->readCount) {
        *arg0 = rx->readBuf[rx->readPos++];
        readErr = 0;
    }

    return readErr;
}

/**
 * @note Address: 0x800F70FC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Writes one byte into the UART TX buffer (gWriteBuf) at the current
 * write position and advances it; always returns 0.
 */
UARTError WriteUART1(u8 data) {
    TRKUartRxState *rx = (TRKUartRxState *) lbl_8026D808;
    gWriteBuf[rx->writePos++] = data;
    return 0;
}

/**
 * @note Address: 0x800F7124
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * Real inlined TRKWriteUARTN (retail has no standalone symbol for it,
 * matching TRKReadUARTPoll's own inlined TRKPollUART/TRKReadUARTN).
 * Zero-fills the UART TX buffer from the current write position up to
 * 0x800 bytes, then, if any bytes were written, flushes them via
 * gDBCommTable.write_func() and resets the write position.
 */
UARTError WriteUARTFlush(void) {
    TRKUartRxState *rx = (TRKUartRxState *) lbl_8026D808;
    UARTError readErr = 0;
    s32 pos = rx->writePos;

    while (pos < 0x800) {
        gWriteBuf[pos] = 0;
        pos++;
    }
    ((TRKUartRxState *) lbl_8026D808)->writePos = pos;
    if (pos != 0) {
        s32 writeErr = ((s32 (*)(void *, u32)) gDBCommTable.write_func)(gWriteBuf, pos);
        readErr = writeErr == 0 ? 0 : -1;
        *(s32 *) lbl_8026D808 = 0;
    }

    return readErr;
}
