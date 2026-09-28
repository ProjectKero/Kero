#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/thp.h>
#include "game/thp/ThpPlayer.h"

/* The THP player's video decoding: the sample's THPVideoDecode.c with its
 * state in the player. */

/**
 * @note Address: 0x80079E10
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopDecodedTextureSet(ThpPlayer *player, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage(&player->decodedTextureSetQueue, &msg, flags) == TRUE) {
        return msg;
    }
    return NULL;
}

/**
 * @note Address: 0x80079E50
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushFreeTextureSet(ThpPlayer *player, OSMessage textureSet) {
    OSSendMessage(&player->freeTextureSetQueue, textureSet, OS_MESSAGE_NOBLOCK);
}

static inline THPTextureSet *PopFreeTextureSet(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->freeTextureSetQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

static inline void PushDecodedTextureSet(ThpPlayer *player, THPTextureSet *textureSet) {
    OSSendMessage(&player->decodedTextureSetQueue, textureSet, OS_MESSAGE_BLOCK);
}

/* Decodes the video of `readBuffer`'s movie frame into a free
 * texture set; the first frame, or a decode error, releases
 * THPPlayerPrepare.
 *
 * Both decoder threads inline this with retail's `tile` and
 * `tileOffsets` in each other's registers. Declaration order, assignment
 * order, the reference decomps' spellings and a 33k-iteration permuter
 * run on VideoDecoder all left that swap in place. */
static inline void VideoDecode(ThpPlayer *player, THPReadBuffer *readBuffer) {
    u32 i;
    BOOL interrupt;
    THPTextureSet *textureSet;
    u8 *tile;
    u32 *tileOffsets;

    tileOffsets = (u32 *) (readBuffer->ptr + 8);
    tile = &readBuffer->ptr[player->compInfo.numComponents * 4] + 8;
    textureSet = PopFreeTextureSet(player);
    for (i = 0; i < player->compInfo.numComponents; i++) {
        switch (player->compInfo.frameComp[i]) {
        case 0:
            player->videoError = THPVideoDecode(tile, textureSet->yTexture, textureSet->uTexture,
                                                textureSet->vTexture, player->thpWorkArea);
            if (player->videoError) {
                if (player->first) {
                    PrepareReady(player, FALSE);
                    player->first = FALSE;
                }
                OSSuspendThread(&player->videoDecodeThread);
            }
            textureSet->frameNumber = readBuffer->frameNumber;
            PushDecodedTextureSet(player, textureSet);
            interrupt = OSDisableInterrupts();
            player->videoDecodeCount++;
            OSRestoreInterrupts(interrupt);
        }
        tile += *tileOffsets;
        tileOffsets++;
    }
    if (player->first) {
        PrepareReady(player, TRUE);
        player->first = FALSE;
    }
}

/**
 * @note Address: 0x80079E78
 * @note Size: 0x1F0
 * @note Match: 99.60% (fuzzy)
 *
 * The video thread for a movie held in memory: skips frames while the
 * audio is ahead, then decodes each frame in turn, looping or stopping
 * at the end like AudioDecoderForOnMemory.
 */
