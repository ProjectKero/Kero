#ifndef _GAME_GAMEBOOT
#define _GAME_GAMEBOOT

#include <dolphin/types.h>

/* MaybeRunBootSequence's own 11-stage boot/loading state machine (its
 * local `tableOffset` variable) - a SEPARATE, inner state machine from
 * the top-level `GameStateIndex`/`g_gameStates` one, entirely finished
 * and torn down before MainLoop's own per-frame loop ever starts. The 2
 * remaining UNKNOWN entries are real, distinct stages (each calls a
 * still-unnamed function) but their purpose isn't guessed at, per this
 * project's standing rule against inventing plausible-sounding but
 * unverified names. */
typedef enum BootStage {
    BOOT_STAGE_SPLASH = 0,           /* boot splash screen, held for kBootSplashHoldSeconds */
    BOOT_STAGE_SPLASH_EXIT = 1,      /* single-frame transition out of the splash (calls fn_80024C5C once) */
    BOOT_STAGE_CARD_LOAD = 2,        /* progress-bar-gated memory-card bring-up (fn_80005724): mounts the card, scans for a "RibbitKing" save, reads it if found - see game/fn_80005724.c. Switches DVD to async read mode on completion */
    BOOT_STAGE_LANGUAGE_SELECT = 3,  /* CONFIRMED: the real interactive language-select menu, first-boot only - see UpdateLanguageSelectMenu */
    BOOT_STAGE_AMBIENT_TRACK_A = 4,  /* MaybePlayAmbientTrack(0, 0x14) */
    BOOT_STAGE_AMBIENT_TRACK_B = 5,  /* MaybePlayAmbientTrack(1, 0) */
    BOOT_STAGE_SONG_BANK_LOAD = 6,   /* MaybeLoadSongBank() */
    BOOT_STAGE_MUSIC_STREAM_INIT = 7, /* Thunk_800CCF74 -> InitMusicStreamState() - zeroes g_musicStreamState and kicks its dispatch case to 1 */
    BOOT_STAGE_PAD_RUMBLE_INIT = 8,  /* InitPadRumbleChannelTable() - allocates+seeds the 4-entry pad-rumble channel table (lbl_8029C068), stops all controller motors */
    BOOT_STAGE_UNKNOWN_9 = 9,        /* calls fn_80024BA0() - real purpose not confirmed */
    BOOT_STAGE_FINAL_LOAD = 10       /* 2nd progress-bar gate (MaybeAdvanceGrowState); completion ends the boot sequence */
} BootStage;

void MaybeRunBootSequence(void);

#endif
