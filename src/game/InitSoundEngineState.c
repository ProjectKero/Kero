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

/* Zeroed (NULL'd) here at boot; CONFIRMED as a second alias of
 * g_currentSaveSlot (game/sweep/sweep_8009C48C.c's own fn_8009C48C
 * publishes it as `lbl_8029C03C = g_currentSaveSlot;` once a save slot is
 * picked) - see game/MainLoop.c's own extern comment and
 * include/game/SaveSlotState.h's playSeconds field for the full identity
 * chain. */
extern SaveSlotData* lbl_8029C03C;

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
    memset(&g_saveDataBuffer, 0, sizeof(SaveDataBuffer));
    lbl_8029C03C = 0;
    g_currentSaveSlot = &g_saveDataBuffer.slots[0];
    g_currentSaveSlot->flags = g_gameSettings.soundModeOffset;

    if (OSGetSoundMode() != 0) {
        g_currentSaveSlot->flags |= 1;
    }

    g_currentSaveSlot->bgmVolume = g_gameSettings.bgmVolume;
    g_currentSaveSlot->seVolume = g_gameSettings.seVolume;
    g_currentSaveSlot->controllerType = g_gameSettings.controllerType;
}
