#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/GameHeap.h"
#include "game/UIMessageUpdate.h"
#include "game/LanguageMenu.h"
#include "game/GameSystem.h"

extern u32 g_retraceCount;
extern u32 g_frameStartRetraceCount;
extern BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern BOOL g_resetHandled;

/* real names/purposes unconfirmed - see this file's own investigation */
extern void fn_80005724(void* saveBlob);
extern void MaybeDrawLanguageSelectMenu(void *renderCtx, LanguageMenuState *menuState);
extern void MaybeDrawBootSplashBackground(void *renderCtx);
extern void fn_800238CC(u8 messageId);
extern void fn_80023928(void); /* real body takes no args, see game/MainLoop.c's own copy of this comment */
/* Real interactive language-select menu (found via user recollection that
 * one exists right after the boot splash, before the main menu) - a 2-way
 * D-pad toggle between exactly 2 packed byte codes in g_languageSelectCodes
 * (.sdata2:0x8029CBC8), with a confirm button and a smooth highlight-scale
 * animation between the 2 choices (shared animation-target constants
 * g_menuCursorScaleMax/g_menuCursorScaleMin - the same ones UpdateMainMenuState's own
 * highlight animation uses). Confirmed via full m2c decompile: on first
 * call (state 0) seeds the cursor from g_languageSelectCodes[g_gameSettings.language]
 * (the same byte MaybeHubTransitionFirstBoot, game/HubTransition.c, also
 * touches - the two subsystems coordinate through it) and advances to
 * state 1 (the interactive toggle loop); returns 0 while running, 1 once
 * confirmed (state 2). Runs once here in the boot sequence's own case 3,
 * and again later via g_hubTransitionHandlers' phase 8
 * (MaybeUpdateLanguageSettingScreen) - confirmed via its own disasm to
 * embed ANOTHER UpdateLanguageSelectMenu instance, and on confirm map the
 * 0/1 cursor through g_optionsLanguageCodes (a separate 2-byte table from
 * g_languageSelectCodes) into the real active-language byte
 * (g_gameSettings.language, falls back to 1 if the mapped value isn't 1 or 2),
 * applying it via the already-confirmed MaybeSetLanguageStringTables, then
 * showing a brief "applying" transition before returning to phase 7. So
 * the same interactive widget IS genuinely reused somewhere beyond the
 * one-time boot prompt - but NOT confirmed to be the real Options menu:
 * the user checked the actual retail Options screen (Sound/BGM/SE/
 * Vibration/Controller Type) and found no path back to a language picker
 * from it. This phase's real trigger is still unconfirmed - could be
 * region-specific, debug-only, or reached through some other screen not
 * yet found. Named descriptively based on confirmed BEHAVIOR only, not a
 * confirmed reachability claim. See game/LanguageMenu.h for
 * UpdateLanguageSelectMenu's real declaration. */
extern void fn_80024BA0(void);
extern void fn_80024C5C(void);
extern void fn_800AE764(s32 a);
extern void fn_800AF078(s32 a);
extern void fn_800B9B84(void);
extern void fn_800BB788(s32 a);
extern void fn_800BCA38(s32 a);
extern void fn_800CBB88(void);
extern s32 MaybePlayAmbientTrack(s32 channel, s32 trackIndex);
extern void Thunk_800CCF74(void);
extern void fn_8012ED64(s32 a, s32 b, s32 c, s32 d);
extern s32 fn_8013FCA0(void);
extern void fn_8013FD1C(void);
extern void fn_8014003C(void* elapsedAccum, f32 elapsedSeconds);

/* Real per-loading-stage progress tracker, size unconfirmed - only offsets
 * 0/4/8 (both f32) touched here. Field 0 (u8, via fn_8013FD1C's caller
 * check) may not actually belong to the same struct as 4/8; unconfirmed. */
extern u8 lbl_80262520[0xC];

extern s32 lbl_8029C068;
extern u16 lbl_8029C8A0;
extern f32 lbl_8029C8A4;
extern f32 lbl_8029C8A8;
extern f32 lbl_8029C8AC;
extern f32 lbl_8029C8B0;
extern f32 lbl_8029C8B4;

