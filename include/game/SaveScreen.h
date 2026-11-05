#ifndef GAME_SAVESCREEN_H
#define GAME_SAVESCREEN_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"

/* The save screen's (GAME_STATE_SAVE_SCREEN's) phase: an index into
 * g_saveScreenStateHandlers. Each tick UpdateSaveScreenState calls the
 * current phase's handler and moves to the phase it returns (-1 stays).
 * Stored as a u8 in SaveSlotSelectState.phase/.prevPhase, the same fields
 * the save slot picker uses for SaveSlotSelectPhase. */
typedef enum SaveScreenPhase {
    SAVE_SCREEN_PHASE_DIALOGUE = 0,            /* SaveScreenPhaseDialogue: the event-script save dialogue; the first phase */
    SAVE_SCREEN_PHASE_RESET_CARD = 1,          /* SaveScreenPhaseResetCard: clears the card state and unmounts the card */
    SAVE_SCREEN_PHASE_PROBE_CARD = 2,          /* SaveScreenPhaseProbeCard: waits for a card in slot A; B goes back to the dialogue */
    SAVE_SCREEN_PHASE_EXIT = 3,                /* SaveScreenPhaseExit: dialogue step 5 */
    SAVE_SCREEN_PHASE_EXIT_ALT = 4,            /* SaveScreenPhaseExit: dialogue step 6, same as SAVE_SCREEN_PHASE_EXIT */
    SAVE_SCREEN_PHASE_MOUNT_CARD = 5,          /* SaveScreenPhaseMountCard */
    SAVE_SCREEN_PHASE_SCAN_CARD = 6,           /* SaveScreenPhaseScanCard: lists the card's files */
    SAVE_SCREEN_PHASE_READ_SAVE_FILE = 7,      /* SaveScreenPhaseReadSaveFile: reads and checks "RibbitKing" */
    SAVE_SCREEN_PHASE_CONFIRM_SAVE = 8,        /* SaveScreenPhaseConfirmSave: "Do you wish to save...?" */
    SAVE_SCREEN_PHASE_CONFIRM_DELETE_FILE = 9, /* SaveScreenPhaseConfirmDeleteFile: offers to delete a broken save file */
    SAVE_SCREEN_PHASE_CONFIRM_FORMAT = 10,     /* SaveScreenPhaseConfirmFormat: offers to format an unreadable card */
    SAVE_SCREEN_PHASE_WRITE_SAVE_FILE = 11,    /* SaveScreenPhaseWriteSaveFile */
    SAVE_SCREEN_PHASE_SHOW_CARD_ERROR = 12,    /* SaveScreenPhaseShowCardError: shows a card message until A/B or the card changes */
    SAVE_SCREEN_PHASE_REPROBE_CARD = 13,       /* SaveScreenPhaseReprobeCard: nothing goes here */
    SAVE_SCREEN_PHASE_CONFIRM_OVERWRITE = 14   /* SaveScreenPhaseConfirmOverwrite: the card holds another save; overwrite it? */
} SaveScreenPhase;

void SetSaveScreenMessageText(const char *text);

s32 IsSaveScreenMessageFinished(void);

s32 SaveScreenPhaseShowCardError(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseProbeCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseReprobeCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseConfirmFormat(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void DrawSaveScreenOverlay(SaveSlotSelectState *state);
s32 SaveScreenPhaseConfirmOverwrite(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseConfirmDeleteFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void InitSaveScreenState(void);
void ExitSaveScreenState(void);
void UpdateSaveScreenState(s32 elapsedFrames);
s32 SaveScreenPhaseDialogue(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseExit(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseResetCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseMountCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseScanCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseReadSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseConfirmSave(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void PrepareSaveCardFile(SaveSlotSelectState *state);
s32 SaveScreenPhaseWriteSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
