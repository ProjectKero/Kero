#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSRtc.h>
#include <dolphin/hw_regs.h>
#include <dolphin/vi.h>
#include "dolphin/os/MaybeBlitErrorScreenGlyph.h"

extern u32 __OSTVMode AT_ADDRESS(0x800000CC); /* real fixed-address Dolphin SDK global (TV encoding: 0=NTSC, per VI_NTSC etc) */

/* real storage for pikmin2's own function-static `fontEncode` local -
 * NOT static here (unlike pikmin2's own source): 2 still-unclaimed
 * neighbor functions (OSLoadFont, MaybeBlitErrorScreenGlyph) reference
 * it by name too, so a static (internal-linkage) definition fails the
 * link the same way dolphin/exi/EXIUart.c's own `Chan` comment already
 * documents. Initialized to 0xFFFF (so the first real call always
 * recomputes), matching pikmin2's own local initializer and retail's
 * real .sdata bytes. Size 0x8 in symbols.txt (oversized vs the real u16
 * - boundary with a neighbor not independently investigated, matches
 * this project's own AlarmForBreak precedent, see dolphin/dvd/
 * DvdRuntimeState.c). */
u16 g_fontEncode = 0xFFFF;

/**
 * @note Address: 0x800D2BC8
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c
 * OSGetFontEncode (same exact size). Caches the result in a real
 * static local (g_fontEncode, initialized to 0xFFFF so the first real
 * call always recomputes) - NTSC consults the VI hardware's own
 * DTV_STAT bit to distinguish SJIS vs ANSI, every other TV mode is
 * unconditionally ANSI. TRUE 100% (raw_bytes_match: IDENTICAL) - the
 * real switch needs ALL of pikmin2's own case labels written out
 * (VI_PAL/VI_MPAL/VI_DEBUG/VI_DEBUG_PAL/VI_EURGB60 falling through to
 * default), not collapsed to a plain if/else or a 2-case switch -
 * MWCC's switch-lowering shape for the non-NTSC branch depends on the
 * real number of case labels present, not just the logical grouping.
 */
u16 OSGetFontEncode(void) {
    if (g_fontEncode <= 1) {
        return g_fontEncode;
    }
    switch (__OSTVMode) {
    case VI_NTSC:
        g_fontEncode = (__VIRegs[VI_DTV_STAT] & 2) ? 1 : 0;
        break;
    case VI_PAL:
    case VI_MPAL:
    case VI_DEBUG:
    case VI_DEBUG_PAL:
    case VI_EURGB60:
    default:
        g_fontEncode = 0;
        break;
    }
    return g_fontEncode;
}

/**
 * @note Address: 0x800D2C20
 * @note Size: 0x8C
 * @note Match: 100% (fuzzy)
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c ReadROM
 * (same exact size) - reads `len` bytes from the font ROM at `offset`
 * into `string`, chunked to a max of 0x100 bytes per real
 * __OSReadROM call, retrying each chunk until it succeeds. TRUE 100%
 * (raw_bytes_match: IDENTICAL). NOT static (unlike pikmin2's own
 * source) - OSLoadFont, a still-unclaimed neighbor, references it by
 * name too; see g_fontEncode's own extern comment for the same real
 * link-order constraint.
 */
void ReadROM(void *string, int len, int offset) {
    int inc;

    while (len > 0) {
        inc = (len <= 0x100) ? len : 0x100;
        len -= inc;
        while (!__OSReadROM(string, inc, offset)) {
        }
        offset += inc;
        string = (u8 *) string + inc;
    }
}

int GetFontCode(u16 code); /* dolphin/os/GetFontCode.c, no shared header - same local-extern convention as this project's other cross-file OS calls */
void Decode(u8 *src, u8 *dst); /* dolphin/os/GetFontCode.c */

/* real storage for pikmin2's own static FontData/SheetImage/WidthTable/
 * CharsInSheet globals - graduated out of game/OSInternalStateGap1c.c once
 * OSLoadFont below identified them. NOT static (unlike pikmin2's own
 * source): still-unclaimed neighbors OSInitFont/OSGetFontTexture reference
 * them by name too, same real link-order constraint as g_fontEncode above. */
OSFontHeader *FontData;
u8 *SheetImage;
u8 *WidthTable;
s32 CharsInSheet;

/**
 * @note Address: N/A
 * @note Size: 0x38
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c GetFontSize -
 * the font ROM image starts with a 3-byte "Yay" magic followed by a
 * u32 size field; returns 0 (a real decode failure code, not a "no
 * font" edge case) if the magic doesn't match. Fully inlined into
 * OSLoadFont below by -inline auto (single call site).
 */
