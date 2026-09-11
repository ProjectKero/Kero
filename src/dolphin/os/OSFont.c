#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSRtc.h>
#include <dolphin/hw_regs.h>
#include <dolphin/vi.h>

extern u32 __OSTVMode AT_ADDRESS(0x800000CC); /* real fixed-address Dolphin SDK global (TV encoding: 0=NTSC, per VI_NTSC etc) */

/* real storage for pikmin2's own function-static `fontEncode` local -
 * NOT static here (unlike pikmin2's own source): 2 still-unclaimed
 * neighbor functions (OSLoadFont, MaybeBlitErrorScreenGlyph) reference
 * it by name too, so a static (internal-linkage) definition fails the
 * link the same way dolphin/exi/EXIUart.c's own `Chan` comment already
 * documents. Size 0x8 in symbols.txt (oversized vs the real u16 -
 * boundary with a neighbor not independently investigated, matches
 * this project's own AlarmForBreak precedent, see dolphin/dvd/
 * DvdRuntimeState.c). */
u16 lbl_8029BE28;

/**
 * @note Address: 0x800D2BC8
 * @note Size: 0x58
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c
 * OSGetFontEncode (same exact size). Caches the result in a real
 * static local (lbl_8029BE28, initialized to 0xFFFF so the first real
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
    if (lbl_8029BE28 <= 1) {
        return lbl_8029BE28;
    }
    switch (__OSTVMode) {
    case VI_NTSC:
        lbl_8029BE28 = (__VIRegs[VI_DTV_STAT] & 2) ? 1 : 0;
        break;
    case VI_PAL:
    case VI_MPAL:
    case VI_DEBUG:
    case VI_DEBUG_PAL:
    case VI_EURGB60:
    default:
        lbl_8029BE28 = 0;
        break;
    }
    return lbl_8029BE28;
}

/**
 * @note Address: 0x800D2C20
 * @note Size: 0x8C
 *
 * Real verbatim port of pikmin2's own dolphin/os/OSFont.c ReadROM
 * (same exact size) - reads `len` bytes from the font ROM at `offset`
 * into `string`, chunked to a max of 0x100 bytes per real
 * __OSReadROM call, retrying each chunk until it succeeds. TRUE 100%
 * (raw_bytes_match: IDENTICAL). NOT static (unlike pikmin2's own
 * source) - OSLoadFont, a still-unclaimed neighbor, references it by
 * name too; see lbl_8029BE28's own extern comment for the same real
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
