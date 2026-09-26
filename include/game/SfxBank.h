#ifndef GAME_SFXBANK_H
#define GAME_SFXBANK_H

#include <dolphin/types.h>

/* A sound-effect bank: its id and its "xxx.sfx" file. The v*.sfx entries
 * are per-character voice banks. */
typedef struct SfxBankEntry {
    s32 id;
    char *path;
} SfxBankEntry;

extern SfxBankEntry g_sfxBanks[24];

#endif
