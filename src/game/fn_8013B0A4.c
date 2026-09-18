#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>
#include "game/fn_8013B0A4.h"
#include "game/GameHeap.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];
extern const f32 lbl_8029FED4;
extern const f32 lbl_8029FEE8;
extern const f32 lbl_8029FEEC;

/**
 * @note Address: 0x8013B0A4
 * @note Size: 0x1A8
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap - the 2nd
 * `TrackedObj` setup function (game/TrackedObj.h; see
 * game/fn_800AD458.c's own `fn_8013B0A4(actorManager->trackedObj, 6, 8,
 * ...)` call). Confirmed via m2c (ppc-mwcc-c, clean output, no
 * M2C_ERROR spots) - genuinely near-identical reset+init logic to
 * game/fn_8013B24C.c's own constructor body (same field writes, same
 * default constants, same dead buffer-free-then-memset-again shape,
 * same dead texCacheSlots scan loop), just operating on an
 * ALREADY-ALLOCATED `a` instead of allocating a fresh one - no
 * GameHeapAlloc call here. Retail keeps this as 2 separate real
 * functions with duplicated bodies rather than one shared helper (no
 * `bl` between them either direction), reproduced faithfully rather
 * than refactored into a shared call.
 *
 * Same as game/fn_8013AFD4.c's own destructor: the scan loop's own
 * walking pointer starts at `a` itself and applies `texCacheSlots`'s
 * own offset at each load via `offsetof` (include/stddef.h) rather
 * than via `a->texCacheSlots` field syntax - matches retail's real
 * compiled shape while still naming the real field/type. Needed
 * declaring `i` before `base`/`p` (matching game/fn_8013AFD4.c's own
 * declaration order) to close a real register tie-break beyond the
 * offset-fold issue itself.
 */
void fn_8013B0A4(TrackedObj *a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    s32 i;
    void *base;
    u8 *p;

    if (a->buffer0 != NULL) {
        GameHeapFree(a->buffer0);
        a->buffer0 = NULL;
    }
    if (a->buffer1 != NULL) {
        GameHeapFree(a->buffer1);
        a->buffer1 = NULL;
    }

    memset(a, 0, 0xC0);

    a->unk00 = lbl_8029FEE8;
    a->unk04 = lbl_8029FEEC;

    if (a->buffer0 != NULL) {
        GameHeapFree(a->buffer0);
        a->buffer0 = NULL;
    }
    if (a->buffer1 != NULL) {
        GameHeapFree(a->buffer1);
        a->buffer1 = NULL;
    }

    a->texCacheSlots[0] = -1;
    a->texCacheSlots[1] = -1;
    a->texCacheSlots[2] = -1;
    a->texCacheSlots[3] = -1;
    a->texCacheSlots[4] = -1;

    base = ((RenderState *) lbl_8029A810)->messageTexCacheBase;
    p = (u8 *) a;
    for (i = 0; i < 5; i++, p += 4) {
        s32 slot = *(s32 *) (p + offsetof(TrackedObj, texCacheSlots));
        if (slot >= 0) {
            s32 *entry = (s32 *) GetMessageTexCacheSlot(base, slot);
            *entry = -1;
        }
    }

    a->posX = lbl_8029FED4;
    a->posY = lbl_8029FED4;
    a->posZ = lbl_8029FED4;
    a->unk68 = -1;
    a->unk50 = 0;
    a->unk27 = 0;

    a->paramC = d;
    a->paramG = h;
    a->paramD = e;
    a->paramE = f;
    a->paramF = g;
    a->paramA = (u16) b;
    a->paramB = (u16) c;
}
