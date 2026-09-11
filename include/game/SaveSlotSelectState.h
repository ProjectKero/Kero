#ifndef GAME_SAVESLOTSELECTSTATE_H
#define GAME_SAVESLOTSELECTSTATE_H

#include <dolphin/types.h>

/* The persistent per-instance state for `g_gameStates[GAME_STATE_SAVE_SLOT_SELECT]`/
 * `g_gameStates[GAME_STATE_SAVE_SLOT_DELETE]` (see include/game/GameState.h) -
 * i.e. the block `MaybeInitSaveSlotSelectState` allocates and stores into the
 * global pointer variable `lbl_8029C168`, which `MaybeUpdateSaveSlotSelectState`
 * and `MaybeExitSaveSlotSelectState` (all 3 still raw asm, not yet ported to C)
 * read back every frame, and which this file's own
 * `MaybeDrawSaveSlotSelectScreen`/`MaybeDrawSaveSlotBox` also re-fetch
 * directly via that same global rather than receiving it as a parameter.
 *
 * NOT the same struct as `HubItem` (include/game/HubItem.h) - that one is
 * state 0's own g_hubTransitionHandlers scratch block, allocated/owned by a
 * completely different init function. This is a separate persistent block,
 * evidenced by its own global pointer variable and its own per-frame
 * dispatch table (`lbl_8016EFF0`, indexed by this struct's own `phase`
 * byte, called from inside `MaybeUpdateSaveSlotSelectState`'s per-elapsed-frame
 * catch-up loop - not yet independently decompiled).
 *
 * Real name/role: despite the historical "MovieState2" name (which predates
 * this investigation and was never based on decompiled content - just the
 * enum's guessed label), ground-truth disasm of this cluster shows no movie/
 * cutscene playback anywhere. Every real thing this state does - reading
 * `g_saveDataBuffer`'s 4 save-slot records directly (see include/game/
 * SaveSlotState.h), drawing each slot's own localized "Play Time"/"Money"/
 * "NEW" labels (see game/sweep_data/sweep_data_801696EC.c's `lbl_8016A058`/
 * `lbl_8016A088`), and tracking a live 0-3 `cursor` field - is exactly the
 * user-identified "PLAY WHICH GAME?" 4-save-slot picker screen shown at
 * boot. `mode` (below) most likely selects between this screen's 2 known
 * entry points: `GAME_STATE_SAVE_SLOT_SELECT` ("Start a game", cursor 0/1 from
 * `UpdateMainMenuState`) and `GAME_STATE_SAVE_SLOT_DELETE` ("Delete a saved
 * game", cursor 1) - both index the exact same
 * MaybeInitSaveSlotSelectState/MaybeUpdateSaveSlotSelectState/MaybeExitSaveSlotSelectState triple
 * (confirmed via a raw g_gameStates table dump, see game/
 * HubTransitionAwaitSaveSlotSelectLoad.c's own top comment), which only makes sense
 * if one shared implementation serves both a "pick a slot to play" flow and
 * a "pick a slot to delete" flow, gated by a single mode-like field - `mode`
 * is the strongest candidate found so far (it also picks between 2 distinct
 * icon-quad sets in `MaybeDrawSaveSlotSelectScreen`, and independently gates
 * which of 2 "kind" values `MaybeUpdateSaveSlotSelectState` passes to the shared
 * hint/message-box widget factory `fn_800BFC14` for its own X-held help
 * overlay - the same generic factory HubItem.helpOverlayHandle uses).
 *
 * Only the fields this file's own 2 draw functions actually touch are
 * modeled below - `MaybeUpdateSaveSlotSelectState`'s own disasm shows several more
 * confirmed-real offsets not needed here (+0x1 prevPhase-style byte, +0x2
 * sub-step counter, +0x10 pointer to a sound-channel-like struct, +0x18 a
 * help-overlay-handle field mirroring HubItem's own +0xA4, +0x54 a pointer
 * freed once per elapsed-frame batch, +0x63 an xHeld-equivalent flag, +0x64/
 * +0x66 small animation-phase timers, +0x6D/+0x72 a language-change-detect
 * latch) - left out on purpose rather than guessed at, following this
 * project's own "leave unconfirmed fields as bare offsets, don't invent a
 * false total size" convention (see include/game/SaveSlotState.h). This
 * struct's REAL total size is therefore larger than `sizeof` reports here;
 * never allocate one from this header alone. */
typedef struct SaveSlotSelectState {
    u8 pad00[0x3];
    u8 cursor;    /* +0x3 - selected save-slot cursor, 0-3; also the boolean
                    * source (`cursor == slotIndex`) for each slot's own
                    * highlighted/dimmed draw state in MaybeDrawSaveSlotBox. */
    u8 pad04[0x8];
    u32 bgScrollPhase; /* +0xC - free-running counter MaybeUpdateSaveSlotSelectState
                    * advances every real elapsed frame (wraps at 0x780,
                    * same wrap value as HubItem.scrollPhase); drives the
                    * scrolling background tile grid below via a rotate-
                    * based offset, not a plain modulo. */
    u8 pad10[0x28 - 0x10];
    s32 bgTextureCacheIndex; /* +0x28 - message-texture-cache slot index for
                    * the shared background/decoration atlas, same role as
                    * OptionsMenuState.bgTextureCacheIndex/HubItem's own
                    * entries[4].boundIndex. */
    u8 pad2C[0x60 - 0x2C];
    u8 mode;      /* +0x60 - 0/nonzero mode flag, see this header's own top
                    * comment; selects between 2 icon-quad sets here and 2
                    * message-box "kind" values in MaybeUpdateSaveSlotSelectState. */
} SaveSlotSelectState;

#endif
