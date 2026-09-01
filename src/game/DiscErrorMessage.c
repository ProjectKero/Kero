#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/UIMessageUpdate.h"

/* actual object is a 0x4328-byte DVD driver state block; only index[1] is
 * touched here (the active DVD_STATE_* code, dolphin/dvd.h) - not a
 * confirmed real SDK global (no match in pikmin2/tww/ac-decomp), so left
 * local rather than moved to dvd.h. */
extern u32 g_maybeRegionModeState[];

extern s32 fn_8002391C(s32); /* ignores its argument entirely - always returns the fixed byte at lbl_8029C060+5 */

extern f32 lbl_8029ED30;

/* Real logic near-identical to PollForResetOrDiscError's own disc-error-
 * message drawing block (same -1 sentinel reload, same DVD_STATE_* ->
 * msgType mapping, same 5-line draw loop) but a real standalone function
 * called directly from MainLoop/GameBoot's reset-in-progress path, not via
 * the SetGameTickCallback hook - confirmed via disasm, not just size/shape
 * similarity. Real name unconfirmed. */
void MaybeShowDiscErrorMessage(s32 code) {
    int msgType;
    int i, id, counter;
    char* row;

    switch (code == -1 ? g_maybeRegionModeState[1] : code) {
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
        return;
    }

    MaybeSetMessageBoxTarget(3, lbl_8029ED30, 0);
    MaybeResetMessageBoxWindows();
    MaybeSetMessageBoxRenderState();
    MaybeSetMessageBuffer(0);

    row = (char*) g_sysMessageStringTable + msgType * 0x14;

    id = 0xd2;
    counter = 0;
    for (i = 0; i < 5; i++) {
        int language = fn_8002391C(counter);
        char* line = *(char**) (row + language * 0x64 + counter);
        if (line) {
            DrawMessageLine(0xb0, id, 0x12, (s8*) line, -1);
        }
        id += 0x18;
        counter += 4;
    }

    MaybeRestoreRenderState();
    MaybeUpdateMessageBoxDisplay();
    MaybeSwapFrameBuffer();
}
