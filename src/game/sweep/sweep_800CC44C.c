#include <dolphin/types.h>
#include "game/sweep_800CC44C.h"
#include "game/MusicTrackTable.h"
#include "game/RequestMusicStreamStart.h"

/**
 * @note Address: 0x800CC44C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with only its table flags' bit 0.
 */
void fn_800CC44C(s32 track) {
    MusicTrackEntry *entry = &lbl_80167938[track];

    RequestMusicStreamStart(entry->filename, entry->flags & 1);
}

/**
 * @note Address: 0x800CC488
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with its table flags' bit 0 plus bit 1.
 */
void fn_800CC488(s32 track) {
    MusicTrackEntry *entry = &lbl_80167938[track];

    RequestMusicStreamStart(entry->filename, (entry->flags & 1) | 2);
}

/**
 * @note Address: 0x800CC4C8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with its table flags unchanged.
 */
void fn_800CC4C8(s32 track) {
    MusicTrackEntry *entry = &lbl_80167938[track];

    RequestMusicStreamStart(entry->filename, entry->flags);
}
