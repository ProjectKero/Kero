#ifndef GAME_CHARACTERSTATS_H
#define GAME_CHARACTERSTATS_H

#include <dolphin/types.h>

/* A character's 7 stat words, copied into the player's record. */
typedef struct CharacterStats {
    u32 words[7];
} CharacterStats;

/* The stats of each character kind. */
extern CharacterStats g_characterStats[20];

#endif
