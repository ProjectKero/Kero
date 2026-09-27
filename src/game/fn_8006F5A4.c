#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8006F550.h"
#include "game/WidgetRecord.h"
#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/ResultsScreenContext.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"

/* The results-screen context blob (game/ConfigureSoundSource.h) - this
 * function reads the WidgetRecord* stored at its own +0xc field. */

/* Still fully unclaimed - real signature inferred from this file's own
 * call site (2 args, 2nd forwarded unchanged from this function's own
 * 3rd param). */
extern void fn_800BA818(WidgetRecord *record, s32 c);

/**
 * @note Address: 0x8006F550
 * @note Size: 0x54
 * @note Match: 86.43% (fuzzy)
 *
 * If the WidgetRecord* stored at g_resultsScreenContext+0xc exists, stores `a`
 * at its own +0x12 byte, `b` at its own +0x13 byte, clears bit 0x200
 * of its own +0x20 flags word (a newly-confirmed bit beyond this
 * struct's own already-documented 0x20/0x1000/0x2000/0x3000/0x4000
 * set), then calls fn_800BA818(record, c). Was previously unclaimed,
 * address-contiguous right before this file's own fn_8006F5A4;
 * confirmed 1 real caller (game/ActorEventHandlerCluster_80026A30.c's
 * OpForwardActorInitValueWithResolvedOffset). Real field/parameter
 * purposes unconfirmed beyond the struct offsets.
 */
void fn_8006F550(s32 a, s32 b, s32 c) {
    WidgetRecord *record = g_resultsScreenContext->widget;

    if (record != NULL) {
        *((u8 *) record + 0x12) = (u8) a;
        *((u8 *) record + 0x13) = (u8) b;
        record->flags &= ~0x200;
        fn_800BA818(record, c);
    }
}

/**
 * @note Address: 0x8006F5A4
 * @note Size: 0xAC
 * @note Match: 100.00% (fuzzy)
 *
 * For mode 3 only: sets bit 0x800 of the record's +0x20 flags and draws
 * the results screen's quad 5 with the first cached text texture.
 *
 * Phase 2 has an explicit empty case: retail's compare tree
 * (`beq case; bge end; b end`) has the leftover `bge` of a lower case
 * label whose body was empty. Which phase it was is inferred, not seen.
 */
s32 fn_8006F5A4(void *arg0, s32 arg1) {
    switch (arg1) {
    case 2:
        break;
    case 3:
        M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) | 0x800);
        BindTextTexture(g_resultsScreenContext->texCache[0].boundIndex);
        SetRenderOption(0x18, 1);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeFlushChannelState();
        DrawQuad(&lbl_8016C4D8[5], 1);
        break;
    }
    return 0;
}
