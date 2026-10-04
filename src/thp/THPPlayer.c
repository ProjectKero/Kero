#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "thp/THPPlayer.h"
#include <dolphin/thp.h>

THPPlayer *g_thpPlayer;

/* The sample's THPPlayer.c, changed by the game: the player is allocated
 * by THPPlayerInit and passed to every call (the AI and VI callbacks find
 * it in g_thpPlayer), the sample's file-scope state lives in it, and the
 * movie is read through the game's stream buffers rather than DVDRead.
 *
 * Deferred code generation emits the functions in reverse definition
 * order; they are defined here in the sample's order. */
#pragma defer_codegen on

static void PlayControl(u32 retraceCnt);
static inline BOOL ProperTimingForStart(THPPlayer *player);
static inline BOOL ProperTimingForGettingNextFrame(THPPlayer *player);
static inline void PushUsedTextureSet(THPPlayer *player, OSMessage buffer);
static inline OSMessage PopUsedTextureSet(THPPlayer *player);
static void THPAudioMixCallback(void);
static void MixAudio(THPPlayer *player, s16 *destination, s16 *source, u32 sample);

/* The THP player's volume curve: the attenuation (Q1.15) for each of
 * the 128 volume levels. */
u16 VolumeTable[0x80] = {
    0x0000, 0x0002, 0x0008, 0x0012, 0x0020, 0x0032, 0x0049, 0x0063,
    0x0082, 0x00A4, 0x00CB, 0x00F5, 0x0124, 0x0157, 0x018E, 0x01C9,
    0x0208, 0x024B, 0x0292, 0x02DD, 0x032C, 0x037F, 0x03D7, 0x0432,
    0x0492, 0x04F5, 0x055D, 0x05C9, 0x0638, 0x06AC, 0x0724, 0x07A0,
    0x0820, 0x08A4, 0x092C, 0x09B8, 0x0A48, 0x0ADD, 0x0B75, 0x0C12,
    0x0CB2, 0x0D57, 0x0DFF, 0x0EAC, 0x0F5D, 0x1012, 0x10CA, 0x1187,
    0x1248, 0x130D, 0x13D7, 0x14A4, 0x1575, 0x164A, 0x1724, 0x1801,
    0x18E3, 0x19C8, 0x1AB2, 0x1BA0, 0x1C91, 0x1D87, 0x1E81, 0x1F7F,
    0x2081, 0x2187, 0x2291, 0x239F, 0x24B2, 0x25C8, 0x26E2, 0x2801,
    0x2923, 0x2A4A, 0x2B75, 0x2CA3, 0x2DD6, 0x2F0D, 0x3048, 0x3187,
    0x32CA, 0x3411, 0x355C, 0x36AB, 0x37FF, 0x3956, 0x3AB1, 0x3C11,
    0x3D74, 0x3EDC, 0x4048, 0x41B7, 0x432B, 0x44A3, 0x461F, 0x479F,
    0x4923, 0x4AAB, 0x4C37, 0x4DC7, 0x4F5C, 0x50F4, 0x5290, 0x5431,
    0x55D6, 0x577E, 0x592B, 0x5ADC, 0x5C90, 0x5E49, 0x6006, 0x61C7,
    0x638C, 0x6555, 0x6722, 0x68F4, 0x6AC9, 0x6CA2, 0x6E80, 0x7061,
    0x7247, 0x7430, 0x761E, 0x7810, 0x7A06, 0x7C00, 0x7DFE, 0x8000,
};

/**
 * @note Address: 0x8007C38C
 * @note Size: 0x148
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerInit: allocates the player, hooks the audio DMA callback and,
 * without an external audio system, starts DMA from its own silent
 * buffers. Returns NULL on failure. The game allocates the player here,
 * where the sample clears its static one.
 */
