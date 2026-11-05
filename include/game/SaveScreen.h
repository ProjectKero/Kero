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
    SAVE_SCREEN_PHASE_DIALOGUE = 0,            /* UpdateSaveScreenActorState: the event-script save dialogue; the first phase */
    SAVE_SCREEN_PHASE_RESET_CARD = 1,          /* InitConfigDependentState: clears the card state and unmounts the card */
    SAVE_SCREEN_PHASE_PROBE_CARD = 2,          /* PollCardStatusOrCancel: waits for a card in slot A; B goes back to the dialogue */
    SAVE_SCREEN_PHASE_EXIT = 3,                /* WaitAndFadeSaveScreenTransition: dialogue step 5 */
    SAVE_SCREEN_PHASE_EXIT_ALT = 4,            /* WaitAndFadeSaveScreenTransition: dialogue step 6, same as SAVE_SCREEN_PHASE_EXIT */
    SAVE_SCREEN_PHASE_MOUNT_CARD = 5,          /* UpdateSaveCardMountPhase */
    SAVE_SCREEN_PHASE_SCAN_CARD = 6,           /* UpdateSaveCardScanPhase: lists the card's files */
    SAVE_SCREEN_PHASE_READ_SAVE_FILE = 7,      /* ValidateSaveRecordMagicChecksum: reads and checks "RibbitKing" */
    SAVE_SCREEN_PHASE_CONFIRM_SAVE = 8,        /* SaveScreenPhaseConfirmSave: "Do you wish to save...?" */
    SAVE_SCREEN_PHASE_CONFIRM_DELETE_FILE = 9, /* SaveScreenPhaseConfirmDeleteFile: offers to delete a broken save file */
    SAVE_SCREEN_PHASE_CONFIRM_FORMAT = 10,     /* RunSaveConfirmPopup: offers to format an unreadable card */
    SAVE_SCREEN_PHASE_WRITE_SAVE_FILE = 11,    /* BuildOrRepairSaveRecord */
    SAVE_SCREEN_PHASE_SHOW_CARD_ERROR = 12,    /* PollCardStatusChange: shows a card message until A/B or the card changes */
    SAVE_SCREEN_PHASE_REPROBE_CARD = 13,       /* ReprobeCardAfterUnmount: nothing goes here */
    SAVE_SCREEN_PHASE_CONFIRM_OVERWRITE = 14   /* SaveScreenPhaseConfirmOverwrite: the card holds another save; overwrite it? */
} SaveScreenPhase;

void SetSaveScreenMessageText(const char *text);

s32 IsSaveScreenMessageFinished(void);

s32 PollCardStatusChange(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 PollCardStatusOrCancel(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 ReprobeCardAfterUnmount(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 RunSaveConfirmPopup(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void DrawSaveScreenTextCrawl(SaveSlotSelectState *state);
s32 SaveScreenPhaseConfirmOverwrite(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseConfirmDeleteFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void InitSaveScreenState(void);
void ExitSaveScreenState(void);
void UpdateSaveScreenState(s32 elapsedFrames);
s32 UpdateSaveScreenActorState(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 WaitAndFadeSaveScreenTransition(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 InitConfigDependentState(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 UpdateSaveCardMountPhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 UpdateSaveCardScanPhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 ValidateSaveRecordMagicChecksum(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhaseConfirmSave(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void PrepareSaveCardFile(SaveSlotSelectState *state);
s32 BuildOrRepairSaveRecord(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