/* Real game boot/loading state machine, called once from MainLoop before its
 * own real per-frame loop starts. Allocates the game heap (8MB) and a second
 * ~3MB scratch blob, then runs an 11-stage switch (0-10) once per real
 * frame, advancing to the next stage only when each stage's own real
 * completion condition is met (a timer for stage 0, an elapsed-vs-target
 * progress compare via fn_8014003C/lbl_80262520 for stages 2 and 10, the
 * real interactive language-select menu - see UpdateLanguageSelectMenu's
 * own comment - for stage 3, which only runs on the very first boot: this
 * is the ONE-TIME, non-state-machine "language menu right after the boot
 * splash" the user remembers, confirmed by disasm; it is NOT anywhere in
 * the reusable g_gameStates machine, which is why earlier searches through
 * that table (see game/LogoState.c / game/HubTransition.c's own comments)
 * never found it). Stage semantics beyond stage 3 aren't confirmed (asset
 * upload? save data check?) - real names left as fn_/lbl_ placeholders
 * throughout.
 *
 * UPDATED: was missing -use_lmw_stmw on (fixed - now cflags_base default
 * project-wide, closes a whole-function register-cascade this caused).
 * Also found and fixed a real bug: FlushTextRingSegment1(sp18)/
 * FlushTextRingSegment2(spC) were called with zero args, but retail's
 * disasm shows both real (empty, see game/Message.c) bodies still get
 * sp18/spC passed as dead arguments at this call site - confirmed by
 * disassembling retail's exact call sequence, which now matches ours
 * byte-for-byte from the ResetTextBuffers/FlushTextRingSegment1/
 * FlushTextRingSegment2/GameHeapAlloc(0x800000)/GameHeapAlloc(0x2E39A0)
 * calls onward. Remaining gap (1092 vs retail's 1084 bytes, 206 raw
 * diffs): a separate, pre-existing 3-way register-allocation tie in the
 * earlier global-reset setup block (g_resetInProgress/g_resetButtonPressed/
 * g_retraceCount/g_frameStartRetraceCount/g_resetHandled all zeroed via
 * one shared register, tableOffset/elapsedAccum/languageCode/done cached
 * for the rest of the function) - same class as game/
 * ReleaseAllPoolNodesInArray.c's r29/r30/r31 tie, not yet chased here. */
