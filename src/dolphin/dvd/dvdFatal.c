#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXTypes.h>
#include <dolphin/os/OSFatal.h>
#include <dolphin/dvd/dvdstate.h>

/* Fused 2026-09-12 from dvdFatal.c's own former content + dvdFatal_2.c
 * (address-contiguous immediately after, 0x800DB5F0-0x800DB690) - both
 * real fragments of the same tww src/dolphin/dvd/dvdFatal.c TU. Each
 * piece's own "own file so this doesn't drag down its real 100%-match
 * neighbors" comment reflected a deliberate progress-optics choice, not a
 * technical constraint - merged per this project's now-established
 * convention of following real TU structure over per-function match-
 * percentage optics (a Matching+NonMatching merge stays whole-file
 * NonMatching, same as GXPixel.c/GXFrameBuf.c elsewhere in this project).
 * dvdidutils.c (also address-contiguous, immediately before) is a
 * genuinely SEPARATE real tww file (its own src/dolphin/dvd/dvdidutils.c)
 * - NOT merged here, unlike dvdFatal_2.c. */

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
/* real identity CONFIRMED via pikmin2/tww's own real source (`const char*
 * Japanese = "...";` / `const char* English = "...";` in ShowMessage) -
 * renamed from those literal SDK names to something less collision-prone
 * for this project's own much larger, project-wide symbol namespace (a
 * bare "English"/"Japanese" global is indistinguishable from the same
 * word appearing in ordinary prose everywhere else in this codebase).
 * Real definitions now that this file's own ~3KB .data blob
 * (0x80258A20-0x80259604, shared with dolphin/dvd/dvd.c's __DVDVersion)
 * is landed; an earlier hardcoded-address-cast attempt was tried and
 * reverted (see kero_data_gap_sweep_2026_09_12 memory) only because that
 * backing storage was out of scope at the time. Byte content read
 * directly from the retail DOL at 0x80258FF0 (Japanese, Shift-JIS) /
 * 0x80259060 (English) - the English text is byte-identical to tww's own
 * copy; the Japanese text differs slightly from tww's copy in wording
 * (confirmed via direct byte comparison, not copied from tww on faith),
 * same real Nintendo-licensed SDK message pair regardless.
 * kDvdFatalMessageJapanese's bytes are hex-escaped throughout (matching
 * this project's own established convention for embedded Shift-JIS, see
 * game/BannerLocalizedText.c) to keep the source file plain ASCII and
 * avoid C's unbounded-length \x escape swallowing a following hex-digit
 * character; the decoded Unicode text is transcribed below per that same
 * convention. */
/* Unicode: "エラーが発生しました。
 *
 * 本体のパワーボタンを押して電源をOFFにし、
 * 本体の取扱説明書の指示に従ってください。" */
const char *kDvdFatalMessageJapanese =
    "\n\n\n\x83\x47\x83\x89\x81\x5b\x82\xaa\x94\xad\x90\xb6\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42\n\n"
    "\x96\x7b\x91\xcc\x82\xcc\x83\x70\x83\x8f\x81\x5b\x83\x7b\x83\x5e\x83\x93\x82\xf0\x89\x9f\x82\xb5\x82\xc4\x93\x64\x8c\xb9\x82\xf0\x4f\x46\x46\x82\xc9\x82\xb5\x81\x41\n"
    "\x96\x7b\x91\xcc\x82\xcc\x8e\xe6\x88\xb5\x90\xe0\x96\xbe\x8f\x91\x82\xcc\x8e\x77\x8e\xa6\x82\xc9\x8f\x5d\x82\xc1\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42";
const char *kDvdFatalMessageEnglish =
    "\n\n\nAn error has occurred.\n"
    "Turn the power off and refer to the\n"
    "Nintendo GameCube Instruction Booklet\n"
    "for further instructions.";

/* fn_800DB564 (was ShowMessage in tww's real dvdFatal.c) - logic ported
 * directly from that reference (VIGetTvFormat/OSGetFontEncode/OSGetLanguage
 * message selection). Real logic/globals/callees all confirmed via m2c +
 * disasm, not a guess, but stays NonMatching: raw_bytes_match shows a real
 * 12-byte stack-slot-scheduling gap (retail materializes bg/fg into TWO
 * extra temporaries at sp+0x10/sp+0x14 before copying them into the actual
 * call-arg slots at sp+0x8/sp+0xc, this compile passes &bg/&fg directly) -
 * not chased further this pass; also depends on several still-unclaimed
 * globals (kDvdFatalMessageJapanese/kDvdFatalMessageEnglish above, the
 * bg/fg color constants) so it couldn't reach Matching status even if
 * the scheduling gap were closed (OSFatal itself is landed now,
 * dolphin/os/OSFatal.c). */
void fn_800DB564(void) {
    GXColor fg = lbl_8029F7A0;
    GXColor bg = lbl_8029F7A4;
    const char* message;

    if (VIGetTvFormat() == 0) {
        if (OSGetFontEncode() == 1) {
            message = kDvdFatalMessageJapanese;
        } else {
            message = kDvdFatalMessageEnglish;
        }
    } else {
        message = lbl_801638B0[OSGetLanguage()];
    }

    OSFatal(&fg, &bg, message, GXCOLOR_AS_U32(fg));
}

/* real backing storage: game/OSInternalStateGap4a.c's own
 * `u8 lbl_8029C358[0x8]` (opaque byte blob there) - extern'd here with the
 * function-pointer type this file's call sites actually need, name-only
 * linkage (same pattern as OdemuExi2's DBGCallback). */
extern void (*lbl_8029C358)(void);

/* SetDVDCallback (was DVDSetAutoFatalMessaging in tww's real dvdFatal.c):
 * TRUE 100% (raw_bytes_match confirmed) - its only external dependency,
 * lbl_8029C358 (FatalFunc), already has real backing storage in
 * game/OSInternalStateGap4a.c. */
BOOL SetDVDCallback(BOOL enable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = lbl_8029C358 != NULL ? TRUE : FALSE;
    lbl_8029C358 = enable ? fn_800DB564 : NULL;
    OSRestoreInterrupts(enabled);
    return prev;
}

/* Maybe__DVDPrintFatalMessage (was __DVDPrintFatalMessage in tww's real
 * dvdFatal.c): TRUE 100% (raw_bytes_match confirmed) - same
 * already-claimed lbl_8029C358 dependency as SetDVDCallback. */
void Maybe__DVDPrintFatalMessage(void) {
    if (lbl_8029C358) {
        lbl_8029C358();
    }
}
