#include <dolphin/types.h>
#include "game/PreloadMusicTrack.h"
#include "game/PreloadMusicFile.h"
#include "game/PlayStreamTrack.h"
#include "game/MusicTrackTable.h"
#include "game/RequestMusicStreamStart.h"

/**
 * @note Address: 0x800CC418
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Looks up `g_musicTracks[value]`'s own `filename` field (the 76-track
 * music table, see include/game/MusicTrackTable.h) and forwards it to
 * the real no-op PreloadMusicFile. Was previously unclaimed, address-
 * contiguous right before this file's own function below; confirmed 1
 * real caller (game/ActorEventHandlerCluster_8002ABA8.c), passing a
 * dead load from `ctx-4`.
 */
void PreloadMusicTrack(s32 value) {
    PreloadMusicFile((s32) g_musicTracks[value].filename);
}

/**
 * @note Address: 0x800CC44C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with only its table flags' bit 0.
 */
void PlayStreamTrackAsSe(s32 track) {
    MusicTrackEntry *entry = &g_musicTracks[track];

    RequestMusicStreamStart(entry->filename, entry->flags & 1);
}

/**
 * @note Address: 0x800CC488
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with its table flags' bit 0 plus bit 1.
 */
void PlayStreamTrackAsBgm(s32 track) {
    MusicTrackEntry *entry = &g_musicTracks[track];

    RequestMusicStreamStart(entry->filename, (entry->flags & 1) | 2);
}

/**
 * @note Address: 0x800CC4C8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with its table flags unchanged.
 */
void PlayStreamTrack(s32 track) {
    MusicTrackEntry *entry = &g_musicTracks[track];

    RequestMusicStreamStart(entry->filename, entry->flags);
}
