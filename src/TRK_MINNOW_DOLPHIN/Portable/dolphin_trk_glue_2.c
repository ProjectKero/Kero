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

/* game/PersistentGameState.c's own raw .bss blobs - real ac-decomp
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
 * would split PersistentGameState.c's single contiguous .bss claim into
 * 2 pieces sandwiching this file's own claim, a genuine cyclic
 * link-order dependency (confirmed via a real `dtk dol split` failure
 * attempting exactly that - same architectural class as
 * dolphin_trk_impl.c's own documented lc_base gap). */
extern u8 lbl_8026D808[0x111C];
extern u8 lbl_8026E924[0x110C];
#define gWritePos (*(s32 *) (lbl_8026D808 + 0x0))
#define gReadPos (*(s32 *) (lbl_8026D808 + 0x4))
#define gReadCount (*(s32 *) (lbl_8026D808 + 0x8))
#define gReadBuf (lbl_8026D808 + 0x10)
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
 * NonMatching: real logic 100% confirmed correct via direct disasm cross-
 * check (every field offset, branch, and the read_func call's argument
 * shape all verified against retail byte-for-byte) - 42 raw diffs remain
 * (raw_bytes_match), all a single root cause: retail assigns the
 * lbl_8026D808 base pointer to r30 and the `arg0` parameter to r31, our
 * compile assigns the opposite (r31=base, r30=arg0) - a genuine MWCC -O4
 * register-allocation tie-break (same class extensively documented
 * elsewhere in this project, e.g. dolphin/os/OS.c's ClearArena), not a
 * source-shape bug. Tried: hoisting `gReadPos` into an explicit local
 * before the final `*arg0 = gReadBuf[gReadPos++]` (to match retail's
 * "compute new pos, store it, then use old pos" instruction order) - no
 * change. Not chased further past this.
 */
UARTError TRKReadUARTPoll(u8 *arg0) {
    UARTError readErr = 4;
    s32 cnt;

    if (gReadPos >= gReadCount) {
        gReadPos = 0;
        cnt = gReadCount = ((s32 (*)(void)) gDBCommTable.poll_func)();
        if (cnt > 0) {
            if (cnt > 0x110A) {
                gReadCount = 0x110A;
            }
            readErr = ((s32 (*)(void *, u32)) gDBCommTable.read_func)(gReadBuf, gReadCount) == 0 ? 0 : -1;
            if (readErr != 0) {
                gReadCount = 0;
            }
        }
    }
    if (gReadPos < gReadCount) {
        *arg0 = gReadBuf[gReadPos++];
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
    gWriteBuf[gWritePos++] = data;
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
 * NonMatching: real logic 100% confirmed correct via direct disasm
 * cross-check - 38 raw diffs remain (raw_bytes_match), dominant cause is
 * retail's real 8x-unrolled zero-fill loop (mtctr/bdnz idiom over the
 * `while (gWritePos < 0x800) gWriteBuf[gWritePos++] = 0;` zero-fill) not
 * reproduced from the identical literal source - same well-established
 * "MWCC auto-unroller doesn't trigger the same way from a fresh
 * single-file compile" class documented extensively elsewhere in this
 * project (e.g. game/AllocTask.c, game/SongBankTable.c). Tried an
 * equivalent `for (; gWritePos < 0x800; gWritePos++)` rewrite (the style
 * that DOES trigger the unroller for game/DrawUnrolledDescendingTriStream.c's
 * counted loop) - no change here, since this loop's bound is a global's
 * current runtime value compared to a constant, not a simple `for(i=0;
 * i<count;i++)` shape. Same register-allocation tie-break as
 * TRKReadUARTPoll (r30/r31 swapped vs retail) also present underneath the
 * unroll gap. Not chased further past this.
 */
UARTError WriteUARTFlush(void) {
    UARTError readErr = 0;

    while (gWritePos < 0x800) {
        gWriteBuf[gWritePos] = 0;
        gWritePos++;
    }
    if (gWritePos != 0) {
        readErr = ((s32 (*)(void *, u32)) gDBCommTable.write_func)(gWriteBuf, gWritePos) == 0 ? 0 : -1;
        gWritePos = 0;
    }

    return readErr;
}
