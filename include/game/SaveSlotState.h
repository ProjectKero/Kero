#ifndef GAME_SAVESLOTSTATE_H
#define GAME_SAVESLOTSTATE_H

#include <dolphin/types.h>

/* A Bottle Cap id: its bit in SaveSlotData.bottleCaps (the in-game number is the id + 1, named in
 * g_bottleCapTableEnglish; docs/bottle_caps.md says what awards each). Characters with two caps
 * have a _1 and a _2. */
typedef enum BottleCapId {
    BOTTLE_CAP_SCOOTER = 0,
    BOTTLE_CAP_PICWICK = 1,
    BOTTLE_CAP_PAN_PAN_1 = 2,
    BOTTLE_CAP_PAN_PAN_2 = 3,
    BOTTLE_CAP_PRINCESS_TIPPI_1 = 4,
    BOTTLE_CAP_PRINCESS_TIPPI_2 = 5,
    BOTTLE_CAP_KOSMO_1 = 6,
    BOTTLE_CAP_KOSMO_2 = 7,
    BOTTLE_CAP_SIR_WADDLELOT_1 = 8,
    BOTTLE_CAP_SIR_WADDLELOT_2 = 9,
    BOTTLE_CAP_SPARKY_WHOOSH_1 = 10,
    BOTTLE_CAP_SPARKY_WHOOSH_2 = 11,
    BOTTLE_CAP_LUNK_1 = 12,
    BOTTLE_CAP_LUNK_2 = 13,
    BOTTLE_CAP_PAPPY = 14,
    BOTTLE_CAP_PEPE_PAPPY_PAPOO = 15,
    BOTTLE_CAP_GUMBAH_GOO = 16,
    BOTTLE_CAP_BUBBLE = 17,
    BOTTLE_CAP_FLY = 18,
    BOTTLE_CAP_SPIDER_WEB = 19,
    BOTTLE_CAP_SNAKE = 20,
    BOTTLE_CAP_DINO_BIRD = 21,
    BOTTLE_CAP_FROG_LAUNCHER = 22,
    BOTTLE_CAP_SALAMANDER = 23,
    BOTTLE_CAP_BLIZZARD_MONSTER = 24,
    BOTTLE_CAP_TINY_TEES = 25,
    BOTTLE_CAP_CHOMP = 26,
    BOTTLE_CAP_BLACK_HOLE = 27,
    BOTTLE_CAP_WOOLLY = 28,
    BOTTLE_CAP_SLIMIES = 29,
    BOTTLE_CAP_DROPSIE = 30,
    BOTTLE_CAP_BUBBLE_GHOST = 31,
    BOTTLE_CAP_SMUSHY = 32,
    BOTTLE_CAP_UFO = 33,
    BOTTLE_CAP_BUBBLE_TOWER = 34,
    BOTTLE_CAP_CLOUD = 35,
    BOTTLE_CAP_FROZO = 36,
    BOTTLE_CAP_FLYING_WHALE = 37,
    BOTTLE_CAP_BOMB = 38,
    BOTTLE_CAP_CLOD = 39,
    BOTTLE_CAP_SLUGGY = 40,
    BOTTLE_CAP_KING = 41,
    BOTTLE_CAP_CHAMBERLAINS = 42,
    BOTTLE_CAP_CAPTAIN_OINKA = 43,
    BOTTLE_CAP_SNORK = 44,
    BOTTLE_CAP_SKITTER = 45,
    BOTTLE_CAP_BLASTER_II = 46,
    BOTTLE_CAP_VEND_O_MATIC = 47,
    BOTTLE_CAP_FUV = 48,
    BOTTLE_CAP_FROLF_CUP = 49
} BottleCapId;

/* Whether `slot` has the Bottle Cap `cap`. */
#define BOTTLE_CAP_OWNED(slot, cap) ((slot)->bottleCaps[(cap) >> 3] & (1 << ((cap) & 7)))

/* A clip of the hub's clip gallery: its bit in SaveSlotData.clipUnlocks (SetUnlockFlag). */
typedef enum ClipId {
    CLIP_ALL_WORLDS_WON = 0,   /* a rival beaten in every world */
    CLIP_CAPS_10 = 1,          /* 10 Bottle Caps */
    CLIP_WIN_STREAK_5 = 2,     /* a Champion win streak of 5 */
    CLIP_CHAMPION_TURNS = 3,   /* 10 Champion turns that left the hole undecided (unlock3Progress) */
    CLIP_CAPS_20 = 4,          /* 20 Bottle Caps */
    CLIP_WIN_STREAK_10 = 5,    /* a win streak of 10 */
    CLIP_CAPS_30 = 6,          /* 30 Bottle Caps */
    CLIP_UNLOCK_MASK_20 = 7,   /* unlockMask bit 0x20 (only once clips 0-6 are all unlocked) */
    CLIP_UNLOCK_MASK_10 = 8    /* unlockMask bit 0x10 */
} ClipId;

