/* DVD for the port: files come from the Emscripten file system under
 * /disc/files (the player's own disc data, never shipped with the page).
 * Reads complete immediately; "asynchronous" ones report completion the
 * next time a thread blocks, like a drive interrupt arriving later. Disc
 * audio streaming hands the file to the AI (port_ai.c). */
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

/* Files left out of the page's bundle (the movies, over a gigabyte) are
 * read from the server next to the page, at disc/files/<name>, a range
 * request per read. Their handles live in sRemote, so they can be told apart
 * from the bundled files' FILE handles. */
typedef struct RemoteFile {
    char url[128];
    s32 length;
    BOOL used;
} RemoteFile;

static RemoteFile sRemote[4];

static BOOL IsRemote(void *handle) {
    return (RemoteFile *) handle >= &sRemote[0] && (RemoteFile *) handle < &sRemote[4];
}

/* The length of the file at `url`, or -1 if the server has none. */
EM_ASYNC_JS(int, PortFetchLength, (const char *url), {
    try {
        const response = await fetch(UTF8ToString(url), { method: 'HEAD' });
        if (!response.ok) {
            return -1;
        }
        return Number(response.headers.get('Content-Length') ?? -1);
    } catch (e) {
        return -1;
    }
});

/* Reads `length` bytes at `offset` of the file at `url` into `addr`.
 * Returns the count read, or -1. */
EM_ASYNC_JS(int, PortFetchRange, (const char *url, void *addr, int length, int offset), {
    try {
        const response = await fetch(UTF8ToString(url), { headers: { Range: `bytes=${offset}-${offset + length - 1}` } });
        if (!response.ok) {
            return -1;
        }
        let data = new Uint8Array(await response.arrayBuffer());
        if (response.status === 200) {
            data = data.subarray(offset, offset + length); /* the server ignored the range */
        }
        HEAPU8.set(data.subarray(0, length), addr);
        return Math.min(data.length, length);
    } catch (e) {
        return -1;
    }
});

static RemoteFile *OpenRemote(const char *fileName) {
    s32 i;

    for (i = 0; i < 4; i++) {
        RemoteFile *remote = &sRemote[i];

        if (!remote->used) {
            snprintf(remote->url, sizeof(remote->url), "disc/files/%s", fileName);
            remote->length = PortFetchLength(remote->url);
            if (remote->length < 0) {
                return NULL;
            }
            remote->used = TRUE;
            return remote;
        }
    }
    return NULL;
}

BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo) {
    char path[256];
    FILE *f;
    RemoteFile *remote;

    while (*fileName == '/') {
        fileName++;
    }
    snprintf(path, sizeof(path), DISC_ROOT "/%s", fileName);
    memset(fileInfo, 0, sizeof(*fileInfo));
    f = fopen(path, "rb");
    if (f != NULL) {
        fseek(f, 0, SEEK_END);
        fileInfo->length = (u32) ftell(f);
        fileInfo->auroraHandle = f;
    } else if ((remote = OpenRemote(fileName)) != NULL) {
        PortLog("DVDOpen: streaming %s (%d bytes)", remote->url, remote->length);
        fileInfo->length = (u32) remote->length;
        fileInfo->auroraHandle = remote;
    } else {
        PortLog("DVDOpen: %s not found", path);
        return FALSE;
    }
    fileInfo->cb.state = DVD_STATE_END;
    return TRUE;
}

BOOL DVDClose(DVDFileInfo *fileInfo) {
    if (IsRemote(fileInfo->auroraHandle)) {
        ((RemoteFile *) fileInfo->auroraHandle)->used = FALSE;
        fileInfo->auroraHandle = NULL;
    } else if (fileInfo->auroraHandle != NULL) {
        fclose((FILE *) fileInfo->auroraHandle);
        fileInfo->auroraHandle = NULL;
    }
    return TRUE;
}

static s32 ReadNow(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset) {
    FILE *f = fileInfo->auroraHandle;
    size_t got;

    if (IsRemote(f)) {
        s32 read = PortFetchRange(((RemoteFile *) f)->url, addr, length, offset);

        fileInfo->cb.transferredSize = read < 0 ? 0 : (u32) read;
        return read < 0 ? DVD_RESULT_FATAL_ERROR : read;
    }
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

/* Disc streaming (the music): the AI reads the prepared file region in
 * DTK frames as it plays. A length of 0 streams to the end of the file. */
static s32 ReadStream(void *file, void *addr, s32 length, s32 offset) {
    return ReadNow((DVDFileInfo *) file, addr, length, offset);
}

BOOL DVDPrepareStreamAsync(DVDFileInfo *fileInfo, u32 length, u32 offset, DVDCallback callback) {
    if (length == 0 || offset + length > fileInfo->length) {
        length = fileInfo->length - offset;
    }
    PortAiStartStream(ReadStream, fileInfo, offset, length);
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, fileInfo);
    }
    return TRUE;
}

int DVDCancelStreamAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    PortAiCancelStream();
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, block);
    }
    return TRUE;
}

int DVDStopStreamAtEndAsync(DVDCommandBlock *block, DVDCBCallback callback) {
    PortAiStopStreamAtEnd();
    if (callback != NULL) {
        callback(DVD_RESULT_GOOD, block);
    }
    return TRUE;
}
