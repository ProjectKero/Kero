#ifndef _GAME_MAINMENUSTATE
#define _GAME_MAINMENUSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/FrontEndPhase.h"

struct FrontEndState;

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

#endif
