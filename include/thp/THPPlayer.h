#ifndef _GAME_THPPLAYER
#define _GAME_THPPLAYER

#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx.h>
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"

/* The game's THP movie player: the Dolphin SDK THPPlayer sample adapted to
 * take the player as an argument. Its layout is the sample's with the
 * leading DVDFileInfo replaced by one word. */

typedef struct THPHeader {
    char magic[4];
    u32 version;
    u32 bufsize;
    u32 audioMaxSamples;
    f32 frameRate;
    u32 numFrames;
    u32 firstFrameSize;
    u32 movieDataSize;
    u32 compInfoDataOffsets;
    u32 offsetDataOffsets;
    u32 movieDataOffsets;
    u32 finalFrameDataOffsets;
} THPHeader;

typedef struct THPFrameCompInfo {
    u32 numComponents;
    u8 frameComp[16];
} THPFrameCompInfo;

typedef struct THPVideoInfo {
    u32 xSize;
    u32 ySize;
    u32 videoType;
} THPVideoInfo;

typedef struct THPAudioInfo {
    u32 sndChannels;
    u32 sndFrequency;
    u32 sndNumSamples;
    u32 sndNumTracks;
} THPAudioInfo;

typedef struct THPReadBuffer {
    u8 *ptr;
    s32 frameNumber;
    BOOL isValid;
} THPReadBuffer;

typedef struct THPTextureSet {
    u8 *ytexture;
    u8 *utexture;
    u8 *vtexture;
    s32 frameNumber;
} THPTextureSet;

typedef struct THPAudioBuffer {
    s16 *buffer;
    s16 *curPtr;
    u32 validSample;
} THPAudioBuffer;

/* THPPlayer.state and internalState */
typedef enum THPPlayerState {
    THP_PLAYER_STOP,
    THP_PLAYER_PREPARE,
    THP_PLAYER_PLAY,
    THP_PLAYER_PLAYED,
    THP_PLAYER_PAUSE,
    THP_PLAYER_ERROR,
} THPPlayerState;

typedef struct THPPlayer {
    StreamBuffer *stream;       /* +0x00: the open movie file */
    THPHeader header;           /* +0x04 */
    THPFrameCompInfo compInfo;  /* +0x34 */
    THPVideoInfo videoInfo;     /* +0x48 */
    THPAudioInfo audioInfo;     /* +0x54 */
    void *thpWork;              /* +0x64 */
    volatile BOOL open;         /* +0x68: volatile - see THPPlayerGetAudioInfo */
    volatile u8 state;          /* +0x6C: also changed by PlayControl in the VI callback */
    u8 internalState;           /* +0x6D */
    u8 playFlag;                /* +0x6E */
    u8 audioExist;              /* +0x6F */
    s32 dvdError;               /* +0x70 */
    s32 videoError;             /* +0x74 */
    BOOL onMemory;              /* +0x78 */
    u8 *movieData;              /* +0x7C */
    s32 initOffset;             /* +0x80 */
    s32 initReadSize;           /* +0x84 */
    s32 initReadFrame;          /* +0x88 */
    u32 curField;               /* +0x8C */
    s64 retaceCount;            /* +0x90: the sample's spelling */
    s32 prevCount;              /* +0x98 */
    s32 curCount;               /* +0x9C */
    s32 videoDecodeCount;       /* +0xA0 */
    f32 curVolume;              /* +0xA4 */
    f32 targetVolume;           /* +0xA8 */
    f32 deltaVolume;            /* +0xAC */
    s32 rampCount;              /* +0xB0 */
    s32 curAudioTrack;          /* +0xB4 */
    s32 curVideoNumber;         /* +0xB8 */
    s32 curAudioNumber;         /* +0xBC */
    THPTextureSet *dispTextureSet;    /* +0xC0 */
    THPAudioBuffer *playAudioBuffer;  /* +0xC4 */
    THPReadBuffer readBuffer[10];     /* +0xC8 */
    THPTextureSet textureSet[3];      /* +0x140 */
    THPAudioBuffer audioBuffer[3];    /* +0x170 */
    /* The sample's file-scope state: */
    s32 audioSystem;            /* +0x194 */
    s32 soundBufferIndex;       /* +0x198 */
    s16 *lastAudioBuffer;       /* +0x19C */
    s16 *curAudioBuffer;        /* +0x1A0 */
    AIDCallback oldAIDCallback; /* +0x1A4 */
    VIRetraceCallback oldVIPostCallback; /* +0x1A8 */
    u8 pad1AC[0x1C0 - 0x1AC];
    s16 soundBuffer[2][0x140];  /* +0x1C0 */
    OSMessageQueue prepareReadyQueue;      /* +0x6C0 */
    OSMessageQueue usedTextureSetQueue;    /* +0x6E0 */
    OSMessage prepareReadyMessage;         /* +0x700 */
    OSMessage usedTextureSetMessage[3];    /* +0x704 */
    /* THPRead.c: */
    BOOL readThreadCreated;                /* +0x710 */
    OSThread readThread;                   /* +0x718 */
    u8 readThreadStack[0x1000];            /* +0xA30 */
    OSMessageQueue freeReadBufferQueue;    /* +0x1A30 */
    OSMessageQueue readedBufferQueue;      /* +0x1A50 */
    OSMessageQueue readedBufferQueue2;     /* +0x1A70 */
    OSMessage freeReadBufferMessage[10];   /* +0x1A90 */
    OSMessage readedBufferMessage[10];     /* +0x1AB8 */
    OSMessage readedBufferMessage2[10];    /* +0x1AE0 */
    /* THPAudioDecode.c: */
    BOOL audioDecodeThreadCreated;         /* +0x1B08 */
    OSThread audioDecodeThread;            /* +0x1B10 */
    void *audioDecodeTask;                 /* +0x1E28: movie data when playing from memory */
    u8 audioDecodeThreadStack[0x1000];     /* +0x1E2C */
    OSMessageQueue freeAudioBufferQueue;   /* +0x2E2C */
    OSMessageQueue decodedAudioBufferQueue; /* +0x2E4C */
    OSMessage freeAudioBufferMessage[3];   /* +0x2E6C */
    OSMessage decodedAudioBufferMessage[3]; /* +0x2E78 */
    /* THPVideoDecode.c: */
    BOOL videoDecodeThreadCreated;         /* +0x2E84 */
    OSThread videoDecodeThread;            /* +0x2E88 */
    void *videoDecodeTask;                 /* +0x31A0: movie data when playing from memory */
    u8 videoDecodeThreadStack[0x1000];     /* +0x31A4 */
    OSMessageQueue freeTextureSetQueue;    /* +0x41A4 */
    OSMessageQueue decodedTextureSetQueue; /* +0x41C4 */
    OSMessage freeTextureSetMessage[3];    /* +0x41E4 */
    OSMessage decodedTextureSetMessage[3]; /* +0x41F0 */
    BOOL first;                            /* +0x41FC */
} THPPlayer;

