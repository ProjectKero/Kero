#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

#ifndef offsetof
#define offsetof(type, memb) ((u32) & ((type *)0)->memb)
#endif

typedef struct FSTEntry {
    /* 0x0 */ u32 isDirAndStringOff;
    /* 0x4 */ u32 parentOrPosition;
    /* 0x8 */ u32 nextEntryOrLength;
} FSTEntry;

/* real globals, addresses confirmed via disasm - left extern (not defined
 * here), same safe pattern as __piReg/__cpReg elsewhere. */
extern OSBootInfo *BootInfo;
extern FSTEntry *FstStart;
extern char *FstStringStart;
extern u32 MaxEntryNum;
extern u32 currentDirectory;
extern u32 __DVDLongFileNameFlag;
extern OSThreadQueue __DVDThreadQueue;

#define entryIsDir(i) (((FstStart[i].isDirAndStringOff & 0xFF000000) == 0) ? FALSE : TRUE)
#define stringOff(i) (FstStart[i].isDirAndStringOff & ~0xFF000000)
#define parentDir(i) (FstStart[i].parentOrPosition)
#define nextDir(i) (FstStart[i].nextEntryOrLength)
#define filePosition(i) (FstStart[i].parentOrPosition)
#define fileLength(i) (FstStart[i].nextEntryOrLength)

#define RoundUp32KB(x) (((u32)(x) + 32 * 1024 - 1) & ~(32 * 1024 - 1))
#define Is32KBAligned(x) (((u32)(x) & (32 * 1024 - 1)) == 0)

void __DVDFSInit(void) {
    BootInfo = (OSBootInfo *)OSPhysicalToCached(0);
    FstStart = (FSTEntry *)BootInfo->fst_location;

    if (FstStart) {
        MaxEntryNum = FstStart[0].nextEntryOrLength;
        FstStringStart = (char *)&(FstStart[MaxEntryNum]);
    }
}

/* Real name/behavior unconfirmed (still fn_800F91D8 elsewhere in this
 * project) - called exactly like pikmin2's isSame() calls tolower() on
 * both operands, matches this call shape/args (single-byte in, sign-
 * extended int-in-register out). Not independently renamed here - out of
 * this task's scope. */
extern s32 fn_800F91D8(s32 c);

static BOOL isSame(const char *path, const char *string) {
    while (*string != '\0') {
        if (fn_800F91D8(*path++) != fn_800F91D8(*string++)) {
            return FALSE;
        }
    }

    if ((*path == '/') || (*path == '\0')) {
        return TRUE;
    }

    return FALSE;
}

/**
 * @note Address: 0x800D7EDC
 * @note Size: 0x2F4
 * @note Match: 100.00% (fuzzy)
 */
