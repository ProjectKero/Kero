#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXTypes.h>

/* real name unconfirmed - MaybeShowErrorScreen (0x800D20E0, symbols.txt-only
 * so far, not independently landed) is Kero's own OSFatal-equivalent
 * wrapper. Real disasm confirms the call passes &bg/&fg (address-of, not
 * by-value like tww's real OSFatal(fg, bg, message) call) plus a 4th raw
 * u32 arg that reloads the exact same bg-slot value a second time - not
 * modeled as semantically meaningful here, just reproduced byte-for-byte. */
extern void MaybeShowErrorScreen(GXColor* bg, GXColor* fg, const char* msg, u32 bgValue);

/* real backing storage: game/sweep_data/sweep_data_80143640.c's own
 * `char lbl_801638B0[24]` (6 raw pointers, still typed as an opaque byte
 * blob there - see kero_raw_cast_to_struct_audit memory) - extern'd here
 * with the type this call site actually needs, name-only linkage. */
extern const char* const lbl_801638B0[6];

extern const GXColor lbl_8029F7A0; /* bg - real backing storage not yet claimed (still lives in an unclaimed .sdata2 auto blob) */
extern const GXColor lbl_8029F7A4; /* fg - same unclaimed .sdata2 auto blob */
extern const char* const lbl_8029BE60; /* Japanese message pointer - real backing storage not yet claimed (unclaimed .sdata auto blob) */
extern const char* const lbl_8029BE64; /* English message pointer - same unclaimed .sdata auto blob */

/* fn_800DB564 (was ShowMessage in tww's real dvdFatal.c) - logic ported
 * directly from that reference (VIGetTvFormat/OSGetFontEncode/OSGetLanguage
 * message selection). Real logic/globals/callees all confirmed via m2c +
 * disasm, not a guess, but stays NonMatching: raw_bytes_match shows a real
 * 12-byte stack-slot-scheduling gap (retail materializes bg/fg into TWO
 * extra temporaries at sp+0x10/sp+0x14 before copying them into the actual
 * call-arg slots at sp+0x8/sp+0xc, this compile passes &bg/&fg directly) -
 * not chased further this pass; also depends on several still-unclaimed
 * globals (the message pointers, the bg/fg color constants, and
 * MaybeShowErrorScreen itself) so it couldn't reach Matching status even if
 * the scheduling gap were closed. Own file (split out from
 * dvdidutils.c/dvdFatal_2.c) so its NonMatching status doesn't drag down
 * its two real 100%-match neighbors. */
void fn_800DB564(void) {
    GXColor bg = lbl_8029F7A0;
    GXColor fg = lbl_8029F7A4;
    const char* message;

    if (VIGetTvFormat() == 0) {
        if (OSGetFontEncode() == 1) {
            message = lbl_8029BE60;
        } else {
            message = lbl_8029BE64;
        }
    } else {
        message = lbl_801638B0[OSGetLanguage()];
    }

    MaybeShowErrorScreen(&bg, &fg, message, GXCOLOR_AS_U32(bg));
}
