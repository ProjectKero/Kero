#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/thp.h>
#include "thp/THPPlayer.h"

/* The THP player's audio decoding: the sample's THPAudioDecode.c with its
 * state in the player.
 *
 * Deferred code generation emits the functions in reverse definition
 * order; they are defined here in the sample's order. */
#pragma defer_codegen on

static void *AudioDecoder(THPPlayer *player);
static void *AudioDecoderForOnMemory(THPPlayer *player);
static inline void AudioDecode(THPPlayer *player, THPReadBuffer *readBuffer);
static inline OSMessage PopFreeAudioBuffer(THPPlayer *player);
static inline void PushDecodedAudioBuffer(THPPlayer *player, OSMessage buffer);

/**
 * @note Address: 0x80079D70
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * The game makes one OSCreateThread call, choosing the thread function
 * by `ptr`, and the thread gets the player, which holds `ptr` (the movie
 * data when playing from memory).
 */
BOOL CreateAudioDecodeThread(THPPlayer *player, OSPriority priority, void *ptr) {
    player->audioDecodeTask = ptr;
    if (!OSCreateThread(&player->audioDecodeThread,
                        ptr != NULL ? (void *(*)(void *)) AudioDecoderForOnMemory
                                    : (void *(*)(void *)) AudioDecoder,
                        player, player->audioDecodeThreadStack + sizeof(player->audioDecodeThreadStack),
                        sizeof(player->audioDecodeThreadStack), priority, OS_THREAD_ATTR_DETACH)) {
        return FALSE;
    }
    OSInitMessageQueue(&player->freeAudioBufferQueue, player->freeAudioBufferMessage, 3);
    OSInitMessageQueue(&player->decodedAudioBufferQueue, player->decodedAudioBufferMessage, 3);
    player->audioDecodeThreadCreated = TRUE;
    return TRUE;
}

/**
 * @note Address: 0x80079D40
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
void AudioDecodeThreadStart(THPPlayer *player) {
    if (player->audioDecodeThreadCreated) {
        OSResumeThread(&player->audioDecodeThread);
    }
}

/**
 * @note Address: 0x80079CFC
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 */
void AudioDecodeThreadCancel(THPPlayer *player) {
    if (player->audioDecodeThreadCreated) {
        OSCancelThread(&player->audioDecodeThread);
        player->audioDecodeThreadCreated = FALSE;
    }
}

/**
 * @note Address: 0x80079C28
 * @note Size: 0xD4
 * @note Match: 100.00% (fuzzy)
 *
 * The audio thread for a streamed movie: decodes each frame the read
 * thread delivers, then passes the buffer on to the video decoder.
 */
static void *AudioDecoder(THPPlayer *player) {
    THPReadBuffer *buf;

    while (TRUE) {
        buf = PopReadedBuffer(player);
        AudioDecode(player, buf);
        PushReadedBuffer2(player, buf);
    }
}

/**
 * @note Address: 0x80079B0C
 * @note Size: 0x11C
 * @note Match: 100.00% (fuzzy)
 *
 * The audio thread for a movie held in memory: walks the frames from the
 * starting one, wrapping to the start of the movie when looping and
 * stopping after the last frame otherwise.
 */
static void *AudioDecoderForOnMemory(THPPlayer *player) {
    s32 readSize;
    s32 frame;
    THPReadBuffer readBuffer;

    frame = 0;
    readSize = player->initReadSize;
    readBuffer.ptr = player->audioDecodeTask;
    while (TRUE) {
        s32 remaining;

        readBuffer.frameNumber = frame;
        AudioDecode(player, &readBuffer);
        remaining = (frame + player->initReadFrame) % player->header.numFrames;
        if (remaining == player->header.numFrames - 1) {
            if (player->playFlag & 1) {
                readSize = *(s32 *) readBuffer.ptr;
                readBuffer.ptr = player->movieData;
            } else {
                OSSuspendThread(&player->audioDecodeThread);
            }
        } else {
            s32 size = *(s32 *) readBuffer.ptr;

            readBuffer.ptr += readSize;
            readSize = size;
        }
        frame++;
    }
}

/* Decodes the current audio track of one movie frame into a free audio
 * buffer. */
static inline void AudioDecode(THPPlayer *player, THPReadBuffer *readBuffer) {
    THPAudioBuffer *audioBuf;
    s32 i;
    u32 *offsets;
    u8 *audioData;

    offsets = (u32 *) (readBuffer->ptr + 8);
    audioData = &readBuffer->ptr[player->compInfo.numComponents * 4] + 8;
    audioBuf = PopFreeAudioBuffer(player);
    for (i = 0; i < player->compInfo.numComponents; i++) {
        switch (player->compInfo.frameComp[i]) {
        case 1:
            audioBuf->validSample =
                THPAudioDecode(audioBuf->buffer, audioData + *offsets * player->curAudioTrack, 0);
            audioBuf->curPtr = audioBuf->buffer;
            PushDecodedAudioBuffer(player, audioBuf);
            return;
        }
        audioData += *offsets;
        offsets++;
    }
}

static inline OSMessage PopFreeAudioBuffer(THPPlayer *player) {
    OSMessage buf;

    OSReceiveMessage(&player->freeAudioBufferQueue, &buf, OS_MESSAGE_BLOCK);
    return buf;
}

/**
 * @note Address: 0x80079AE4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushFreeAudioBuffer(THPPlayer *player, OSMessage buf) {
    OSSendMessage(&player->freeAudioBufferQueue, buf, OS_MESSAGE_NOBLOCK);
}

/**
 * @note Address: 0x80079AA4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopDecodedAudioBuffer(THPPlayer *player, s32 flag) {
    OSMessage buf;

    if (OSReceiveMessage(&player->decodedAudioBufferQueue, &buf, flag) == TRUE) {
        return buf;
    }
    return NULL;
}

static inline void PushDecodedAudioBuffer(THPPlayer *player, OSMessage buf) {
    OSSendMessage(&player->decodedAudioBufferQueue, buf, OS_MESSAGE_BLOCK);
}