s32 DVDConvertPathToEntrynum(char *pathPtr) {
    const char *ptr;
    char *stringPtr;
    BOOL isDir;
    u32 length;
    u32 dirLookAt;
    u32 i;
    const char *origPathPtr = pathPtr;
    const char *extentionStart;
    BOOL illegal;
    BOOL extention;

    dirLookAt = currentDirectory;

    while (1) {
        if (*pathPtr == '\0') {
            return (s32)dirLookAt;
        } else if (*pathPtr == '/') {
            dirLookAt = 0;
            pathPtr++;
            continue;
        } else if (*pathPtr == '.') {
            if (*(pathPtr + 1) == '.') {
                if (*(pathPtr + 2) == '/') {
                    dirLookAt = parentDir(dirLookAt);
                    pathPtr += 3;
                    continue;
                } else if (*(pathPtr + 2) == '\0') {
                    return (s32)parentDir(dirLookAt);
                }
            } else if (*(pathPtr + 1) == '/') {
                pathPtr += 2;
                continue;
            } else if (*(pathPtr + 1) == '\0') {
                return (s32)dirLookAt;
            }
        }

        if (__DVDLongFileNameFlag == 0) {
            extention = FALSE;
            illegal = FALSE;

            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++) {
                if (*ptr == '.') {
                    if ((ptr - pathPtr > 8) || (extention == TRUE)) {
                        illegal = TRUE;
                        break;
                    }
                    extention = TRUE;
                    extentionStart = ptr + 1;
                } else if (*ptr == ' ') {
                    illegal = TRUE;
                }
            }

            if ((extention == TRUE) && (ptr - extentionStart > 3)) {
                illegal = TRUE;
            }

            if (illegal) {
                OSPanic("dvdfs.c", 387,
                        "DVDConvertEntrynumToPath(possibly DVDOpen or DVDChangeDir or DVDOpenDir): "
                        "specified directory or file (%s) doesn't match standard 8.3 format. This is a "
                        "temporary restriction and will be removed soon\n",
                        origPathPtr);
            }
        } else {
            for (ptr = pathPtr; (*ptr != '\0') && (*ptr != '/'); ptr++)
                ;
        }

        isDir = (*ptr == '\0') ? FALSE : TRUE;
        length = (u32)(ptr - pathPtr);

        ptr = pathPtr;

        for (i = dirLookAt + 1; i < nextDir(dirLookAt); i = entryIsDir(i) ? nextDir(i) : (i + 1)) {
            if ((entryIsDir(i) == FALSE) && (isDir == TRUE)) {
                continue;
            }

            stringPtr = FstStringStart + stringOff(i);

            if (isSame(ptr, stringPtr) == TRUE) {
                goto next_hier;
            }
        }

        return -1;

    next_hier:
        if (!isDir) {
            return (s32)i;
        }

        dirLookAt = i;
        pathPtr += length + 1;
    }
}

/**
 * @note Address: 0x800D81D0
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 */
BOOL DVDOpen(char *fileName, DVDFileInfo *fileInfo) {
    s32 entry;
    char currentDir[128];

    entry = DVDConvertPathToEntrynum(fileName);

    if (0 > entry) {
        DVDGetCurrentDir(currentDir, 128);
        OSReport("Warning: DVDOpen(): file '%s' was not found under %s.\n", fileName, currentDir);
        return FALSE;
    }

    if (entryIsDir(entry)) {
        return FALSE;
    }

    fileInfo->startAddr = filePosition(entry);
    fileInfo->length = fileLength(entry);
    fileInfo->callback = (DVDCallback)NULL;
    fileInfo->cBlock.state = DVD_STATE_END;

    return TRUE;
}

/**
 * @note Address: 0x800D8298
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Real identity of the former "fn_800D8298" auto-integrated placeholder
 * (dolphin/sweep/sweep_800D8298.c, folded in here - address-contiguous
 * with DVDOpen above): exact 0x24-byte size match against pikmin2's real
 * DVDClose, `DVDClose(fileInfo) { DVDCancel(&fileInfo->cBlock); return
 * TRUE; }` - since cBlock is DVDFileInfo's first field, `&fileInfo->cBlock`
 * is the same address as `fileInfo` itself, so the whole body compiles to
 * just forwarding the incoming pointer through to DVDCancel unchanged,
 * matching the placeholder's own observed "zero real body, one call,
 * return 1" shape (m2c had guessed a bogus `void fn_800D8298(void)` -
 * it happened to byte-match only because the real single caller left the
 * intended argument sitting un-clobbered in r3 the whole time).
 */
BOOL DVDClose(DVDFileInfo *fileInfo) {
    DVDCancel(&fileInfo->cBlock);
    return TRUE;
}

/**
 * @note Address: N/A (pikmin2)
 * @note Size: 0x38
 *
 * Real Dolphin SDK static helper, inlined below into entryToPath's own
 * single call site (no standalone address in pikmin2 either).
 */
static u32 myStrncpy(char *dest, char *src, u32 maxlen) {
    u32 i = maxlen;

    while ((i > 0) && (*src != 0)) {
        *dest++ = *src++;
        i--;
    }

    return (maxlen - i);
}

