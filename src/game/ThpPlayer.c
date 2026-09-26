#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "game/ThpPlayer.h"
#include "game/fn_80079CFC.h"
#include "game/fn_80079D40.h"
#include "game/fn_8007A32C.h"
#include "game/fn_8007A600.h"
#include "game/fn_8007A370.h"
#include "game/fn_8007A644.h"
#include "game/fn_8007A674.h"
#include <dolphin/thp.h>


/**
 * @note Address: 0x8007B310
 * @note Size: 0x168
 *
 * THPAudioMixCallback, the AI DMA callback: queues the other half of the
 * player's sound buffer and mixes the next movie audio into it, on top
 * of the audio system's own output when there is one.
 */
void ThpAudioMixCallback(void) {
    ThpPlayer *player = g_thpPlayer;
    BOOL interrupt;

    if (player == NULL) {
        return;
    }
    if (player->audioSystem == 0) {
        player->soundBufferIndex ^= 1;
        AIInitDMA((u32) player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
        interrupt = OSEnableInterrupts();
        fn_8007AE10(player, player->soundBuffer[player->soundBufferIndex], NULL, 160);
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
        interrupt = OSEnableInterrupts();
        if (player->curAudioBuffer != NULL) {
            DCInvalidateRange(player->curAudioBuffer, sizeof(player->soundBuffer[0]));
        }
        fn_8007AE10(player, player->soundBuffer[player->soundBufferIndex], player->curAudioBuffer, 160);
    }
    DCFlushRange(player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
    OSRestoreInterrupts(interrupt);
}

/**
 * @note Address: 0x8007B478
 * @note Size: 0x64
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerDrawDone: returns every frame that has been drawn to the
 * decoder's free list.
 */
void ThpPlayerDrawDone(ThpPlayer *player) {
    OSMessage textureSet;

    if (player != NULL) {
        while (TRUE) {
            textureSet = PopUsedTextureSet(player);
            if (textureSet == NULL) {
                break;
            }
            PushFreeTextureSet(player, textureSet);
        }
    }
}

/**
 * @note Address: 0x8007B4DC
 * @note Size: 0xC0
 *
 * THPPlayerDrawCurrentFrame: draws the displayed frame at (`x`, `y`) and
 * returns its frame number, or -1 when there is nothing to show.
 */
s32 ThpPlayerDrawCurrentFrame(ThpPlayer *player, GXRenderModeObj *rmode, s32 x, s32 y, s32 polygonWidth,
                              s32 polygonHeight) {
    s32 frame;

    if (player != NULL && player->isOpen && player->state != 0 && player->dispTextureSet != NULL) {
        ThpGXYuv2RgbSetup(rmode);
        fn_8007A70C(player->dispTextureSet->yTexture, player->dispTextureSet->uTexture,
                    player->dispTextureSet->vTexture, x, y, player->videoInfo.xSize, player->videoInfo.ySize,
                    polygonWidth, polygonHeight);
        ThpGXRestore();
        frame = (player->dispTextureSet->frameNumber + player->initReadFrame) % player->header.numFrames;
    } else {
        frame = -1;
    }
    return frame;
}

extern const f32 lbl_8029E368; /* 100.0f */

static inline BOOL ProperTimingForStart(ThpPlayer *player) {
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

static inline BOOL ProperTimingForGettingNextFrame(ThpPlayer *player) {
    if (player->videoInfo.videoType & 1) {
        if (VIGetNextField() == 0) {
            return TRUE;
        }
    } else if (player->videoInfo.videoType & 2) {
        if (VIGetNextField() == 1) {
            return TRUE;
        }
    } else {
        s32 rate = lbl_8029E368 * player->header.frameRate;

        if (VIGetTvFormat() == VI_PAL) {
            player->curCount = player->retraceCount * rate / 5000;
        } else {
            player->curCount = player->retraceCount * rate / 5994;
        }
        if (player->prevCount != player->curCount) {
            player->prevCount = player->curCount;
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x8007B59C
 * @note Size: 0x3C4
 *
 * PlayControl, the VI post-retrace callback: picks up the next decoded
 * frame when it is due (keeping video no more than a frame ahead of
 * audio) and ends playback at the last frame unless looping.
 */
void ThpPlayControl(u32 retraceCount) {
    THPTextureSet *decodedTexture;
    ThpPlayer *player = g_thpPlayer;

    if (player->oldVIPostCallback != NULL) {
        player->oldVIPostCallback(retraceCount);
    }
    decodedTexture = (THPTextureSet *) -1;
    if (player != NULL && player->isOpen && player->state == 2) {
        if (player->dvdError || player->videoError) {
            player->internalState = 5;
            player->state = 5;
            return;
        }
        if (++player->retraceCount == 0) {
            if (ProperTimingForStart(player)) {
                if (player->audioExist) {
                    if (player->curVideoNumber - player->curAudioNumber <= 1) {
                        decodedTexture = PopDecodedTextureSet(player, OS_MESSAGE_NOBLOCK);
                        player->videoDecodeCount--;
                        player->curVideoNumber++;
                    } else {
                        player->internalState = 2;
                    }
                } else {
                    decodedTexture = PopDecodedTextureSet(player, OS_MESSAGE_NOBLOCK);
                }
            } else {
                player->retraceCount = -1;
            }
        } else {
            if (player->retraceCount == 1) {
                player->internalState = 2;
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
                OSSendMessage(&player->usedTextureSetQueue, player->dispTextureSet, OS_MESSAGE_NOBLOCK);
            }
            player->dispTextureSet = decodedTexture;
        }
        if ((player->playFlag & 1) == 0) {
            if (player->audioExist) {
                u32 audioFrame = player->curAudioNumber + player->initReadFrame;

                if (audioFrame == player->header.numFrames && player->playAudioBuffer == NULL) {
                    player->internalState = 3;
                    player->state = 3;
                }
            } else {
                u32 curFrame = player->dispTextureSet != NULL
                                   ? player->dispTextureSet->frameNumber + player->initReadFrame
                                   : player->initReadFrame - 1;

                if (curFrame == player->header.numFrames - 1 && decodedTexture == NULL) {
                    player->internalState = 3;
                    player->state = 3;
                }
            }
        }
    }
}

/**
 * @note Address: 0x8007B960
 * @note Size: 0xD4
 *
 * THPPlayerStop: stops playback, cancelling the stream read and the
 * decode threads and dropping any frames waiting to be drawn.
 */
void ThpPlayerStop(ThpPlayer *player) {
    if (player != NULL && player->isOpen && player->state != 0) {
        player->internalState = 0;
        player->state = 0;
        VISetPostRetraceCallback(player->oldVIPostCallback);
        if (!player->isOnMemory) {
            fn_8012E55C(&player->stream->block);
            fn_8007A600(player);
        }
        fn_8007A32C(player);
        if (player->audioExist) {
            fn_80079CFC(player);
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
 * @note Address: 0x8007BA34
 * @note Size: 0x5C
 *
 * THPPlayerPlay: starts a prepared or paused player.
 */
BOOL ThpPlayerPlay(ThpPlayer *player) {
    if (player != NULL && player->isOpen && (player->state == 1 || player->state == 4)) {
        player->state = 2;
        player->prevCount = 0;
        player->curCount = 0;
        player->retraceCount = -1;
        return TRUE;
    }
    return FALSE;
}

static inline void InitAllMessageQueue(ThpPlayer *player) {
    s32 i;

    if (!player->isOnMemory) {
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

static inline BOOL WaitUntilPrepare(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->prepareReadyQueue, &msg, OS_MESSAGE_BLOCK);
    if ((BOOL) msg) {
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007BA90
 * @note Size: 0x330
 *
 * THPPlayerPrepare: positions the player at `frame`, starts its decode
 * and read threads and waits until the first frame is ready.
 */
BOOL ThpPlayerPrepare(ThpPlayer *player, s32 frame, u8 flag, s32 audioTrack) {
    u32 frameOffsets[2];
    u8 *threadData;

    if (player != NULL && player->isOpen && player->state == 0) {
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
        if (player->isOnMemory) {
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
            fn_8007A674(player, 8);
        }
        InitAllMessageQueue(player);
        fn_8007A370(player);
        if (player->audioExist) {
            fn_80079D40(player);
        }
        if (!player->isOnMemory) {
            fn_8007A644(player);
        }
        if (!WaitUntilPrepare(player)) {
            return FALSE;
        }
        player->state = 1;
        player->internalState = 0;
        player->dispTextureSet = NULL;
        player->playAudioBuffer = NULL;
        player->curVideoNumber = 0;
        player->curAudioNumber = 0;
        player->oldVIPostCallback = VISetPostRetraceCallback(ThpPlayControl);
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007BDC0
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 */
void PrepareReady(ThpPlayer *player, BOOL ready) {
    OSSendMessage(&player->prepareReadyQueue, (OSMessage) ready, OS_MESSAGE_BLOCK);
}

#define THP_ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)

/**
 * @note Address: 0x8007BDE8
 * @note Size: 0x21C
 *
 * THPPlayerSetBuffer: carves `data` (ThpPlayerCalcNeedMemory bytes) into
 * the player's read, frame and audio buffers and its work area.
 */
BOOL ThpPlayerSetBuffer(ThpPlayer *player, u8 *data) {
    u8 *workPtr;
    u32 ySampleSize;
    u32 uvSampleSize;
    u32 i;

    if (player != NULL && player->isOpen && player->state == 0) {
        workPtr = data;
        if (player->isOnMemory) {
            player->movieData = data;
            workPtr += player->header.movieDataSize;
        } else {
            for (i = 0; i < 10; i++) {
                player->readBuffer[i].ptr = workPtr;
                workPtr += THP_ROUND_UP_32(player->header.bufSize);
            }
        }
        ySampleSize = THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize);
        uvSampleSize = THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize / 4);
        for (i = 0; i < 3; i++) {
            player->textureSet[i].yTexture = workPtr;
            DCInvalidateRange(workPtr, ySampleSize);
            workPtr += ySampleSize;
            player->textureSet[i].uTexture = workPtr;
            DCInvalidateRange(workPtr, uvSampleSize);
            workPtr += uvSampleSize;
            player->textureSet[i].vTexture = workPtr;
            DCInvalidateRange(workPtr, uvSampleSize);
            workPtr += uvSampleSize;
        }
        if (player->audioExist) {
            for (i = 0; i < 3; i++) {
                player->audioBuffer[i].buffer = (s16 *) workPtr;
                player->audioBuffer[i].curPtr = (s16 *) workPtr;
                player->audioBuffer[i].validSample = 0;
                workPtr += THP_ROUND_UP_32(player->header.audioMaxSamples * 4);
            }
        }
        player->thpWorkArea = workPtr;
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007C004
 * @note Size: 0xA0
 *
 * The buffer memory an open `player` needs: its read buffers (or the whole
 * movie when playing from memory), three YUV frame buffers, three audio
 * buffers if it has audio, and 0x1000 bytes of work space. 0 if the player
 * isn't open.
 */
u32 ThpPlayerCalcNeedMemory(ThpPlayer *player) {
    u32 size;

    if (player->isOpen) {
        if (player->isOnMemory) {
            size = THP_ROUND_UP_32(player->header.movieDataSize);
        } else {
            size = THP_ROUND_UP_32(player->header.bufSize) * 10;
        }
        size += THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize) * 3;
        size += THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize / 4) * 3;
        size += THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize / 4) * 3;
        if (player->audioExist) {
            size += THP_ROUND_UP_32(player->header.audioMaxSamples * 4) * 3;
        }
        return size + 0x1000;
    }
    return 0;
}

/**
 * @note Address: 0x8007C0A4
 * @note Size: 0x50
 *
 * THPPlayerClose: closes the movie file of an open, stopped player.
 */
BOOL ThpPlayerClose(ThpPlayer *player) {
    if (player->isOpen && player->state == 0) {
        player->isOpen = FALSE;
        CloseStreamBufferSlot(player->stream);
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007C0F4
 * @note Size: 0x22C
 *
 * THPPlayerOpen: opens the movie `desc` names and reads its header and
 * video/audio info.
 */
BOOL ThpPlayerOpen(ThpPlayer *player, void *desc, BOOL onMemory) {
    u32 i;

    if (player == NULL) {
        return FALSE;
    }
    if (player->isOpen) {
        return FALSE;
    }
    memset(&player->videoInfo, 0, sizeof(THPVideoInfo));
    memset(&player->audioInfo, 0, sizeof(THPAudioInfo));
    player->stream = OpenDvdAudioStream(desc, "rb");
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
    player->audioExist = FALSE;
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
            player->audioExist = TRUE;
            break;
        default:
            return FALSE;
        }
    }
    player->internalState = 0;
    player->state = 0;
    player->playFlag = 0;
    player->isOnMemory = onMemory;
    player->isOpen = TRUE;
    player->curVolume = 127.0f;
    player->targetVolume = player->curVolume;
    player->rampCount = 0;
    return TRUE;
}

/**
 * @note Address: 0x8007C320
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerQuit: restores the AI DMA callback the player replaced and
 * frees it.
 */
void ThpPlayerQuit(ThpPlayer *player) {
    if (player != NULL) {
        BOOL interrupt;

        LCDisable();
        interrupt = OSDisableInterrupts();
        if (player->oldAIDCallback != NULL) {
            AIRegisterDMACallback(player->oldAIDCallback);
        }
        OSRestoreInterrupts(interrupt);
        GameHeapFree(player);
        g_thpPlayer = NULL;
    }
}

/**
 * @note Address: 0x8007C38C
 * @note Size: 0x148
 *
 * THPPlayerInit: allocates the player, hooks the audio DMA callback and,
 * without an external audio system, starts DMA from its own silent
 * buffers. Returns NULL on failure.
 */
ThpPlayer *ThpPlayerInit(s32 audioSystem) {
    BOOL interrupt;
    ThpPlayer *player = GameHeapAlloc(sizeof(ThpPlayer));

    if (player == NULL) {
        return NULL;
    }
    memset(player, 0, sizeof(ThpPlayer));
    LCEnable();
    OSInitMessageQueue(&player->usedTextureSetQueue, player->usedTextureSetMessage, 3);
    if (THPInit() == FALSE) {
        GameHeapFree(player);
        return NULL;
    }
    interrupt = OSDisableInterrupts();
    g_thpPlayer = player;
    player->audioSystem = audioSystem;
    player->soundBufferIndex = 0;
    player->lastAudioBuffer = NULL;
    player->curAudioBuffer = NULL;
    player->oldAIDCallback = AIRegisterDMACallback(ThpAudioMixCallback);
    if (player->oldAIDCallback == NULL && player->audioSystem != 0) {
        AIRegisterDMACallback(NULL);
        OSRestoreInterrupts(interrupt);
        GameHeapFree(player);
        g_thpPlayer = NULL;
        return NULL;
    }
    OSRestoreInterrupts(interrupt);
    if (player->audioSystem == 0) {
        memset(player->soundBuffer, 0, sizeof(player->soundBuffer));
        DCFlushRange(player->soundBuffer, sizeof(player->soundBuffer));
        AIInitDMA((u32) player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
        AIStartDMA();
    }
    return player;
}
