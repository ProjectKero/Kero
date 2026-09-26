#ifndef _GAME_THPPLAYER
#define _GAME_THPPLAYER

#include <dolphin/types.h>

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

typedef struct ThpPlayer {
    u32 unk00;                  /* +0x00 */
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
} ThpPlayer;

u32 ThpPlayerCalcNeedMemory(ThpPlayer *player);

#endif
