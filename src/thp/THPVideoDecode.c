#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/thp.h>
#include "thp/THPPlayer.h"

/* The THP player's video decoding: the sample's THPVideoDecode.c with its
 * state in the player.
 *
 * Deferred code generation emits the functions in reverse definition
 * order; they are defined here in the sample's order. */
#pragma defer_codegen on

static void *VideoDecoder(THPPlayer *player);
static void *VideoDecoderForOnMemory(THPPlayer *player);
static inline void VideoDecode(THPPlayer *player, THPReadBuffer *readBuffer);
static inline OSMessage PopFreeTextureSet(THPPlayer *player);
static inline void PushDecodedTextureSet(THPPlayer *player, OSMessage buffer);

/**
 * @note Address: 0x8007A3A0
 * @note Size: 0xA4
 * @note Match: 100.00% (fuzzy)
 *
 * The game makes one OSCreateThread call, choosing the thread function
 * by `ptr`, and the thread gets the player, which holds `ptr` (the movie
 * data when playing from memory).
 */
BOOL CreateVideoDecodeThread(THPPlayer *player, OSPriority priority, void *ptr) {
    player->videoDecodeTask = ptr;
    if (!OSCreateThread(&player->videoDecodeThread,
                        ptr != NULL ? (void *(*)(void *)) VideoDecoderForOnMemory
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

/**
 * @note Address: 0x8007A370
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
void VideoDecodeThreadStart(THPPlayer *player) {
    if (player->videoDecodeThreadCreated) {
        OSResumeThread(&player->videoDecodeThread);
    }
}

/**
 * @note Address: 0x8007A32C
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 */
void VideoDecodeThreadCancel(THPPlayer *player) {
    if (player->videoDecodeThreadCreated) {
        OSCancelThread(&player->videoDecodeThread);
        player->videoDecodeThreadCreated = FALSE;
    }
}

/**
 * @note Address: 0x8007A068
 * @note Size: 0x2C4
 * @note Match: 100.00% (fuzzy)
 *
 * The video thread for a streamed movie: while the audio is ahead it
 * drops frames (decoding only a non-looping movie's last one), then
 * decodes each frame the audio decoder (or, without audio, the read
 * thread) passes on.
 */
static void *VideoDecoder(THPPlayer *player) {
    BOOL old;
    THPReadBuffer *thpBuffer;

    while (TRUE) {
        if (player->audioExist) {
            while (player->videoDecodeCount < 0) {
                s32 remaining;

                thpBuffer = PopReadedBuffer2(player);
                remaining = (thpBuffer->frameNumber + player->initReadFrame) % player->header.numFrames;
                if (remaining == player->header.numFrames - 1 && (player->playFlag & 1) == 0) {
                    VideoDecode(player, thpBuffer);
                }
                PushFreeReadBuffer(player, thpBuffer);
                old = OSDisableInterrupts();
                player->videoDecodeCount++;
                OSRestoreInterrupts(old);
            }
        }
        if (player->audioExist) {
            thpBuffer = PopReadedBuffer2(player);
        } else {
            thpBuffer = PopReadedBuffer(player);
        }
        VideoDecode(player, thpBuffer);
        PushFreeReadBuffer(player, thpBuffer);
    }
}

/**
 * @note Address: 0x80079E78
 * @note Size: 0x1F0
 * @note Match: 100.00% (fuzzy)
 *
 * The video thread for a movie held in memory: skips frames while the
 * audio is ahead, then decodes each frame in turn, looping or stopping
 * at the end like AudioDecoderForOnMemory.
 */
static void *VideoDecoderForOnMemory(THPPlayer *player) {
    s32 readSize;
    s32 frame;
    THPReadBuffer readBuffer;

    frame = 0;
    readSize = player->initReadSize;
    readBuffer.ptr = player->videoDecodeTask;
    while (TRUE) {
        s32 remaining;

        if (player->audioExist) {
            while (player->videoDecodeCount < 0) {
                BOOL old = OSDisableInterrupts();

                player->videoDecodeCount++;
                OSRestoreInterrupts(old);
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

/* Decodes the video of `readBuffer`'s movie frame into a free texture set;
 * the first frame, or a decode error, releases THPPlayerPrepare. */
static inline void VideoDecode(THPPlayer *player, THPReadBuffer *readBuffer) {
    THPTextureSet *textureSet;
    s32 i;
    u32 *tileOffsets;
    u8 *tile;
    BOOL old;

    tileOffsets = (u32 *) (readBuffer->ptr + 8);
    tile = &readBuffer->ptr[player->compInfo.numComponents * 4] + 8;
    textureSet = PopFreeTextureSet(player);
    for (i = 0; i < player->compInfo.numComponents; i++) {
        switch (player->compInfo.frameComp[i]) {
        case 0:
            player->videoError = THPVideoDecode(tile, textureSet->ytexture, textureSet->utexture,
                                                textureSet->vtexture, player->thpWork);
            if (player->videoError) {
                if (player->first) {
                    PrepareReady(player, FALSE);
                    player->first = FALSE;
                }
                OSSuspendThread(&player->videoDecodeThread);
            }
            textureSet->frameNumber = readBuffer->frameNumber;
            PushDecodedTextureSet(player, textureSet);
            old = OSDisableInterrupts();
            player->videoDecodeCount++;
            OSRestoreInterrupts(old);
        }
        tile += *tileOffsets;
        tileOffsets++;
    }
    if (player->first) {
        PrepareReady(player, TRUE);
        player->first = FALSE;
    }
}

static inline OSMessage PopFreeTextureSet(THPPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->freeTextureSetQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

/**
 * @note Address: 0x80079E50
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushFreeTextureSet(THPPlayer *player, OSMessage buffer) {
    OSSendMessage(&player->freeTextureSetQueue, buffer, OS_MESSAGE_NOBLOCK);
}

/**
 * @note Address: 0x80079E10
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopDecodedTextureSet(THPPlayer *player, s32 flag) {
    OSMessage msg;

    if (OSReceiveMessage(&player->decodedTextureSetQueue, &msg, flag) == TRUE) {
        return msg;
    }
    return NULL;
}

static inline void PushDecodedTextureSet(THPPlayer *player, OSMessage buffer) {
    OSSendMessage(&player->decodedTextureSetQueue, buffer, OS_MESSAGE_BLOCK);
}
