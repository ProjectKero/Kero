#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/StreamBuffer.h"
#include "game/thp/ThpPlayer.h"

/* The THP player's read thread: the sample's THPRead.c with its state in
 * the player, reading through the game's stream buffer instead of
 * DVDReadPrio. */

/**
 * @note Address: 0x8007A444
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushReadedBuffer2(ThpPlayer *player, OSMessage readBuffer) {
    OSSendMessage(&player->readedBufferQueue2, readBuffer, OS_MESSAGE_BLOCK);
}

/**
 * @note Address: 0x8007A46C
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopReadedBuffer2(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->readedBufferQueue2, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

/**
 * @note Address: 0x8007A49C
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushFreeReadBuffer(ThpPlayer *player, OSMessage readBuffer) {
    OSSendMessage(&player->freeReadBufferQueue, readBuffer, OS_MESSAGE_BLOCK);
}

/**
 * @note Address: 0x8007A4C4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopReadedBuffer(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->readedBufferQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

static inline THPReadBuffer *PopFreeReadBuffer(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->freeReadBufferQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

static inline void PushReadedBuffer(ThpPlayer *player, THPReadBuffer *readBuffer) {
    OSSendMessage(&player->readedBufferQueue, readBuffer, OS_MESSAGE_BLOCK);
}

/**
 * @note Address: 0x8007A4F4
 * @note Size: 0x10C
 * @note Match: 100.00% (fuzzy)
 *
 * Reads the movie one frame at a time into free read buffers, each frame's
 * header giving the size of the next; a looping movie seeks back to its
 * first frame after the last one, a non-looping one stops there.
 */
static void *Reader(ThpPlayer *player) {
    THPReadBuffer *readBuffer;
    s32 result;
    u32 remaining;
    s32 offset = player->initOffset;
    s32 readSize = player->initReadSize;
    s32 frame = 0;

    ResetStreamBufferCache(player->stream);
    SeekStreamBufferSlot(player->stream, offset, 0);
    while (TRUE) {
        readBuffer = PopFreeReadBuffer(player);
        result = ServiceStreamBuffer(player->stream, readBuffer->ptr, readSize);
        if (result != readSize) {
            if (result == -1) {
                player->dvdError = -1;
            }
            if (frame == 0) {
                PrepareReady(player, FALSE);
            }
            OSSuspendThread(&player->readThread);
        }
        readBuffer->frameNumber = frame;
        PushReadedBuffer(player, readBuffer);
        readSize = *(s32 *) readBuffer->ptr;
        remaining = (frame + player->initReadFrame) % player->header.numFrames;
        if (remaining == player->header.numFrames - 1) {
            if (player->playFlag & 1) {
                SeekStreamBufferSlot(player->stream, player->header.movieDataOffsets, 0);
            } else {
                OSSuspendThread(&player->readThread);
            }
        }
        frame++;
    }
}

/**
 * @note Address: 0x8007A600
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 */
void ReadThreadCancel(ThpPlayer *player) {
    if (player->readThreadCreated) {
        OSCancelThread(&player->readThread);
        player->readThreadCreated = FALSE;
    }
}

/**
 * @note Address: 0x8007A644
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
void ReadThreadStart(ThpPlayer *player) {
    if (player->readThreadCreated) {
        OSResumeThread(&player->readThread);
    }
}

/**
 * @note Address: 0x8007A674
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 */
BOOL CreateReadThread(ThpPlayer *player, OSPriority priority) {
    if (!OSCreateThread(&player->readThread, (void *(*)(void *)) Reader, player,
                        player->readThreadStack + sizeof(player->readThreadStack), sizeof(player->readThreadStack),
                        priority, OS_THREAD_ATTR_DETACH)) {
        return FALSE;
    }
    OSInitMessageQueue(&player->freeReadBufferQueue, player->freeReadBufferMessage, 10);
    OSInitMessageQueue(&player->readedBufferQueue, player->readedBufferMessage, 10);
    OSInitMessageQueue(&player->readedBufferQueue2, player->readedBufferMessage2, 10);
    player->readThreadCreated = TRUE;
    return TRUE;
}
