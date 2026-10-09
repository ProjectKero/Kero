#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"
#include "thp/THPPlayer.h"

/* The THP player's read thread: the sample's THPRead.c with its state in
 * the player, reading through the game's stream buffer instead of
 * DVDReadPrio.
 *
 * Deferred code generation emits the functions in reverse definition
 * order; they are defined here in the sample's order. */
#pragma defer_codegen on

static void *Reader(THPPlayer *player);
static inline OSMessage PopFreeReadBuffer(THPPlayer *player);
static inline void PushReadedBuffer(THPPlayer *player, OSMessage buffer);

/**
 * @note Address: 0x8007A674
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * The thread gets the player rather than NULL.
 */
BOOL CreateReadThread(THPPlayer *player, OSPriority priority) {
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

/**
 * @note Address: 0x8007A644
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
void ReadThreadStart(THPPlayer *player) {
    if (player->readThreadCreated) {
        OSResumeThread(&player->readThread);
    }
}

/**
 * @note Address: 0x8007A600
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 */
void ReadThreadCancel(THPPlayer *player) {
    if (player->readThreadCreated) {
        OSCancelThread(&player->readThread);
        player->readThreadCreated = FALSE;
    }
}

/**
 * @note Address: 0x8007A4F4
 * @note Size: 0x10C
 * @note Match: 100.00% (fuzzy)
 *
 * Reads the movie one frame at a time into free read buffers, each frame's
 * header giving the size of the next; a looping movie seeks back to its
 * first frame after the last one, a non-looping one stops there. The game
 * reads through its stream buffer, seeking instead of passing an offset.
 */
static void *Reader(THPPlayer *player) {
    THPReadBuffer *buf;
    s32 status;
    s32 curFrame;
    s32 offset = player->initOffset;
    s32 initReadSize = player->initReadSize;
    s32 frame = 0;

    ResetStreamBufferCache(player->stream);
    SeekStreamBufferSlot(player->stream, offset, 0);
    while (TRUE) {
        buf = PopFreeReadBuffer(player);
        status = ServiceStreamBuffer(player->stream, buf->ptr, initReadSize);
        if (status != initReadSize) {
            if (status == -1) {
                player->dvdError = -1;
            }
            if (frame == 0) {
                PrepareReady(player, FALSE);
            }
            OSSuspendThread(&player->readThread);
        }
        buf->frameNumber = frame;
        PushReadedBuffer(player, buf);
        initReadSize = *(s32 *) buf->ptr;
        curFrame = (frame + player->initReadFrame) % player->header.numFrames;
        if (curFrame == player->header.numFrames - 1) {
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
 * @note Address: 0x8007A4C4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopReadedBuffer(THPPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->readedBufferQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

static inline void PushReadedBuffer(THPPlayer *player, OSMessage buffer) {
    OSSendMessage(&player->readedBufferQueue, buffer, OS_MESSAGE_BLOCK);
}

static inline OSMessage PopFreeReadBuffer(THPPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->freeReadBufferQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

/**
 * @note Address: 0x8007A49C
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushFreeReadBuffer(THPPlayer *player, OSMessage buffer) {
    OSSendMessage(&player->freeReadBufferQueue, buffer, OS_MESSAGE_BLOCK);
}

/**
 * @note Address: 0x8007A46C
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopReadedBuffer2(THPPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->readedBufferQueue2, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

/**
 * @note Address: 0x8007A444
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushReadedBuffer2(THPPlayer *player, OSMessage buffer) {
    OSSendMessage(&player->readedBufferQueue2, buffer, OS_MESSAGE_BLOCK);
}
