#include <dolphin/types.h>
#include "game/LanguageMenu.h"

/* The 4 per-language table-family selector globals this function writes.
 * Each is a raw pointer to one of 6 real per-language struct instances
 * (already landed data, see below), already extern'd elsewhere in the
 * project as the "currently active language" pointer for that family. */
extern void *lbl_8029BD70; /* Bottle-Cap family, see game/MaybeDrawBottleCapGalleryPanel.c/game/MaybeUpdateBottleCapGallery.c's own extern comments */
extern void *lbl_8029BD20; /* STOCKED-item name+desc family, see game/ShopStateUpdate.c/game/fn_800C3E7C.c's own extern comments */
extern void *lbl_8029BD50; /* 15-frog name/bio family, see game/MaybeDrawPicwickFrogsTab.c/game/fn_8006B074.c's own extern comments */
extern void *lbl_8029BDF0; /* VS-setup UI string family, see game/DrawHolePreviewModeSelector.c/game/ScorecardStateUpdate.c's own extern comments */

/* The 6 real per-language instances of each family (Japanese, then
 * English/Spanish/French/German/Italian), already landed data - see
 * game/sweep_data/sweep_data_8024B138.c (Bottle-Cap/STOCKED-item/frog
 * families) and game/sweep_data/sweep_data_801696EC.c (VS-setup UI
 * family) for their own real struct definitions. Declared here as raw
 * byte arrays purely to take their base address, matching this project's
 * established convention for referencing an opaque already-typed global
 * from an unrelated translation unit. */
extern u8 lbl_8016E208[], lbl_802515E0[], lbl_80251838[], lbl_80251A90[], lbl_80251388[], lbl_80251130[]; /* Bottle-Cap family: JP, English, Spanish, French, German, Italian */
extern u8 lbl_8016B698[], lbl_80251E28[], lbl_80251EC8[], lbl_80251F68[], lbl_80251D88[], lbl_80251CE8[]; /* STOCKED-item family: JP, English, Spanish, French, German, Italian */
extern u8 lbl_8016C938[], lbl_802520F8[], lbl_80252170[], lbl_802521E8[], lbl_80252080[], lbl_80252008[]; /* frog family: JP, English, Spanish, French, German, Italian */
extern u8 lbl_8016A0E8[], lbl_8016A148[], lbl_8016A1A8[], lbl_8016A208[], lbl_8016A268[], lbl_8016A2C8[]; /* VS-setup UI family: JP, English, Spanish, French, German, Italian */

/**
 * @note Address: 0x800CE0F0
 * @note Size: 0x16C
 *
 * Points all 4 per-language table-family selector globals (lbl_8029BD70/
 * lbl_8029BD20/lbl_8029BD50/lbl_8029BDF0) at the `language`-th real
 * instance of each family. `language` values: 0=Japanese, 1=English,
 * 2=Spanish, 3=French, 4=German, 5=Italian (confirmed via direct
 * string-content reads at each target address); any other value is a
 * no-op (leaves all 4 selectors unchanged). Leaf function, no callees.
 *
 * Real callers pass either `g_gameSettings.language` (game/fn_800238CC.c,
 * game/OptionsLanguageSetting.c) or the literal `1` (English) as a hard
 * fallback (game/GetLanguage.c, game/HubTransition.c) - see those files'
 * own comments.
 *
 * TRUE 100% (raw_bytes_match-confirmed IDENTICAL, 0/91 instructions
 * differ) - a plain `switch` reproduces retail's real compare-cascade
 * dispatch exactly, including its case-block layout order (0, 1, 2, 3, 4,
 * 5) and the specific forward/fallthrough branch shape for cases 3 and
 * 5 vs the rest; no rewrite needed.
 */
void MaybeSetLanguageStringTables(s32 language) {
    switch (language) {
    case 0:
        lbl_8029BD70 = lbl_8016E208;
        lbl_8029BD20 = lbl_8016B698;
        lbl_8029BD50 = lbl_8016C938;
        lbl_8029BDF0 = lbl_8016A0E8;
        break;
    case 1:
        lbl_8029BD70 = lbl_802515E0;
        lbl_8029BD20 = lbl_80251E28;
        lbl_8029BD50 = lbl_802520F8;
        lbl_8029BDF0 = lbl_8016A148;
        break;
    case 2:
        lbl_8029BD70 = lbl_80251838;
        lbl_8029BD20 = lbl_80251EC8;
        lbl_8029BD50 = lbl_80252170;
        lbl_8029BDF0 = lbl_8016A1A8;
        break;
    case 3:
        lbl_8029BD70 = lbl_80251A90;
        lbl_8029BD20 = lbl_80251F68;
        lbl_8029BD50 = lbl_802521E8;
        lbl_8029BDF0 = lbl_8016A208;
        break;
    case 4:
        lbl_8029BD70 = lbl_80251388;
        lbl_8029BD20 = lbl_80251D88;
        lbl_8029BD50 = lbl_80252080;
        lbl_8029BDF0 = lbl_8016A268;
        break;
    case 5:
        lbl_8029BD70 = lbl_80251130;
        lbl_8029BD20 = lbl_80251CE8;
        lbl_8029BD50 = lbl_80252008;
        lbl_8029BDF0 = lbl_8016A2C8;
        break;
    }
}
