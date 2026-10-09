#ifndef GAME_SOUNDBANKSTATE_H
#define GAME_SOUNDBANKSTATE_H

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SongBank.h"
#include "game/AmbientSoundChannel.h"
#include "game/SoundSystem.h"

/* One pushed MusyX sound group: an ambient track's loaded sound data.
 * The data blob starts with the byte offsets of its four sndPushGroup
 * parts; after the push it is shrunk to end where the samples begin. */
typedef struct SoundGroupRecord {
    u16 groupId;               /* +0x00 - the ambient track id */
    void *data;                /* +0x04 - the shrunk data blob */
    void *project;             /* +0x08 */
    void *sampleDir;           /* +0x0C */
    void *pool;                /* +0x10 */
    void *samples;             /* +0x14 */
} SoundGroupRecord;

/* The game's sound system state (g_songBankState): the MusyX hooks,
 * listener and aux effects it sets up in InitSoundBankState, plus the
 * song table. */
typedef struct SoundBankState {
    void *(*allocFn)(u32);    /* +0x000 */
    void (*freeFn)(void *);   /* +0x004 */
    u8 bgmVolume;              /* +0x008 - see game/FadeBgmMasterVolume.c's own comment */
    u8 seVolume;               /* +0x009 - see game/FadeSeMasterVolume.c's own comment */
    u8 flagA;                  /* +0x00A */
    u8 pad00B[1];
    SND_HOOKS hooks;           /* +0x00C - MusyX's allocator */
    SND_LISTENER listener;     /* +0x014 */
    void *listenerOwner;       /* +0x0A4 - whose view `listener` follows; NULL while not added to MusyX */
    SND_FVECTOR listenerPos;   /* +0x0A8 - last position, for the listener's velocity */
    f32 listenerFrontSurround; /* +0x0B4 - sndAddListenerEx front_sur */
    f32 listenerBackSurround;  /* +0x0B8 - sndAddListenerEx back_sur */
    f32 listenerSoundSpeed;    /* +0x0BC - sndAddListenerEx soundSpeed */
    f32 listenerVolPosOffset;  /* +0x0C0 - sndAddListenerEx volPosOffset */
    f32 emitterComp;             /* +0x0C4 - every 3D sound effect's sndAddEmitter comp */
    u8 groupStackDepth;          /* +0x0C8 - entries used in groupStack */
    u8 soundMode;                 /* +0x0C9 */
    u8 busy;                      /* +0x0CA - "init/command in progress" flag */
    u8 pad0CB[0x154 - 0xCB];
    SND_AUX_REVERBSTD reverb;  /* +0x154 - studio 0's aux A effect */
    SND_AUX_CHORUS chorus;     /* +0x2A8 - studio 0's aux B effect */
    SoundGroupRecord groupStack[8]; /* +0x344 - pushed sound groups, oldest first */
    u32 arStackIndices[8];             /* +0x404 - ARInit's own stack_index_addr, 8 entries */
    u8 pad424[0x464 - 0x424];
    SongBankEntry *songTable;           /* +0x464 - see include/game/SongBank.h */
} SoundBankState; /* 0x468 bytes; the 0x18 after it pad the SDK's 32-byte-aligned DriveInfo */

extern SoundBankState g_songBankState;

#endif
