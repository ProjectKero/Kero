#ifndef _GAME_THPPLAYER
#define _GAME_THPPLAYER

#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include "game/StreamBuffer.h"

/* The game's THP movie player: the Dolphin SDK THPPlayer sample adapted to
 * take the player as an argument. Its layout is the sample's with the
 * leading DVDFileInfo replaced by one word. */

typedef struct THPHeader {
    char magic[4];
    u32 version;
    u32 bufSize;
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
    u8 *yTexture;
    u8 *uTexture;
    u8 *vTexture;
    s32 frameNumber;
} THPTextureSet;

typedef struct THPAudioBuffer {
    s16 *buffer;
    s16 *curPtr;
    u32 validSample;
} THPAudioBuffer;

typedef struct ThpPlayer {
    StreamBuffer *stream;       /* +0x00: the open movie file */
    THPHeader header;           /* +0x04 */
    THPFrameCompInfo compInfo;  /* +0x34 */
    THPVideoInfo videoInfo;     /* +0x48 */
    THPAudioInfo audioInfo;     /* +0x54 */
    void *thpWorkArea;          /* +0x64 */
    BOOL isOpen;                /* +0x68 */
    u8 state;                   /* +0x6C */
    u8 internalState;           /* +0x6D */
    u8 playFlag;                /* +0x6E */
    u8 audioExist;              /* +0x6F */
    s32 dvdError;               /* +0x70 */
    s32 videoError;             /* +0x74 */
    BOOL isOnMemory;            /* +0x78 */
    u8 *movieData;              /* +0x7C */
    s32 initOffset;             /* +0x80 */
    s32 initReadSize;           /* +0x84 */
    s32 initReadFrame;          /* +0x88 */
    u32 curField;               /* +0x8C */
    s64 retraceCount;           /* +0x90 */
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
    u8 pad1A8[0x1C0 - 0x1A8];
    s16 soundBuffer[2][0x140];  /* +0x1C0 */
    OSMessageQueue prepareReadyQueue;      /* +0x6C0 */
    OSMessageQueue usedTextureSetQueue;    /* +0x6E0 */
    void *prepareReadyMessage;             /* +0x700 */
    OSMessage usedTextureSetMessage[3];    /* +0x704 */
    u8 pad710[0x4200 - 0x710];
} ThpPlayer;

extern ThpPlayer *g_thpPlayer;

void ThpPlayerQuit(ThpPlayer *player);
ThpPlayer *ThpPlayerInit(s32 audioSystem);
u32 ThpPlayerCalcNeedMemory(ThpPlayer *player);
BOOL ThpPlayerClose(ThpPlayer *player);
BOOL ThpPlayerOpen(ThpPlayer *player, void *desc, BOOL onMemory);

#endif
