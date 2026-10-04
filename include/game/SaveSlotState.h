#ifndef GAME_SAVESLOTSTATE_H
#define GAME_SAVESLOTSTATE_H

#include <dolphin/types.h>


/* Shared struct for the subset of the above fields that are BOTH confirmed
 * AND touched by more than one call site with a single, unambiguous
 * meaning - deliberately NOT the same type as game/InitSoundEngineState.c's
 * own local SaveSlotInitFields (that file's own top comment explains why:
 * this struct didn't exist yet when it was written, and that file is
 * already a delicate byte-exact match not worth touching just to switch
 * struct types). Every other confirmed-but-sparser/dynamically-indexed/
 * still-unconfirmed field documented above (the +0x1D..0x22 category
 * counters, the +0x32 Bottle Cap bitmask, +0x41/+0x46/+0x6E/+0x78/+0x8A/
 * +0x94, the +6/+7/+8 key cache, the +9..0x17 per-key table) is left as a
 * raw offset cast at each call site on purpose - either genuinely
 * array-shaped (an index, not a fixed field), or the offset's semantics
 * are contested/only partially pinned down, per this header's own comment
 * above. As with SaveSlotInitFields, callers must keep re-casting
 * `g_currentSaveSlot` fresh at each use (`((SaveSlotData*)g_currentSaveSlot)->field`)
 * rather than caching a typed pointer in a local - see
 * SaveSlotState.h/game/LevelState.c's own "always re-fetch a nested
 * pointer field" convention note; caching one has been shown to regress
 * an otherwise-Matching function's codegen elsewhere in this codebase. */
