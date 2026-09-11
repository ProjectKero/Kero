#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXTypes.h>
#include <dolphin/os/OSFatal.h>

/* real name CONFIRMED - OSFatal (0x800D20E0, dolphin/os/OSFatal.c), the
 * real Dolphin SDK's fatal-error-screen entry point (cross-checked
 * against dolsdk2004's own src/os/OSFatal.c, see that file's own comment
 * for the real parameter-order/dead-4th-arg differences from the
 * reference). */

/* real backing storage: game/sweep_data/sweep_data_80143640.c's own
 * `char lbl_801638B0[24]` (6 raw pointers, still typed as an opaque byte
 * blob there - see kero_raw_cast_to_struct_audit memory) - extern'd here
 * with the type this call site actually needs, name-only linkage. */
extern const char* const lbl_801638B0[6];

extern const GXColor lbl_8029F7A0; /* fg (corrected - see OSFatal.h's own comment on the real fg/bg field order) - real backing storage not yet claimed (still lives in an unclaimed .sdata2 auto blob) */
extern const GXColor lbl_8029F7A4; /* bg (corrected) - same unclaimed .sdata2 auto blob */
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
 * globals (the message pointers, the bg/fg color constants) so it
 * couldn't reach Matching status even if the scheduling gap were closed
 * (OSFatal itself is landed now, dolphin/os/OSFatal.c). Own file (split
 * out from
 * dvdidutils.c/dvdFatal_2.c) so its NonMatching status doesn't drag down
 * its two real 100%-match neighbors. */
void fn_800DB564(void) {
    GXColor fg = lbl_8029F7A0;
    GXColor bg = lbl_8029F7A4;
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

    OSFatal(&fg, &bg, message, GXCOLOR_AS_U32(fg));
}
