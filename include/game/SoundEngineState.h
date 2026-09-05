#ifndef GAME_SOUNDENGINESTATE_H
#define GAME_SOUNDENGINESTATE_H

#include <dolphin/types.h>

/* Current sound-engine sub-struct pointer (&lbl_80264280+0x18, set up by
 * game/InitSoundEngineState.c's own MaybeInitSoundEngineState). Real
 * field layout only partially confirmed: +0x3E (flags word), +0xB6/
 * +0xB7/+0xC8 (see game/GameSettings.h's bgmVolume/seVolume/
 * controllerType), +0x41 (game/LevelState.c), +4/+6 (game/
 * PicwickState.c), +0x7C (game/GetSoundEngineField.c) - not enough
 * to model as a real named struct yet,
 * left as an opaque pointer with raw-offset access at each site.
 *
 * +0x1D..0x22 (confirmed via direct disasm of
 * ActorEventHandlerCluster_8002A9B4.c's OpIncrementSoundCategoryCounter/
 * OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter, entries
 * 334/351 of g_actorInitValueHandlers): a base+1-indexed array of (at
 * least) 5 independent per-category byte counters at +0x1E, +0x1F, +0x20,
 * +0x21, +0x22 (index = one-based `categoryId`, byte = `+0x1D+categoryId`),
 * each incremented by 1 (capped at 99 via `fn_8006E3DC(state,
 * categoryId-1) < 0x63` before the store) whenever an in-level
 * "category `categoryId` item collected" actor event fires. NOT part of
 * the +0x70 money/points total (that's a separate, already-confirmed
 * field - see game/ShopMenuGrid.c's own comment). `fn_8006E3DC(state,
 * idx)` (0-based idx, idx = categoryId-1) is the real read-side accessor
 * for these same counters - confirmed by game/ShopMenuGrid.c/
 * game/ShopState.c literally calling `fn_8006E3DC(soundState, 0)`,
 * `fn_8006E3DC(soundState, 1)`, `fn_8006E3DC(soundState, 2)` to test all
 * 3 of the first 3 categories for "maxed out" (>=99).
 *
 * The Shop screen (game state 5) surfaces only the first 3 of these
 * counters (+0x1E/+0x1F/+0x20, i.e. categoryId 1/2/3) project-wide:
 *   - game/ShopState.c / game/ShopMenuGrid.c copy them into 3 identical
 *     8-byte "counter widget" records (mode byte + target-value byte +
 *     s16 duration, e.g. 0x3E8/0x1F4/0x12C ms) alongside the +0x70 money
 *     total - i.e. these drive an animated count-up UI widget, the same
 *     family as the money readout, not a plain static label.
 *   - game/fn_80065680.c renders them as 3 independent right-aligned
 *     2-digit decimal numbers (confirming they really are numeric counts,
 *     not just flags - the money readout uses the exact same digit-icon
 *     mechanism).
 *   - game/ShopGridBadgeDraw.c re-reads the same 3 bytes as plain
 *     booleans (nonzero -> draw a small notification-badge quad on that
 *     category's tab) - a boolean reuse of the same physical counters.
 *   - game/ShopMenuGrid.c/game/ShopState.c gate per-item purchase
 *     availability: an item's own "category" byte (`item->0`) is looked
 *     up via `fn_8006E3DC(soundState, item->0)` - if >=99 the item is
 *     marked "maxed" (state 2); if all of categories 0/1/2 are >=99 the
 *     whole grid is marked globally maxed (`ctx->3 |= 2`).
 * Real-world label for what a "category" represents (e.g. a crafting-
 * material/collectible-set type) is NOT confirmed - only the counter
 * MECHANISM above is disasm-verified. Categories 4/5 (+0x21/+0x22) are
 * only ever touched by the level-side actor-event handlers above; no
 * Shop-side code reads them, so they may back some other (non-Shop)
 * on-screen counter not yet located.
 *
 * CONFIRMED (2026-09): +0x32 is a 50-bit (7-byte, ceil(50/8)) "Bottle Cap"
 * collectible-unlock bitmask, one bit per Bottle Cap ID (0-based, IDs
 * 0-49 = in-game "#1".."#50" - see game/sweep_data/sweep_data_8024B138.c's
 * top comment for the full identity list and cross-referenced gallery-
 * screen/string-table evidence). Bit `id & 7` of byte `(id >> 3) + 0x32`.
 * Tested by game/ActorEventHandlerCluster_80026A30.c's
 * OpTestBottleCapUnlocked (g_actorInitValueHandlers entry 429) and the
 * real Bottle Cap gallery screen itself (game/BocapState.c's
 * MaybeInitBottleCapState + the still-undecompiled fn_8008BEFC); set by that
 * same file's OpUnlockBottleCapAndAdvanceMilestone (entry 427, the real
 * game-wide "unlock cap N" trigger - purely dispatch-table/actor-event-
 * script driven, zero direct .text callers); cleared by
 * OpClearBottleCapUnlocked (entry 428, no confirmed caller). A SEPARATE,
 * unrelated 8-bit flag byte-array lives at +0xF0/+0xF1 (game/
 * MaybeSetUnlockFlag.h) with its own +0xF8 u16 "how many caps unlocked so
 * far" milestone counter (capped at 30, crossing 10/20/30 fires
 * MaybeSetUnlockFlag(1)/(4)/(6)) - do not conflate the two bit arrays
 * despite the identical bit-test/set shape.
 */
extern void *g_soundEngineState;

#endif
