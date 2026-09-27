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
 * @note Match: 100% (fuzzy)
 *
 * Boot-time save-slot init: clears g_saveDataBuffer, points
 * g_currentSaveSlot at the slot 0x18 bytes into it, and seeds its flags
 * from g_gameSettings.soundModeOffset (bit 0 set when OSGetSoundMode()
 * returns nonzero), then copies the BGM/SE volumes and controller type
 * from g_gameSettings.
 */
void InitSoundEngineState(void) {
    memset(g_saveDataBuffer, 0, 0x418);
    lbl_8029C03C = 0;
    g_currentSaveSlot = (SaveSlotInitFields *) (g_saveDataBuffer + 0x18);
    ((SaveSlotInitFields *) g_currentSaveSlot)->flags = g_gameSettings.soundModeOffset;

    if (OSGetSoundMode() != 0) {
        ((SaveSlotInitFields *) g_currentSaveSlot)->flags |= 1;
    }

    ((SaveSlotInitFields *) g_currentSaveSlot)->bgmVolume = g_gameSettings.bgmVolume;
    ((SaveSlotInitFields *) g_currentSaveSlot)->seVolume = g_gameSettings.seVolume;
    ((SaveSlotInitFields *) g_currentSaveSlot)->controllerType = g_gameSettings.controllerType;
}