/* SaveSlotData.frogGrowth[frog]: how far a frog the player owns has grown. The opponents'
 * offers and the capsules give an egg; OpGrowFrogs (after a won Champion hole) advances each by
 * one stage; the Picwick roster lists a frog from FROG_GROWTH_FROG on and draws a different
 * icon for each stage. The party's frogs and frogs not owned read FROG_GROWTH_NONE. */
typedef enum FrogGrowth {
    FROG_GROWTH_NONE = 0,
    FROG_GROWTH_EGG = 1,
    FROG_GROWTH_TADPOLE = 2,
    FROG_GROWTH_FROG = 3
} FrogGrowth;

/* SaveSlotData.unlockMask: set by event scripts (OpApplyUnlockMask) */
#define UNLOCK_MASK_INTRO_MOVIE 0x1 /* the ship's opening movie (2) has played */
#define UNLOCK_MASK_MOVIE_20 0x2 /* movie 20, after HUB_COURSE_HYPNOTRON_PAN_PAN_2 */
#define UNLOCK_MASK_MOVIE_21 0x4 /* movie 21, after HUB_COURSE_FROSTICLE_WADDLELOT_2 */
#define UNLOCK_MASK_ALL_RIVALS 0x8 /* movie 17, at progress 14 */
#define UNLOCK_MASK_SECRET_1 0x10 /* the first story's ending: grants Scrappy's egg; unlocks a Vs frog and clip 8 */
#define UNLOCK_MASK_KING 0x20 /* the second story's ending: unlocks King Hippity-Hop in Vs, a Vs frog and clip 7 */
/* The results screen's offers, each made once (the egg's frog is named after the bit) */
#define UNLOCK_MASK_EGG_LIL_LUNK 0x40
#define UNLOCK_MASK_EGG_WADSWORTH 0x80
#define UNLOCK_MASK_EGG_SHAKEY 0x100
#define UNLOCK_MASK_OFFER_LAVATRON_PEPE_PAPPY_PAPOO 0x200
#define UNLOCK_MASK_EGG_DIPSY 0x400
#define UNLOCK_MASK_OFFER_HINTS_AND_CLUES 0x1000 /* Sparky and Whoosh 2's Mega-Zapper-Men 2 offer */
#define UNLOCK_MASK_EGG_ATOM 0x2000
#define UNLOCK_MASK_EGG_BINKY 0x4000
#define UNLOCK_MASK_EGG_FLIPPY 0x8000
#define UNLOCK_MASK_EGG_POUNCER 0x10000

/* SaveSlotData.championFlags */
#define CHAMPION_FLAGS_PICWICK_PLANETS 0x1F /* bit per planet whose Picwick course is won */
#define CHAMPION_FLAG_ENDING_SEEN 0x40  /* the movie for all 15 courses cleared has played */
#define CHAMPION_FLAG_TUTORIAL_DONE 0x80 /* the tutorial exit was taken */

/* One 0x100-byte save slot: a player's profile and progress (see
 * g_currentSaveSlot below). */
#define SAVE_SLOT_MAGIC_KD 0x4B44 /* "KD", SaveSlotData.kdMagic of an initialised slot */

