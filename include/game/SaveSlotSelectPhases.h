#ifndef GAME_SAVESLOTSELECTPHASES_H
#define GAME_SAVESLOTSELECTPHASES_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"

/* The save slot picker's (GAME_STATE_SAVE_SLOT_SELECT's and
 * GAME_STATE_SAVE_SLOT_DELETE's) phase: an index into
 * g_saveSlotSelectPhaseHandlers. Each tick UpdateSaveSlotSelectState calls
 * the current phase's handler and moves to the phase it returns (-1 stays).
 * Stored as a u8 (SaveSlotSelectState.phase/.prevPhase). The save screen
 * (SaveScreen.c) uses the same state struct with its own phase table. */
typedef enum SaveSlotSelectPhase {
    SAVE_SLOT_SELECT_PHASE_INIT = 0,                /* SaveSlotPhaseInit: resets the picker and unmounts the card */
    SAVE_SLOT_SELECT_PHASE_PROBE_CARD = 1,          /* ProbeSaveSlotSelectCard: waits for a card to show up in slot A */
    SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW = 2, /* WaitAndFadeSaveSlotSelectTransition: fade out, then GAME_STATE_HOLE_PREVIEW */
    SAVE_SLOT_SELECT_PHASE_EXIT_TO_FRONT_END = 3,   /* WaitAndFadeSaveSlotSelectTransition: fade out, then back to GAME_STATE_FRONT_END */
    SAVE_SLOT_SELECT_PHASE_MOUNT_CARD = 4,          /* SaveSlotPhaseMountCard */
    SAVE_SLOT_SELECT_PHASE_SCAN_CARD = 5,           /* SaveSlotPhaseScanCard: lists the card's files */
    SAVE_SLOT_SELECT_PHASE_READ_SAVE_FILE = 6,      /* SaveSlotPhaseReadSaveFile: loads "RibbitKing" into g_saveDataBuffer */
    SAVE_SLOT_SELECT_PHASE_PICK_SLOT = 7,           /* SaveSlotPhasePickSlot: the slot picker itself */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_DELETE_FILE = 8, /* SaveSlotPhaseConfirmDeleteFile: offers to delete a broken save file */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT = 9,      /* SaveSlotPhaseConfirmFormat: offers to format an unreadable card */
    SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON = 10,    /* SaveSlotPhaseWaitForButton: shows an error until A or B */
    SAVE_SLOT_SELECT_PHASE_HOLD_11 = 11,            /* SaveSlotPhaseHold11: always stays; nothing goes here */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_ERASE = 12,      /* SaveSlotPhaseConfirmErase: "Erase Ribbit King save data?" (delete mode) */
    SAVE_SLOT_SELECT_PHASE_WRITE_SAVE_FILE = 13,    /* SaveSlotPhaseWriteSaveFile */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_SAVE = 14,       /* SaveSlotPhaseConfirmSave: "Do you want to save your game data...?" */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_CONTINUE = 15,   /* SaveSlotPhaseConfirmContinue: "you won't be able to save" - start anyway? */
    SAVE_SLOT_SELECT_PHASE_HOLD_16 = 16,            /* SaveSlotPhaseHold16: always stays; nothing goes here */
    SAVE_SLOT_SELECT_PHASE_HOLD_17 = 17             /* SaveSlotPhaseHold17: always stays; nothing goes here */
} SaveSlotSelectPhase;

/* One save slot select phase: returns the next phase, or -1 to stay. */
typedef s32 (*SaveSlotSelectPhaseHandler)(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