static u32 GetFontSize(u8 *in) {
    if (in[0] == 'Y' && in[1] == 'a' && in[2] == 'y') {
        return *(u32 *) (in + 0x4);
    }

    return 0;
}

/**
 * @note Address: N/A
 * @note Size: 0x16C
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c ReadFont -
 * reads the SJIS or ANSI font ROM image into `img` depending on
 * OSGetFontEncode() vs the caller-supplied `encode`, then returns
 * GetFontSize(img). Fully inlined into OSLoadFont below by -inline
 * auto (single call site, always called with fontInfo=NULL and
 * encode=OS_FONT_ENCODE_SJIS - both fold to compile-time constants,
 * which is why OSLoadFont's real disasm shows a plain `stw 0` for
 * `SheetImage = fontInfo;` and no runtime `encode` comparison).
 */
static u32 ReadFont(void *img, u16 encode, void *fontInfo) {
    SheetImage = fontInfo;
    if (OSGetFontEncode() == encode) {
        ReadROM(img, OS_FONT_ROM_SIZE_SJIS, 0x1AFF00);
    } else {
        ReadROM(img, OS_FONT_ROM_SIZE_ANSI, 0x1FCF00);
    }

    return GetFontSize(img);
}

/**
 * @note Address: 0x800D2CAC
 * @note Size: 0x334
 * @note Match: 100.00% (fuzzy)
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c OSLoadFont
 * (same exact size). Reads the SJIS font ROM image into `temp` (via
 * the inlined ReadFont/GetFontSize helpers above), decompresses it
 * into `fontInfo` (Decode, dolphin/os/GetFontCode.c), then - SJIS only
 * - patches 4 texels of the 'T' glyph's texture sheet with a fixed
 * 0x2ABE/0x003D/0x003D/0x003D pattern. Real pikmin2 comment ("what is
 * this even doing") kept verbatim; not otherwise understood, but this
 * project's own established policy (comments_facts_not_process) is to
 * port real retail behavior even when its purpose is opaque, not to
 * paraphrase around it.
 *
 * Real logic 100% confirmed (raw_bytes_match: 203/205 real instructions
 * IDENTICAL). 2 documented residuals at +0x130/+0x138: the local `const
 * u16 codes[4]` initializer above compiles to one merged 8-byte
 * anonymous literal-pool blob here, vs 2 separate named 4-byte .sdata2
 * objects in retail (lbl_8029F798/lbl_8029F79C, still unclaimed) - the
 * standard named-pooled-constant fix was tried 2 ways and both made the
 * match strictly worse (see configure.py's own comment for this file),
 * consistent with kero_register_tiebreak_playbook's existing "multi-
 * element local-aggregate initializer" caveat on that technique.
 */
u32 OSLoadFont(OSFontHeader *fontInfo, void *temp) {
    u8 *image;
    u8 *ptr;
    int fontCodeT, sheet, numChars, row, column, x, y;

    u32 fontSize = ReadFont(temp, OS_FONT_ENCODE_SJIS, NULL);
    if (fontSize) {
        Decode(temp, (void *) fontInfo);
        FontData = fontInfo;
        WidthTable = (u8 *) FontData + fontInfo->widthTable;
        CharsInSheet = fontInfo->sheetColumn * fontInfo->sheetRow;
        if (OSGetFontEncode() == OS_FONT_ENCODE_SJIS) {
            /* what is this even doing */

            const u16 codes[4] = { 0x2ABE, 0x003D, 0x003D, 0x003D };

            fontCodeT = GetFontCode('T');
            sheet = fontCodeT / CharsInSheet;
            numChars = fontCodeT - sheet * CharsInSheet;
            row = numChars / FontData->sheetColumn;
            column = numChars - row * FontData->sheetColumn;
            row *= FontData->cellHeight;
            column *= FontData->cellWidth;

            image = (u8 *) FontData + FontData->sheetImage;
            image += sheet * FontData->sheetSize / 2;

            for (y = 4; y < 8; y++) {
                x = 0;
                ptr = image + (((FontData->sheetWidth / 8) * 32) / 2) * ((row + y) / 8);
                ptr += 16 * ((column + x) / 8);
                ptr += 2 * ((row + y) % 8);
                ptr += ((column + x) % 8) / 4;

                *(u16 *) ptr = codes[y - 4];
            }
        }
    }

    return fontSize;
}

