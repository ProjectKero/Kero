/* The SDK's DVD library for the Wii build: files are read out of the
 * player's own disc image, an .iso in the game's folder on the SD card or
 * USB drive, or else from the disc in the drive.
 *
 * Reads made asynchronously are done in order by a reader thread, which
 * calls each one's callback when it is done, as the drive's interrupt does
 * on the GameCube. The music the GameCube streams from the disc is decoded
 * and mixed into the game's sound output instead (wii_audio.c). */
#include <dirent.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <dolphin/os/OSMessage.h>
#include <dolphin/os/OSMutex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "port.h"
#include "wii.h"
#include "wii_sys.h"

/* The disc image's file system table, as it is on the disc. */
typedef struct FstEntry {
    u32 typeAndName; /* the top byte is 1 for a folder; the rest, the name's offset */
    u32 offset;      /* a file's offset in the image, or a folder's parent */
    u32 length;      /* a file's length, or the index past a folder's last entry */
} FstEntry;

#define FST_IS_FOLDER(entry) (((entry)->typeAndName >> 24) != 0)

static FILE *sDisc;
static BOOL sFromDrive;
static OSMutex sDiscMutex;
static FstEntry *sFst;
static u32 sFstCount;
static const char *sNames;
static DVDDiskID sDiskID ATTRIBUTE_ALIGN(32);

/* Reads `length` bytes at `offset` in the image or on the disc, with no
 * lock taken. Returns the count read, or -1. */
static s32 SourceRead(void *addr, s32 length, u32 offset) {
    if (sFromDrive) {
        return WiiDriveRead(addr, length, offset);
    }
    if (fseek(sDisc, (off_t) offset, SEEK_SET) != 0) {
        return -1;
    }
    return (s32) fread(addr, 1, (size_t) length, sDisc);
}

/* Reads `length` bytes at `offset` on the disc. Returns the count read, or
 * -1. */
static s32 DiscRead(void *addr, s32 length, u32 offset) {
    s32 read;

    OSLockMutex(&sDiscMutex);
    read = SourceRead(addr, length, offset);
    OSUnlockMutex(&sDiscMutex);
    /* The drive writes to memory directly, so what it read is never left in
     * the CPU's cache: the GPU and the DSP read these buffers too. */
    if (read > 0) {
        DCFlushRange(addr, (u32) read);
    }
    return read;
}

/* Reads the disc's header and file system table, if it is this game's disc. */
static BOOL ReadDiscLayout(void) {
    u8 header[0x430];
    u32 fstOffset;
    u32 fstLength;

    if (SourceRead(header, sizeof(header), 0) != sizeof(header) || memcmp(header, "GKRE", 4) != 0) {
        return FALSE;
    }
    memcpy(&sDiskID, header, sizeof(sDiskID));
    memcpy(&fstOffset, header + 0x424, sizeof(fstOffset));
    memcpy(&fstLength, header + 0x428, sizeof(fstLength));
    free(sFst);
    sFst = malloc(fstLength);
    if (sFst == NULL || SourceRead(sFst, (s32) fstLength, fstOffset) != (s32) fstLength) {
        return FALSE;
    }
    sFstCount = sFst[0].length;
    sNames = (const char *) &sFst[sFstCount];
    return TRUE;
}

/* Opens the image at `path` if it is this game's disc. */
static BOOL TryImage(const char *path) {
    sDisc = fopen(path, "rb");
    if (sDisc == NULL) {
        return FALSE;
    }
    if (!ReadDiscLayout()) {
        fclose(sDisc);
        sDisc = NULL;
        return FALSE;
    }
    PortLog("disc: %s", path);
    return TRUE;
}

/* Uses the disc in the drive if it is this game's. */
static BOOL TryDrive(void) {
    u8 id[32];

    if (!WiiDriveOpen(id)) {
        PortLog("disc: no disc in the drive");
        return FALSE;
    }
    if (memcmp(id, "GKRE", 4) != 0) {
        PortLog("disc: the drive's disc is %.6s, not GKRE", (const char *) id);
        return FALSE;
    }
    sFromDrive = TRUE;
    if (!ReadDiscLayout()) {
        sFromDrive = FALSE;
        return FALSE;
    }
    PortLog("disc: the drive");
    return TRUE;
}

