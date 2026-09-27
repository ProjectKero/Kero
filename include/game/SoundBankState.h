#ifndef GAME_SOUNDBANKSTATE_H
#define GAME_SOUNDBANKSTATE_H

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SongBank.h"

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
    u32 listenerActive;        /* +0x0A4 - listener has been added to MusyX */
    u8 pad0A8[0xB4 - 0xA8];
    f32 fieldB4;                /* +0x0B4 */
    f32 fieldB8;                /* +0x0B8 */
    f32 fieldBC;                /* +0x0BC */
    u8 pad0C0[0xC4 - 0xC0];
    f32 emitterComp;             /* +0x0C4 - every 3D sound effect's sndAddEmitter comp */
    u8 pad0C8[0xC9 - 0xC8];
    u8 soundMode;                 /* +0x0C9 */
    u8 busy;                      /* +0x0CA - "init/command in progress" flag */
    u8 pad0CB[0x154 - 0xCB];
    SND_AUX_REVERBSTD reverb;  /* +0x154 - studio 0's aux A effect */
    SND_AUX_CHORUS chorus;     /* +0x2A8 - studio 0's aux B effect */
    u8 pad344[0x404 - 0x344];
    u32 arStackIndices[8];             /* +0x404 - ARInit's own stack_index_addr, 8 entries */
    u8 pad424[0x464 - 0x424];
    SongBankEntry *songTable;           /* +0x464 - see include/game/SongBank.h */
    u8 pad468[0x480 - 0x468];
} SoundBankState;

extern SoundBankState g_songBankState;

#endif