/**
 * @note Address: N/A
 * @note Size: 0x58
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c IsSjisLeadByte
 * (marked "UNUSED FUNCTION" there, but genuinely called below - this
 * game's own MaybeBlitErrorScreenGlyph uses it where pikmin2's identical
 * OSGetFontTexture/OSGetFontWidth call sites apparently got compiled
 * out or never linked). Fully inlined into MaybeBlitErrorScreenGlyph
 * below by -inline auto (single call site).
 */
static BOOL IsSjisLeadByte(u8 letter) {
    return (0x81 <= letter && letter <= 0x9F) || (0xE0 <= letter && letter <= 0xFC);
}

/**
 * @note Address: 0x800D2FE0
 * @note Size: 0x304
 * @note Match: 74.75% (fuzzy)
 *
 * Not from pikmin2 - this game's own routine, built out of the same
 * real pieces pikmin2's OSGetFontTexture/ExpandFontSheet use (lead-byte
 * SJIS combining, GetFontCode, FontData's row/column/sheet math, and
 * ExpandFontSheet's own 2-bit-per-texel c0..c3 palette unpack), but
 * fused into one glyph-at-a-time blit straight into a caller-supplied
 * destination image instead of going through OSInitFont/OSGetFontTexture's
 * full sheet-expansion pipeline - consistent with neither OSInitFont nor
 * OSGetFontTexture/ExpandFontSheet appearing anywhere else in this
 * binary. `destWidth`'s exact real unit is unconfirmed (retail's own
 * real tile-stride expression is `(destWidth*4/8)<<5`, not the more
 * familiar `(width/8)*32` FontData->sheetWidth itself uses a few lines
 * below) - kept as the literal shape retail's disasm shows rather than
 * an algebraically-equivalent simplification, since the two are not
 * guaranteed to compile identically.
 *
 * Real logic 100% confirmed - every mismatched word in the nested-loop
 * body has an IDENTICAL mnemonic/operand shape to retail's own, just a
 * different physical register number (retail's real register footprint
 * spans 2 more callee-saved registers, r17-r18, than this compiles to;
 * tried hoisting the destWidth-derived row stride and the row-only
 * `row+cy` subexpressions out of the inner loop to match retail's own
 * real hoisting there, per kero_register_tiebreak_playbook, but each
 * attempt increased rather than decreased the diff count and was
 * reverted). NonMatching, 79/193 real words IDENTICAL.
 */
const char *MaybeBlitErrorScreenGlyph(const char *string, u8 *dest, s32 x, s32 destWidth, s32 *width) {
    u16 firstChar = (u8) string[0];
    s32 code;
    s32 sheet, numChars, row, column;
    const u8 *tmp;
    u8 *sheetImage;
    s32 cx, cy;
    s32 dx;
    u8 *destPtr;
    u8 mask;
    u8 destByte;
    s32 srcOfs;
    u8 srcByte;
    u8 idx;

    if (firstChar == 0) {
        return string;
    }
    string++;

    if (OSGetFontEncode() == OS_FONT_ENCODE_SJIS) {
        if (IsSjisLeadByte(firstChar) && string[0]) {
            firstChar = (firstChar << 8) | (u8) *string++;
        }
    }

    tmp = &FontData->c0;
    code = GetFontCode(firstChar);
    sheet = code / CharsInSheet;
    numChars = code - sheet * CharsInSheet;
    row = numChars / FontData->sheetColumn;
    column = numChars - row * FontData->sheetColumn;
    row *= FontData->cellHeight;
    column *= FontData->cellWidth;

    sheetImage = (u8 *) FontData + FontData->sheetImage;
    sheetImage += sheet * FontData->sheetSize / 2;

    for (cy = 0; cy < FontData->cellHeight; cy++) {
        for (cx = 0; cx < FontData->cellWidth; cx++) {
            dx = x + cx;
            destPtr = dest + ((cy / 8) * ((destWidth * 4 / 8) << 5)) + ((dx / 8) << 5) + ((cy % 8) * 4) + ((dx % 8) / 2);
            mask = ((dx % 2) != 0) ? 0xF : 0xF0;
            destByte = *destPtr;
            srcOfs = (((FontData->sheetWidth / 8) * 32) / 2) * ((row + cy) / 8);

            srcOfs += 16 * ((column + cx) / 8);
            srcOfs += 2 * ((row + cy) % 8);
            srcOfs += ((column + cx) % 8) / 4;

            srcByte = sheetImage[srcOfs];
            idx = (srcByte >> (6 - ((column + cx) % 4) * 2)) & 3;

            *destPtr = destByte | (tmp[idx] & mask);
        }
    }

    if (width) {
        *width = WidthTable[code];
    }

    return string;
}
