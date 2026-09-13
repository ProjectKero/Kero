#ifndef _GAME_GAMEBOOT
#define _GAME_GAMEBOOT

#include <dolphin/types.h>
#include "game/LanguageMenu.h"
#include "game/CardFileRecordScan.h"

/* RunBootSequence's own ~0x2E39A0-byte card-init scratch allocation. The
 * `records` array (game/CardFileRecordScan.c's own CardFileRecord type,
 * confirmed stride 0x5B40) is a real field here, not a separately-managed
 * raw offset - game/UpdateCardBootLoad.c's own case-4 record search uses
 * `cardState->records[i].fileNo`/`.statBytes` directly. Past the array
 * (CARDMemoryCard workArea, worker-thread stack, RibbitKing-save read
 * destination) stays raw offset-documented bytes instead, since those
 * regions are owned/typed by game/UpdateCardBootLoad.c - see
 * game/GameBoot.c's own top comment for the full field-by-field layout. */
typedef struct BootCardState {
    u8 started;
    u8 phase;
    u8 cardMounted;
    u8 saveLoaded;
    u8 done;
    u8 pad5[3];
    s32 recordCount;
    LanguageMenuState languageMenu;
    u8 pad28[0xC0 - 0x28]; /* unconfirmed - never read/written anywhere in this project */
    CardFileRecord records[CARD_MAX_FILE];
} BootCardState;

/* RunBootSequence's own 11-stage boot/loading state machine (its
 * local `tableOffset` variable) - a SEPARATE, inner state machine from
 * the top-level `GameStateIndex`/`g_gameStates` one, entirely finished
 * and torn down before MainLoop's own per-frame loop ever starts. */
typedef enum BootStage {
    BOOT_STAGE_SPLASH = 0,           /* boot splash screen, held for kBootSplashHoldSeconds */
    BOOT_STAGE_SPLASH_EXIT = 1,      /* single-frame transition out of the splash (calls StartBootSplashExitFade once) */
    BOOT_STAGE_CARD_LOAD = 2,        /* memory-card bring-up (UpdateCardBootLoad): mounts the card, scans for a "RibbitKing" save, reads it if found - see game/UpdateCardBootLoad.c. Gated on the SAME fade-in timer StartBootSplashExitFade started in stage 1 (revealing the language-select background as it completes), not an independent progress bar. Switches DVD to async read mode on completion */
    BOOT_STAGE_LANGUAGE_SELECT = 3,  /* CONFIRMED: the real interactive language-select menu, first-boot only - see UpdateLanguageSelectMenu */
    BOOT_STAGE_AMBIENT_TRACK_A = 4,  /* MaybePlayAmbientTrack(0, 0x14) */
    BOOT_STAGE_AMBIENT_TRACK_B = 5,  /* MaybePlayAmbientTrack(1, 0) */
    BOOT_STAGE_SONG_BANK_LOAD = 6,   /* LoadSongBank() */
    BOOT_STAGE_MUSIC_STREAM_INIT = 7, /* InitMusicStreamStateThunk -> InitMusicStreamState() - zeroes g_musicStreamState and kicks its dispatch case to 1 */
    BOOT_STAGE_PAD_RUMBLE_INIT = 8,  /* InitPadRumbleChannelTable() - allocates+seeds the 4-entry pad-rumble channel table (lbl_8029C068), stops all controller motors */
    BOOT_STAGE_FINAL_LOAD_FADE = 9,  /* StartBootFinalLoadFade() - starts the timer BOOT_STAGE_FINAL_LOAD polls below */
    BOOT_STAGE_FINAL_LOAD = 10       /* polls the fade-out timer BOOT_STAGE_FINAL_LOAD_FADE started (AdvanceScreenFadeOverlay); completion ends the boot sequence - see game/StartBootFinalLoadFade.c for why this isn't a "progress bar" */
} BootStage;

void RunBootSequence(void);

#endif
