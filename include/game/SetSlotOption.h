#ifndef _GAME_SETSLOTOPTION
#define _GAME_SETSLOTOPTION

#include <dolphin/types.h>

/* SetSlotOption's own `code` dispatch values (0-0x1E, real compiler-
 * emitted jump table - see SetSlotOption.c's own doc comment for the
 * full mechanism). Every value not named here (0, 7-10, 12-25) is a real,
 * confirmed no-op in retail and deliberately has no constant.
 *
 * The REMAP_COLOR_* / REMAP_ALPHA_* names encode which GXTevColorArg/
 * GXTevAlphaArg category (include/dolphin/gx/GXEnum.h) each case's remap
 * loop matches against an already-installed colorIn/alphaIn field: the
 * colorIn loop masks with `& ~1`, so it matches an adjacent GX_CC_* pair
 * (TEXC/TEXA, CPREV/APREV, C0/A0) at once, while the alphaIn cases match
 * exactly one GX_CA_* value each. */
typedef enum TevSlotOptionCode {
    SLOT_OPTION_COLOR_PRESET = 1,          /* install a color preset (ApplyTevColorPreset); stashes `param` into stage->terminator as the last-installed color presetId */
    SLOT_OPTION_REMAP_COLOR_TEXC_TEXA = 2, /* remap colorIn fields matching GX_CC_TEXC/GX_CC_TEXA (masked category 8) */
    SLOT_OPTION_REMAP_COLOR_CPREV_APREV = 3, /* remap colorIn fields matching GX_CC_CPREV/GX_CC_APREV (masked category 0) */
    SLOT_OPTION_ALPHA_PRESET = 4,          /* install an alpha preset (ApplyTevAlphaPreset); stashes `param` into stage->pad0A as the last-installed alpha presetId */
    SLOT_OPTION_REMAP_ALPHA_TEXA = 5,      /* remap alphaIn fields matching GX_CA_TEXA (category 4) */
    SLOT_OPTION_REMAP_ALPHA_APREV = 6,     /* remap alphaIn fields matching GX_CA_APREV (category 0) */
    SLOT_OPTION_TEX_COORD = 0xB,           /* set stage->texCoord */
    SLOT_OPTION_REMAP_COLOR_C0_A0 = 0x1A,  /* remap colorIn fields matching GX_CC_C0/GX_CC_A0 (masked category 2) */
    SLOT_OPTION_REMAP_ALPHA_A0 = 0x1B,     /* remap alphaIn fields matching GX_CA_A0 (category 1) */
    SLOT_OPTION_RESET_OUTPUT_REGS = 0x1C,  /* reset stage->colorOutReg/alphaOutReg to 2 */
    SLOT_OPTION_K_COLOR_SEL = 0x1D,        /* set stage->kColorSel */
    SLOT_OPTION_K_ALPHA_SEL = 0x1E         /* set stage->kAlphaSel */
} TevSlotOptionCode;

s32 SetSlotOption(s32 slot, s32 code, u32 value);

#endif
