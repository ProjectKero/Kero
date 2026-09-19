#ifndef GAME_SOUNDBANKSTATE_H
#define GAME_SOUNDBANKSTATE_H

#include <dolphin/types.h>
#include "game/SoundResampleEngine.h"
#include "game/SongBank.h"

/* Real backing struct for g_songBankState (0x480 bytes, .bss,
 * game/DolphinRuntimeState.c) - previously an opaque `u8[0x480]` array
 * accessed via scattered raw offset casts across 8 different files.
 * Fields below are confirmed by game/InitSoundBankState.c's own real
 * writes (see that file's own doc comment for the full derivation),
 * cross-checked/named against every other real consumer: bgmVolume/
 * seVolume (game/fn_800CDDE4.c/fn_800CDDA4.c), soundMode (game/
 * SoundModeByte.c's GetSoundModeByte/SetSoundModeByte), songTable
 * (game/SongBankTable.c/AcquireSoundChannel.c, see
 * include/game/SongBank.h for the SongBankEntry table itself).
 * Everything else is unconfirmed padding. */
typedef struct SoundBankState {
    void *(*allocFn)(u32);    /* +0x000 */
    void (*freeFn)(void *);   /* +0x004 */
    u8 bgmVolume;              /* +0x008 - see game/fn_800CDDE4.c's own comment */
    u8 seVolume;               /* +0x009 - see game/fn_800CDDA4.c's own comment */
    u8 flagA;                  /* +0x00A */
    u8 pad00B[1];
    void *(*allocFn2)(u32);   /* +0x00C - 2nd copy, unconfirmed which purpose */
    void (*freeFn2)(void *);  /* +0x010 - 2nd copy, unconfirmed which purpose */
    u8 pad014[0xA4 - 0x14];
    u32 fieldA4;               /* +0x0A4 */
    u8 pad0A8[0xB4 - 0xA8];
    f32 fieldB4;                /* +0x0B4 */
    f32 fieldB8;                /* +0x0B8 */
    f32 fieldBC;                /* +0x0BC */
    u8 pad0C0[0xC4 - 0xC0];
    f32 fieldC4;                 /* +0x0C4 */
    u8 pad0C8[0xC9 - 0xC8];
    u8 soundMode;                 /* +0x0C9 */
    u8 busy;                      /* +0x0CA - "init/command in progress" flag */
    u8 pad0CB[0x154 - 0xCB];
    u8 region154[0x290 - 0x154];   /* +0x154 - opaque, passed to still-unclaimed sndAuxCallbackPrepareReverbSTD/sndSetAuxProcessingCallbacks */
    u8 field290;                    /* +0x290 */
    u8 pad291[0x294 - 0x291];
    f32 field294;                    /* +0x294 */
    f32 field298;                    /* +0x298 */
    f32 field29C;                    /* +0x29C */
    f32 field2A0;                    /* +0x2A0 */
    f32 field2A4;                    /* +0x2A4 */
    SoundResampleEngine engine;       /* +0x2A8 */
    u8 pad344[0x404 - 0x344];
    u32 arStackIndices[8];             /* +0x404 - ARInit's own stack_index_addr, 8 entries */
    u8 pad424[0x464 - 0x424];
    SongBankEntry *songTable;           /* +0x464 - see include/game/SongBank.h */
    u8 pad468[0x480 - 0x468];
} SoundBankState;

extern SoundBankState g_songBankState;

#endif
