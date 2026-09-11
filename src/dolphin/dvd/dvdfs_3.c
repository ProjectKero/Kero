#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>

/* Own file rather than merged into dvdfs_2.c - not address-contiguous with
 * it (0x800D7EDC vs 0x800D84E0-0x800D870C); fn_800D841C (real name still
 * unconfirmed) sits unclaimed in the gap between this file's end and
 * dvdfs_2.c's start. Real names/bodies confirmed via exact-size + exact
 * embedded-string cross-check against pikmin2's dvdfs.c (DVDConvertPathToEntrynum
 * 0x2F4 bytes both builds, DVDOpen 0xC8 bytes both builds - see
 * kero_pikmin2_sdk_match memory) - this project's real symbols.txt entries
 * for these two ("fn_800D7EDC"/"MaybeFindStreamFileInfo") were placeholder
 * names pending this confirmation. */

typedef struct FSTEntry {
    /* 0x0 */ u32 isDirAndStringOff;
    /* 0x4 */ u32 parentOrPosition;
    /* 0x8 */ u32 nextEntryOrLength;
} FSTEntry;

extern FSTEntry *FstStart;
extern char *FstStringStart;
extern u32 currentDirectory;
extern u32 __DVDLongFileNameFlag;

#define entryIsDir(i) (((FstStart[i].isDirAndStringOff & 0xFF000000) == 0) ? FALSE : TRUE)
#define stringOff(i) (FstStart[i].isDirAndStringOff & ~0xFF000000)
#define parentDir(i) (FstStart[i].parentOrPosition)
#define nextDir(i) (FstStart[i].nextEntryOrLength)
#define filePosition(i) (FstStart[i].parentOrPosition)
#define fileLength(i) (FstStart[i].nextEntryOrLength)

/* Real name/behavior unconfirmed (still fn_800F91D8 elsewhere in this
 * project) - called exactly like pikmin2's isSame() calls tolower() on
 * both operands, matches this call shape/args (single-byte in, sign-
 * extended int-in-register out). Not independently renamed here - out of
 * this task's scope. */
extern s32 fn_800F91D8(s32 c);

/* real name/body unconfirmed (still unclaimed, out of this file's scope) -
 * exact-size match (0xC4) against pikmin2's DVDGetCurrentDir strongly
 * suggests that's what this is, but not independently confirmed against
 * disasm the way the rest of this file's functions were, so left under
 * its placeholder name rather than assumed. */
extern BOOL fn_800D841C(char *path, u32 maxLength);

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
 */
BOOL DVDOpen(char *fileName, DVDFileInfo *fileInfo) {
    s32 entry;
    char currentDir[128];

    entry = DVDConvertPathToEntrynum(fileName);

    if (0 > entry) {
        fn_800D841C(currentDir, 128);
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