typedef struct SaveSlotData {
    u16 kdMagic; /* +0x0 - "KD" (0x4B44) tag written only at fresh-slot
                   * creation (game/sweep/sweep_8009C48C.c); the real
                   * per-slot "this slot is populated" test, confirmed by
                   * both SaveSlotPhaseReadSaveFile's own slot-scan loop and the save-
                   * slot-select screen's own occupied/empty check (game/
                   * SaveSlotSelectDraw.c's DrawSaveSlotBox). */
    u16 version; /* +0x2 - 0x104 at fresh-slot creation */
    s8 leadFrog; /* +0x4 - partyFrogs[0] - 1, the lead frog as a roster index; set on leaving Picwick */
    u8 pad05;
    u8 partyFrogs[3]; /* +0x6 - the frogs taken into a level (the Picwick party), each
                       * one more than its g_playerKindPresets index (0 = none): [0] the
                       * player's own (LevelTransitionPlayer.field2 in Champion mode),
                       * [1]/[2] the companions SpawnLevelPlayer spawns beside it */
    u8 frogGrowth[0xF]; /* +0x09 - per frog: its growth stage 1-3 (the Picwick roster
                         * draws one sprite per stage and lists it from stage 3),
                         * 0 while it is not owned or is in the party. Set by
                         * OpSetFrogGrowth1/3, advanced by OpGrowFrogs */
    u8 pad18;
    u8 stockedItems[5]; /* +0x19 - the items taken into a level, item + 1 (0 for an
                         * empty slot); copied back from the LevelTransitionPlayer
                         * record (+0x71..+0x75) on leaving it (CopyPlayerCustomization) */
    u8 itemCounts[20];  /* +0x1E - the items held, by item; GetItemPurchaseCount adds the stocked ones */
    u8 bottleCaps[7];   /* +0x32 - a bit per Bottle Cap collected (50); the first ones
                         * also unlock Vs characters and frogs */
    u8 pad39;
    u8 progress; /* +0x3A - courses list on the world hub once this reaches
                  * their WorldHubCourse.requiredProgress */
    u8 clearedCourses[3]; /* +0x3B - bit per g_worldHubCourses entry */
    u16 flags; /* +0x3E - bit 2 gates in-level sound-effect playback (see
                * game/LevelStateUpdate.c and its StrokePlay/AttractMode
                * siblings); seeded from GameSettings.soundModeOffset at
                * fresh-slot creation (game/sweep/sweep_8009C48C.c). */
    u8 worldMask; /* +0x40 - worlds shown on the world hub even without an
                   * unlocked course */
    u8 courseHole; /* +0x41 - hole of the active course being played */
    u8 championFlags; /* +0x42 - bits 0-4: a bit per course group (world) whose Champion
                       * course was won with character 1 in the field, all five
                       * unlocking Bottle Cap 1; 0x40: set when the player goes on to the
                       * world hub from the title menu; 0x80: set by an exit-reason-7
                       * win (ResultsStateExit). Zero sends the title menu to the
                       * first-time path (JpTitleState, UpdateHolePreviewLogic). */
    u8 soloClears;    /* +0x43 - rival-less course finishes (exit reason 0), up to 10;
                       * the 10th unlocks Bottle Cap 0x28 */
    u16 rivalsBeatenMask; /* +0x44 - bit per rival (characterId) beaten */
    u16 rivalWins[18]; /* +0x46 - Champion course wins against each rival
                        * (characterId), +1 per win. Nonzero means the rival is
                        * beaten: that character is unlocked for VS mode and
                        * the save slot select screen shows their badge (from
                        * index 3 on); nothing shown reads the count itself */
    u8 pad6A[0x6E - 0x6A];
    u8 bottleCapNotice; /* +0x6E - show the world hub's "New BottleCap!" popup */
    u8 unlocksNotice;   /* +0x6F - show it for `pendingUnlocks`, then apply them */
    s32 money; /* +0x70 - money/points total, seeded to 0x7D0 (2000) at
                * fresh-slot creation; see game/ShopMenuGrid.c's own
                * comment. */
    u32 soloWorldMask : 8; /* +0x74 - a bit per course group finished without a rival;
                            * all five unlock Bottle Cap 0x2E */
    u32 moviesSeen : 24; /* +0x74 - bit per world hub movie (WorldHubState.movieIndex)
                          * already watched; START skips a watched one */
    u32 playSeconds; /* +0x78 - "seconds played"-style counter (see this
                * struct's own top comment); confirmed as the real source of
                * the save-slot-select screen's "Play Time" HH:MM readout by
                * game/SaveSlotSelectDraw.c's DrawSaveSlotBox
                * (`playSeconds/3600 : (playSeconds/60)%60`, sprintf format
                * "%3d:%02d", kStr3d02d). */
    s32 unlockMask; /* +0x7C - OR-accumulated unlock-mask; see
                      * game/GetSoundEngineField.c/game/ApplyUnlockMask.c.
                      * Bits 0x10/0x20 also fire
                      * SetUnlockFlag(8)/(7). */
    u16 prizeCount; /* +0x80 - Gashapon prizes won, counted up to 50; the 50th unlocks UnlockBottleCap(0x30) */
    u8 pad82[0x84 - 0x82];
    u16 saveCount; /* +0x84 - saves made, counted up to 50; the 50th unlocks King
                    * Hippity-Hop (UpdateSaveScreenActorState) */
    u16 championLosses; /* +0x86 - Champion holes not won, up to 10; the 10th unlocks Bottle Cap 0x2A */
    u16 championWins;   /* +0x88 - Champion holes won, up to 40; 20 and 40 unlock Bottle Caps 0x2C and 0x2B */
    u16 purchaseCount;  /* +0x8A - shop purchases, up to 50; the 50th unlocks Bottle Cap 0x2F */
    u8 pad8C[2];
    u16 fliesEaten;     /* +0x8E - flies eaten (UpdateJumpToFlyMovementState), up to 50;
                         * the 50th unlocks Bottle Cap 0x12 (#19 Fly) */
    u16 snakeEscapes;   /* +0x90 - frogs shaken free of the snake (TickSnake), up to 50;
                         * the 50th unlocks Bottle Cap 0x14 (#21 Snake) */
    u16 webBounceCount; /* +0x92 - spiderweb launches, counted up to 50; the 50th unlocks Bottle Cap 0x13 (#20 Spider & Web) */
    u16 gimmickSeen[17]; /* +0x94 - per course gimmick, a bit per event of it the player has
                          * seen, set and read by the course scripts (OpSetGimmickSeenBits/
                          * OpGetGimmickSeenBits); a full set unlocks that gimmick's Bottle
                          * Cap - index 2 bits 0-3: #24 Salamander, index 10 == 3: #22 Dino-Bird */
    u8 bgmVolume; /* +0xB6 - see include/game/GameSettings.h; also read as
                    * a bitmask/nonzero-boolean by a couple of actor-event
                    * handlers (game/ActorEventHandlerCluster_80029FFC.c's
                    * OpForwardAmbientSoundChannelIfEnabled,
                    * game/ActorEventHandlerCluster_8002A358.c's
                    * OpCheckMusicEnabled) - same physical
                    * field, just bit-tested instead of compared as a
                    * level. */
    u8 seVolume; /* +0xB7 - see include/game/GameSettings.h. */
    s64 hintSeen; /* +0xB8 - one bit per hint/tutorial line already shown;
                    * see game/SetupHelpPopupWidget.c. */
    u64 fuvObjectsShown; /* +0xC0 - one bit per FUV object; see
                           * game/UpdateCourseSelectHintCategoryBrowser.c's
                           * ToggleFuvObject. */
    u8 controllerType; /* +0xC8 - see include/game/GameSettings.h. */
    u8 pendingUnlocks[0x27]; /* +0xC9 - unlock ids (0 ends the list) the world hub
                              * applies after the unlocksNotice popup */
    u8 clipNotice;      /* +0xF0 - show the world hub's "Got a new clip!" popup */
    u8 padF1[0xF4 - 0xF1];
    u16 winStreak;      /* +0xF4 - Champion holes won in a row, up to 10 (reset by a loss);
                         * 5 and 10 set unlock flags 2 and 5 */
    u16 unlock3Progress; /* +0xF6 - bumped (up to 10) by UpdateChampionCameraPhase when a Champion
                          * hole ends with exit reason 1 short of the last hole;
                          * reaching 10 sets unlock flag 3 */
    u16 bottleCapMilestoneCount; /* +0xF8 - "how many Bottle Caps unlocked
                                   * so far" milestone counter, capped at
                                   * 30; crossing 10/20/30 fires
                                   * SetUnlockFlag(1)/(4)/(6). See
                                   * game/ActorEventHandlerCluster_80026A30.c. */
    u8 padFA[0x100 - 0xFA];
} SaveSlotData;

