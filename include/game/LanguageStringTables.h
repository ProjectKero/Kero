#ifndef _GAME_LANGUAGESTRINGTABLES
#define _GAME_LANGUAGESTRINGTABLES

#include <dolphin/types.h>

/* The 3 real per-language string-table families MaybeSetLanguageStringTables
 * (0x800CE0F0) selects, each declared as a real array of a shared entry
 * struct - confirmed via every real consumer's own fixed-stride indexed
 * access (see each typedef's own comment for the evidence), not assumed. */

/* Stride 8 bytes (2 pointers) - confirmed via game/ShopStateUpdate.c's own
 * `g_activeStockedItemTable + itemTabByte*8` and game/fn_800C3E7C.c's/game/fn_8006B074.c's
 * own `+ itemId*8` accesses. 20 real entries: the 18 real STOCKED items
 * (#1 Frog-Fuel .. #18 Big 10 Bang) followed by 2 frog-character bios
 * (Sebastian/Slugger) - see game/sweep_data/sweep_data_8024B138.c's own
 * top comment for the full identity list. */
typedef struct {
    const char *name;
    const char *desc;
} StockedItemEntry;

/* Stride 8 bytes (2 pointers) - confirmed via game/fn_8006B074.c's own
 * `g_activeFrogRosterTable + frogId*8` access, frogId bounds-checked 0-14. 15 real
 * entries: the "select a frog" roster - see [[kero_frog_roster]] memory /
 * game/sweep_data/sweep_data_8024B138.c's own top comment for the full
 * name+bio list. */
typedef struct {
    const char *name;
    const char *bio;
} FrogRosterEntry;

/* Stride 0xC bytes (3 pointers) - confirmed via the real Bottle Cap
 * gallery draw code (MaybeUpdateBottleCapGallery/MaybeDrawBottleCapGalleryPanel)
 * indexing this table with a 0xC-byte stride and a 50-iteration loop. 50
 * real entries: name, locked-state tagline, unlocked description - see
 * game/sweep_data/sweep_data_8024B138.c's own top comment for the full
 * #1-50 identity list. */
typedef struct {
    const char *name;
    const char *tagline;
    const char *desc;
} BottleCapEntry;

#endif