static BOOL HasImageExtension(const char *name) {
    const char *dot = strrchr(name, '.');

    return dot != NULL && (strcasecmp(dot, ".iso") == 0 || strcasecmp(dot, ".gcm") == 0);
}

void WiiOpenDisc(void) {
    const char *folder = WiiSysAppFolder();
    DIR *dir;

    OSInitMutex(&sDiscMutex);
    if (folder != NULL && (dir = opendir(folder)) != NULL) {
        struct dirent *entry;

        while (sDisc == NULL && (entry = readdir(dir)) != NULL) {
            char path[512];

            if (HasImageExtension(entry->d_name)) {
                snprintf(path, sizeof(path), "%s/%s", folder, entry->d_name);
                TryImage(path);
            }
        }
        closedir(dir);
    }
    if (sDisc == NULL && !TryDrive()) {
        char message[512];

        snprintf(message, sizeof(message),
                 "No Ribbit King disc was found.\n\n"
                 "Put your Ribbit King disc (USA) in the drive, or copy\n"
                 "your own disc image as an .iso file into\n%s/",
                 folder != NULL ? folder : "the apps/kero folder");
        WiiSysFatal(message);
    }
}

/* The FST index of `path` (relative to the disc's root), or -1. */
static s32 FindEntry(const char *path) {
    u32 dir = 0;
    u32 i = 1;

    while (*path == '/') {
        path++;
    }
    while (*path != '\0') {
        const char *slash = strchr(path, '/');
        size_t length = slash != NULL ? (size_t) (slash - path) : strlen(path);
        u32 end = sFst[dir].length;
        BOOL found = FALSE;

        while (i < end) {
            const FstEntry *entry = &sFst[i];
            const char *name = sNames + (entry->typeAndName & 0xFFFFFF);

            if (strncasecmp(name, path, length) == 0 && name[length] == '\0') {
                found = TRUE;
                break;
            }
            i = FST_IS_FOLDER(entry) ? entry->length : i + 1;
        }
        if (!found) {
            return -1;
        }
        if (slash == NULL) {
            return (s32) i;
        }
        if (!FST_IS_FOLDER(&sFst[i])) {
            return -1;
        }
        dir = i;
        i++;
        path = slash + 1;
        while (*path == '/') {
            path++;
        }
    }
    return (s32) dir;
}

/* --- Files ----------------------------------------------------------------- */

void DVDInit(void) {}

int DVDSetAutoFatalMessaging(BOOL enable) {
    (void) enable;
    return 0;
}

BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo) {
    s32 index = FindEntry(fileName);

    memset(fileInfo, 0, sizeof(*fileInfo));
    if (index < 0 || FST_IS_FOLDER(&sFst[index])) {
        PortLog("DVDOpen: %s not found", fileName);
        return FALSE;
    }
    fileInfo->startAddr = sFst[index].offset;
    fileInfo->length = sFst[index].length;
    fileInfo->cb.state = DVD_STATE_END;
    return TRUE;
}

BOOL DVDClose(DVDFileInfo *fileInfo) {
    (void) fileInfo;
    return TRUE;
}

/* Reads part of an open file, clipped to its end. */
static s32 ReadFile(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset) {
    s32 read;

    if (offset < 0 || (u32) offset > fileInfo->length) {
        return DVD_RESULT_FATAL_ERROR;
    }
    if ((u32) length > fileInfo->length - (u32) offset) {
        length = (s32) (fileInfo->length - (u32) offset);
    }
    read = DiscRead(addr, length, fileInfo->startAddr + (u32) offset);
    fileInfo->cb.transferredSize = read < 0 ? 0 : (u32) read;
    return read < 0 ? DVD_RESULT_FATAL_ERROR : read;
}

s32 DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio) {
    s32 result;

    (void) prio;
    fileInfo->cb.state = DVD_STATE_BUSY;
    result = ReadFile(fileInfo, addr, length, offset);
    fileInfo->cb.state = result < 0 ? DVD_STATE_FATAL_ERROR : DVD_STATE_END;
    return result;
}

