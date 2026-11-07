/* DVD for the port: files are read out of the player's own disc image, which
 * the page asked for and keeps in browser storage (port/web/disc.js). Reads
 * complete immediately; "asynchronous" ones report completion the next time
 * a thread blocks, like a drive interrupt arriving later. Disc audio
 * streaming hands the file to the AI (port_ai.c). */
#include <dolphin/dvd.h>
#include <emscripten.h>
#include <string.h>

#include "port.h"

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

/* The length of the disc file at `path`, with its offset in the image stored
 * at `offset`, or -1 if the disc has no such file. */
EM_JS(int, PortDiscFind, (const char *path, u32 *offset), {
    const entry = Module.keroDisc.files[UTF8ToString(path)];
    if (!entry) {
        return -1;
    }
    HEAPU32[offset >> 2] = entry.offset;
    return entry.length;
});

/* Reads `length` bytes at `offset` in the disc image into `addr`. Returns the
 * count read, or -1. */
EM_ASYNC_JS(int, PortDiscRead, (void *addr, int length, u32 offset), {
    try {
        const data = await Module.keroDisc.file.slice(offset, offset + length).arrayBuffer();
        HEAPU8.set(new Uint8Array(data), addr);
        return data.byteLength;
    } catch (e) {
        return -1;
    }
});

BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo) {
    u32 offset;
    s32 length;

    while (*fileName == '/') {
        fileName++;
    }
    memset(fileInfo, 0, sizeof(*fileInfo));
    length = PortDiscFind(fileName, &offset);
    if (length < 0) {
        PortLog("DVDOpen: %s not found", fileName);
        return FALSE;
    }
    fileInfo->startAddr = offset;
    fileInfo->length = (u32) length;
    fileInfo->cb.state = DVD_STATE_END;
    return TRUE;
}

BOOL DVDClose(DVDFileInfo *fileInfo) {
    (void) fileInfo;
    return TRUE;
}

static s32 ReadNow(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset) {
    s32 read;

    if (offset < 0 || (u32) offset > fileInfo->length) {
        return DVD_RESULT_FATAL_ERROR;
    }
    if ((u32) length > fileInfo->length - (u32) offset) {
        length = (s32) (fileInfo->length - (u32) offset);
    }
    read = PortDiscRead(addr, length, fileInfo->startAddr + (u32) offset);
    fileInfo->cb.transferredSize = read < 0 ? 0 : (u32) read;
    return read < 0 ? DVD_RESULT_FATAL_ERROR : read;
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
