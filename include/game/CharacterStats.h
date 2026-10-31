#ifndef GAME_CHARACTERSTATS_H
#define GAME_CHARACTERSTATS_H

#include <dolphin/types.h>

/* A character's stats, copied into the player's record. */
typedef struct CharacterStats {
    f32 launchSpeedScale;  /* 0x00: scales the throw: CalcProjectileSpeed(20 * launchSpeedScale, ...) */
    f32 aimCap;      /* 0x04: the aim angle clamp (ApplyAttractAimInput) */
    f32 stat08;      /* 0x08: 1.0 for every character; no reader found */
    f32 stat0C;      /* 0x0C: 1.0 for every character; no reader found */
    u32 reserved[3]; /* 0x10: always 0 */
} CharacterStats;

/* The stats of each character kind. */
extern CharacterStats g_characterStats[20];

#endif
