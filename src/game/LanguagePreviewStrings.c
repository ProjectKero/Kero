/* Real definition of g_languagePreviewStrings - the language-select
 * screen's per-language preview-sentence pointer table (see
 * game/LanguageSelectMenuDraw.c's own writeup: `extern u8
 * *g_languagePreviewStrings[5]`, read as `g_languagePreviewStrings[cursor]`
 * and passed to DrawText). Confirmed address .data:0x8016A340. Every
 * entry is a CONFIRMED real R_PPC_ADDR32 relocation (extracted via
 * tools/elfutil.py's read_relocations() against the auto-generated
 * reference object for this span, not guessed) pointing at one of the 5
 * real EFIGS preview-sentence strings already landed as `char[]` globals
 * in game/sweep_data/sweep_data_80143640.c (see that file's own header
 * comment: "real EFIGS localized strings extracted from build/orig_main.dol"). */

#include <dolphin/types.h>

extern char lbl_8014953C[];
extern char lbl_80149558[];
extern char lbl_80149574[];
extern char lbl_80149590[];
extern char lbl_801495B0[];

char *g_languagePreviewStrings[5] = {
    lbl_8014953C,
    lbl_80149558,
    lbl_80149574,
    lbl_80149590,
    lbl_801495B0,
};
