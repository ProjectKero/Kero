/* The Japanese stocked-item table (SetLanguageStringTables): each item's
 * name and description. */
#include <dolphin/types.h>
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"

extern char kFrogFuelItemNameJp[];
extern char kFrogFuelItemDescJp[];
extern char kPowerFuelItemNameJp[];
extern char kPowerFuelItemDescJp[];
extern char kBetaRibbotinItemNameJp[];
extern char kBetaRibbotinItemDescJp[];
extern char kJumpPumpItemNameJp[];
extern char kJumpPumpItemDescJp[];
extern char kWingItemNameJp[];
extern char kWingItemDescJp[];
extern char kFlyDarItemNameJp[];
extern char kFlyDarItemDescJp[];
extern char kFrogGuardItemNameJp[];
extern char kFrogGuardItemDescJp[];
extern char kSloMoMakerItemNameJp[];
extern char kSloMoMakerItemDescJp[];
extern char kSuperSpringItemNameJp[];
extern char kSuperSpringItemDescJp[];
extern char kInstaIceItemNameJp[];
extern char kInstaIceItemDescJp[];
extern char kFlyByeItemNameJp[];
extern char kFlyByeItemDescJp[];
extern char kFrocketItemNameJp[];
extern char kFrocketItemDescJp[];
extern char kScubaFrogItemNameJp[];
extern char kScubaFrogItemDescJp[];
extern char kDeBouncerItemNameJp[];
extern char kDeBouncerItemDescJp[];
extern char kPowerStarItemNameJp[];
extern char kPowerStarItemDescJp[];
extern char kRockItemNameJp[];
extern char kRockItemDescJp[];
extern char kLuckyPlaqueItemNameJp[];
extern char kLuckyPlaqueItemDescJp[];
extern char kBig10BangItemNameJp[];
extern char kBig10BangItemDescJp[];
extern char kSebastianItemNameJp[];
extern char kSebastianItemDescJp[];
extern char kSluggerItemNameJp[];
extern char kSluggerItemDescJp[];

/* Real evidence via direct disasm at SetLanguageStringTables
 * (0x800CE0F0 - a real symbols.txt name already referenced by
 * game/GameBoot.c's own comments, though the function body itself is
 * still asm, not yet decompiled to C) - its `cmpwi r3,0` (language id 0,
 * the default/first language) case
 * at 0x800ce124-0x800ce154 loads FOUR pointer constants and stores them
 * into four fixed SDA-relative global slots (the project's "current active
 * localized table" pointers): this object (g_stockedItemTableJapanese, stored to
 * -0x7f20(r13)), plus g_frogRosterTableJapanese and g_bottleCapTableJapanese later in this file
 * (stored to -0x7ed0(r13) and -0x7ef0(r13)), plus one more table outside
 * this file's own range. Every OTHER language id (1-5) points these same
 * four slots at a completely different address range (0x8025xxxx) instead
 * - real, confirmed evidence this is language-0's own version of one of
 * four parallel per-language string/data tables, not a one-off. The 40
 * pointers themselves mostly target un-owned addresses in the
 * still-unclaimed span below this file (kFrogFuelItemDescJp etc.) so their own
 * pointee content isn't independently confirmed here. */
StockedItemEntry g_stockedItemTableJapanese[20] = {
    { kFrogFuelItemNameJp, kFrogFuelItemDescJp }, /* #1  Frog-Fuel */
    { kPowerFuelItemNameJp, kPowerFuelItemDescJp }, /* #2  Power-Fuel */
    { kBetaRibbotinItemNameJp, kBetaRibbotinItemDescJp }, /* #3  Beta-Ribbotin */
    { kJumpPumpItemNameJp, kJumpPumpItemDescJp }, /* #4  Jump-Pump */
    { kWingItemNameJp, kWingItemDescJp }, /* #5  Wing */
    { kFlyDarItemNameJp, kFlyDarItemDescJp }, /* #6  FlyDar */
    { kFrogGuardItemNameJp, kFrogGuardItemDescJp }, /* #7  Frog-Guard */
    { kSloMoMakerItemNameJp, kSloMoMakerItemDescJp }, /* #8  Slo-Mo Maker */
    { kSuperSpringItemNameJp, kSuperSpringItemDescJp }, /* #9  Super-Spring */
    { kInstaIceItemNameJp, kInstaIceItemDescJp }, /* #10 Insta-Ice */
    { kFlyByeItemNameJp, kFlyByeItemDescJp }, /* #11 Fly-Bye */
    { kFrocketItemNameJp, kFrocketItemDescJp }, /* #12 Frocket */
    { kScubaFrogItemNameJp, kScubaFrogItemDescJp }, /* #13 Scuba-Frog */
    { kDeBouncerItemNameJp, kDeBouncerItemDescJp }, /* #14 De-Bouncer */
    { kPowerStarItemNameJp, kPowerStarItemDescJp }, /* #15 Power-Star */
    { kRockItemNameJp, kRockItemDescJp }, /* #16 Rock */
    { kLuckyPlaqueItemNameJp, kLuckyPlaqueItemDescJp }, /* #17 Lucky Plaque */
    { kBig10BangItemNameJp, kBig10BangItemDescJp }, /* #18 Big 10 Bang */
    { kSebastianItemNameJp, kSebastianItemDescJp }, /* Sebastian - Picwick's frog */
    { kSluggerItemNameJp, kSluggerItemDescJp }, /* Slugger - Sluggy's frog */
};
