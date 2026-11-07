/* DVD for the port: files come from the Emscripten file system under
 * /disc/files (the player's own disc data, never shipped with the page).
 * Reads complete immediately; "asynchronous" ones report completion the
 * next time a thread blocks, like a drive interrupt arriving later. Disc
 * audio streaming is accepted and plays nothing yet. */
#include <dolphin/dvd.h>
#include <emscripten.h>
#include <stdio.h>
#include <string.h>

#include "port.h"

#define DISC_ROOT "/disc/files"

typedef struct PendingRead {
    DVDFileInfo *file;
    s32 result;
} PendingRead;

static PendingRead sPending[32];
static s32 sPendingCount;
static DVDDiskID sDiskID = {{'G', 'K', 'R', 'E'}, {'B', '2'}, 0, 0};

void DVDInit(void) {}
int DVDSetAutoFatalMessaging(BOOL enable) {
    (void) enable;
    return 0;
}

/* Files left out of the page's bundle (the movies) are fetched from the
 * server next to the page, at disc/files/<name>, the first time they are
 * opened, and kept in the file system. */
EM_ASYNC_JS(int, PortFetchDiscFile, (const char *name, const char *path), {
    const url = 'disc/files/' + UTF8ToString(name);
    const target = UTF8ToString(path);
    try {
        const response = await fetch(url);
        if (!response.ok) {
            return 0;
        }
        const data = new Uint8Array(await response.arrayBuffer());
        FS.mkdirTree(target.substring(0, target.lastIndexOf('/')));
        FS.writeFile(target, data);
        return 1;
    } catch (e) {
        return 0;
    }
});

BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo) {
    char path[256];
    FILE *f;

    while (*fileName == '/') {
        fileName++;
    }
    snprintf(path, sizeof(path), DISC_ROOT "/%s", fileName);
    f = fopen(path, "rb");
    if (f == NULL && PortFetchDiscFile(fileName, path)) {
        f = fopen(path, "rb");
    }
    if (f == NULL) {
        PortLog("DVDOpen: %s not found", path);
        return FALSE;
    }
    memset(fileInfo, 0, sizeof(*fileInfo));
    fseek(f, 0, SEEK_END);
    fileInfo->length = (u32) ftell(f);
    fileInfo->auroraHandle = f;
    fileInfo->cb.state = DVD_STATE_END;
    return TRUE;
}

BOOL DVDClose(DVDFileInfo *fileInfo) {
    if (fileInfo->auroraHandle != NULL) {
        fclose((FILE *) fileInfo->auroraHandle);
        fileInfo->auroraHandle = NULL;
    }
    return TRUE;
}

static s32 ReadNow(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset) {
    FILE *f = fileInfo->auroraHandle;
    size_t got;

    if (f == NULL || fseek(f, offset, SEEK_SET) != 0) {
        return DVD_RESULT_FATAL_ERROR;
    }
    got = fread(addr, 1, (size_t) length, f);
    fileInfo->cb.transferredSize = (u32) got;
    return (s32) got;
}

s32 DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio) {
    (void) prio;
    return ReadNow(fileInfo, addr, length, offset);
}

BOOL DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, DVDCallback callback,
                      s32 prio) {
    (void) prio;
    fileInfo->callback = callback;
    fileInfo->cb.state = DVD_STATE_BUSY;
    if (sPendingCount == (s32) (sizeof(sPending) / sizeof(sPending[0]))) {
        PortRunPendingCallbacks();
    }
    sPending[sPendingCount].file = fileInfo;
    sPending[sPendingCount].result = ReadNow(fileInfo, addr, length, offset);
    sPendingCount++;
    return TRUE;
}

void PortRunPendingCallbacks(void) {
    while (sPendingCount > 0) {
        PendingRead read = sPending[0];

        memmove(&sPending[0], &sPending[1], (size_t) (sPendingCount - 1) * sizeof(sPending[0]));
        sPendingCount--;
        read.file->cb.state = read.result < 0 ? DVD_STATE_FATAL_ERROR : DVD_STATE_END;
        if (read.file->callback != NULL) {
            read.file->callback(read.result, read.file);
        }
    }
}

s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block) {
    if (block->state == DVD_STATE_BUSY) {
        PortRunPendingCallbacks();
    }
    return block->state;
}

s32 DVDGetDriveStatus(void) {
    PortPollPoint();
    return sPendingCount ? DVD_STATE_BUSY : DVD_STATE_END;
}

s32 DVDCancel(volatile DVDCommandBlock *block) {
    block->state = DVD_STATE_CANCELED;
    return 0;
}

DVDDiskID *DVDGetCurrentDiskID(void) { return &sDiskID; }

/* Disc streaming (the music): accepted, silent for now. */
BOOL DVDPrepareStreamAsync(DVDFileInfo *fileInfo, u32 length, u32 offset, DVDCallback callback) {
    (void) length;
    (void) offset;
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, fileInfo);
    }
    return TRUE;
}

int DVDCancelStreamAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, block);
    }
    return TRUE;
}

int DVDStopStreamAtEndAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, block);
    }
    return TRUE;
}
