#ifndef _GAME_FRONTENDPHASE
#define _GAME_FRONTENDPHASE

#include <dolphin/types.h>

/* The front end's (GAME_STATE_FRONT_END's) phase: an index into
 * g_frontEndLayout.handlers. Each tick UpdateFrontEndState calls the
 * current phase's handler and moves to the phase it returns (-1 stays).
 * Stored as a u8 (FrontEndState.phase/.prevPhase).
 *
 * MWCC types `cond ? PHASE_A : PHASE_B` as this enum rather than int, which
 * loses the adjacent-values `base + cond` form; cast each arm to (s32)
 * where retail used it. */
typedef enum FrontEndPhase {
    FRONT_END_PHASE_LOAD_SEQUENCE = 0,           /* RunFrontEndLoadSequence: the asset-streaming load into the title screen */
    FRONT_END_PHASE_FORWARD_TO_TITLE_SCREEN = 1, /* FrontEndForwardToTitleScreen; no handler returns 1 */
    FRONT_END_PHASE_TITLE_SCREEN = 2,            /* UpdateTitleScreenState: "press START", with the attract-mode timeout */
    FRONT_END_PHASE_MAIN_MENU = 3,               /* UpdateMainMenuState: Start a game / Delete a saved game / Options */
    FRONT_END_PHASE_OPTIONS_MENU = 4,            /* UpdateSoundOptionsMenu */
    FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD = 5, /* FrontEndAwaitSaveSlotSelectLoad: waits out the load into save-slot select/delete */
    FRONT_END_PHASE_FIRST_BOOT = 6,              /* FrontEndFirstBoot: sets the default language on a genuine first boot */
    FRONT_END_PHASE_ENTRY = 7,                   /* FrontEndEntry: the first phase; loads title%s.cat and picks the next phase */
    FRONT_END_PHASE_LANGUAGE_SETTING = 8,        /* UpdateLanguageSettingScreen: the Options menu's language screen */
    FRONT_END_PHASE_IDLE = 9                     /* FrontEndIdle: always stays */
} FrontEndPhase;

#endif
