#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* real SDK data, verbatim (projectPiki/pikmin2's own
 * MetroTRK/memmap.h) - a single all-encompassing range, which is why
 * TRKValidMemory32's real compiled size (0x124) is much smaller than
 * pikmin2's own listed size (0x2A4): with sizeof(gTRKMemMap)/sizeof(memRange)
 * a compile-time constant 1, -O4 fully unrolls the for loop to a single
 * pass instead of pikmin2's build unrolling more entries. */
const memRange gTRKMemMap[1] = { { (u8 *)0, (u8 *)-1, TRUE, TRUE } };

/* real total size 0x10 confirmed via symbols.txt/disasm; only the fields
 * this function actually touches (exceptionDetected@0xd) are named, the
 * rest (StopInfo_PPC exceptionInfo@0x0/inTRK@0xc) is unconfirmed-shape
 * padding here - other files use a raw u8[0x10] + hex offsets instead
 * (see targimpl_4.c), this file needs a real struct so a plain C struct
 * assignment reproduces the confirmed 4-word inline copy/restore. */
typedef struct TRKExceptionStatus {
    u8 pad0[0xd];
    u8 exceptionDetected;
    u8 pad0e[2];
} TRKExceptionStatus;

extern TRKExceptionStatus gTRKExceptionStatus;
extern u8 gTRKCPUState[0x430];

/**
 * CLOSED 2026-09-05: true 100% (raw_bytes_match confirmed, full DOL link
 * verified). Running this through m2c (per this project's standing rule
 * - should have been step one, not a hand-disasm-first guess) confirmed
 * the real control flow has NO loop at all: direct gTRKMemMap[0] access.
 * But writing it that way self-recursively inlined under -O4's default
 * inlining heuristics (ballooning to 1176 bytes) since a small loopless
 * self-recursive function reads as trivially inlinable; `#pragma
 * dont_inline on` (this project's existing fix for the same class of
 * problem elsewhere, e.g. DBGReadStatus) suppresses that - but ALSO,
 * unexpectedly, keeping pikmin2's literal `for` loop (with dont_inline)
 * compiles closer to real (288 vs the loop-free version's 240, which
 * over-eagerly constant-folds away the readable/writeable checks since
 * gTRKMemMap[0]'s fields are compile-time-known TRUE/TRUE - the loop
 * form defeats that fold). The final remaining 48-raw-diff gap (a single
 * `clrlwi`/`cmplwi` byte-mask instruction-selection asymmetry between the
 * 2 halves of the OR'd readWriteable condition) was fixed by an explicit
 * `(u8) readWriteable` cast at EACH comparison site, not by changing the
 * parameter's own declared type - an earlier attempt had tried declaring
 * the whole parameter `u8` instead of `ValidMemoryOptions` and found no
 * change, which is a genuinely different, weaker lever: with `-enum int`
 * project-wide, a `u8`-typed parameter still arrives sign/zero-extended
 * into a full register with no narrower storage to force a real load-and-
 * mask, so nothing forces MWCC to emit a mask when it can prove the
 * comparison is safe on the full word. An explicit per-comparison cast
 * instead tells MWCC the COMPARISON itself must observe only the low
 * byte, which is what actually forces the real `clrlwi`/`cmplwi` byte-
 * truncate-then-compare shape retail has (and retail's asymmetry - a
 * combined record-form `clrlwi.`+`bne` for the first comparison, a
 * separate `clrlwi`+`cmplwi`+`bne` for the second - falls out naturally
 * once both are truncate-compared, no manual asymmetry needed in C).
 */
#pragma dont_inline on
DSError TRKValidMemory32(const void *addr, u32 length, ValidMemoryOptions readWriteable) {
    DSError err = DS_InvalidMemory;
    const u8 *start;
    const u8 *end;
    s32 i;

    start = (const u8 *)addr;
    end = ((const u8 *)addr + (length - 1));

    if (end < start)
        return DS_InvalidMemory;

    for (i = 0; (i < (s32)(sizeof(gTRKMemMap) / sizeof(memRange))); i++) {
        if ((start <= (const u8 *)gTRKMemMap[i].end) && (end >= (const u8 *)gTRKMemMap[i].start)) {
            if ((((u8) readWriteable == VALIDMEM_Readable) && !gTRKMemMap[i].readable)
                || (((u8) readWriteable == VALIDMEM_Writeable) && !gTRKMemMap[i].writeable)) {
                err = DS_InvalidMemory;
            } else {
                err = DS_NoError;

                if (start < (const u8 *)gTRKMemMap[i].start)
                    err = TRKValidMemory32(start, (u32)((const u8 *)gTRKMemMap[i].start - start), readWriteable);

                if ((err == DS_NoError) && (end > (const u8 *)gTRKMemMap[i].end))
                    err = TRKValidMemory32((const u8 *)gTRKMemMap[i].end, (u32)(end - (const u8 *)gTRKMemMap[i].end), readWriteable);
            }

            break;
        }
    }

    return err;
}
#pragma dont_inline reset

