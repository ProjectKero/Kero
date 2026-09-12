#include <dolphin/types.h>
#include <dolphin/dvd/dvdlow.h>

extern DVDCommand CommandList[3];
extern vu32 NextCommandNumber;

/**
 * @note Address: 0x800D7348
 * @note Size: 0x84
 *
 * Real Dolphin SDK function `ProcessNextCommand` (dolphin/dvd/dvdlow.c).
 * Ported directly from pikmin2's identically-built src/Dolphin/dvd/dvdlow.c
 * (static there, always inlined into its own sole caller
 * __DVDInterruptHandler - already landed hand-inlined in
 * dolphin/dvd/dvdlow_6.c per that file's own comment - but genuinely
 * compiled as its own standalone function here in Kero's real binary).
 *
 * Retail's real disasm has no explicit "return TRUE"/"return FALSE"
 * setup anywhere (unlike pikmin2's own `BOOL`-returning source) - the
 * TRUE paths just fall through after the `bl` (the callee's own return
 * value serves as this function's, the same "leftover live register at
 * return" idiom this project confirms elsewhere), and the FALSE
 * fallthrough leaves r3 untouched. Declared `void` to match this
 * exactly; no confirmed caller checks a return value here.
 *
 * NonMatching, 20/33 real word diffs (132 vs our 128 bytes) - real
 * logic/control-flow/offsets 100% confirmed via disasm cross-check.
 * Retail computes `&CommandList[n]` TWICE (once via indexed addressing
 * just for the `.cmd` check, a 2nd time via a fresh `add` for the
 * field reads inside each branch), while this compiles to one shared
 * computation reused for both - the same MWCC -O4 CSE behavior this
 * project has now confirmed repeatedly collapses multiple textually-
 * separate array-index expressions back into one shared address
 * regardless of C-level phrasing (tried both a single combined index
 * expression and a freshly-declared local pointer inside each branch -
 * byte-identical output either way). Not chased further.
 */
void ProcessNextCommand(void) {
    s32 n = NextCommandNumber;

    if (CommandList[n].cmd == 1) {
        NextCommandNumber++;
        fn_800D743C(CommandList[n].addr, CommandList[n].length, CommandList[n].offset, CommandList[n].callback);
    } else if (CommandList[n].cmd == 2) {
        NextCommandNumber++;
        DVDLowSeek(CommandList[n].offset, CommandList[n].callback);
    }
}