void MaybeRunBootSequence(void) {
    /* FlushTextRingSegment1/2's real bodies take no args (see
     * game/Message.c) - this call site's retail bytes still pass sp18/spC
     * as dead arguments, reproduced here to match exactly (same class as
     * MaybeReleasePoolNode's mismatched-declaration callers elsewhere in
     * this project). Declared function-local to shadow game/Message.h's
     * real void(void) declaration without conflicting with it. */
    extern void FlushTextRingSegment1(void *unused);
    extern void FlushTextRingSegment2(void *unused);
    void* saveBlob;
    void* scratch;
    PadSlot* pad;
    u8 sp18[0xC]; /* real size/layout unconfirmed - out-param scratch for MaybeDrawBootSplashBackground/MaybeDrawLanguageSelectMenu, both of which read a texture ID from its own +8 field */
    u8 spC[0xC];
    u16 languageCode;
    s32 tableOffset;
    BOOL done;
    f32 elapsedAccum;
    f32 targetSeconds;
    f32 elapsedSeconds;

    g_resetInProgress = 0;
    tableOffset = 0;
    elapsedAccum = lbl_8029C8A4;
    done = FALSE;
    g_resetButtonPressed = 0;
    languageCode = lbl_8029C8A0;
    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    g_resetHandled = 0;

    ResetTextBuffers();
    FlushTextRingSegment1(sp18);
    FlushTextRingSegment2(spC);

    saveBlob = GameHeapAlloc(0x800000);
    scratch = GameHeapAlloc(0x2E39A0);
    GameHeapFree(saveBlob);
    memset(scratch, 0, 0x2E39A0);
    fn_8012ED64(1, 0xF, 0x14, 0xF);
    ((u8*) scratch)[0xD] = 0xFF;
    targetSeconds = lbl_8029C8A8;

    while (!done) {
        elapsedSeconds = (f32) (g_retraceCount - g_frameStartRetraceCount) / targetSeconds;
        g_frameStartRetraceCount = g_retraceCount;

        if (g_resetButtonPressed) {
            if (!OSGetResetButtonState()) {
                g_resetInProgress = 1;
                if (!g_resetHandled) {
                    VISetBlack(TRUE);
                    VIFlush();
                    VIWaitForRetrace();
                    OSResetSystem(0, 0, 0);
                }
            }
        } else if (OSGetResetButtonState()) {
            g_resetButtonPressed = 1;
        }

        if (lbl_8029C068 == 0) {
            MaybeSetTextTarget(3, 0, lbl_8029C8AC);
        }

        pad = UpdatePadSystem(0);

        if (tableOffset <= 0xA) {
            switch (tableOffset) {
            case 0:
                elapsedAccum += elapsedSeconds;
                if (elapsedAccum <= lbl_8029C8B0) {
                    break;
                }
                tableOffset++;
                /* fallthrough */
            case 1:
                fn_80024C5C();
                tableOffset++;
                break;
            case 2:
                fn_80005724(scratch);
                fn_8014003C(lbl_80262520, elapsedSeconds / lbl_8029C8B4);
                if (*(f32*) (lbl_80262520 + 4) < *(f32*) (lbl_80262520 + 8)) {
                    break;
                }
                if (((u8*) scratch)[2] != 0) {
                    fn_800AF078(0);
                    ((u8*) scratch)[2] = 0;
                }
                if (((u8*) scratch)[0] != 0) {
                    fn_800AE764(0);
                    ((u8*) scratch)[0] = 0;
                }
                if (((u8*) scratch)[3] == 0) {
                    fn_80023928();
                } else {
                    fn_800238CC(*(u8*) (0x2E31F0 + (u32) scratch));
                }
                SetDvdReadMode(1);
                tableOffset++;
                break;
            case 3:
                /* real language-select menu (see this file's own extern
                 * comment) - runs until the player confirms a choice */
                if (UpdateLanguageSelectMenu(pad, (LanguageMenuState*) ((u8*) scratch + 0xC), elapsedSeconds) != 0) {
                    fn_800238CC(*((u8*) &languageCode + ((u8*) scratch)[0xD]));
                    fn_800B9B84();
                    fn_800BB788(4);
                    fn_800BCA38(8);
                    tableOffset++;
                }
                break;
            case 4:
                MaybePlayAmbientTrack(0, 0x14);
                tableOffset++;
                break;
            case 5:
                MaybePlayAmbientTrack(1, 0);
                tableOffset++;
                break;
            case 6:
                fn_800CBB88();
                tableOffset++;
                break;
            case 7:
                Thunk_800CCF74();
                tableOffset++;
                break;
            case 8:
                lbl_8029C068 = fn_8013FCA0();
                tableOffset++;
                break;
            case 9:
                fn_80024BA0();
                tableOffset++;
                break;
            case 10:
                fn_8014003C(lbl_80262520, elapsedSeconds);
                if (*(f32*) (lbl_80262520 + 4) >= *(f32*) (lbl_80262520 + 8)) {
                    done = TRUE;
                    SetAsyncDvdRead();
                }
                break;
            }
        }

        if (lbl_8029C068 == 0) {
            MaybeResetTextWindows();
            MaybeSetTextRenderState();
            if (tableOffset == 0) {
                MaybeDrawBootSplashBackground(spC);
            } else {
                MaybeDrawLanguageSelectMenu(sp18, (LanguageMenuState*) ((u8*) scratch + 0xC));
            }
            if (lbl_80262520[0] != 0) {
                fn_8013FD1C();
            }
            MaybeRestoreRenderState();
            MaybeUpdateTextDisplay();
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            MaybeSwapFrameBuffer();
            g_retraceCount = VIGetRetraceCount();
        } else {
            MaybeShowDiscErrorMessage(-1);
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            g_retraceCount = VIGetRetraceCount();
        }
    }

    GameHeapFree(scratch);
}