/* True 100% (raw_bytes_match confirmed). tempExceptionStatus's save/restore
 * is a genuine 4-word struct copy in the real compiled output (confirmed
 * via disasm), reproduced here via a real struct assignment rather than
 * this project's usual raw u8[0x10] + hex-offset convention for this
 * global (see targimpl_4.c) - a memcpy() call risks not inlining the same
 * way. gTRKCPUState.Extended1.MSR is at real offset 0x1f8 (confirmed via
 * disasm, not the nested-struct-arithmetic value - see
 * kero_pikmin2_port_worklist memory for why hand computation is off by 4
 * bytes for this struct). Needed -use_lmw_stmw on (file-level extra_cflags
 * in configure.py) to get retail's inline stmw/lmw prologue/epilogue
 * instead of MWCC's default _savegpr_25/_restgpr_25 runtime-helper calls. */
DSError TRKTargetAccessMemory(void *data, u32 start, u32 *length, MemoryAccessOptions accessOptions, BOOL read) {
    DSError error;
    u32 uVar5;
    void *addr;
    u32 param4;
    TRKExceptionStatus tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = FALSE;

    addr = (void *)TRKTargetTranslate(start);
    error = TRKValidMemory32(addr, *length, read == FALSE);

    if (error != DS_NoError) {
        *length = 0;
    } else {
        uVar5 = __TRK_get_MSR();
        param4 = uVar5 | (*(u32 *)(gTRKCPUState + 0x1f8) & 0x10);

        if (read) {
            TRK_ppc_memcpy(data, addr, *length, uVar5, param4);
        } else {
            TRK_ppc_memcpy(addr, data, *length, param4, uVar5);
            TRK_flush_cache((u32)addr, *length);
            if ((void *)start != addr) {
                TRK_flush_cache(start, *length);
            }
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = DS_CWDSException;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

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
 * Sandwiched between TRKValidMemory32 and InitMetroTRK. Real name/
 * prototype confirmed 2026-09-10 via ac-decomp's own TRK_MINNOW_DOLPHIN/
 * targsupp.s (`TRKAccessFile: twui r0, 0x0 / blr` - the same
 * unconditional-trap "unimplemented on this SDK build" stub, and
 * include/TRK_MINNOW_DOLPHIN/trk.h's own confirmed C prototype) - one
 * of 4 byte-identical siblings at 0x800F69E0/E8/F0/F8, matching
 * ac-decomp's own 4-symbol source order exactly (TRKAccessFile/
 * TRKOpenFile/TRKCloseFile/TRKPositionFile). Appended here (address-
 * contiguous, was its own file TRK_MINNOW_DOLPHIN/Portable/
 * targimpl_9.c before this contiguity was confirmed). No confirmed
 * Kero caller for this one specifically.
 */
ASM u32 TRKAccessFile(u32 cmd, u32 handle, u32 *count, u8 *buffer) {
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
 * Byte-identical sibling of TRKAccessFile - see that function's own
 * comment. No confirmed C-level prototype for this one in either
 * codebase, kept void(void).
 */
ASM void TRKOpenFile(void) {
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
 * Byte-identical sibling of TRKAccessFile - see that function's own
 * comment. Called from __close_console (formerly fn_800F73F8,
 * identified via MSL/uart_console_io.c's own cross-reference-decomp
 * investigation as the MSL __files[] console device's `close` handler
 * - fittingly unimplemented, since a debug console can't really be
 * closed) with r3=DSMSG_CloseFile and r4=handle, with the return
 * value classified into 0-3 afterward.
 */
ASM u32 TRKCloseFile(MessageCommandID cmd, u32 handle) {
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
 * Byte-identical sibling of TRKAccessFile - see that function's own
 * comment. No confirmed C-level prototype for this one in either
 * codebase, kept void(void).
 */
ASM void TRKPositionFile(void) {
#ifdef __MWERKS__ // clang-format off
    nofralloc
    twi 31, r0, 0
    blr
#endif // clang-format on
}
