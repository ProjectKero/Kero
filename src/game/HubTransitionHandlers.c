/* Real definition of g_hubTransitionHandlers - the hub/loading-screen
 * "phase" dispatcher table referenced throughout game/HubTransition*.c (see
 * that file's own top-of-file writeup for the full mechanism: each item
 * has a byte holding its current phase index 0-9, and each frame the game
 * calls `g_hubTransitionHandlers[phase](item, ...)` then moves to whatever
 * phase the handler returns). Confirmed address .data:0x80166658. The
 * first 10 words (0x28 bytes) are a CONFIRMED real R_PPC_ADDR32 relocation
 * run - extracted directly from decomp-toolkit's own auto-generated
 * reference object for this span (tools/elfutil.py's read_relocations())
 * - each pointing at a real function (mostly not yet ported to C, still
 * full auto-.text-blob addresses, confirmed real names via
 * config/GKREB2/symbols.txt; each gets its own local
 * `extern void Name(void);` declaration below, matching this project's own
 * established convention for this exact situation - see game/GameStates.c).
 *
 * The remaining 0x1A8 bytes (words 10-115) carry NO relocations at all
 * (confirmed - not a pointer at any of those words) and sit within the
 * SAME symbol per existing extern usage elsewhere (game/HubTransitionUpdate.c,
 * game/LanguageSelectMenuDraw.c both declare `extern u8
 * g_hubTransitionHandlers[0x1D0]`, and game/SoundOptionsMenuDraw.c reaches
 * PAST it into the next symbol via `g_hubTransitionHandlers[0x1D0+0x3CC]`
 * pointer arithmetic - all 3 treat this as one 0x1D0-byte block). Inspected
 * for structure: several words decode as plausible pixel/rect data (e.g.
 * word 1 = 0x0200/0x01E0 as two u16 = 512/480, the GameCube's real 4:3
 * framebuffer resolution; words 44-47 as f32 = 27.0/378.0/307.0/418.0,
 * plausible on-screen rect corners) consistent with this being real UI
 * layout data for the phase handlers above, but no single consistent
 * record stride was found across all 106 words in the time available -
 * left as portable `u32` words (correct bytes for any target endianness)
 * rather than guessing a false struct shape. */

#include <dolphin/types.h>
#include "game/HubTransition.h"
#include "game/MaybeRunHubTransitionLoadSequence.h"
#include "game/HubTransitionHandlers.h"

extern void MaybeHubTransitionForwardToConfirm(void);
extern void UpdateTitleScreenState(void);
extern void UpdateMainMenuState(void);
extern void MaybeUpdateSoundOptionsMenu(void);
extern void MaybeHubTransitionAwaitSaveSlotSelectLoad(void);
extern void MaybeHubTransitionFirstBoot(void);
extern void MaybeHubTransitionEntry(void);
extern void MaybeUpdateLanguageSettingScreen(void);
extern void MaybeHubTransitionIdle(void);

void *g_hubTransitionHandlers[116] = {
    (void*) MaybeRunHubTransitionLoadSequence,        /* HUB_PHASE_LOAD_SEQUENCE */
    (void*) MaybeHubTransitionForwardToConfirm,       /* HUB_PHASE_FORWARD_TO_CONFIRM */
    (void*) UpdateTitleScreenState,                   /* HUB_PHASE_TITLE_SCREEN */
    (void*) UpdateMainMenuState,                      /* HUB_PHASE_MAIN_MENU */
    (void*) MaybeUpdateSoundOptionsMenu,              /* HUB_PHASE_OPTIONS_MENU */
    (void*) MaybeHubTransitionAwaitSaveSlotSelectLoad,/* HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD */
    (void*) MaybeHubTransitionFirstBoot,              /* HUB_PHASE_FIRST_BOOT */
    (void*) MaybeHubTransitionEntry,                  /* HUB_PHASE_ENTRY */
    (void*) MaybeUpdateLanguageSettingScreen,         /* HUB_PHASE_LANGUAGE_SETTING */
    (void*) MaybeHubTransitionIdle,                   /* HUB_PHASE_IDLE */
    (void*) 0x00000000, (void*) 0x020001e0, (void*) 0x00000000, (void*) 0x40003c00, (void*) 0x02000000, (void*) 0x028001e0,
    (void*) 0x00000000, (void*) 0x10003c00, (void*) 0x020301a4, (void*) 0x026301c4, (void*) 0x34000000, (void*) 0x40000400,
    (void*) 0x0016015f, (void*) 0x01360187, (void*) 0x10000000, (void*) 0x34000500, (void*) 0x0016015f, (void*) 0x01360187,
    (void*) 0x10000500, (void*) 0x34000a00, (void*) 0x00230163, (void*) 0x012b0183, (void*) 0x10000a00, (void*) 0x31000e00,
    (void*) 0x00230163, (void*) 0x012b0183, (void*) 0x10000e00, (void*) 0x31001200, (void*) 0x00230183, (void*) 0x012b01a3,
    (void*) 0x10001200, (void*) 0x31001600, (void*) 0x00230183, (void*) 0x012b01a3, (void*) 0x10001600, (void*) 0x31001a00,
    (void*) 0x002301a3, (void*) 0x012b01c3, (void*) 0x10001a00, (void*) 0x31001e00, (void*) 0x002301a3, (void*) 0x012b01c3,
    (void*) 0x10001e00, (void*) 0x31002200, (void*) 0x41d80000, (void*) 0x43bd0000, (void*) 0x43998000, (void*) 0x43d10000,
    (void*) 0x10002200, (void*) 0x33002700, (void*) 0x00c00090, (void*) 0x01c00150, (void*) 0x00000000, (void*) 0x40004000,
    (void*) 0x00c00070, (void*) 0x01c00170, (void*) 0x00000000, (void*) 0x40004000, (void*) 0x00ca002e, (void*) 0x01ba005e,
    (void*) 0x00000000, (void*) 0x1e000c00, (void*) 0x00ca002e, (void*) 0x01ba005e, (void*) 0x1e000c00, (void*) 0x3c001800,
    (void*) 0x00fa00b4, (void*) 0x019a00dc, (void*) 0x00001800, (void*) 0x14002200, (void*) 0x00fa00b4, (void*) 0x019a00dc,
    (void*) 0x00002200, (void*) 0x14002c00, (void*) 0x00f40102, (void*) 0x0194012a, (void*) 0x14002c00, (void*) 0x28003600,
    (void*) 0x00f40102, (void*) 0x0194012a, (void*) 0x14003600, (void*) 0x28004000, (void*) 0xff35ff50, (void*) 0xff75ff78,
    (void*) 0x38003600, (void*) 0x40004000, (void*) 0xff35fef6, (void*) 0xff75ff1e, (void*) 0x30003600, (void*) 0x38004000,
    (void*) 0x00400181, (void*) 0x005801c1, (void*) 0x3c000000, (void*) 0x3f001000, (void*) 0x02280181, (void*) 0x024001c1,
    (void*) 0x3c001000, (void*) 0x3f002000, (void*) 0x00580181, (void*) 0x022901c1, (void*) 0x3f000000, (void*) 0x40001000,
    (void*) 0x000a000a, (void*) 0x004a0032, (void*) 0x3f000000, (void*) 0x40001000,
};
