#ifndef GAME_MUSICTRACKTABLE_H
#define GAME_MUSICTRACKTABLE_H

#include <dolphin/types.h>

/* One entry of the 76-track music table (g_musicTracks, defined in
 * game/sweep_data/sweep_data_80167448.c). `flags` is passed to
 * RequestMusicStreamStart: bit 0 -> rateFlagLow, bit 1 -> rateSelect. */
typedef struct MusicTrackEntry {
    s32 flags;
    char *filename;  /* audio stream filename in the sweep_data_80143640.c string pool */
} MusicTrackEntry;

extern MusicTrackEntry g_musicTracks[76];

#endif
