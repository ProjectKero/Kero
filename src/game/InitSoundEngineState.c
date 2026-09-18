#include <dolphin/types.h>
#include <dolphin/os.h>
#include <string.h>
#include "game/GameSettings.h"
#include "game/SaveSlotState.h"
#include "game/InitSoundEngineState.h"

/* Real size confirmed via symbols.txt (0x418, matching this function's own
 * memset call exactly) - the real 4-slot Memory Card save-data buffer
 * (RENAMED 2026-09 from lbl_80264280/"persistent sound-engine state
 * block" - see include/game/SaveSlotState.h for the full identification:
 * a 0x18-byte header + 4 of the 0x100-byte save-slot records
 * g_currentSaveSlot points into, confirmed via game/sweep/sweep_8009C48C.c/
 * sweep_8009C960.c's Memory Card slot-picker/loader handlers). */
extern u8 g_saveDataBuffer[0x418];

/* Zeroed (NULL'd) here at boot; CONFIRMED as a second alias of
 * g_currentSaveSlot (game/sweep/sweep_8009C48C.c's own fn_8009C48C
 * publishes it as `lbl_8029C03C = g_currentSaveSlot;` once a save slot is
 * picked) - see game/MainLoop.c's own extern comment and
 * include/game/SaveSlotState.h's playSeconds field for the full identity
 * chain. */
extern SaveSlotData* lbl_8029C03C;

/* This function's own 4 confirmed sub-struct fields (+0x3E/+0xB6/+0xB7/
 * +0xC8), given real names/types instead of raw offset casts - purely a
 * local convenience type for this file (mirrors AllocSpawnRangesFromTemplate.c's
 * own local MinMaxPair/SpawnRanges convention), NOT the project-wide
 * g_currentSaveSlot type: include/game/SaveSlotState.h's own comment
 * lists several more confirmed fields from OTHER files (+0x41, +4/+6,
 * +0x7C, +0x1D..0x22) that are too sparse/non-contiguous to be worth a
 * single shared struct yet, so g_currentSaveSlot itself stays declared
 * `void*` there. Field offsets/types confirmed by this function's own
 * disasm (a u16 flags word, 2 u8 volume levels, 1 u8 controller-type
 * byte - see this function's own top comment). */
typedef struct SaveSlotInitFields {
    u8 pad00[0x3E];
    u16 flags; /* seeded from GameSettings.soundModeOffset, OR'd with bit0 if OSGetSoundMode() reports a non-default mode */
    u8 pad40[0xB6 - 0x40];
    u8 bgmVolume;
    u8 seVolume;
    u8 padB8[0xC8 - 0xB8];
    u8 controllerType;
} SaveSlotInitFields;

/**
 * @note Address: 0x8009A9A8
 * @note Size: 0x94
 * @note Match: 88.92% (fuzzy)
 *
 * Confirmed via ground-truth disasm of the retail passthrough object
 * (build/GKREB2/obj/game/InitSoundEngineState.o). Boot-time save-slot
 * init (function name kept as-is; only the misnamed g_currentSaveSlot/
 * lbl_80264280 globals it sets up were renamed, see include/game/
 * SaveSlotState.h): zeroes the persistent g_saveDataBuffer block, resets a counter, points
 * g_currentSaveSlot at a sub-struct 0x18 bytes into that block, and seeds that
 * sub-struct's flags word (+0x3E) from g_gameSettings.soundModeOffset -
 * OR'ing in bit 0 if OSGetSoundMode() reports a non-default mode. Then
 * copies g_gameSettings.bgmVolume/seVolume/controllerType into 3 more
 * sub-struct fields (+0xB6/+0xB7/+0xC8) - see include/game/GameSettings.h
 * for how those 3 fields map to a real Options-screen screenshot. The
 * final 3-field-copy block is now TRUE 100% (raw_bytes_match) using plain
 * `g_gameSettings.field` reads and direct
 * `((SaveSlotInitFields*)g_currentSaveSlot)->field` stores (this
 * file's own local struct, see its own top comment) - no local re-caching
 * `g_currentSaveSlot` across statements, matching the "always re-fetch a
 * nested pointer field" convention documented on SaveSlotState.h/
 * game/LevelState.c; re-verified byte-for-byte identical via
 * raw_bytes_match after converting the raw offset casts to real
 * SaveSlotInitFields field accesses. Retyping
 * GameSettings.soundModeOffset from `s16` to `u16` (this function's own
 * read is the only load site; MainLoop.c's write always goes through an
 * explicit `*(s16*)&`/local-s16 cast so its store codegen is unaffected)
 * fixed a real `lha`-vs-`lhz` mismatch, dropping this function from 11
 * mismatched words down to 3. Residual gap (raw_bytes_match: 3/37 words):
 * retail schedules the `g_gameSettings.soundModeOffset` read AFTER the
 * `lbl_8029C03C = 0` store (word order zero-store, then read), while our
 * compile schedules the same read BEFORE that store regardless of the
 * two statements' source order - tried 4 reorderings (before/after each
 * other, with/without a separate `u16` temp) and all 4 produced the
 * identical 3-word diff, so this is treated as a genuine MWCC -O4
 * independent-store scheduling choice, not a source-shape bug; not
 * chased further.
 */
void MaybeInitSoundEngineState(void) {
    SaveSlotInitFields *state;

    memset(g_saveDataBuffer, 0, 0x418);
    lbl_8029C03C = 0;
    state = (SaveSlotInitFields *) (g_saveDataBuffer + 0x18);
    g_currentSaveSlot = state;
    state->flags = g_gameSettings.soundModeOffset;

    if (OSGetSoundMode() != 0) {
        ((SaveSlotInitFields *) g_currentSaveSlot)->flags |= 1;
    }

    ((SaveSlotInitFields *) g_currentSaveSlot)->bgmVolume = g_gameSettings.bgmVolume;
    ((SaveSlotInitFields *) g_currentSaveSlot)->seVolume = g_gameSettings.seVolume;
    ((SaveSlotInitFields *) g_currentSaveSlot)->controllerType = g_gameSettings.controllerType;
}
