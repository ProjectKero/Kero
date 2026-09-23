#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include "game/game.h"
#include "game/GameSystem.h"
#include "game/GetLanguage.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"

/* actual object is a 0x4328-byte DVD driver state block; only index[1] is
 * touched here (the active DVD_STATE_* code, dolphin/dvd.h) - not a
 * confirmed real SDK global (no match in pikmin2/tww/ac-decomp), so left
 * local rather than moved to dvd.h. */
extern u32 g_maybeDvdDriverState[];

extern f32 kDiscErrorTextClearDepthScale; /* CONFIRMED = 1.0 via build/orig_main.dol byte read (.sdata2:0x8029ED30) - the same "full/far-plane depth clear" value as kTextClearDepthScale (game/MainLoop.c), just a separate compile-time literal-pool copy used by this reset/disc-error text draw path instead */
extern u32 g_retraceCount;
extern u32 g_frameStartRetraceCount;

/**
 * @note Address: 0x800AE5B4
 * @note Size: 0x12C
 * @note Match: 97.35% (fuzzy)
 *
 * Real logic near-identical to PollForResetOrDiscError's own disc-error-
 * message drawing block (same -1 sentinel reload, same DVD_STATE_* ->
 * msgType mapping, same 5-line draw loop) but a real standalone function
 * called directly from MainLoop/GameBoot's reset-in-progress path, not via
 * the SetDvdStreamStatusCallback hook - confirmed via disasm, not just
 * size/shape similarity. Real name unconfirmed.
 *
 * Was missing the `g_frameStartRetraceCount = g_retraceCount;` line
 * PollForResetOrDiscError's own copy of this block has (a real bug, not
 * a scheduling tie - confirmed via retail's relocation table showing a
 * g_frameStartRetraceCount store right after the g_retraceCount load,
 * absent from this compile entirely); adding it dropped the gap from
 * 119 to 91 raw_bytes_match diffs. The remaining gap is retail never
 * loading a fresh argument into r3 before any of the 5 `bl
 * GetLanguage` calls in the draw loop (confirmed: r3 holds
 * unrelated leftover data at every one of those call sites in retail,
 * yet the return value is used identically) - GetLanguage ignores
 * its own parameter (see game/GetLanguage.c), and retail's original
 * single-TU compilation could prove the argument dead and skip
 * materializing it at each call site; this project's one-function-per-
 * file split makes that specific interprocedural dead-argument
 * elimination unreproducible without merging the two functions into one
 * translation unit, so it's left as a genuine, understood residual. */
void MaybeShowDiscErrorMessage(s32 code) {
    int msgType;
    int i, id, counter;
    char* row;

    switch (code == -1 ? g_maybeDvdDriverState[1] : code) {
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

    g_frameStartRetraceCount = g_retraceCount;

    SetCopyClearParams(CLEAR_PARAM_ENABLE_COPY_CLEAR | CLEAR_PARAM_ENABLE_Z_UPDATE, kDiscErrorTextClearDepthScale, 0);
    MaybeResetTextWindows();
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
}
