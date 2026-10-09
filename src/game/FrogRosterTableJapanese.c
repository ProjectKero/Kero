/* The Japanese frog roster table (SetLanguageStringTables): each frog's
 * name and bio. */
#include <dolphin/types.h>
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"

extern char kSkitterFrogNameJp[];
extern char kSkitterFrogBioJp[];
extern char kSebastianFrogNameJp[];
extern char kSebastianFrogBioJp[];
extern char kSluggerFrogNameJp[];
extern char kSluggerFrogBioJp[];
extern char kPouncerFrogNameJp[];
extern char kPouncerFrogBioJp[];
extern char kDipsyFrogNameJp[];
extern char kDipsyFrogBioJp[];
extern char kLilLunkFrogNameJp[];
extern char kLilLunkFrogBioJp[];
extern char kBinkyFrogNameJp[];
extern char kBinkyFrogBioJp[];
extern char kWadsworthFrogNameJp[];
extern char kWadsworthFrogBioJp[];
extern char kShakeyFrogNameJp[];
extern char kShakeyFrogBioJp[];
extern char kAtomFrogNameJp[];
extern char kAtomFrogBioJp[];
extern char kFlippyFrogNameJp[];
extern char kFlippyFrogBioJp[];
extern char kFlyGuyFrogNameJp[];
extern char kFlyGuyFrogBioJp[];
extern char kScrappyFrogNameJp[];
extern char kScrappyFrogBioJp[];
extern char kKingCroakyFrogNameJp[];
extern char kKingCroakyFrogBioJp[];
extern char kPigStyFrogNameJp[];
extern char kPigStyFrogBioJp[];

/* Same language-0 default-table cluster as g_stockedItemTableJapanese above (see that
 * table's own comment for the SetLanguageStringTables citation) - this
 * is the slot stored to -0x7ed0(r13) at 0x800ce144. */
FrogRosterEntry g_frogRosterTableJapanese[15] = {
    { kSkitterFrogNameJp, kSkitterFrogBioJp }, /* Skitter */
    { kSebastianFrogNameJp, kSebastianFrogBioJp }, /* Sebastian */
    { kSluggerFrogNameJp, kSluggerFrogBioJp }, /* Slugger */
    { kPouncerFrogNameJp, kPouncerFrogBioJp }, /* Pouncer */
    { kDipsyFrogNameJp, kDipsyFrogBioJp }, /* Dipsy */
    { kLilLunkFrogNameJp, kLilLunkFrogBioJp }, /* Li'l Lunk */
    { kBinkyFrogNameJp, kBinkyFrogBioJp }, /* Binky */
    { kWadsworthFrogNameJp, kWadsworthFrogBioJp }, /* Wadsworth */
    { kShakeyFrogNameJp, kShakeyFrogBioJp }, /* Shakey */
    { kAtomFrogNameJp, kAtomFrogBioJp }, /* Atom */
    { kFlippyFrogNameJp, kFlippyFrogBioJp }, /* Flippy */
    { kFlyGuyFrogNameJp, kFlyGuyFrogBioJp }, /* Fly Guy */
    { kScrappyFrogNameJp, kScrappyFrogBioJp }, /* Scrappy */
    { kKingCroakyFrogNameJp, kKingCroakyFrogBioJp }, /* King Croaky */
    { kPigStyFrogNameJp, kPigStyFrogBioJp }, /* Pig Sty */
};