typedef struct SaveSlotData {
    u16 kdMagic; /* +0x0 - "KD" (0x4B44) tag written only at fresh-slot
                   * creation (game/SaveSlotSelect.c); the per-slot "this slot
                   * is populated" test, used by SaveSlotPhaseReadSaveFile's
                   * slot-scan loop and the save-slot-select screen's
                   * occupied/empty check (DrawSaveSlotSelectScreen's
                   * DrawSaveSlotBox). */
    u16 version; /* +0x2 - 0x104 at fresh-slot creation */
    s8 leadFrog; /* +0x4 - partyFrogs[0] - 1, the lead frog as a roster index; set on leaving Picwick */
    u8 pad05;
    u8 partyFrogs[3]; /* +0x6 - the frogs taken into a level (the Picwick party), each
                       * one more than its g_playerKindPresets index (0 = none): [0] the
                       * player's own (LevelTransitionPlayerRecord.frogKind in Champion mode),
                       * [1]/[2] the companions SpawnLevelPlayer spawns beside it */
    u8 frogGrowth[0xF]; /* +0x09 - per frog: its FrogGrowth stage (the Picwick roster
                         * draws one sprite per stage and lists it from stage 3),
                         * 0 while it is not owned or is in the party. Set by
                         * OpGiveFrogEgg/3, advanced by OpGrowFrogs */
    u8 pad18;
    u8 stockedItems[5]; /* +0x19 - the items taken into a level, item + 1 (0 for an
                         * empty slot); copied back from the LevelTransitionPlayerRecord
                         * record (+0x71..+0x75) on leaving it (CopyPlayerCustomization) */
    u8 itemCounts[20];  /* +0x1E - the items held, by item; GetOwnedItemCount adds the stocked ones */
    u8 bottleCaps[7];   /* +0x32 - a bit per Bottle Cap collected (50); the first ones
                         * also unlock Vs characters and frogs */
    u8 pad39;
    u8 progress; /* +0x3A - courses list on the world hub once this reaches
                  * their WorldHubCourse.requiredProgress */
    u8 clearedCourses[3]; /* +0x3B - bit per g_worldHubCourses entry */
    u16 flags; /* +0x3E - OPTION_FLAG_MONO and OPTION_FLAG_RUMBLE (GameSettings.h);
                * seeded from GameSettings.optionFlags when a slot is created */
    u8 worldMask; /* +0x40 - worlds shown on the world hub even without an
                   * unlocked course */
    u8 courseHole; /* +0x41 - hole of the active course being played */
    u8 championFlags; /* +0x42 - bits 0-4: a bit per planet whose Picwick course (the
                       * world hub's random four-hole row against Picwick) was won,
                       * all five unlocking Bottle Cap 1; 0x40: set when the player goes on to the
                       * world hub from the title menu; 0x80: set by an exit-reason-7
                       * win (ExitResultsState). Zero sends the title menu to the
                       * first-time path (JpTitleState, UpdateHolePreviewLogic). */
    u8 soloClears;    /* +0x43 - solo courses finished (the world hub's random four-hole
                       * row with no opponent, exit reason 0), up to 10; the 10th
                       * unlocks Bottle Cap 0x28 */
    u16 rivalsBeatenMask; /* +0x44 - bit per rival (characterId) beaten */
    u16 rivalWins[18]; /* +0x46 - Champion course wins against each rival
                        * (characterId), +1 per win. Nonzero means the rival is
                        * beaten: that character is unlocked for VS mode and
                        * the save slot select screen shows their badge (from
                        * index 3 on); nothing shown reads the count itself */
    u8 pad6A[0x6E - 0x6A];
    u8 bottleCapNotice; /* +0x6E - show the world hub's "New BottleCap!" popup */
    u8 unlocksNotice;   /* +0x6F - show it for `pendingUnlocks`, then apply them */
    u32 money; /* +0x70 - money/points total, seeded to 0x7D0 (2000) at
                * fresh-slot creation; see ShopMenuGrid's own
                * comment. */
    u32 soloWorldMask : 8; /* +0x74 - a bit per planet (Planet) on which a solo course
                            * was finished; all five unlock Bottle Cap 0x2E */
    u32 moviesSeen : 24; /* +0x74 - bit per world hub movie (WorldHubState.movieIndex)
                          * already watched; START skips a watched one */
    u32 playSeconds; /* +0x78 - seconds played, ticked once per second while
                * g_playTimeSaveSlot is set; the save-slot-select screen's
                * "Play Time" readout (DrawSaveSlotBox:
                * `playSeconds/3600 : (playSeconds/60)%60`, "%3d:%02d"). */
    s32 unlockMask; /* +0x7C - OR-accumulated unlock-mask; see
                      * OpApplyUnlockMask (game/KeroNatives.c).
                      * Bits 0x10/0x20 also fire
                      * SetUnlockFlag(8)/(7). */
    u16 prizeCount; /* +0x80 - Gashapon prizes won, counted up to 50; the 50th unlocks UnlockBottleCap(0x30) */
    u8 pad82[0x84 - 0x82];
    u16 saveCount; /* +0x84 - saves made, counted up to 50; the 50th unlocks King
                    * Hippity-Hop (SaveScreenPhaseDialogue) */
    u16 championLosses; /* +0x86 - Champion courses lost (a tie for the top score counts), up to 10; the 10th unlocks Bottle Cap 0x2A */
    u16 championWins;   /* +0x88 - Champion courses won, up to 40; 20 and 40 unlock Bottle Caps 0x2C and 0x2B */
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
    u8 bgmVolume; /* +0xB6 - see include/game/GameSettings.h; also tested
                    * as nonzero by actor-event handlers
                    * (OpAmbientSoundChannelIfEnabled, OpCheckMusicEnabled). */
    u8 seVolume; /* +0xB7 - see include/game/GameSettings.h. */
    s64 unlockedItems; /* +0xB8 - one bit per unlocked item: goods 0-0x21
                         * (toys, objects, fashion, makeover; see HelpPopup.c),
                         * frogs from 0x22 (see WorldHub.c ApplyPendingUnlocks). */
    u64 fuvObjectsShown; /* +0xC0 - one bit per FUV object; see
                           * UpdateWorldHubGoodsBrowser's
                           * ToggleFuvObject. */
    u8 controllerLayout; /* +0xC8 - see include/game/GameSettings.h. */
    u8 pendingUnlocks[0x27]; /* +0xC9 - unlock ids (0 ends the list) the world hub
                              * applies after the unlocksNotice popup */
    u8 clipNotice;      /* +0xF0 - show the world hub's "Got a new clip!" popup */
    u8 clipUnlocks[3];  /* +0xF1 - a bit per unlocked clip, set by SetUnlockFlag */
    u16 winStreak;      /* +0xF4 - Champion courses won in a row, up to 10 (reset by a loss);
                         * 5 and 10 set unlock flags 2 and 5 */
    u16 unlock3Progress; /* +0xF6 - bumped (up to 10) by UpdateChampionCameraPhase when a Champion
                          * hole ends with exit reason 1 short of the last hole;
                          * reaching 10 sets unlock flag 3 */
    u16 bottleCapCount; /* +0xF8 - "how many Bottle Caps unlocked
                                   * so far" milestone counter, capped at
                                   * 30; crossing 10/20/30 fires
                                   * SetUnlockFlag(1)/(4)/(6). See
                                   * UnlockBottleCap. */
} SaveSlotData;

