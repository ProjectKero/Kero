#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/GameHeap.h"
#include "game/UIMessageUpdate.h"

extern u32 g_retraceCount;
extern u32 g_frameStartRetraceCount;
extern BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern BOOL g_resetHandled;

/* real names/purposes unconfirmed - see this file's own investigation */
extern void fn_80005724(void* saveBlob);
extern void fn_80023504(void* a, void* b);
extern void fn_800237E8(void* a);
extern void fn_800238CC(u8 messageId);
extern void fn_80023928(void); /* real body takes no args, see game/MainLoop.c's own copy of this comment */
extern s32 fn_800243EC(void* a, f32 elapsedSeconds);
extern void fn_80024BA0(void);
extern void fn_80024C5C(void);
extern void fn_800AE764(s32 a);
extern void fn_800AF078(s32 a);
extern void fn_800B9B84(void);
extern void fn_800BB788(s32 a);
extern void fn_800BCA38(s32 a);
extern void fn_800CBB88(void);
extern void fn_800CC690(s32 a, s32 b);
extern void Thunk_800CCF74(void);
extern void fn_8012ED64(s32 a, s32 b, s32 c, s32 d);
extern void* fn_8012EE58(s32 port);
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
 * progress compare via fn_8014003C/lbl_80262520 for stages 2 and 10, an
 * unconfirmed fn_800243EC condition for stage 3). Stage semantics beyond
 * their call shape aren't confirmed (loading screen? asset upload? save
 * data check?) - real names left as fn_/lbl_ placeholders throughout. */
void MaybeRunBootSequence(void) {
    void* saveBlob;
    void* scratch;
    u8 sp18[0xC]; /* real size/layout unconfirmed - out-param scratch for fn_800237E8/fn_80023504 */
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

    MaybeResetMessageBuffers();
    MaybeFlushMessageRingSegment1();
    MaybeFlushMessageRingSegment2();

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
            MaybeSetMessageBoxTarget(3, 0, lbl_8029C8AC);
        }

        fn_8012EE58(0);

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
                MaybeSetDvdReadMode(1);
                tableOffset++;
                break;
            case 3:
                if (fn_800243EC((u8*) scratch + 0xC, elapsedSeconds) != 0) {
                    fn_800238CC(*((u8*) &languageCode + ((u8*) scratch)[0xD]));
                    fn_800B9B84();
                    fn_800BB788(4);
                    fn_800BCA38(8);
                    tableOffset++;
                }
                break;
            case 4:
                fn_800CC690(0, 0x14);
                tableOffset++;
                break;
            case 5:
                fn_800CC690(1, 0);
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
                    MaybeSetAsyncDvdRead();
                }
                break;
            }
        }

        if (lbl_8029C068 == 0) {
            MaybeResetMessageBoxWindows();
            MaybeSetMessageBoxRenderState();
            if (tableOffset == 0) {
                fn_800237E8(spC);
            } else {
                fn_80023504(sp18, (u8*) scratch + 0xC);
            }
            if (lbl_80262520[0] != 0) {
                fn_8013FD1C();
            }
            MaybeRestoreRenderState();
            MaybeUpdateMessageBoxDisplay();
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
