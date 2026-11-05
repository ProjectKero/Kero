#ifndef _GAME_FRONTENDSTATE
#define _GAME_FRONTENDSTATE

#include <dolphin/types.h>
#include "game/TextWindow.h"
#include "game/Movie.h"
#include "game/LanguageMenu.h"
#include "game/TextureCacheEntry.h"
#include "game/PadTriggerPopup.h"

/*
 * The front-end state block shared by every g_frontEndPhaseHandlers phase
 * (FrontEndPhases), which each phase calls `item`; held in
 * `g_frontEndState`.
 *
 * InitFrontEndState allocates it (0x500 bytes, zeroed) and sets `phase` to
 * FRONT_END_PHASE_ENTRY. ExitFrontEndState releases `helpOverlayHandle`
 * through ReleasePadTriggerPopupRecord, frees `titleCatBuffer` and
 * `auxBuffer` if set, then frees the block and clears `g_frontEndState`.
 *
 * One linear struct, with the same meaning for every phase at each offset:
 *   (1) a header (0x00-0x0F, plus xHeld at 0x24 and scrollPhase at 0x2A)
 *       that the dispatcher (UpdateFrontEndState) reads and writes whatever
 *       the phase;
 *   (2) the title%s.cat sub-images (0x54-0x9C), loaded once by FRONT_END_PHASE_ENTRY
 *       (FrontEndEntry) and drawn by whichever phase wants them;
 *   (3) the per-item highlight scales (0x10-0x23): three in the main menu,
 *       five in the options menu;
 *   (4) phase-private fields: the options menu's at 0x25-0x53 and the
 *       language menu's at 0x4D8.
 * Every phase handler takes this one type (FrontEndPhaseHandler).
 *
 * No phase ever sets prevPhase to 0xA, so the draw code's check for it never
 * fires (see DrawAwaitSaveSlotSelectLoadBackground in game/FrontEnd.c).
 */
