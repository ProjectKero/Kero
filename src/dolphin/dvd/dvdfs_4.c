#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

#ifndef offsetof
#define offsetof(type, memb) ((u32) & ((type *)0)->memb)
#endif

/* Own file rather than merged into dvdfs_2.c - not address-contiguous with
 * it (0x800D870C vs 0x800D84E0-0x800D870C ends exactly at this file's
 * start, but fn_800D87F8 immediately follows within THIS file's own
 * range, whereas the byte before dvdfs_2.c's start (0x800D7EDC-0x800D8298)
 * is dvdfs_3.c instead). Real names/bodies confirmed via exact-size match
 * (DVDPrepareStreamAsync 0xEC, cbForPrepareStreamAsync 0x30 - both real
 * bodies from ac-decomp/tww's dvdfs.c, pikmin2's own copies are UNUSED
 * stubs there) AND the 3 embedded OSPanic format strings read directly
 * from the retail DOL at lbl_80258A38+{0x1C8,0x230,0x288} all literally
 * beginning "DVDPrepareStreamAsync():..." (see lbl_80258B6C's own raw
 * decode). Kero's real OSPanic line numbers (1211/1221/1229, i.e.
 * 0x4bb/0x4c5/0x4cd) differ from ac-decomp/tww's own dvdfs.c source line
 * numbers (0x4A2/0x4AC/0x4B4) for this same function - a different file
 * layout/SDK point release, confirmed via direct disasm rather than
 * assumed from the reference. The first "out of file" range check uses
 * `<=` not the reference source's `<` (offset<=length), matching this
 * project's own already-landed DVDReadAsyncPrio's identical check in
 * dvdfs_2.c. */

#define RoundUp32KB(x) (((u32)(x) + 32 * 1024 - 1) & ~(32 * 1024 - 1))
#define Is32KBAligned(x) (((u32)(x) & (32 * 1024 - 1)) == 0)

static void cbForPrepareStreamAsync(s32 result, DVDCommandBlock *block);

/**
 * @note Address: 0x800D870C
 * @note Size: 0xEC
 */
BOOL DVDPrepareStreamAsync(DVDFileInfo *fileInfo, u32 length, u32 offset, DVDCallback callback) {
    u32 start;

    start = fileInfo->startAddr + offset;

    if (!Is32KBAligned(start)) {
        OSPanic("dvdfs.c", 1211,
                "DVDPrepareStreamAsync(): Specified start address (filestart(0x%x) + offset(0x%x)) is "
                "not 32KB aligned",
                fileInfo->startAddr, offset);
    }

    if (length == 0) {
        length = fileInfo->length - offset;
    }

    if (!Is32KBAligned(length)) {
        OSPanic("dvdfs.c", 1221, "DVDPrepareStreamAsync(): Specified length (0x%x) is not a multiple of 32768(32*1024)",
                length);
    }

    if (!((offset <= fileInfo->length) && (offset + length <= fileInfo->length))) {
        OSPanic("dvdfs.c", 1229, "DVDPrepareStreamAsync(): The area specified (offset(0x%x), length(0x%x)) is out of "
                                 "the file",
                offset, length);
    }

    fileInfo->callback = callback;
    return DVDPrepareStreamAbsAsync(&fileInfo->cBlock, length, fileInfo->startAddr + offset, cbForPrepareStreamAsync);
}

/**
 * @note Address: 0x800D87F8
 * @note Size: 0x30
 */
static void cbForPrepareStreamAsync(s32 result, DVDCommandBlock *block) {
    DVDFileInfo *fileInfo = (DVDFileInfo *)((char *)block - offsetof(DVDFileInfo, cBlock));

    if (fileInfo->callback) {
        (fileInfo->callback)(result, fileInfo);
    }
}