/* The whole save file (0x418 bytes, copied to and from the memory card):
 * a header, then the four save slots. */
typedef struct SaveDataBuffer {
    u32 crc;          /* +0x00 - Crc32 of everything after it */
    u32 saveId;       /* +0x04 - MTRandom() when the file was created */
    u64 createdTime;  /* +0x08 - OSGetTime() / timer clock at creation */
    u8 language;      /* +0x10 */
    u8 usedSlotMask;  /* +0x11 - bit n: slot n holds a save */
    u8 selectedSlot;  /* +0x12 */
    u8 isNewFile;     /* +0x13 */
    u8 pad14[4];
    SaveSlotData slots[4]; /* +0x18 */
} SaveDataBuffer;

extern SaveDataBuffer g_saveDataBuffer;

/* The active save slot: this pointer is
 * `&g_saveDataBuffer + N*0x100 + 0x18` (N = the selected Memory Card save
 * slot, 0-3; defaults to slot 0 at boot before any slot is explicitly
 * picked) - see game/InitSoundEngineState.c's own InitSoundEngineState
 * (initial slot-0 point-and-seed) and game/sweep/sweep_8009C48C.c's
 * SaveSlotPhasePickSlot (the real Memory Card slot-picker handler, which repoints
 * this at whichever of the 4 slots the player selects and both creates a
 * fresh slot record or reuses an existing one). g_saveDataBuffer itself
 * (see game/InitSoundEngineState.c's own extern comment) is the real
 * 0x418-byte "4-slot save-data buffer" - a 0x18-byte shared header (RNG
 * seed state, active language, per-slot valid-bitmask, selected-slot
 * index) followed by 4 of these 0x100-byte per-slot records - and is
 * itself copied verbatim to/from the actual Memory Card file's own
 * CRC32-checked 0x414-byte save block (game/sweep/sweep_8009C960.c's
 * SaveSlotPhaseReadSaveFile). So this pointer's real identity is "the active player's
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
 * engine state. Fields confirmed so far are named in SaveSlotData above;
 * the rest, still reached by raw offset at their sites:
 *   +0x0/+0x2: u16 "KD" magic (0x4B44) / u16 record size (0x104), written
 *     only at fresh-slot creation (game/sweep/sweep_8009C48C.c) - the
 *     real per-slot "this slot is populated" tag validated by
 *     SaveSlotPhaseReadSaveFile's own slot-scan loop.
 *   +0x4/+0x6: 2 small bytes set at fresh-slot creation (0/1) and
 *     decremented/read back in game/PicwickState.c's exit handler - real
 *     meaning unconfirmed.
 *   +0x6/+0x7/+0x8 (game/ActorEventHandlerCluster_8002A9B4.c's
 *     OpGrowFrogs /
 *     OpCheckSoundEngineKeyCache): a 3-slot "recently used key" cache.
 *   +0x9..+0x17 (15 bytes, same file, plus game/SetUnlockRecordFlag3.c's
 *     OpSetFrogGrowth3/OpSetFrogGrowth1): a per-key
 *     byte table, dynamically indexed - likely bumped 1->2->3 as some
 *     per-key state advances (OpGrowFrogs
 *     counts how many of these exceed 2 and fires UnlockBottleCap(0x2D) at
 *     12).
 *   +0x3B/+0x3C/+0x3D (game/ActorEventHandlerCluster_80026630.c's
 *     OpReadSoundEngineField, case 1): 3 bytes packed little-endian-style
 *     into one value.
 *   +0x3E (flags word), +0xB6/+0xB7/+0xC8 (see game/GameSettings.h's
 *     bgmVolume/seVolume/controllerType), +0x41 (game/LevelState.c),
 *     +0x7C (game/GetSoundEngineField.c/game/ApplyUnlockMask.c: an
 *     OR-accumulated unlock-mask s32; bits 0x10/0x20 also fire
 *     SetUnlockFlag(8)/(7)).
 *   +0x4E/+0x5C (game/PlanetSelectState.c's own
 *     PlanetSelectPickPhase): 2 u16 unlock-gate flags, tested only
 *     when the pick being confirmed is index 4/2 respectively (nonzero =
 *     unlocked); +0x41 (see above, game/LevelState.c) is zeroed by that
 *     same function on every confirmed pick, real meaning still
 *     unconfirmed beyond "written at pick-confirm time".
 *   +0x46 (game/ActorEventHandlerCluster_80026630.c's
 *     OpGetIndirectU16ArrayField0x46): element of a u16-stride array
 *     indexed by `list[-1]+35`.
 *   +0x6E (game/ActorEventHandlerCluster_80026A30.c's
 *     OpUnlockBottleCapAndAdvanceMilestone): a byte set to 1 whenever a
 *     new Bottle Cap unlocks - likely a "profile needs saving" dirty
 *     flag, unconfirmed.
 *   +0x70: s32 money/points total - see game/ShopMenuGrid.c's own
 *     comment; seeded to 0x7D0 (2000) at fresh-slot creation.
 *   +0x78 (now a named field, `playSeconds` below): s32 "seconds played"
 *     counter, ticked once per real second while a second global alias
 *     (g_playTimeSaveSlot, see game/MainLoop.c's own extern comment) is non-NULL.
 *     CONFIRMED as the real source of the save-slot-select screen's own
 *     "Play Time" HH:MM readout by game/SaveSlotSelectDraw.c's
 *     DrawSaveSlotBox (`playSeconds/3600` hours : `(playSeconds/60)%60`
 *     minutes, via sprintf format "%3d:%02d", kStr3d02d).
 *   +0x8A (game/ShopMenuGrid.c): u16 counter capped at 0x32 (50),
 *     firing UnlockBottleCap(0x2F) on reaching the cap.
 *   +0x94 (game/ActorEventHandlerCluster_80026A30.c's
 *     OpGetGimmickSeenBits/OpSetGimmickSeenBits): element of
 *     the SAME u16-stride array as +0x46, indexed by `index+74`.
 *   +0xB8/+0xBC (game/SetupHelpPopupWidget.c): one 64-bit bitmask (hi word at
 *     +0xB8, lo word at +0xBC) gating which in-game hint/tutorial lines
 *     have already been shown - a "hint already seen" record, tested
 *     bit-by-bit across >=30 distinct hint lines.
 *
 * +0x1D..0x22 (confirmed via direct disasm of
 * ActorEventHandlerCluster_8002A9B4.c's OpIncrementSoundCategoryCounter/
 * OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter, entries
 * 334/351 of g_actorEventOpcodeTable): a base+1-indexed array of (at
 * least) 5 independent per-category byte counters at +0x1E, +0x1F, +0x20,
 * +0x21, +0x22 (index = one-based `categoryId`, byte = `+0x1D+categoryId`),
 * each incremented by 1 (capped at 99 via `GetItemPurchaseCount(state,
 * categoryId-1) < 0x63` before the store) whenever an in-level
 * "category `categoryId` item collected" actor event fires. NOT part of
 * the +0x70 money/points total (that's a separate, already-confirmed
 * field - see game/ShopMenuGrid.c's own comment). `GetItemPurchaseCount(state,
 * idx)` (0-based idx, idx = categoryId-1) is the real read-side accessor
 * for these same counters - confirmed by game/ShopMenuGrid.c/
 * game/ShopState.c literally calling `GetItemPurchaseCount(saveSlot, 0)`,
 * `GetItemPurchaseCount(saveSlot, 1)`, `GetItemPurchaseCount(saveSlot, 2)` to test all
 * 3 of the first 3 categories for "maxed out" (>=99).
 *
 * The Shop screen (game state 5) surfaces only the first 3 of these
 * counters (+0x1E/+0x1F/+0x20, i.e. categoryId 1/2/3) project-wide:
 *   - game/ShopState.c / game/ShopMenuGrid.c copy them into 3 identical
 *     8-byte "counter widget" records (mode byte + target-value byte +
 *     s16 duration, e.g. 0x3E8/0x1F4/0x12C ms) alongside the +0x70 money
 *     total - i.e. these drive an animated count-up UI widget, the same
 *     family as the money readout, not a plain static label.
 *   - game/DrawShopGlowPanelsAndReadouts.c renders them as 3 independent right-aligned
 *     2-digit decimal numbers (confirming they really are numeric counts,
 *     not just flags - the money readout uses the exact same digit-icon
 *     mechanism).
 *   - game/ShopGridBadgeDraw.c re-reads the same 3 bytes as plain
 *     booleans (nonzero -> draw a small notification-badge quad on that
 *     category's tab) - a boolean reuse of the same physical counters.
 *   - game/ShopMenuGrid.c/game/ShopState.c gate per-item purchase
 *     availability: an item's own "category" byte (`item->0`) is looked
 *     up via `GetItemPurchaseCount(saveSlot, item->0)` - if >=99 the item is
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
 * OpTestBottleCapUnlocked (g_actorEventOpcodeTable entry 429) and the
 * real Bottle Cap gallery screen itself (game/BottleCapState.c's
 * InitBottleCapState + game/DrawBottleCapGalleryPanel.c, landed
 * 2026-09-05 as a NonMatching first-cut); set by that
 * same file's OpUnlockBottleCapAndAdvanceMilestone (entry 427, the real
 * game-wide "unlock cap N" trigger - purely dispatch-table/actor-event-
 * script driven, zero direct .text callers); cleared by
 * OpClearBottleCapUnlocked (entry 428, no confirmed caller). A SEPARATE,
 * unrelated 8-bit flag byte-array lives at +0xF0/+0xF1 (game/
 * SetUnlockFlag.h) with its own +0xF8 u16 "how many caps unlocked so
 * far" milestone counter (capped at 30, crossing 10/20/30 fires
 * SetUnlockFlag(1)/(4)/(6)) - do not conflate the two bit arrays
 * despite the identical bit-test/set shape.
 */
extern SaveSlotData *g_currentSaveSlot;

/* The save slot whose play time the main loop counts; NULL outside a game. */
extern SaveSlotData *g_playTimeSaveSlot;

#endif