static void *VideoDecoderForOnMemory(ThpPlayer *player) {
    THPReadBuffer readBuffer;
    s32 readSize;
    s32 frame;

    frame = 0;
    readSize = player->initReadSize;
    readBuffer.ptr = player->videoDecodeTask;
    while (TRUE) {
        u32 remaining;

        if (player->audioExist) {
            while (player->videoDecodeCount < 0) {
                BOOL interrupt = OSDisableInterrupts();

                player->videoDecodeCount++;
                OSRestoreInterrupts(interrupt);
                remaining = (frame + player->initReadFrame) % player->header.numFrames;
                if (remaining == player->header.numFrames - 1) {
                    if ((player->playFlag & 1) == 0) {
                        break;
                    }
                    readSize = *(s32 *) readBuffer.ptr;
                    readBuffer.ptr = player->movieData;
                } else {
                    s32 size = *(s32 *) readBuffer.ptr;

                    readBuffer.ptr += readSize;
                    readSize = size;
                }
                frame++;
            }
        }
        readBuffer.frameNumber = frame;
        VideoDecode(player, &readBuffer);
        remaining = (frame + player->initReadFrame) % player->header.numFrames;
        if (remaining == player->header.numFrames - 1) {
            if (player->playFlag & 1) {
                readSize = *(s32 *) readBuffer.ptr;
                readBuffer.ptr = player->movieData;
            } else {
                OSSuspendThread(&player->videoDecodeThread);
            }
        } else {
            s32 size = *(s32 *) readBuffer.ptr;

            readBuffer.ptr += readSize;
            readSize = size;
        }
        frame++;
    }
}

/**
 * @note Address: 0x8007A068
 * @note Size: 0x2C4
 * @note Match: 99.24% (fuzzy)
 *
 * The video thread for a streamed movie: while the audio is ahead it
 * drops frames (decoding only a non-looping movie's last one), then
 * decodes each frame the audio decoder (or, without audio, the read
 * thread) passes on.
 */
static void *VideoDecoder(ThpPlayer *player) {
    THPReadBuffer *readBuffer;
    BOOL interrupt;

    while (TRUE) {
        if (player->audioExist) {
            while (player->videoDecodeCount < 0) {
                u32 remaining;

                readBuffer = PopReadedBuffer2(player);
                remaining = (readBuffer->frameNumber + player->initReadFrame) % player->header.numFrames;
                if (remaining == player->header.numFrames - 1 && (player->playFlag & 1) == 0) {
                    VideoDecode(player, readBuffer);
                }
                PushFreeReadBuffer(player, readBuffer);
                interrupt = OSDisableInterrupts();
                player->videoDecodeCount++;
                OSRestoreInterrupts(interrupt);
            }
        }
        if (player->audioExist) {
            readBuffer = PopReadedBuffer2(player);
        } else {
            readBuffer = PopReadedBuffer(player);
        }
        VideoDecode(player, readBuffer);
        PushFreeReadBuffer(player, readBuffer);
    }
}

/**
 * @note Address: 0x8007A32C
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 */
void VideoDecodeThreadCancel(ThpPlayer *player) {
    if (player->videoDecodeThreadCreated) {
        OSCancelThread(&player->videoDecodeThread);
        player->videoDecodeThreadCreated = FALSE;
    }
}

/**
 * @note Address: 0x8007A370
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
void VideoDecodeThreadStart(ThpPlayer *player) {
    if (player->videoDecodeThreadCreated) {
        OSResumeThread(&player->videoDecodeThread);
    }
}

/**
 * @note Address: 0x8007A3A0
 * @note Size: 0xA4
 * @note Match: 100.00% (fuzzy)
 *
 * The sample's CreateVideoDecodeThread; the thread gets the player and
 * finds `task` (the movie data when playing from memory) in it.
 */
BOOL CreateVideoDecodeThread(ThpPlayer *player, OSPriority priority, void *task) {
    player->videoDecodeTask = task;
    if (!OSCreateThread(&player->videoDecodeThread,
                        task != NULL ? (void *(*)(void *)) VideoDecoderForOnMemory
                                     : (void *(*)(void *)) VideoDecoder,
                        player, player->videoDecodeThreadStack + sizeof(player->videoDecodeThreadStack),
                        sizeof(player->videoDecodeThreadStack), priority, OS_THREAD_ATTR_DETACH)) {
        return FALSE;
    }
    OSInitMessageQueue(&player->freeTextureSetQueue, player->freeTextureSetMessage, 3);
    OSInitMessageQueue(&player->decodedTextureSetQueue, player->decodedTextureSetMessage, 3);
    player->videoDecodeThreadCreated = TRUE;
    player->first = TRUE;
    return TRUE;
}
