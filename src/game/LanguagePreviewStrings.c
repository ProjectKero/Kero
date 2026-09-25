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
#include "game/LanguagePreviewStrings.h"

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

/* ---- formerly game/sweep_data/sweep_data_8016A354.c (same retail translation unit) ---- */

/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/ActorInitValueHandlers.c / HubTransitionHandlers.c /
 * BannerLocalizedText.c / LanguagePreviewStrings.c for the real
 * structures independently identified elsewhere in this same
 * original span - this file covers what's left AROUND those).
 * Every relocation entry here (`void*` array elements pointing at a
 * real named function or data symbol, with a real byte addend where
 * the target is a switch-statement jump table landing mid-function)
 * is a CONFIRMED real R_PPC_ADDR32 relocation extracted directly
 * from decomp-toolkit's own auto-generated reference object for this
 * span (tools/elfutil.py's read_relocations()) - not guessed. Several
 * `jumptable_*` entries are real switch-jump-tables for functions
 * not yet ported to C (their case count/targets are a genuine new
 * data point about those functions' real control flow). Words with
 * NO relocation are plain data (verified: not a pointer at that
 * word) - represented as `u32` (portable 32-bit words, correct for
 * any target endianness) since individual field-level semantics for
 * this non-pointer data were not recoverable in the time available
 * (checked for a consistent record stride and for embedded text;
 * found one real string table - see lbl_80164714 below - but
 * nothing else - see the per-symbol names/sizes below, which ARE
 * decomp-toolkit's own real confirmed symbol boundaries, not
 * arbitrary chunking). Also cross-referenced every symbol name
 * against the whole existing codebase for an already-known real
 * type/accessor before finalizing - see individual symbol comments
 * below where one was found and retyped accordingly. */


extern u8 lbl_801495E8[];
extern u8 lbl_801495F4[];
extern u8 lbl_80149600[];
extern u8 lbl_8014960C[];
extern u8 lbl_8029BCC8[];
extern u8 lbl_8029BCD0[];
extern u8 lbl_8029BCD8[];
extern u8 lbl_8029BCE0[];
extern u8 lbl_8029BCE8[];
extern u8 lbl_8029BCF0[];
extern u8 lbl_8029BCF8[];
extern u8 lbl_8029D84C[];

void *lbl_8016A354[6] = {
    (void*)lbl_8029BCC8,
    (void*)lbl_8029BCD0,
    (void*)lbl_8029BCD8,
    (void*)lbl_8029BCE0,
    (void*)lbl_8029BCE8,
    (void*)lbl_8029BCF0,
};

void *lbl_8016A36C[6] = {
    (void*)lbl_8029BCF8,
    (void*)lbl_8029BCD0,
    (void*)lbl_8029BCD8,
    (void*)lbl_8029BCE0,
    (void*)lbl_8029BCE8,
    (void*)lbl_8029BCF0,
};

void *lbl_8016A384[6] = {
    (void*)lbl_801495E8,
    (void*)lbl_801495F4,
    (void*)lbl_80149600,
    (void*)lbl_8029D84C,
    (void*)lbl_801495F4,
    (void*)lbl_8014960C,
};
