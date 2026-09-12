#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

#ifndef offsetof
#define offsetof(type, memb) ((u32) & ((type *)0)->memb)
#endif

extern OSThreadQueue __DVDThreadQueue;

/* Own file rather than merged into dvdfs.c - not address-contiguous with it
 * (0x800D84E0 vs 0x800D7EA4-0x800D7EDC); dolphin/dvd/dvdfs_3.c (extended to
 * 0x800D84E0, now also covering DVDConvertPathToEntrynum/DVDOpen/DVDClose/
 * entryToPath/DVDGetCurrentDir) fills the gap between them. Confirmed real
 * dvdfs.c content (not a Kero-specific wrapper) via
 * this file's own embedded OSPanic strings, read directly from the retail
 * DOL: "dvdfs.c" (lbl_8029BE40), "DVDReadAsync(): specified area is out of
 * the file  " (lbl_80258B38, DVDReadAsyncPrio's own checks) and "DVDRead():
 * specified area is out of the file  " (lbl_80258B6C, DVDReadPrio's own
 * checks) - both OSErrorLine(line, msg) call sites embed the exact same
 * line numbers (750/756/820/826) as pikmin2's own literal dvdfs.c source,
 * confirmed via m2c before writing. Real names, signatures and field
 * offsets (DVDFileInfo.startAddr/length/callback at 0x30/0x34/0x38) all
 * cross-checked against pikmin2's dvdfs.c and dvd.h.
 *
 * The OSPanic calls below use fresh inline string literals (matching
 * pikmin2's own literal OSErrorLine(line, msg) source and dvd.c's own
 * established `OSPanic("dvd.c", 650, "...")` convention for this exact
 * situation), NOT extern references to the pre-existing lbl_80258B38/
 * lbl_80258B6C/lbl_8029BE40 bytes - tried the extern-reference form first
 * since those real strings already exist in the still-unclaimed
 * auto_05_80258A20_data/auto_07_8029BC40_sdata blobs, but MWCC's `-str
 * reuse` correctly recognizes both of a function's two calls as the exact
 * same extern global address and hoists/reuses ONE materialization instead
 * of retail's real independent one-per-call-site materialization (real
 * disasm at both 0x8012e5a0 and 0x8012e88c shows 2 separate `lis`+`addi`
 * pairs, not 1) - shrinks the function by 8 bytes (0xB8 vs the real 0xC0)
 * and cascades into dozens of spurious raw-byte diffs. Plain string
 * literals (distinct compiler-visible literal instances, even though
 * byte-identical text) don't get hoisted the same way and reproduce the
 * real instruction count/size exactly; the only residual is that MWCC then
 * gives the fresh literal its own new .data address rather than resolving
 * to the pre-existing lbl_ symbols' real one - a real, but genuinely
 * not-independently-fixable-per-function "string pool position" gap, same
 * class already accepted elsewhere in this exact cluster (see fstload.c's
 * own comment on its OSReport format string, and dvd_4.c/DVDInit's "load
 * fst\n" string, both landing in a different anonymous string-pool slot
 * than retail for the same structural reason). */

static void cbForReadAsync(s32 result, DVDCommandBlock *block);
static void cbForReadSync(s32 result, DVDCommandBlock *block);

/**
 * @note Address: 0x800D84E0
 * @note Size: 0xC0
 */
BOOL DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio) {
    if (!((0 <= offset) && ((u32)offset <= fileInfo->length))) {
        OSPanic("dvdfs.c", 750, "DVDReadAsync(): specified area is out of the file  ");
    }

    if (!((0 <= offset + length) && ((u32)(offset + length) < fileInfo->length + DVD_MIN_TRANSFER_SIZE))) {
        OSPanic("dvdfs.c", 756, "DVDReadAsync(): specified area is out of the file  ");
    }

    fileInfo->callback = callback;
    DVDReadAbsAsyncPrio(&fileInfo->cBlock, addr, length, (s32)(fileInfo->startAddr + offset), cbForReadAsync, prio);

    return TRUE;
}

/**
 * @note Address: 0x800D85A0
 * @note Size: 0x30
 */
static void cbForReadAsync(s32 result, DVDCommandBlock *block) {
    DVDFileInfo *fileInfo = (DVDFileInfo *)((char *)block - offsetof(DVDFileInfo, cBlock));

    if (fileInfo->callback) {
        (fileInfo->callback)(result, fileInfo);
    }
}

/**
 * @note Address: 0x800D85D0
 * @note Size: 0x118
 */
s32 DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio) {
    DVDCommandBlock *block;
    BOOL enabled;
    s32 state;
    s32 retVal;

    if (!((0 <= offset) && ((u32)offset <= fileInfo->length))) {
        OSPanic("dvdfs.c", 820, "DVDRead(): specified area is out of the file  ");
    }

    if (!((0 <= offset + length) && ((u32)(offset + length) < fileInfo->length + DVD_MIN_TRANSFER_SIZE))) {
        OSPanic("dvdfs.c", 826, "DVDRead(): specified area is out of the file  ");
    }

    block = &fileInfo->cBlock;

    if (DVDReadAbsAsyncPrio(block, addr, length, (s32)(fileInfo->startAddr + offset), cbForReadSync, prio) == FALSE) {
        return -1;
    }

    enabled = OSDisableInterrupts();

    for (;;) {
        state = ((volatile DVDCommandBlock *)block)->state;

        if (state == DVD_STATE_END) {
            retVal = (s32)block->transferred_size;
            break;
        }
        if (state == DVD_STATE_FATAL_ERROR) {
            retVal = DVD_RESULT_FATAL_ERROR;
            break;
        }
        if (state == DVD_STATE_CANCELED) {
            retVal = DVD_RESULT_CANCELED;
            break;
        }

        OSSleepThread(&__DVDThreadQueue);
    }

    OSRestoreInterrupts(enabled);
    return retVal;
}

/**
 * @note Address: 0x800D86E8
 * @note Size: 0x24
 */
static void cbForReadSync(s32 result, DVDCommandBlock *block) {
    OSWakeupThread(&__DVDThreadQueue);
}