typedef struct FrontEndState {
    u8 phase;             /* 0x00 - a FrontEndPhase value (game/FrontEndPhase.h) */
    u8 prevPhase;         /* 0x01 - a FrontEndPhase value (game/FrontEndPhase.h) */
    u8 initialized;       /* 0x02 - also used by
                            * OptionsLanguageSetting's own FRONT_END_PHASE_LANGUAGE_SETTING as
                            * a 0/1/2 sub-step counter, same "own byte 2"
                            * convention every phase reuses. */
    u8 cursor;            /* 0x03 */
    f32 promptScale;      /* 0x04 - ALSO written
                            * (to g_menuCursorScaleMin, never read back) by
                            * OptionsLanguageSetting's own FRONT_END_PHASE_LANGUAGE_SETTING on
                            * entry - i.e. this is really a generic
                            * "whichever phase is active gets a scratch
                            * float here" slot, not exclusively the title-
                            * screen pulse value (that's just FRONT_END_PHASE_TITLE_SCREEN/FRONT_END_PHASE_MAIN_MENU/FRONT_END_PHASE_OPTIONS_MENU's
                            * OWN use of it). */
    Movie *movie;         /* 0x08 - the video playing behind the menus, if any;
                            * drawn and released by UpdateFrontEndState */
    TextWindowState *textWindow; /* 0x0C - the movie's subtitles, drawn while it plays */
    f32 itemScale[5];     /* 0x10 - each item's highlight scale (the main menu
                            * uses three, the options menu five) */
    u8 xHeld;             /* 0x24 - X is held; read and reset by the
                            * dispatcher (UpdateFrontEndState) to gate
                            * the helpOverlayHandle widget below, and
                            * reset to 0 by OptionsLanguageSetting's
                            * own FRONT_END_PHASE_LANGUAGE_SETTING on entry */
    /* 0x25-0x29: the options menu's copies of the GameSettings it edits */
    u8 stereoMono;        /* 0x25 - GameSettings.optionFlags bit 0: 0/1 */
    u8 bgmVolume;         /* 0x26 - 0-3 */
    u8 seVolume;          /* 0x27 - 0-3 */
    u8 rumble;            /* 0x28 - the Vibration row: OPTION_FLAG_RUMBLE of GameSettings.optionFlags */
    u8 controllerLayout;    /* 0x29 - 0-2 */
    u16 scrollPhase;      /* 0x2A - background scroll counter:
                            * UpdateFrontEndState advances it every tick
                            * whatever the phase and wraps it to 0 at
                            * 0x780. The options menu's draw feeds it to
                            * DrawTiledScrollBackground's `span`. */
    /* 0x2C-0x53: the options menu's animation state */
    u8 blinkPhase;        /* 0x2C - 0-2, advances every time blinkTimer wraps */
    u8 blinkTimer;        /* 0x2D - countdown: 20 when first armed, 15 after every wrap */
    f32 stereoMonoScale[2]; /* 0x30 - highlight scale of each Stereo/Mono button */
    u8 pad38[4];
    f32 rumbleScale[2]; /* 0x3C - highlight scale of row 3's two buttons */
    u8 pad44[4];
    f32 controllerLayoutScale[3]; /* 0x48 - highlight scale of each Controller Type button */
    TextureCacheEntry languageBgEntry; /* 0x54-0x5F - the language menu's
                            * background, passed as `renderCtx` to
                            * DrawLanguageSelectMenu by
                            * DrawLanguageSelectBackground (FRONT_END_PHASE_LANGUAGE_SETTING's draw
                            * case). FrontEndEntry's loop does not fill it;
                            * what does is unknown. */
    TextureCacheEntry entries[5]; /* 0x60-0x9B - the five title%s.cat
                            * sub-images, loaded once by FRONT_END_PHASE_ENTRY
                            * (FrontEndEntry) from one LZ-compressed
                            * archive. DrawLoadingScreenBackground (FRONT_END_PHASE_LOAD_SEQUENCE)
                            * draws entries[0]/[1], DrawFrontEndBackground
                            * (the background of FRONT_END_PHASE_TITLE_SCREEN, FRONT_END_PHASE_MAIN_MENU, FRONT_END_PHASE_OPTIONS_MENU and FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD) entries[2]/[3]. */
    void *titleCatBuffer; /* 0x9C - the decompressed title%s.cat buffer,
                            * set by FrontEndEntry (NULL on a failed load)
                            * and freed by ExitFrontEndState */
    void *auxBuffer;       /* 0xA0 - another heap buffer, freed like
                            * titleCatBuffer by ExitFrontEndState; nothing
                            * known sets it */
    PadTriggerPopupRecord *helpOverlayHandle; /* 0xA4 - the Help message overlay shown while
                            * X is held: created through
                            * `SetupHelpPopupWidget(mask, -1, resourceSlot)`
                            * (the generic message-box allocator) once xHeld
                            * is set while this is NULL, released through
                            * `ReleasePadTriggerPopupRecord` (and reset to
                            * NULL) when X is let go, and released by
                            * ExitFrontEndState if still up. */
    u8 pad_a8[0x430];     /* 0xA8-0x4D7 - unknown */
    LanguageMenuState languageMenu; /* 0x4D8-0x4F3 - FRONT_END_PHASE_LANGUAGE_SETTING's own private
                            * UpdateLanguageSelectMenu/DrawLanguageSelectMenu
                            * widget instance (OptionsLanguageSetting),
                            * the same reusable widget GameBoot's
                            * separate boot-time scratch buffer also embeds
                            * (a DIFFERENT allocation, not this one - see
                            * that file's own `scratch` local). */
    u8 padEnd[0xC];       /* 0x4F4-0x4FF - trailing bytes up to the
                            * 0x500-byte allocation */
} FrontEndState; /* 0x500 bytes total */

/* The front-end state, allocated by InitFrontEndState and freed by ExitFrontEndState; NULL otherwise. */
extern FrontEndState *g_frontEndState;

#endif