/**
 * @note Address: 0x800D82BC
 * @note Size: 0x160
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own static entryToPath - confirmed via
 * disasm cross-check (exact 0x160-byte size match, same recursive
 * self-call and myStrncpy inlining). Fills the previously-unclaimed gap
 * right after this file's own original end.
 */
static u32 entryToPath(u32 entry, char *path, u32 maxlen) {
    char *name;
    u32 loc;

    if (entry == 0) {
        return 0;
    }

    name = FstStringStart + stringOff(entry);

    loc = entryToPath(parentDir(entry), path, maxlen);

    if (loc == maxlen) {
        return loc;
    }

    *(path + loc++) = '/';

    loc += myStrncpy(path + loc, name, maxlen - loc);

    return loc;
}

/**
 * @note Address: 0x800D841C
 * @note Size: 0xC4
 * @note Match: 15.31% (fuzzy)
 *
 * Real verbatim port of pikmin2's own DVDGetCurrentDir. pikmin2's real
 * DVDGetCurrentDir is just a one-line wrapper around a separate static
 * DVDConvertEntrynumToPath (0x154 bytes there) - but DVDConvertEntrynumToPath
 * is static with only this one real call site, so -inline auto fully
 * inlines it here, producing one combined 0xC4-byte function instead of
 * two (confirmed via disasm: no `bl` to any DVDConvertEntrynumToPath-shaped
 * callee, just entryToPath's own call followed by the inlined logic).
 */
BOOL DVDGetCurrentDir(char *path, u32 maxlen) {
    s32 entrynum = (s32)currentDirectory;
    u32 loc;

    loc = entryToPath((u32)entrynum, path, maxlen);

    if (loc == maxlen) {
        path[maxlen - 1] = '\0';
        return FALSE;
    }

    if (entryIsDir(entrynum)) {
        if (loc == maxlen - 1) {
            path[loc] = '\0';
            return FALSE;
        }

        path[loc++] = '/';
    }

    path[loc] = '\0';
    return TRUE;
}

/* Confirmed real dvdfs.c content (not a Kero-specific wrapper) via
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
 * @note Match: 100.00% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100.00% (fuzzy)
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
 * @note Match: 100% (fuzzy)
 */
static void cbForReadSync(s32 result, DVDCommandBlock *block) {
    OSWakeupThread(&__DVDThreadQueue);
}

/* Real names/bodies confirmed via exact-size match (DVDPrepareStreamAsync
 * 0xEC, cbForPrepareStreamAsync 0x30 - both real bodies from ac-decomp/
 * tww's dvdfs.c, pikmin2's own copies are UNUSED stubs there) AND the 3
 * embedded OSPanic format strings read directly from the retail DOL at
 * lbl_80258A38+{0x1C8,0x230,0x288} all literally beginning
 * "DVDPrepareStreamAsync():..." (see lbl_80258B6C's own raw decode).
 * Kero's real OSPanic line numbers (1211/1221/1229, i.e. 0x4bb/0x4c5/0x4cd)
 * differ from ac-decomp/tww's own dvdfs.c source line numbers
 * (0x4A2/0x4AC/0x4B4) for this same function - a different file
 * layout/SDK point release, confirmed via direct disasm rather than
 * assumed from the reference. The first "out of file" range check uses
 * `<=` not the reference source's `<` (offset<=length), matching this
 * project's own already-landed DVDReadAsyncPrio's identical check above. */

static void cbForPrepareStreamAsync(s32 result, DVDCommandBlock *block);

/**
 * @note Address: 0x800D870C
 * @note Size: 0xEC
 * @note Match: 94.92%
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
 * @note Match: 100% (fuzzy)
 */
static void cbForPrepareStreamAsync(s32 result, DVDCommandBlock *block) {
    DVDFileInfo *fileInfo = (DVDFileInfo *)((char *)block - offsetof(DVDFileInfo, cBlock));

    if (fileInfo->callback) {
        (fileInfo->callback)(result, fileInfo);
    }
}
