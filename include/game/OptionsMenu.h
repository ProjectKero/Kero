#ifndef _GAME_OPTIONSMENU
#define _GAME_OPTIONSMENU

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* Real per-instance state for the interactive Options menu (phase 4 of
 * g_hubTransitionHandlers, see game/HubTransition.c's own top comment),
 * carved out of the same 10-entry hub "item" blob every other phase
 * handler reuses for its own private scratch - only the fields this
 * function itself touches are named here, following the same
 * per-phase-reinterpretation convention as LanguageMenuState/
 * MaybeRunHubTransitionLoadSequence's own item-blob usage. See
 * game/HubItem.h for the full, confirmed shape of that shared blob (real
 * 0x500-byte GameHeapAlloc size, and the cross-phase/dispatcher-owned
 * fields - e.g. `scrollPhase` below is the exact same offset/field as
 * HubItem.scrollPhase, advanced generically every tick regardless of which
 * phase is active, not an Options-exclusive counter). 5 selectable
 * rows (cursor 0-4) map 1:1 onto the retail Options screen the user
 * already screenshotted: Sound (Stereo/Mono), BGM volume, SE volume,
 * a 2-choice toggle (Vibration?), and Controller Type (A/B/C) - matching
 * GameSettings' own bgmVolume/seVolume/controllerType fields exactly, plus
 * 2 single-bit fields packed into GameSettings.soundModeOffset (bit 0 =
 * the Stereo/Mono choice already documented there; bit 2, newly found
 * here, is a second on/off toggle GameSettings.h had only guessed might
 * live in its unconfirmed `pad6` bytes - it doesn't, it's this bit). */
typedef struct OptionsMenuState {
    u8 unk0[2];       /* 0x00-0x01 - unconfirmed, not touched by this function */
    u8 initialized;   /* 0x02 - 0 the first time this phase runs after entry, then 1 (same "own byte 2" scratch convention other phases reuse) */
    u8 cursor;        /* 0x03 - selected row, 0-4 */
    u8 unk4[0xC];     /* 0x04-0x0F - unconfirmed/unused by this function */
    f32 rowScale[5];  /* 0x10-0x23 - per-row (0-4) highlight-scale animation value */
    u8 xHeld;         /* 0x24 - mirrors PAD_BUTTON_X held-this-frame; while held, the rest of this function is skipped entirely */
    u8 stereoMono;     /* 0x25 - GameSettings.soundModeOffset bit 0 mirror: 0/1 */
    u8 bgmVolume;      /* 0x26 - GameSettings.bgmVolume mirror: 0-3 */
    u8 seVolume;       /* 0x27 - GameSettings.seVolume mirror: 0-3 */
    u8 toggle28;       /* 0x28 - GameSettings.soundModeOffset bit 2 mirror: 0/1, purpose unconfirmed (Vibration?) */
    u8 controllerType; /* 0x29 - GameSettings.controllerType mirror: 0-2 */
    u16 scrollPhase;   /* 0x2A - CONFIRMED via a real byte-level diff pass of game/SoundOptionsMenuDraw.c against retail (a single `lhz`, zero-extending - the prior s16/`lha` claim was wrong, never actually raw_bytes_match-verified): fed straight into MaybeDrawTiledScrollBackground's `span` parameter as this menu's scrolling-background phase - presumably advanced once per frame somewhere not yet independently confirmed. Matches HubItem.scrollPhase's own already-correct u16 typing (same shared field, see this struct's own top comment). */
    u8 blinkPhase;     /* 0x2C - 0-2, advances every time blinkTimer wraps */
    u8 blinkTimer;     /* 0x2D - countdown, 0x14 (20) on first arm, 0xF (15) on every wrap after */
    u8 unk2E[2];       /* 0x2E-0x2F - unconfirmed */
    f32 stereoMonoScale[2]; /* 0x30/0x34 - per-choice highlight scale for the Stereo/Mono row's own 2 buttons */
    u8 unk38[4];            /* 0x38-0x3B - real gap between the 2 sub-choice-scale clusters below (confirmed via the memset(this+0x30, 0, 0x24) call zeroing 0x30-0x53 as one contiguous run, but the 2 gaps inside it are never individually touched by this function) */
    f32 toggle28Scale[2];   /* 0x3C/0x40 - per-choice highlight scale for row 3's own 2 buttons */
    u8 unk44[4];            /* 0x44-0x47 - real gap, same as unk38 above */
    f32 controllerTypeScale[3]; /* 0x48/0x4C/0x50 - per-choice highlight scale for the Controller Type row's own 3 buttons */
    u8 unk54[0x44]; /* 0x54-0x97 - unconfirmed/unused by either MaybeUpdateSoundOptionsMenu or MaybeDrawSoundOptionsMenu; likely other fields of the same shared hub `item` blob (see game/HubTransitionEntry.c) unrelated to the Options screen specifically. */
    s32 bgTextureCacheIndex; /* 0x98 - texture-cache slot index for a shared background/decoration texture, read straight into BindTextTexture by game/SoundOptionsMenuDraw.c. Lines up exactly with the 5th texture-cache "entry" MaybeHubTransitionEntry populates at item+0x90 (this is that same entry's own +8 "texture-cache index" sub-field, per game/FlushMessageTextureCacheEntry.c's struct writeup) - real evidence the hub's shared texture-cache entries (loaded once from title%s.cat) are reused by more than one hub-phase screen, not exclusive to a single "title screen". */
} OptionsMenuState;

/* Real Options-menu update handler (phase 4 of g_hubTransitionHandlers,
 * .text:0x80023A8C, size 0x780) - paired with the already-landed draw
 * routine MaybeDrawSoundOptionsMenu (game/SoundOptionsMenuDraw.c-to-be,
 * currently still fn_-named at .text:0x80022DEC). Reachable 2 ways,
 * both confirmed by this function's own exit logic: (1) from the real
 * main menu (UpdateMainMenuState, phase 3) pressing the back button with
 * "Options" selected, and (2) directly from MaybeHubTransitionEntry
 * (phase 7) when resuming the hub from a paused Hole Preview (state 19) -
 * exiting via the confirm button (PAD_BUTTON_A, always -> phase 3/main
 * menu) or the back button (PAD_BUTTON_B, checks g_prevGameStateIndex:
 * if it's still 19/Hole Preview, re-requests state 19 to resume the
 * paused round instead of falling through to the main menu) both save
 * every row back into the real g_gameSettings fields first. NOT a title
 * screen - this is the real, already-screenshotted retail Options menu. */
s32 MaybeUpdateSoundOptionsMenu(OptionsMenuState *menuState, PadSlot *pad, f32 elapsedSeconds);

#endif
