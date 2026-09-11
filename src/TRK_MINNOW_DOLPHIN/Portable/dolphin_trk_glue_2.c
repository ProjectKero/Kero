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
 *
 * Landed 2026-09-04 against ac-decomp's real source (dolphin_trk_glue.c).
 * ac-decomp's own real TRKPollUART/TRKReadUARTN wrappers around
 * gDBCommTable.poll_func()/read_func() have NO standalone symbol in
 * either this build or ac-decomp's own GAFE01_00 reference build
 * (confirmed via that build's symbols.txt - the gap between
 * ReserveEXI2Port and EnableEXI2Interrupts there is exactly
 * TRKReadUARTPoll+WriteUART1+WriteUARTFlush's combined size, 0xF0+0x28+
 * 0xE0=0x1F8, with no room for 3 more standalone functions) - both are
 * always fully inlined at their own (and every other) call site, so their
 * bodies are written inline here directly rather than as separate calls.
 * gDBCommTable's fields are all declared as plain `void (*)(void)` in
 * this project's own trk.h (matching how InitMetroTRKCommTable's real
 * assignments cast every real backend function down to that one common
 * pointer type) - cast back up to the real calling shape at each call
 * site here, matching ac-decomp's own DBCommReadFunc-style typed field
 * (this project just resolved that typedef to `void(*)(void)` instead of
 * keeping named typedefs, same simplification already used throughout
 * dolphin_trk_glue_3.c's own InitMetroTRKCommTable assignments).
 *
 * CLOSED 2026-09-04: true 100% (raw_bytes_match confirmed). The prior
 * 42-raw-diff gap (retail assigns the lbl_8026D808 base pointer to r30 and
 * `arg0` to r31, our compile picked the opposite) was NOT a real MWCC -O4
 * tie-break - it was this file's own per-field `#define gReadPos (*(s32*)
 * (lbl_8026D808+0x4))`-style macros defeating the optimizer's ability to
 * recognize repeated field accesses as the SAME base pointer: each macro
 * expansion re-derives its own fresh `lis/addi`, so MWCC never gets the
 * chance to notice retail's real shape (one base-pointer computed ONCE and
 * reused for every field, matching a genuine struct). Replacing the
 * per-field macros with a single `TRKUartRxState *rx = (TRKUartRxState *)
 * lbl_8026D808;` cast at function entry, then accessing fields via
 * `rx->field`, reproduced retail's exact r30-reuse shape and closed this
 * function outright with zero other changes - confirming retail's real
 * source genuinely treats this blob as one struct, not 4 separate raw
 * offsets (same "codegen-SHAPE fix reveals real source type" lesson as
 * elsewhere in this project's register-tiebreak playbook).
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
 *
 * True 100% (raw_bytes_match confirmed), appended (exactly contiguous
 * with TRKReadUARTPoll above, matching ac-decomp's own real address
 * order).
 */
UARTError WriteUART1(u8 data) {
    TRKUartRxState *rx = (TRKUartRxState *) lbl_8026D808;
    gWriteBuf[rx->writePos++] = data;
    return 0;
}

/**
 * @note Address: 0x800F7124
 * @note Size: 0xE0
 *
 * Appended (exactly contiguous with WriteUART1 above). Same inline-
 * TRKWriteUARTN pattern as TRKReadUARTPoll's inline TRKReadUARTN above -
 * no standalone symbol exists for it either.
 *
 * CLOSED 2026-09-04: true 100% (raw_bytes_match confirmed), in 3 stacked
 * fixes on top of TRKReadUARTPoll's struct-overlay fix above:
 * 1. Same per-field-macro-defeats-CSE root cause as TRKReadUARTPoll -
 *    switching to the `TRKUartRxState *rx` struct overlay let MWCC
 *    recognize `gWriteBuf[gWritePos] = 0; gWritePos++;` as a real
 *    register-promotable induction variable, which in turn (unexpectedly)
 *    unlocked the exact 8x-unrolled mtctr/bdnz zero-fill idiom retail has -
 *    the "auto-unroller doesn't trigger" symptom documented elsewhere in
 *    this project (AllocTask.c/SongBankTable.c) was actually a downstream
 *    SYMPTOM of the aliasing-through-a-raw-macro problem here, not an
 *    independent unroller limitation: once `pos` is a plain register-local
 *    induction variable (hoisted via `s32 pos = rx->writePos;` before the
 *    loop, written back via `rx->writePos = pos;` after), the unroller
 *    engages on its own, no pragma/attribute needed.
 * 2. The post-loop writeback and the post-`gDBCommTable.write_func()` call
 *    reset both need a FRESH `(TRKUartRxState *) lbl_8026D808` cast (or
 *    the even plainer `*(s32 *) lbl_8026D808 = 0`) rather than reusing the
 *    entry-computed `rx` pointer - MWCC's CSE will otherwise keep the
 *    whole struct pointer alive in a callee-saved register across the
 *    `gDBCommTable.write_func` indirect call just to save re-deriving it
 *    (address values survive any call, so this is legal, just not what
 *    retail's compile chose) or across the unroll loop's own body,
 *    costing exactly the same "wrong-register-alive-across-a-gap" shape
 *    as [[kero_register_tiebreak_playbook]]'s general call-arg/gap lever.
 * 3. Once the shape matched, only a genuine call-argument/statement-order
 *    tie remained in the trailing `(writeErr==0)?0:-1` idiom shared with
 *    `gWritePos=0` - capturing the call's result into its own named
 *    `writeErr` local FIRST, computing `readErr` from it SECOND, and only
 *    THEN resetting `gWritePos` (moving the reset to be the LAST statement
 *    instead of the middle one) matched retail's real instruction order
 *    exactly. This project's declaration/statement-order levers apply to
 *    inlined-callee code exactly as they do to hand-written code.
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
