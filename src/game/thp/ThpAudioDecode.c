#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/thp.h>
#include "game/thp/ThpPlayer.h"

/* The THP player's audio decoding: the sample's THPAudioDecode.c with its
 * state in the player. */

/**
 * @note Address: 0x80079AA4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 */
OSMessage PopDecodedAudioBuffer(ThpPlayer *player, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage(&player->decodedAudioBufferQueue, &msg, flags) == TRUE) {
        return msg;
    }
    return NULL;
}

/**
 * @note Address: 0x80079AE4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PushFreeAudioBuffer(ThpPlayer *player, OSMessage audioBuffer) {
    OSSendMessage(&player->freeAudioBufferQueue, audioBuffer, OS_MESSAGE_NOBLOCK);
}

static inline THPAudioBuffer *PopFreeAudioBuffer(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->freeAudioBufferQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}

static inline void PushDecodedAudioBuffer(ThpPlayer *player, THPAudioBuffer *audioBuffer) {
    OSSendMessage(&player->decodedAudioBufferQueue, audioBuffer, OS_MESSAGE_BLOCK);
}

/* Decodes the current audio track of one movie frame into a free audio
 * buffer. */
static inline void AudioDecode(ThpPlayer *player, u8 *frame) {
    u32 *offsets = (u32 *) (frame + 8);
    u8 *audioData = frame + player->compInfo.numComponents * 4 + 8;
    THPAudioBuffer *audioBuffer = PopFreeAudioBuffer(player);
    u32 i;
    for (i = 0; i < player->compInfo.numComponents; i++) {
        switch (player->compInfo.frameComp[i]) {
        case 1:
            audioBuffer->validSample =
                THPAudioDecode(audioBuffer->buffer, audioData + *offsets * player->curAudioTrack, 0);
            audioBuffer->curPtr = audioBuffer->buffer;
            PushDecodedAudioBuffer(player, audioBuffer);
            return;
        }
        audioData += *offsets;
        offsets++;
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
static void *AudioDecoderForOnMemory(ThpPlayer *player) {
    u8 *data;
    s32 readSize;
    s32 frame;

    frame = 0;
    readSize = player->initReadSize;
    data = player->audioDecodeTask;
    while (TRUE) {
        u32 remaining;

        AudioDecode(player, data);
        remaining = (frame + player->initReadFrame) % player->header.numFrames;
        if (remaining == player->header.numFrames - 1) {
            if (player->playFlag & 1) {
                readSize = *(s32 *) data;
                data = player->movieData;
            } else {
                OSSuspendThread(&player->audioDecodeThread);
            }
        } else {
            s32 size = *(s32 *) data;

            data += readSize;
            readSize = size;
        }
        frame++;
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
static void *AudioDecoder(ThpPlayer *player) {
    THPReadBuffer *readBuffer;

    while (TRUE) {
        readBuffer = PopReadedBuffer(player);
        AudioDecode(player, readBuffer->ptr);
        PushReadedBuffer2(player, readBuffer);
    }
}

/**
 * @note Address: 0x80079CFC
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 */
void AudioDecodeThreadCancel(ThpPlayer *player) {
    if (player->audioDecodeThreadCreated) {
        OSCancelThread(&player->audioDecodeThread);
        player->audioDecodeThreadCreated = FALSE;
    }
}

/**
 * @note Address: 0x80079D40
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 */
void AudioDecodeThreadStart(ThpPlayer *player) {
    if (player->audioDecodeThreadCreated) {
        OSResumeThread(&player->audioDecodeThread);
    }
}

/**
 * @note Address: 0x80079D70
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * The sample's CreateAudioDecodeThread; the thread gets the player and
 * finds `task` (the movie data when playing from memory) in it.
 */
BOOL CreateAudioDecodeThread(ThpPlayer *player, OSPriority priority, void *task) {
    player->audioDecodeTask = task;
    if (!OSCreateThread(&player->audioDecodeThread, task != NULL ? (void *(*)(void *)) AudioDecoderForOnMemory : (void *(*)(void *)) AudioDecoder, player,
                        player->audioDecodeThreadStack + sizeof(player->audioDecodeThreadStack),
                        sizeof(player->audioDecodeThreadStack), priority, OS_THREAD_ATTR_DETACH)) {
        return FALSE;
    }
    OSInitMessageQueue(&player->freeAudioBufferQueue, player->freeAudioBufferMessage, 3);
    OSInitMessageQueue(&player->decodedAudioBufferQueue, player->decodedAudioBufferMessage, 3);
    player->audioDecodeThreadCreated = TRUE;
    return TRUE;
}