/* The game's replacement for the sample's static ActivePlayer: the player
 * THPPlayerInit allocated, for the AI and VI callbacks. */
extern THPPlayer *g_thpPlayer;

/* The sample's static VolumeTable, left in the game's data. */
extern u16 VolumeTable[128];

/* THPPlayer.c */
THPPlayer *THPPlayerInit(s32 audioSystem);
void THPPlayerQuit(THPPlayer *player);
BOOL THPPlayerOpen(THPPlayer *player, char **path, BOOL onMemory);
BOOL THPPlayerClose(THPPlayer *player);
u32 THPPlayerCalcNeedMemory(THPPlayer *player);
BOOL THPPlayerSetBuffer(THPPlayer *player, u8 *data);
void PrepareReady(THPPlayer *player, BOOL flag);
BOOL THPPlayerPrepare(THPPlayer *player, s32 frame, u8 flag, s32 audioTrack);
BOOL THPPlayerPlay(THPPlayer *player);
void THPPlayerStop(THPPlayer *player);
s32 THPPlayerDrawCurrentFrame(THPPlayer *player, GXRenderModeObj *rmode, s32 x, s32 y, s32 polyWidth,
                              s32 polyHeight);
void THPPlayerDrawDone(THPPlayer *player);
BOOL THPPlayerSetVolume(THPPlayer *player, s32 vol, s32 duration);

/* THPRead.c */
BOOL CreateReadThread(THPPlayer *player, OSPriority priority);
void ReadThreadStart(THPPlayer *player);
void ReadThreadCancel(THPPlayer *player);
OSMessage PopReadedBuffer(THPPlayer *player);
void PushFreeReadBuffer(THPPlayer *player, OSMessage buffer);
OSMessage PopReadedBuffer2(THPPlayer *player);
void PushReadedBuffer2(THPPlayer *player, OSMessage buffer);

/* THPAudioDecode.c */
BOOL CreateAudioDecodeThread(THPPlayer *player, OSPriority priority, void *ptr);
void AudioDecodeThreadStart(THPPlayer *player);
void AudioDecodeThreadCancel(THPPlayer *player);
void PushFreeAudioBuffer(THPPlayer *player, OSMessage buf);
OSMessage PopDecodedAudioBuffer(THPPlayer *player, s32 flag);

/* THPVideoDecode.c */
BOOL CreateVideoDecodeThread(THPPlayer *player, OSPriority priority, void *ptr);
void VideoDecodeThreadStart(THPPlayer *player);
void VideoDecodeThreadCancel(THPPlayer *player);
void PushFreeTextureSet(THPPlayer *player, OSMessage buffer);
OSMessage PopDecodedTextureSet(THPPlayer *player, s32 flag);

/* THPDraw.c */
void THPGXRestore(void);
void THPGXYuv2RgbSetup(GXRenderModeObj *rmode);
void THPGXYuv2RgbDraw(u8 *yImage, u8 *uImage, u8 *vImage, s32 x, s32 y, s32 texWidth, s32 texHeight,
                      s32 polyWidth, s32 polyHeight);

/* THPPlayerGetAudioInfo, returning the player's own audio info rather than
 * copying it: NULL unless the player is open. Retail reads `open` once more
 * and discards it before the test (most likely a release-build assert that
 * still evaluates its expression); the discarded read of the volatile field
 * reproduces that load. */
static inline THPAudioInfo *THPPlayerGetAudioInfo(THPPlayer *player) {
    (void) player->open;
    if (player->open) {
        return &player->audioInfo;
    }
    return NULL;
}

#endif