/* The whole save file (0x418 bytes, copied to and from the memory card):
 * a header, then the four save slots. */
typedef struct SaveDataBuffer {
    u32 crc;          /* +0x00 - crc32_with_table of everything after it */
    u32 saveId;       /* +0x04 - MTRandom() when the file was created */
    u64 createdTime;  /* +0x08 - OSGetTime() / timer clock at creation */
    u8 language;      /* +0x10 */
    u8 usedSlotMask;  /* +0x11 - bit n: slot n holds a save */
    u8 selectedSlot;  /* +0x12 */
    u8 isNewFile;     /* +0x13 */
    SaveSlotData slots[4]; /* +0x18 */
} SaveDataBuffer;


/* The active save slot: `&g_saveDataBuffer.slots[N]` for the selected
 * Memory Card slot N (0-3; slot 0 at boot until one is picked).
 * ResetSaveData points it at slot 0; game/SaveSlotSelect.c's
 * SaveSlotPhasePickSlot repoints it at the slot the player selects,
 * creating a fresh record or reusing an existing one. g_saveDataBuffer is
 * copied to and from the memory card file's CRC32-checked save block
 * (SaveSlotPhaseReadSaveFile).
 *
 * Besides progress, a slot keeps the Options-screen settings (`flags`,
 * bgmVolume, seVolume, controllerLayout - see game/GameSettings.h), saved
 * per save file.
 *
 * itemCounts: each count is capped at 99. The Shop screen (GAME_STATE_SHOP)
 * shows the first 3 as animated count-ups beside the money total
 * (DrawShopGlowPanelsAndReadouts), badges their tabs when nonzero
 * (DrawShopGridBadges), and marks an item maxed when its count is 99.
 *
 * bottleCaps: bit `id & 7` of byte `id >> 3`, one bit per Bottle Cap
 * (ids 0-49 = in-game "#1".."#50"). Tested by OpTestBottleCapUnlocked and
 * the Bottle Cap gallery (InitBottleCapState, DrawBottleCapGalleryPanel),
 * set by OpUnlockBottleCap (the game-wide "unlock cap N" trigger, driven
 * by the actor-event scripts), cleared by OpClearBottleCapUnlocked. The
 * caps count up bottleCapCount (capped at 30); crossing 10/20/30 unlocks
 * clips 1/4/6 through SetUnlockFlag, which sets bits in clipUnlocks.
 * game/BitArray.h has the bit test/set/clear macros for these arrays.
 *
 * PlanetSelectPickPhase tests rivalWins[4] and rivalWins[11] to unlock
 * picks 4 and 2, and zeroes courseHole on every confirmed pick.
 */
extern SaveSlotData *g_currentSaveSlot;

/* The save slot whose play time the main loop counts; NULL outside a game. */
extern SaveSlotData *g_playTimeSaveSlot;

#endif
