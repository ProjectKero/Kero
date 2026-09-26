#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include "game/game.h"
#include "game/GameInit.h"
#include "game/GameSystem.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "main.h"
#include "game/OSInternalStateGap1a.h"

void main(void)
{
    ClearStartupFlag(0);
    GameInit();
    DVDSetAutoFatalMessaging(1);
    SetDvdStreamStatusCallback(PollForResetOrDiscError);
    MainLoop();
    OSPanic("main.c", 46, "End of KeroKeroKingDX");
}

BOOL g_resetInProgress;
BOOL g_resetButtonPressed;
static u32 unk_8029C054;
BOOL g_resetHandled;
static u32 unk_8029C05C;

/* actual object is a 0x4328-byte DVD driver state block; only index[1] is
 * touched here (the active DVD_STATE_* code, dolphin/dvd.h) - not a
 * confirmed real SDK global (no match in pikmin2/tww/ac-decomp), so left
 * local rather than moved to dvd.h. */
extern u32 g_maybeDvdDriverState[];

extern u32 g_retraceCount;
extern f32 kDiscErrorTextClearDepthScale; /* CONFIRMED = 1.0 via build/orig_main.dol byte read (.sdata2:0x8029ED30) - see game/DiscErrorMessage.c's own comment */

void PollForResetOrDiscError(s32 dvdState)
{
    int msgType;
    int i, id, counter;
    char* row;

    if (g_resetButtonPressed) {
        if (!OSGetResetButtonState()) {
            g_resetInProgress = 1;
            if (!g_resetHandled) {
                MaybeStopControllerMotors(1);
                MaybeFlushControllerFlags();
                VIWaitForRetrace();
                OSResetSystem(0, 0, 0);
            }
        }
    } else {
        if (OSGetResetButtonState()) {
            g_resetButtonPressed = 1;
        }
    }

    if (dvdState == 1) {
        return;
    }

    switch (dvdState == -1 ? g_maybeDvdDriverState[1] : dvdState) {
    case DVD_STATE_COVER_OPEN:
        msgType = 0;
        break;
    case DVD_STATE_NO_DISK:
        msgType = 1;
        break;
    case DVD_STATE_WRONG_DISK:
        msgType = 2;
        break;
    case DVD_STATE_RETRY:
        msgType = 3;
        break;
    default:
        goto skip_update;
    }

    g_frameStartRetraceCount = g_retraceCount;

    SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, kDiscErrorTextClearDepthScale, 0);
    ResetRenderState();
    SetTextRenderState();
    SetFontAtlas(0);

    row = (char*) &g_sysMessageStringTable + msgType * 0x14;

    id = 0xd2;
    counter = 0;
    for (i = 0; i < 5; i++) {
        int language = GetLanguage(counter);
        char* line = *(char**) (row + language * 0x64 + counter);
        if (line) {
            DrawTextLine(0xb0, id, 0x12, (s8*) line, -1);
        }
        id += 0x18;
        counter += 4;
    }

    RestoreRenderState();
    FinishFrameCopy();
    SwapFrameBuffer();

skip_update:
    g_retraceCount = VIGetRetraceCount();
}
