#ifndef _GAME_GAMEBOOT
#define _GAME_GAMEBOOT

#include <dolphin/types.h>
#include "game/LanguageMenu.h"
#include "game/FrontEnd.h"
#include "game/SetLanguageStringTables.h"
#include "game/CardFileRecordScan.h"

/* Two .sbss bytes beside g_frameTimeNeedsReset that boot zeroes; nothing else
 * is known to read or write them. */
extern u8 g_unusedBootFlag0;

extern u8 g_unusedBootFlag1;

/* RunBootSequence's own ~0x2E39A0-byte card-init scratch allocation. The
 * `records` array (game/CardFileRecordScan.c's own CardFileRecord type,
 * confirmed stride 0x5B40) is a real field here, not a separately-managed
 * raw offset - game/UpdateCardBootLoad.c's own case-4 record search uses
 * `cardState->records[i].fileNo`/`.stat` directly. `workArea` is the
 * CARD work area SubmitCardMountJob hands to CARDMount. The tail past that is a
 * genuine TEMPORAL reuse, not 2 independently-sized regions: the same
 * bytes are StartCardWorkerThread's own stack early on (phase 0),
 * then get overwritten as the RibbitKing-save read destination once the
 * thread is idle (phase 4+, "the thread is parked on its own condvar with
 * shallow stack usage by the time this read runs" - see
 * game/UpdateCardBootLoad.c's own top comment) - modeled as a union of
 * the 2 real uses rather than one arbitrary/misleading `pad[]`. The read
 * destination's own real size is runtime-determined by the actual save
 * file's length (unconfirmed byte-for-byte); `data`'s declared size is
 * just the max this allocation can hold without overflowing. */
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
    u8 workArea[CARD_WORKAREA_SIZE];
    union {
        struct {
            u8 pad[0x1000]; /* unconfirmed - never read/written anywhere in this project */
            u8 stack[0x1000]; /* StartCardWorkerThread's own stack */
        } worker;
        struct {
            u8 pad[0x1420]; /* covers `worker.pad` + the first 0x420 bytes of `worker.stack`, no longer live by read time */
            u8 data[0x4000]; /* found RibbitKing save file's read destination - max size, real length unconfirmed */
        } save;
    };
} BootCardState;

/* RunBootSequence's own 11-stage boot/loading state machine (its
 * local `tableOffset` variable) - a SEPARATE, inner state machine from
 * the top-level `GameStateIndex`/`g_gameStates` one, entirely finished
 * and torn down before MainLoop's own per-frame loop ever starts. */
typedef enum BootStage {
    BOOT_STAGE_SPLASH = 0,           /* boot splash screen, held for 1.5 seconds */
    BOOT_STAGE_SPLASH_EXIT = 1,      /* single-frame transition out of the splash (calls StartBootSplashExitFade once) */
    BOOT_STAGE_CARD_LOAD = 2,        /* memory-card bring-up (UpdateCardBootLoad): mounts the card, scans for a "RibbitKing" save, reads it if found - see game/UpdateCardBootLoad.c. Gated on the SAME fade-in timer StartBootSplashExitFade started in stage 1 (revealing the language-select background as it completes), not an independent progress bar. Switches DVD to async read mode on completion */
    BOOT_STAGE_LANGUAGE_SELECT = 3,  /* CONFIRMED: the real interactive language-select menu, first-boot only - see UpdateLanguageSelectMenu */
    BOOT_STAGE_AMBIENT_TRACK_A = 4,  /* PlayAmbientTrack(0, 0x14) */
    BOOT_STAGE_AMBIENT_TRACK_B = 5,  /* PlayAmbientTrack(1, 0) */
    BOOT_STAGE_SONG_BANK_LOAD = 6,   /* LoadSongBank() */
    BOOT_STAGE_MUSIC_STREAM_INIT = 7, /* InitMusicStreamStateThunk -> InitMusicStreamState() - zeroes g_musicStreamState and kicks its dispatch case to 1 */
    BOOT_STAGE_PAD_RUMBLE_INIT = 8,  /* InitPadRumbleChannelTable() - allocates+seeds the 4-entry pad-rumble channel table (g_padRumbleChannels), stops all controller motors */
    BOOT_STAGE_FINAL_LOAD_FADE = 9,  /* StartBootFinalLoadFade() - starts the timer BOOT_STAGE_FINAL_LOAD polls below */
    BOOT_STAGE_FINAL_LOAD = 10       /* polls the fade-out timer BOOT_STAGE_FINAL_LOAD_FADE started (AdvanceScreenFadeOverlay); completion ends the boot sequence - see game/StartBootFinalLoadFade.c for why this isn't a "progress bar" */
} BootStage;

#endif