THPPlayer *THPPlayerInit(s32 audioSystem) {
    BOOL inter;
    THPPlayer *player = Z_Malloc(sizeof(THPPlayer));

    if (player == NULL) {
        return NULL;
    }
    memset(player, 0, sizeof(THPPlayer));
    LCEnable();
    OSInitMessageQueue(&player->usedTextureSetQueue, player->usedTextureSetMessage, 3);
    if (THPInit() == FALSE) {
        Z_Free(player);
        return NULL;
    }
    inter = OSDisableInterrupts();
    g_thpPlayer = player;
    player->audioSystem = audioSystem;
    player->soundBufferIndex = 0;
    player->lastAudioBuffer = NULL;
    player->curAudioBuffer = NULL;
    player->oldAIDCallback = AIRegisterDMACallback(THPAudioMixCallback);
    if (player->oldAIDCallback == NULL && player->audioSystem != 0) {
        AIRegisterDMACallback(NULL);
        OSRestoreInterrupts(inter);
        Z_Free(player);
        g_thpPlayer = NULL;
        return NULL;
    }
    OSRestoreInterrupts(inter);
    if (player->audioSystem == 0) {
        memset(player->soundBuffer, 0, sizeof(player->soundBuffer));
        DCFlushRange(player->soundBuffer, sizeof(player->soundBuffer));
        AIInitDMA((u32) player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
        AIStartDMA();
    }
    return player;
}

/**
 * @note Address: 0x8007C320
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerQuit: restores the AI DMA callback the player replaced and
 * frees it.
 */
void THPPlayerQuit(THPPlayer *player) {
    if (player != NULL) {
        BOOL old;

        LCDisable();
        old = OSDisableInterrupts();
        if (player->oldAIDCallback != NULL) {
            AIRegisterDMACallback(player->oldAIDCallback);
        }
        OSRestoreInterrupts(old);
        Z_Free(player);
        g_thpPlayer = NULL;
    }
}

/**
 * @note Address: 0x8007C0F4
 * @note Size: 0x22C
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerOpen: opens the movie file `*path` and reads its header and
 * video/audio info. The game opens it as a stream and reads each part
 * straight into the player, where the sample reads through WorkBuffer.
 */
BOOL THPPlayerOpen(THPPlayer *player, char **path, BOOL onMemory) {
    u32 i;

    if (player == NULL) {
        return FALSE;
    }
    if (player->open) {
        return FALSE;
    }
    memset(&player->videoInfo, 0, sizeof(THPVideoInfo));
    memset(&player->audioInfo, 0, sizeof(THPAudioInfo));
    player->stream = OpenDvdAudioStream(path, "rb");
    if (player->stream == NULL) {
        return FALSE;
    }
    if (ServiceLargeStreamBuffer(&player->header, sizeof(THPHeader), 1, player->stream) != sizeof(THPHeader)) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    if (strcmp(player->header.magic, "THP") != 0) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    if (player->header.version != 0x11000) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    SeekStreamBufferSlot(player->stream, player->header.compInfoDataOffsets, 0);
    if (ServiceLargeStreamBuffer(&player->compInfo, sizeof(THPFrameCompInfo), 1, player->stream) != sizeof(THPFrameCompInfo)) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    player->audioExist = 0;
    for (i = 0; i < player->compInfo.numComponents; i++) {
        switch (player->compInfo.frameComp[i]) {
        case 0:
            if (ServiceLargeStreamBuffer(&player->videoInfo, sizeof(THPVideoInfo), 1, player->stream) != sizeof(THPVideoInfo)) {
                CloseStreamBufferSlot(player->stream);
                return FALSE;
            }
            break;
        case 1:
            if (ServiceLargeStreamBuffer(&player->audioInfo, sizeof(THPAudioInfo), 1, player->stream) != sizeof(THPAudioInfo)) {
                CloseStreamBufferSlot(player->stream);
                return FALSE;
            }
            player->audioExist = 1;
            break;
        default:
            return FALSE;
        }
    }
    player->internalState = THP_PLAYER_STOP;
    player->state = THP_PLAYER_STOP;
    player->playFlag = 0;
    player->onMemory = onMemory;
    player->open = TRUE;
    player->curVolume = 127.0f;
    player->targetVolume = player->curVolume;
    player->rampCount = 0;
    return TRUE;
}

/**
 * @note Address: 0x8007C0A4
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerClose: closes the movie file of an open, stopped player.
 */
BOOL THPPlayerClose(THPPlayer *player) {
    if (player->open && player->state == THP_PLAYER_STOP) {
        player->open = FALSE;
        CloseStreamBufferSlot(player->stream);
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007C004
 * @note Size: 0xA0
 * @note Match: 100.00% (fuzzy)
 *
 * The buffer memory an open `player` needs: its read buffers (or the whole
 * movie when playing from memory), three YUV frame buffers, three audio
 * buffers if it has audio, and 0x1000 bytes of work space. 0 if the player
 * isn't open.
 */
u32 THPPlayerCalcNeedMemory(THPPlayer *player) {
    if (player->open) {
        u32 size = player->onMemory ? OSRoundUp32B(player->header.movieDataSize)
                                    : OSRoundUp32B(player->header.bufsize) * 10;

        size += OSRoundUp32B(player->videoInfo.xSize * player->videoInfo.ySize) * 3;
        size += OSRoundUp32B(player->videoInfo.xSize * player->videoInfo.ySize / 4) * 3;
        size += OSRoundUp32B(player->videoInfo.xSize * player->videoInfo.ySize / 4) * 3;
        if (player->audioExist) {
            size += OSRoundUp32B(player->header.audioMaxSamples * 4) * 3;
        }
        return size + 0x1000;
    }
    return 0;
}

/**
 * @note Address: 0x8007BDE8
 * @note Size: 0x21C
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerSetBuffer: carves `data` (THPPlayerCalcNeedMemory bytes) into
 * the player's read, frame and audio buffers and its work area.
 */
BOOL THPPlayerSetBuffer(THPPlayer *player, u8 *data) {
    u8 *ptr;
    u32 ysize;
    u32 uvsize;
    u32 i;

    if (player != NULL && player->open && player->state == THP_PLAYER_STOP) {
        ptr = data;
        if (player->onMemory) {
            player->movieData = data;
            ptr += player->header.movieDataSize;
        } else {
            for (i = 0; i < 10; i++) {
                player->readBuffer[i].ptr = ptr;
                ptr += OSRoundUp32B(player->header.bufsize);
            }
        }
        ysize = OSRoundUp32B(player->videoInfo.xSize * player->videoInfo.ySize);
        uvsize = OSRoundUp32B(player->videoInfo.xSize * player->videoInfo.ySize / 4);
        for (i = 0; i < 3; i++) {
            player->textureSet[i].ytexture = ptr;
            DCInvalidateRange(ptr, ysize);
            ptr += ysize;
            player->textureSet[i].utexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
            player->textureSet[i].vtexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
        }
        if (player->audioExist) {
            for (i = 0; i < 3; i++) {
                player->audioBuffer[i].buffer = (s16 *) ptr;
                player->audioBuffer[i].curPtr = (s16 *) ptr;
                player->audioBuffer[i].validSample = 0;
                ptr += OSRoundUp32B(player->header.audioMaxSamples * 4);
            }
        }
        player->thpWork = ptr;
        return TRUE;
    }
    return FALSE;
}

static inline void InitAllMessageQueue(THPPlayer *player) {
    s32 i;

    if (!player->onMemory) {
        for (i = 0; i < 10; i++) {
            PushFreeReadBuffer(player, &player->readBuffer[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        PushFreeTextureSet(player, &player->textureSet[i]);
    }
    if (player->audioExist) {
        for (i = 0; i < 3; i++) {
            PushFreeAudioBuffer(player, &player->audioBuffer[i]);
        }
    }
    OSInitMessageQueue(&player->prepareReadyQueue, &player->prepareReadyMessage, 1);
}

static inline BOOL WaitUntilPrepare(THPPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->prepareReadyQueue, &msg, OS_MESSAGE_BLOCK);
    if ((BOOL) msg) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/**
 * @note Address: 0x8007BDC0
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PrepareReady(THPPlayer *player, BOOL flag) {
    OSSendMessage(&player->prepareReadyQueue, (OSMessage) flag, OS_MESSAGE_BLOCK);
}

/**
 * @note Address: 0x8007BA90
 * @note Size: 0x330
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerPrepare: positions the player at `frame`, starts its decode
 * and read threads and waits until the first frame is ready. The game
 * seeks and reads through its stream buffer where the sample reads with
 * DVDReadPrio.
 */
BOOL THPPlayerPrepare(THPPlayer *player, s32 frame, u8 flag, s32 audioTrack) {
    u32 frameOffsets[2];
    u8 *threadData;

    if (player != NULL && player->open && player->state == THP_PLAYER_STOP) {
        if (frame > 0) {
            if (player->header.offsetDataOffsets == 0) {
                return FALSE;
            }
            if (player->header.numFrames > frame) {
                SeekStreamBufferSlot(player->stream, player->header.offsetDataOffsets + (frame - 1) * 4, 0);
                if (ServiceLargeStreamBuffer(frameOffsets, sizeof(frameOffsets), 1, player->stream) != sizeof(frameOffsets)) {
                    return FALSE;
                }
                player->initOffset = player->header.movieDataOffsets + frameOffsets[0];
                player->initReadFrame = frame;
                player->initReadSize = frameOffsets[1] - frameOffsets[0];
            } else {
                return FALSE;
            }
        } else {
            player->initOffset = player->header.movieDataOffsets;
            player->initReadSize = player->header.firstFrameSize;
            player->initReadFrame = frame;
        }
        if (player->audioExist) {
            if (audioTrack < 0 || audioTrack >= player->audioInfo.sndNumTracks) {
                return FALSE;
            }
            player->curAudioTrack = audioTrack;
        }
        player->playFlag = flag & 1;
        player->videoDecodeCount = 0;
        if (player->onMemory) {
            SeekStreamBufferSlot(player->stream, player->header.movieDataOffsets, 0);
            if (player->header.movieDataSize != ServiceLargeStreamBuffer(player->movieData, player->header.movieDataSize, 1, player->stream)) {
                return FALSE;
            }
            threadData = player->movieData + player->initOffset - player->header.movieDataOffsets;
            CreateVideoDecodeThread(player, 20, threadData);
            if (player->audioExist) {
                CreateAudioDecodeThread(player, 12, threadData);
            }
        } else {
            CreateVideoDecodeThread(player, 20, NULL);
            if (player->audioExist) {
                CreateAudioDecodeThread(player, 12, NULL);
            }
            CreateReadThread(player, 8);
        }
        InitAllMessageQueue(player);
        VideoDecodeThreadStart(player);
        if (player->audioExist) {
            AudioDecodeThreadStart(player);
        }
        if (!player->onMemory) {
            ReadThreadStart(player);
        }
        if (!WaitUntilPrepare(player)) {
            return FALSE;
        }
        player->state = THP_PLAYER_PREPARE;
        player->internalState = THP_PLAYER_STOP;
        player->dispTextureSet = NULL;
        player->playAudioBuffer = NULL;
        player->curVideoNumber = 0;
        player->curAudioNumber = 0;
        player->oldVIPostCallback = VISetPostRetraceCallback(PlayControl);
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007BA34
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerPlay: starts a prepared or paused player.
 */
BOOL THPPlayerPlay(THPPlayer *player) {
    if (player != NULL && player->open && (player->state == THP_PLAYER_PREPARE || player->state == THP_PLAYER_PAUSE)) {
        player->state = THP_PLAYER_PLAY;
        player->prevCount = 0;
        player->curCount = 0;
        player->retaceCount = -1;
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007B960
 * @note Size: 0xD4
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerStop: stops playback, cancelling the stream read and the
 * decode threads and dropping any frames waiting to be drawn. The game
 * cancels its stream read where the sample calls DVDCancel.
 */
void THPPlayerStop(THPPlayer *player) {
    if (player != NULL && player->open && player->state != THP_PLAYER_STOP) {
        player->internalState = THP_PLAYER_STOP;
        player->state = THP_PLAYER_STOP;
        VISetPostRetraceCallback(player->oldVIPostCallback);
        if (!player->onMemory) {
            CancelStreamBufferRead(&player->stream->block);
            ReadThreadCancel(player);
        }
        VideoDecodeThreadCancel(player);
        if (player->audioExist) {
            AudioDecodeThreadCancel(player);
        }
        while (PopUsedTextureSet(player) != NULL) {
        }
        player->curVolume = player->targetVolume;
        player->rampCount = 0;
        player->dvdError = 0;
        player->videoError = 0;
    }
}

/**
 * @note Address: 0x8007B59C
 * @note Size: 0x3C4
 * @note Match: 100.00% (fuzzy)
 *
 * PlayControl, the VI post-retrace callback: picks up the next decoded
 * frame when it is due (keeping video no more than a frame ahead of
 * audio) and ends playback at the last frame unless looping.
 */
static void PlayControl(u32 retraceCnt) {
    THPTextureSet *decodedTexture;
    THPPlayer *player = g_thpPlayer;

    if (player->oldVIPostCallback != NULL) {
        player->oldVIPostCallback(retraceCnt);
    }
    decodedTexture = (THPTextureSet *) -1;
    if (player != NULL && player->open && player->state == THP_PLAYER_PLAY) {
        if (player->dvdError || player->videoError) {
            player->internalState = THP_PLAYER_ERROR;
            player->state = THP_PLAYER_ERROR;
            return;
        }
        if (++player->retaceCount == 0) {
            if (ProperTimingForStart(player)) {
                if (player->audioExist) {
                    if (player->curVideoNumber - player->curAudioNumber <= 1) {
                        decodedTexture = PopDecodedTextureSet(player, OS_MESSAGE_NOBLOCK);
                        player->videoDecodeCount--;
                        player->curVideoNumber++;
                    } else {
                        player->internalState = THP_PLAYER_PLAY;
                    }
                } else {
                    decodedTexture = PopDecodedTextureSet(player, OS_MESSAGE_NOBLOCK);
                }
            } else {
                player->retaceCount = -1;
            }
        } else {
            if (player->retaceCount == 1) {
                player->internalState = THP_PLAYER_PLAY;
            }
            if (ProperTimingForGettingNextFrame(player)) {
                if (player->audioExist) {
                    if (player->curVideoNumber - player->curAudioNumber <= 1) {
                        decodedTexture = PopDecodedTextureSet(player, OS_MESSAGE_NOBLOCK);
                        player->videoDecodeCount--;
                        player->curVideoNumber++;
                    }
                } else {
                    decodedTexture = PopDecodedTextureSet(player, OS_MESSAGE_NOBLOCK);
                }
            }
        }
        if (decodedTexture != NULL && decodedTexture != (THPTextureSet *) -1) {
            if (player->dispTextureSet != NULL) {
                PushUsedTextureSet(player, player->dispTextureSet);
            }
            player->dispTextureSet = decodedTexture;
        }
        if ((player->playFlag & 1) == 0) {
            if (player->audioExist) {
                s32 audioFrame = player->curAudioNumber + player->initReadFrame;

                if (audioFrame == player->header.numFrames && player->playAudioBuffer == NULL) {
                    player->internalState = THP_PLAYER_PLAYED;
                    player->state = THP_PLAYER_PLAYED;
                }
            } else {
                s32 curFrame = player->dispTextureSet != NULL
                                   ? player->dispTextureSet->frameNumber + player->initReadFrame
                                   : player->initReadFrame - 1;

                if (curFrame == player->header.numFrames - 1 && decodedTexture == NULL) {
                    player->internalState = THP_PLAYER_PLAYED;
                    player->state = THP_PLAYER_PLAYED;
                }
            }
        }
    }
}

/* Whether the next field is the one an interlaced movie starts on. The
 * game rejects the wrong field instead of accepting the right one. */
static inline BOOL ProperTimingForStart(THPPlayer *player) {
    if (player->videoInfo.videoType & 1) {
        if (VIGetNextField() != 0) {
            return FALSE;
        }
    } else if (player->videoInfo.videoType & 2) {
        if (VIGetNextField() != 1) {
            return FALSE;
        }
    }
    return TRUE;
}

/* Whether the next frame is due: on the movie's field for an interlaced
 * movie, else when the frame rate's count of retraces has passed. */
static inline BOOL ProperTimingForGettingNextFrame(THPPlayer *player) {
    if (player->videoInfo.videoType & 1) {
        if (VIGetNextField() == 0) {
            return TRUE;
        }
    } else if (player->videoInfo.videoType & 2) {
        if (VIGetNextField() == 1) {
            return TRUE;
        }
    } else {
        s32 frameRate = player->header.frameRate * 100.0f;

        if (VIGetTvFormat() == VI_PAL) {
            player->curCount = player->retaceCount * frameRate / 5000;
        } else {
            player->curCount = player->retaceCount * frameRate / 5994;
        }
        if (player->prevCount != player->curCount) {
            player->prevCount = player->curCount;
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8007B4DC
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerDrawCurrentFrame: draws the displayed frame at (`x`, `y`) and
 * returns its frame number, or -1 when there is nothing to show.
 */
s32 THPPlayerDrawCurrentFrame(THPPlayer *player, GXRenderModeObj *rmode, s32 x, s32 y, s32 polyWidth,
                              s32 polyHeight) {
    s32 frame;

    if (player != NULL && player->open && player->state != THP_PLAYER_STOP && player->dispTextureSet != NULL) {
        THPGXYuv2RgbSetup(rmode);
        THPGXYuv2RgbDraw(player->dispTextureSet->ytexture, player->dispTextureSet->utexture,
                         player->dispTextureSet->vtexture, x, y, player->videoInfo.xSize, player->videoInfo.ySize,
                         polyWidth, polyHeight);
        THPGXRestore();
        frame = (player->dispTextureSet->frameNumber + player->initReadFrame) % player->header.numFrames;
    } else {
        frame = -1;
    }
    return frame;
}

static inline void PushUsedTextureSet(THPPlayer *player, OSMessage buffer) {
    OSSendMessage(&player->usedTextureSetQueue, buffer, OS_MESSAGE_NOBLOCK);
}

static inline OSMessage PopUsedTextureSet(THPPlayer *player) {
    OSMessage msg;

    if (OSReceiveMessage(&player->usedTextureSetQueue, &msg, OS_MESSAGE_NOBLOCK) == TRUE) {
        return msg;
    }
    return NULL;
}

/**
 * @note Address: 0x8007B478
 * @note Size: 0x64
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerDrawDone: returns every frame that has been drawn to the
 * decoder's free list. The game doesn't wait on GXDrawDone here.
 */
void THPPlayerDrawDone(THPPlayer *player) {
    if (player != NULL) {
        while (TRUE) {
            OSMessage msg = PopUsedTextureSet(player);

            if (msg) {
                PushFreeTextureSet(player, msg);
            } else {
                break;
            }
        }
    }
}

/**
 * @note Address: 0x8007B310
 * @note Size: 0x168
 * @note Match: 100.00% (fuzzy)
 *
 * THPAudioMixCallback, the AI DMA callback: queues the other half of the
 * player's sound buffer and mixes the next movie audio into it, on top
 * of the audio system's own output when there is one.
 */
static void THPAudioMixCallback(void) {
    THPPlayer *player = g_thpPlayer;
    BOOL old;

    if (player == NULL) {
        return;
    }
    if (player->audioSystem == 0) {
        player->soundBufferIndex ^= 1;
        AIInitDMA((u32) player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
        old = OSEnableInterrupts();
        MixAudio(player, player->soundBuffer[player->soundBufferIndex], NULL, 160);
    } else {
        if (player->audioSystem == 1) {
            if (player->lastAudioBuffer != NULL) {
                player->curAudioBuffer = player->lastAudioBuffer;
            }
            player->oldAIDCallback();
            player->lastAudioBuffer = OSPhysicalToCached(AIGetDMAStartAddr());
        } else {
            player->oldAIDCallback();
            player->curAudioBuffer = OSPhysicalToCached(AIGetDMAStartAddr());
        }
        player->soundBufferIndex ^= 1;
        AIInitDMA((u32) player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
        old = OSEnableInterrupts();
        if (player->curAudioBuffer != NULL) {
            DCInvalidateRange(player->curAudioBuffer, sizeof(player->soundBuffer[0]));
        }
        MixAudio(player, player->soundBuffer[player->soundBufferIndex], player->curAudioBuffer, 160);
    }
    DCFlushRange(player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
    OSRestoreInterrupts(old);
}

/**
 * @note Address: 0x8007AE10
 * @note Size: 0x500
 * @note Match: 100.00% (fuzzy)
 *
 * MixAudio: fills `destination` with `sample` stereo samples of the
 * movie's audio at the current volume, added onto `source` (the audio
 * system's own output) when there is one. Without movie audio to play,
 * `source` is copied through, or silence written.
 */
static void MixAudio(THPPlayer *player, s16 *destination, s16 *source, u32 sample) {
    u32 requestSample;

    if (source != NULL) {
        if (player->open && player->internalState == THP_PLAYER_PLAY && player->audioExist) {
            u32 sampleNum;
            u32 i;
            s16 *thpsrc;
            s32 mix;
            s16 *dst;
            s16 *libsrc;
            s32 attenuation;

            requestSample = sample;
            dst = destination;
            libsrc = source;
            while (TRUE) {
                if (player->playAudioBuffer == NULL) {
                    if ((player->playAudioBuffer = PopDecodedAudioBuffer(player, OS_MESSAGE_NOBLOCK)) == NULL) {
                        memcpy(dst, libsrc, requestSample << 2);
                        return;
                    }
                    player->curAudioNumber++;
                }
                if (player->playAudioBuffer->validSample == 0) {
                    continue;
                }
                if (player->playAudioBuffer->validSample >= requestSample) {
                    sampleNum = requestSample;
                } else {
                    sampleNum = player->playAudioBuffer->validSample;
                }
                thpsrc = player->playAudioBuffer->curPtr;
                if (player->rampCount != 0) {
                    for (i = 0; i < sampleNum; i++) {
                        if (player->rampCount != 0) {
                            if (--player->rampCount == 0) {
                                player->curVolume = player->targetVolume;
                            } else {
                                player->curVolume += player->deltaVolume;
                            }
                            attenuation = VolumeTable[(s32) player->curVolume];
                        }
                        mix = *libsrc + ((attenuation * *thpsrc) >> 15);
                        if (mix < -32768) {
                            mix = -32768;
                        } else if (mix > 32767) {
                            mix = 32767;
                        }
                        *dst = mix;
                        mix = libsrc[1] + ((attenuation * thpsrc[1]) >> 15);
                        if (mix < -32768) {
                            mix = -32768;
                        } else if (mix > 32767) {
                            mix = 32767;
                        }
                        dst[1] = mix;
                        dst += 2;
                        thpsrc += 2;
                        libsrc += 2;
                    }
                } else {
                    s32 fixedAttenuation;

                    player->curVolume = player->targetVolume;
                    fixedAttenuation = VolumeTable[(s32) player->curVolume];
                    for (i = 0; i < sampleNum; i++) {
                        mix = *libsrc + ((fixedAttenuation * *thpsrc) >> 15);
                        if (mix < -32768) {
                            mix = -32768;
                        } else if (mix > 32767) {
                            mix = 32767;
                        }
                        *dst = mix;
                        mix = libsrc[1] + ((fixedAttenuation * thpsrc[1]) >> 15);
                        if (mix < -32768) {
                            mix = -32768;
                        } else if (mix > 32767) {
                            mix = 32767;
                        }
                        dst[1] = mix;
                        dst += 2;
                        thpsrc += 2;
                        libsrc += 2;
                    }
                }
                requestSample -= sampleNum;
                player->playAudioBuffer->validSample -= sampleNum;
                player->playAudioBuffer->curPtr = thpsrc;
                if (player->playAudioBuffer->validSample == 0) {
                    PushFreeAudioBuffer(player, player->playAudioBuffer);
                    player->playAudioBuffer = NULL;
                }
                if (requestSample == 0) {
                    break;
                }
            }
        } else {
            memcpy(destination, source, sample << 2);
        }
    } else {
        if (player->open && player->internalState == THP_PLAYER_PLAY && player->audioExist) {
            u32 sampleNum;
            u32 i;
            s16 *thpsrc;
            s32 mix;
            s16 *dst;
            s32 attenuation;

            requestSample = sample;
            dst = destination;
            while (TRUE) {
                if (player->playAudioBuffer == NULL) {
                    if ((player->playAudioBuffer = PopDecodedAudioBuffer(player, OS_MESSAGE_NOBLOCK)) == NULL) {
                        memset(dst, 0, requestSample << 2);
                        return;
                    }
                    player->curAudioNumber++;
                }
                if (player->playAudioBuffer->validSample == 0) {
                    continue;
                }
                if (player->playAudioBuffer->validSample >= requestSample) {
                    sampleNum = requestSample;
                } else {
                    sampleNum = player->playAudioBuffer->validSample;
                }
                thpsrc = player->playAudioBuffer->curPtr;
                if (player->rampCount != 0) {
                    for (i = 0; i < sampleNum; i++) {
                        if (player->rampCount != 0) {
                            if (--player->rampCount == 0) {
                                player->curVolume = player->targetVolume;
                            } else {
                                player->curVolume += player->deltaVolume;
                            }
                            attenuation = VolumeTable[(s32) player->curVolume];
                        }
                        mix = (attenuation * *thpsrc) >> 15;
                        if (mix < -32768) {
                            mix = -32768;
                        } else if (mix > 32767) {
                            mix = 32767;
                        }
                        *dst = mix;
                        mix = (attenuation * thpsrc[1]) >> 15;
                        if (mix < -32768) {
                            mix = -32768;
                        }
                        if (mix > 32767) {
                            mix = 32767;
                        }
                        dst[1] = mix;
                        dst += 2;
                        thpsrc += 2;
                    }
                } else {
                    player->curVolume = player->targetVolume;
                    attenuation = VolumeTable[(s32) player->curVolume];
                    for (i = 0; i < sampleNum; i++) {
                        mix = (attenuation * *thpsrc) >> 15;
                        if (mix < -32768) {
                            mix = -32768;
                        } else if (mix > 32767) {
                            mix = 32767;
                        }
                        *dst = mix;
                        mix = (attenuation * thpsrc[1]) >> 15;
                        if (mix < -32768) {
                            mix = -32768;
                        }
                        if (mix > 32767) {
                            mix = 32767;
                        }
                        dst[1] = mix;
                        dst += 2;
                        thpsrc += 2;
                    }
                }
                requestSample -= sampleNum;
                player->playAudioBuffer->validSample -= sampleNum;
                player->playAudioBuffer->curPtr = thpsrc;
                if (player->playAudioBuffer->validSample == 0) {
                    PushFreeAudioBuffer(player, player->playAudioBuffer);
                    player->playAudioBuffer = NULL;
                }
                if (requestSample == 0) {
                    break;
                }
            }
        } else {
            memset(destination, 0, sample << 2);
        }
    }
}

/**
 * @note Address: 0x8007ACD8
 * @note Size: 0x138
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerSetVolume: ramps the movie's volume (0-127) to `vol` over
 * `duration` milliseconds (at most a minute), or sets it at once for 0.
 */
BOOL THPPlayerSetVolume(THPPlayer *player, s32 vol, s32 duration) {
    BOOL interrupt;
    s32 numSamples;

    if (player->open && player->audioExist) {
        numSamples = AIGetDSPSampleRate() == AI_SAMPLERATE_32KHZ ? 32 : 48;
        if (vol > 127) {
            vol = 127;
        } else if (vol < 0) {
            vol = 0;
        }
        if (duration > 60000) {
            duration = 60000;
        } else if (duration < 0) {
            duration = 0;
        }
        interrupt = OSDisableInterrupts();
        player->targetVolume = vol;
        if (duration != 0) {
            player->rampCount = numSamples * duration;
            player->deltaVolume = (player->targetVolume - player->curVolume) / player->rampCount;
        } else {
            player->rampCount = 0;
            player->curVolume = player->targetVolume;
        }
        OSRestoreInterrupts(interrupt);
        return TRUE;
    }
    return FALSE;
}
