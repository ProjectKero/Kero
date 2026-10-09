#ifndef GAME_FRONTEND_H
#define GAME_FRONTEND_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/FrontEndState.h"
#include "game/FrontEndPhase.h"
#include "game/FrontEndLayout.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/LocalizedText.h"
#include "game/LanguageMenu.h"

s32 FrontEndIdle(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndFirstBoot(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

void DrawSoundOptionsMenu(struct FrontEndState *menuState);

void DrawLanguageSelectMenu(TextureCacheEntry *cache, LanguageMenuState *menuState);

void DrawBootSplashBackground(TextureCacheEntry *cache);

void SetGameLanguage(s32 language);

s32 GetLanguage(void);

void ResetLanguageToDefault(void);

s32 FrontEndAwaitSaveSlotSelectLoad(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* Real per-instance state for the interactive Options menu (phase 4 of
 * g_frontEndPhaseHandlers, see game/FrontEndPhases.c's own top comment),
 * carved out of the same 10-entry hub "item" blob every other phase
 * handler reuses for its own private scratch - only the fields this
 * menu's fields are FrontEndState's (stereoMono..controllerTypeScale,
 * rowScale[5], and the shared scrollPhase the dispatcher advances). 5 selectable
 * rows (cursor 0-4) map 1:1 onto the retail Options screen the user
 * already screenshotted: Sound (Stereo/Mono), BGM volume, SE volume,
 * a 2-choice toggle (Vibration?), and Controller Type (A/B/C) - matching
 * GameSettings' own bgmVolume/seVolume/controllerType fields exactly, plus
 * 2 single-bit fields packed into GameSettings.soundModeOffset (bit 0 =
 * the Stereo/Mono choice already documented there; bit 2, newly found
 * here, is a second on/off toggle GameSettings.h had only guessed might
 * live in its unconfirmed `pad6` bytes - it doesn't, it's this bit). */
/* Real Options-menu update handler (phase 4 of g_frontEndPhaseHandlers,
 * .text:0x80023A8C, size 0x780) - paired with the already-landed draw
 * routine DrawSoundOptionsMenu (game/SoundOptionsMenuDraw.c-to-be,
 * currently still fn_-named at .text:0x80022DEC). Reachable 2 ways,
 * both confirmed by this function's own exit logic: (1) from the real
 * main menu (UpdateMainMenuState, phase 3) pressing the back button with
 * "Options" selected, and (2) directly from FrontEndEntry
 * (phase 7) when resuming the hub from a paused Hole Preview (state 19) -
 * exiting via the confirm button (PAD_BUTTON_A, always -> phase 3/main
 * menu) or the back button (PAD_BUTTON_B, checks g_prevGameStateIndex:
 * if it's still 19/Hole Preview, re-requests state 19 to resume the
 * paused round instead of falling through to the main menu) both save
 * every row back into the real g_gameSettings fields first. NOT a title
 * screen - this is the real, already-screenshotted retail Options menu. */
s32 UpdateSoundOptionsMenu(struct FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds);

s32 UpdateLanguageSettingScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* Real interactive 2-way language-toggle widget (game/LanguageSelectMenu.c)
 * - reused by both the one-time boot prompt (game/GameBoot.c) and a
 * second, not-yet-confirmed-reachable screen (game/OptionsLanguageSetting.c).
 * Returns 0 while running, 1 once confirmed. */
s32 UpdateLanguageSelectMenu(PadSlot *pad, LanguageMenuState *menuState, f32 elapsedSeconds);

/* The interactive main menu is phase 3 of g_frontEndPhaseHandlers; its
 * state is FrontEndState's: `initialized`, `cursor` (0 "Start a game",
 * 1 "Delete a saved game", 2 "Options", confirmed by the user's
 * screenshot), `promptScale`, `cursorScale[3]` and `xHeld` (hold X for the
 * Help overlay, the same convention the options menu uses). */
/* Real main-menu update handler (phase 3 of g_frontEndPhaseHandlers,
 * .text:0x800245C4, size 0x1C4). Decompiled from scratch to settle the
 * "where's the real title screen" investigation (see
 * kero_mainloop_exoskeleton / kero_undecompiled_leads memories for the full
 * prior back-and-forth): this function is immediately, fully interactive
 * from its very first frame - `initialized` is a one-time float/cursor
 * setup flag only, never a "waiting for a press-START gate" sub-state, and
 * there is no internal sub-phase before the 3-item cursor becomes live.
 * The ONLY press-and-hold affordance found anywhere in the front-end machine or
 * GameBoot.c's boot sequence is this function's own X-held Help-overlay
 * check (see FrontEndState.xHeld) - which the user specifically
 * remembered belonging to a separate, earlier "interactive title screen
 * requiring press START to continue". No such separate title-screen
 * function/state was found anywhere in g_gameStates (all 22 real slots
 * already named), the 10-entry g_frontEndPhaseHandlers table (every phase
 * re-examined this session), or GameBoot.c's 11-stage boot switch (also
 * re-examined this session) - so either this main-menu screen doubles as
 * what the user remembers as "the title screen" (its own still-unported
 * draw routine may show a fading "press start"-style prompt via
 * `promptScale` above concurrently with the 3-item list, rather than
 * gating the list behind a separate press), or the real title screen lives
 * in code not yet found by this investigation.
 *
 * Confirm/back are cursor-independent at the button level: PAD_BUTTON_A
 * (the "confirm" SFX, 0x179) computes `cursor < 2 ? 5 : 4` - i.e. cursor 2
 * ("Options") goes straight to phase 4 (the real Options menu, confirmed
 * elsewhere), while cursor 0 ("Start a game") OR cursor 1 ("Delete a saved
 * game") BOTH go to phase 5 (FrontEndAwaitSaveSlotSelectLoad, a loading-
 * bar gate that then queues g_gameStates index 11 or 21 based on this same
 * cursor byte - 0=state 11, 1=state 21). States 11/21 share byte-identical
 * init/update/exit function pointers (InitSaveSlotSelectState/
 * UpdateSaveSlotSelectState/ExitSaveSlotSelectState); InitSaveSlotSelectState itself
 * computes `isState21 = (g_gameStateIndex == 0x15)` into its own struct,
 * confirming the shared code branches internally on which of the two it
 * is - state 21 (from "Delete a saved game") is the real entry point into
 * a shared, table-driven, 18-phase Memory Card Manager widget (game/
 * sweep/sweep_8009AA3C.c's own 13-entry `MemoryCardConfigHandler` table at
 * .data:0x8016F000, SaveSlotPhaseReadSaveFile/SaveSlotPhasePickSlot/etc). That widget's own phase
 * 12 init (.text:0x8009B638) is what loads and displays the literal string
 * "Erase Ribbit King save data?" (found by a raw DOL string search at
 * .rodata:0x80145B64, indexed as English message 11 of a 4-language x
 * 19-message table at .data:0x801699A4 via a 4-entry per-language
 * base-pointer table at .data:0x80169B4C, selected by the current language
 * returned from GetLanguage).
 *
 * CORRECTION 2026-09-05: an earlier pass of this same investigation
 * mis-identified `.text:0x8009AA44` (the single `bl` target at
 * .text:0x8009D6EC) as this Memory Card Manager widget's own "open"
 * function, based on its address falling immediately after
 * `sweep_8009AA3C.c`'s own table-entry-7 stub rather than on decompiled
 * content. Ground-truth decompile (game/SaveSlotSelectDraw.c's
 * DrawSaveSlotSelectScreen, formerly fn_8009AA44) shows this is
 * unrelated: it's the save-slot-select SCREEN's own draw routine, called
 * once per elapsed-frame batch by UpdateSaveSlotSelectState, and it
 * never calls into the `MemoryCardConfigHandler` table or any of its 13
 * entries anywhere in its body. The real connection between
 * UpdateSaveSlotSelectState and the Memory Card Manager widget almost
 * certainly runs through UpdateSaveSlotSelectState's OWN separate
 * per-`phase`-byte dispatch table instead (`g_saveSlotSelectPhaseHandlers`, 18 real
 * `void*` entries - see include/game/SaveSlotSelectState.h's own top
 * comment) - not yet independently confirmed since neither
 * UpdateSaveSlotSelectState nor that table's own 18 callees are
 * decompiled yet. So the "ONLY direct caller found" claim below is now
 * retracted specifically for 0x8009AA44 (which is NOT a caller of this
 * widget at all); whether some OTHER, still-unfound caller reaches the
 * widget directly remains exactly as open a question as it was before this
 * correction.
 *
 * As far as this investigation could trace via both `bl`-caller
 * and raw-pointer-table scans - the "Erase Ribbit King save data?" screen
 * is reachable ONLY through this main-menu path (cursor 1 + confirm), not
 * via any separate direct-from-title-screen shortcut. The user's own
 * memory that the delete-save screen is ALSO reachable directly from the
 * title screen remains an open, unresolved clue: it may point at a
 * genuinely separate, still-unfound trigger (e.g. an automatic corrupted-
 * save check before the main menu ever appears - the SAME message table
 * has several other corrupted-card/no-card messages at neighboring
 * indices), or it may simply reflect that the title screen and this
 * confirmed 3-item main menu are, in the shipped game, the SAME screen the
 * player perceives as two.
 *
 * PAD_BUTTON_B (the "back" SFX, 0x17B) is cursor-INDEPENDENT: pressed from
 * ANY cursor position it unconditionally returns phase 2
 * (ConfirmMainMenuSelection, .text:0x8002478C - a delay gate that itself
 * unconditionally calls StartNewGameSetup once its timer elapses, unless
 * canceled via PAD_BUTTON_START which routes back to phase 3 here) - i.e. a
 * global "quick start a new game" shortcut independent of the highlighted
 * item, confirmed structurally (no cursor check gates this path at all).
 *
 * TRUE 100% - confirmed via raw_bytes_match against retail (ported from a
 * from-scratch disasm read, compiled byte-for-byte identical on the first
 * try, no manual tuning needed).
 */
s32 UpdateMainMenuState(struct FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds);

s32 UpdateTitleScreenState(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* The phase handlers in g_frontEndPhaseHandlers. */
s32 FrontEndForwardToTitleScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* Real 3-arg signature (FrontEndState*, PadSlot*, f32 elapsedSeconds), s32
 * return - was void(void), a stale placeholder that dropped all 3 real
 * arguments AND the real return value. See game/RunFrontEndLoadSequence.c
 * for the full writeup. */
s32 RunFrontEndLoadSequence(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

void StartBootFinalLoadFade(void);

void StartBootSplashExitFade(void);

void UpdateFrontEndState(s32 tickCount);

s32 FrontEndEntry(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

void ExitFrontEndState(void);

void InitFrontEndState(void);

extern TexturedRect g_frontEndBackgroundRect;    /* the shared background's left 512 px */

extern TexturedRect g_frontEndMenuRects[10];

/* [0] the background's right strip, [1] the menu frame,
                                                  * [2]/[3] an item's icon (not selected/selected),
                                                  * [4 + 2 * item] its box, +1 when selected */
extern FloatUvRect g_frontEndTitleBox;           /* DrawPulsingTitleBox's box */

extern TexturedRect g_frontEndLoadingRectEarly;  /* loading screen, steps 0-4 */

extern TexturedRect g_frontEndLoadingRectLate;   /* loading screen, steps 5 on */

extern TexturedRect g_languageSelectBgRects[2];         /* each choice's panel */

extern TexturedRect g_languageSelectCursorRects[4];     /* [2 * choice] its highlighted label, +1 its plain one */

extern TexturedRect g_languageSelectChoiceRects[2];     /* each choice's label */

extern TexturedRect g_languageSelectDecorRects[4];

extern TexturedRect g_bootSplashRect;                   /* DrawBootSplashBackground's quad */

extern TexturedRect g_soundOptionsRects[49];            /* each selectable pair: [n] selected, [n + 1] not */

extern TexturedRect g_controllerIconRects[8];

extern u8 g_controllerIconIndices[3][6];                /* per controller type: its 6 icons */

extern s16 g_controllerIconPositions[6][2];             /* {x, y} of each icon */

#endif
