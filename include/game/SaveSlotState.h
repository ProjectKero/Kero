#ifndef GAME_SAVESLOTSTATE_H
#define GAME_SAVESLOTSTATE_H

#include <dolphin/types.h>

/* RENAMED 2026-09 from the historical "g_currentSaveSlot" - that name was
 * a genuine misnomer, not just an imprecise placeholder. This pointer is
 * `&g_saveDataBuffer + N*0x100 + 0x18` (N = the selected Memory Card save
 * slot, 0-3; defaults to slot 0 at boot before any slot is explicitly
 * picked) - see game/InitSoundEngineState.c's own MaybeInitSoundEngineState
 * (initial slot-0 point-and-seed) and game/sweep/sweep_8009C48C.c's
 * fn_8009C48C (the real Memory Card slot-picker handler, which repoints
 * this at whichever of the 4 slots the player selects and both creates a
 * fresh slot record or reuses an existing one). g_saveDataBuffer itself
 * (see game/InitSoundEngineState.c's own extern comment) is the real
 * 0x418-byte "4-slot save-data buffer" - a 0x18-byte shared header (RNG
 * seed state, active language, per-slot valid-bitmask, selected-slot
 * index) followed by 4 of these 0x100-byte per-slot records - and is
 * itself copied verbatim to/from the actual Memory Card file's own
 * CRC32-checked 0x414-byte save block (game/sweep/sweep_8009C960.c's
 * fn_8009C960). So this pointer's real identity is "the active player's
 * current save-slot record" - a general player-profile/progress block,
 * NOT anything sound-specific. It genuinely DOES hold a handful of
 * sound-related fields (this session's own +0x3E flags word, +0xB6/+0xB7/
 * +0xC8 bgmVolume/seVolume/controllerType - see game/GameSettings.h),
 * because those are Options-screen settings that get saved per save-file
 * alongside everything else here - but sound settings are only one of
 * many unrelated categories confirmed on this struct: a money/points
 * total (+0x70), general unlock-flag bitmasks (+0x7C, +0xB8/+0xBC),
 * per-category Shop item-collection counters (+0x19..0x22), a 50-bit
 * Bottle Cap collectible-unlock bitmask (+0x32) with its own "how many
 * unlocked" milestone counter (+0xF8) and a separate flag byte-array
 * (+0xF0/+0xF1), a small "recently used key" cache + per-key byte table
 * (+6/+7/+8, +9..+0x17), and more (see below) - none of that is sound
 * engine state. Real field layout still only partially confirmed overall
 * (not enough to model as one fully-named struct yet), left as an opaque
 * pointer with raw-offset access at each site:
 *   +0x0/+0x2: u16 "KD" magic (0x4B44) / u16 record size (0x104), written
 *     only at fresh-slot creation (game/sweep/sweep_8009C48C.c) - the
 *     real per-slot "this slot is populated" tag validated by
 *     fn_8009C960's own slot-scan loop.
 *   +0x4/+0x6: 2 small bytes set at fresh-slot creation (0/1) and
 *     decremented/read back in game/PicwickState.c's exit handler - real
 *     meaning unconfirmed.
 *   +0x6/+0x7/+0x8 (game/ActorEventHandlerCluster_8002A9B4.c's
 *     OpAdvanceSoundEngineByteCountersAndNotify /
 *     OpCheckSoundEngineKeyCache): a 3-slot "recently used key" cache.
 *   +0x9..+0x17 (15 bytes, same file, plus game/SetUnlockRecordFlag3.c's
 *     MaybeSetUnlockRecordFlag3/MaybeSetUnlockRecordFlag1): a per-key
 *     byte table, dynamically indexed - likely bumped 1->2->3 as some
 *     per-key state advances (OpAdvanceSoundEngineByteCountersAndNotify
 *     counts how many of these exceed 2 and fires fn_80026D7C(0x2D) at
 *     12).
 *   +0x3B/+0x3C/+0x3D (game/ActorEventHandlerCluster_80026630.c's
 *     OpReadSoundEngineField, case 1): 3 bytes packed little-endian-style
 *     into one value.
 *   +0x3E (flags word), +0xB6/+0xB7/+0xC8 (see game/GameSettings.h's
 *     bgmVolume/seVolume/controllerType), +0x41 (game/LevelState.c),
 *     +0x7C (game/GetSoundEngineField.c/game/ApplyUnlockMask.c: an
 *     OR-accumulated unlock-mask s32; bits 0x10/0x20 also fire
 *     MaybeSetUnlockFlag(8)/(7)).
 *   +0x46 (game/ActorEventHandlerCluster_80026630.c's
 *     OpGetIndirectU16ArrayField0x46): element of a u16-stride array
 *     indexed by `list[-1]+35`.
 *   +0x6E (game/ActorEventHandlerCluster_80026A30.c's
 *     OpUnlockBottleCapAndAdvanceMilestone): a byte set to 1 whenever a
 *     new Bottle Cap unlocks - likely a "profile needs saving" dirty
 *     flag, unconfirmed.
 *   +0x70: s32 money/points total - see game/ShopMenuGrid.c's own
 *     comment; seeded to 0x7D0 (2000) at fresh-slot creation.
 *   +0x78: s32 "seconds played"-style counter, ticked once per real
 *     second while a second global alias (lbl_8029C03C, see
 *     game/MainLoop.c's own extern comment) is non-NULL - real semantics
 *     unconfirmed.
 *   +0x8A (game/ShopMenuGrid.c): u16 counter capped at 0x32 (50),
 *     firing fn_80026D7C(0x2F) on reaching the cap.
 *   +0x94 (game/ActorEventHandlerCluster_80026A30.c's
 *     MaybeGetIndirectU16ArrayField0x94/OpOrSoundEngineField): element of
 *     the SAME u16-stride array as +0x46, indexed by `index+74`.
 *   +0xB8/+0xBC (game/fn_800BFC14.c): one 64-bit bitmask (hi word at
 *     +0xB8, lo word at +0xBC) gating which in-game hint/tutorial lines
 *     have already been shown - a "hint already seen" record, tested
 *     bit-by-bit across >=30 distinct hint lines.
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
 * game/ShopState.c literally calling `fn_8006E3DC(saveSlot, 0)`,
 * `fn_8006E3DC(saveSlot, 1)`, `fn_8006E3DC(saveSlot, 2)` to test all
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
 *     up via `fn_8006E3DC(saveSlot, item->0)` - if >=99 the item is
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
 * real Bottle Cap gallery screen itself (game/BottleCapState.c's
 * MaybeInitBottleCapState + game/MaybeDrawBottleCapGalleryPanel.c, landed
 * 2026-09-05 as a NonMatching first-cut); set by that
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
extern void *g_currentSaveSlot;

#endif