/* --- The reader thread -------------------------------------------------------- */

#define READ_QUEUE_SIZE 32

static OSThread sReaderThread;
static u8 sReaderStack[0x4000] ATTRIBUTE_ALIGN(32);
static OSMessageQueue sReadQueue;
static OSMessage sReadMessages[READ_QUEUE_SIZE];
static volatile s32 sReadsPending;

static void *ReaderMain(void *arg) {
    (void) arg;
    for (;;) {
        OSMessage message;
        DVDFileInfo *fileInfo;
        s32 result;
        BOOL enabled;

        OSReceiveMessage(&sReadQueue, &message, OS_MESSAGE_BLOCK);
        fileInfo = message;
        if (fileInfo->cb.state == DVD_STATE_CANCELED) {
            enabled = OSDisableInterrupts();
            sReadsPending--;
            OSRestoreInterrupts(enabled);
            continue;
        }
        result = ReadFile(fileInfo, fileInfo->cb.addr, (s32) fileInfo->cb.length, (s32) fileInfo->cb.offset);
        /* The callback runs as the drive's interrupt would call it. */
        enabled = OSDisableInterrupts();
        sReadsPending--;
        if (fileInfo->cb.state != DVD_STATE_CANCELED) {
            fileInfo->cb.state = result < 0 ? DVD_STATE_FATAL_ERROR : DVD_STATE_END;
            if (fileInfo->callback != NULL) {
                fileInfo->callback(result, fileInfo);
            }
        }
        OSRestoreInterrupts(enabled);
    }
    return NULL;
}

static void StartReader(void) {
    static BOOL sStarted;

    if (sStarted) {
        return;
    }
    sStarted = TRUE;
    OSInitMessageQueue(&sReadQueue, sReadMessages, READ_QUEUE_SIZE);
    OSCreateThread(&sReaderThread, ReaderMain, NULL, sReaderStack + sizeof(sReaderStack), sizeof(sReaderStack), 1,
                   OS_THREAD_ATTR_DETACH);
    OSResumeThread(&sReaderThread);
}

BOOL DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, DVDCallback callback,
                      s32 prio) {
    BOOL enabled;

    (void) prio;
    StartReader();
    fileInfo->callback = callback;
    fileInfo->cb.addr = addr;
    fileInfo->cb.length = (u32) length;
    fileInfo->cb.offset = (u32) offset;
    fileInfo->cb.state = DVD_STATE_BUSY;
    enabled = OSDisableInterrupts();
    sReadsPending++;
    OSRestoreInterrupts(enabled);
    OSSendMessage(&sReadQueue, fileInfo, OS_MESSAGE_BLOCK);
    return TRUE;
}

s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block) { return block->state; }

/* The game's drive status thread polls this without a break, at a low
 * priority: let it give way to anything else that can run. */
s32 DVDGetDriveStatus(void) {
    WiiThreadYield();
    return sReadsPending > 0 ? DVD_STATE_BUSY : DVD_STATE_END;
}

s32 DVDCancel(volatile DVDCommandBlock *block) {
    block->state = DVD_STATE_CANCELED;
    return 0;
}

DVDDiskID *DVDGetCurrentDiskID(void) { return &sDiskID; }

/* --- The music stream ------------------------------------------------------- */

/* Reads part of the music file for wii_audio.c's stream. */
s32 WiiReadMusic(void *addr, s32 length, u32 discOffset) { return DiscRead(addr, length, discOffset); }

/* A length of 0 streams to the end of the file. */
BOOL DVDPrepareStreamAsync(DVDFileInfo *fileInfo, u32 length, u32 offset, DVDCallback callback) {
    if (length == 0 || offset + length > fileInfo->length) {
        length = fileInfo->length - offset;
    }
    WiiMusicStart(fileInfo->startAddr + offset, length);
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, fileInfo);
    }
    return TRUE;
}

int DVDCancelStreamAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    WiiMusicCancel();
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, block);
    }
    return TRUE;
}

int DVDStopStreamAtEndAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    WiiMusicStopAtEnd();
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, block);
    }
    return TRUE;
}
