#include <dolphin/types.h>
#include "game/fn_800530D8.h"
#include "game/fn_80053310.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/CosPoly.h"
#include "game/fn_800851B8.h"
#include "game/fn_80134D70.h"
#include "game/JitteredWaves.h"
#include "game/InvokeMarkerCallbackA.h"

extern const f32 lbl_8029D994;  /* 0.0f */
extern const f32 lbl_8029D998;  /* 2.0f */
extern const f32 lbl_8029D9A4;  /* 0.8f */
extern const f32 lbl_8029D9A8;  /* 0.2f */
extern const f32 lbl_8029D9AC;  /* 1.0f */
extern const u16 lbl_8029BD60;  /* 0xFFFF sentinel */

/* Still-undecompiled - real signature inferred from this call site
 * only: reads r3 (the record itself), r4 (a table-entry pointer from
 * g_scene's own +0x4c array indexed by b->0x14*8), f1 (a plain
 * float); return value unused. */
extern void fn_800851E0(void *record, void *tableEntry, f32 value);

/**
 * @note Address: 0x800530D8
 * @note Size: 0x238
 * @note Match: 68.71% (fuzzy)
 *
 * The per-frame companion to game/fn_80052F14.c's own init: drives the
 * "attached projectile" record (`b`'s own extraData, `sub`) through
 * its own `+0x56` phase state (0-4) and applies a small per-axis
 * jittered wobble to the attached actor (`sub->0x1c`) afterward.
 *
 * State 0: no-op (record not yet armed).
 * State 1: accumulates `sub->0x20` by `delta`; once either of
 * `sub->0x2c`'s own near/far flag bits (set by fn_80052F14) is set,
 * resets `sub->0x20` to 0 and advances to state 2.
 * State 2: accumulates `sub->0x20` by `delta`, computes a
 * `CosPoly(sub->0x20 / 0.8)`-based value forwarded to the still-
 * unclaimed `fn_800851E0` (a per-table-entry setter) and to
 * `fn_800851B8` (blended into the attached actor's own `+0x3c`/
 * `sub->0x4c`); once `sub->0x20 >= 0.8`, caches `sub->0x34` into
 * `sub->0x30` and advances to state 3, dispatching event 3.
 * State 3: delegates entirely to `fn_80053310(a, b, sub)`.
 * State 4: resets `sub->0x20` to 0, `b->0x14` to the 0xFFFF sentinel,
 * and the state back to 0.
 *
 * Tail (only if `sub->0x1c`'s attached actor is non-NULL): offsets
 * the attached actor's own position by `b->0x48/+0x4c/+0x50` plus a
 * `SampleJitteredSquareWave(a->0x0, ...)` per axis - the same jitter
 * idiom as game/JitteredWaves.c.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed Actor/Scene fields are
 * unconfirmed - kept as raw offsets, same bar as game/fn_80052F14.c/
 * game/fn_8004DB6C.c's own sibling first cuts. NonMatching, honest
 * first cut: control flow/callees/constants confirmed against
 * disasm, exact register/branch shape not chased given the
 * function's size.
 */
void fn_800530D8(void *a, Actor *b) {
    u8 *sub = (u8 *) b->extraData;
    Actor *attached = *(Actor **) (sub + 0x1c);
    f32 delta = *(f32 *) ((u8 *) a + 0x4);
    u16 phase = *(u16 *) (sub + 0x56);

    switch (phase) {
    case 1:
        *(f32 *) (sub + 0x20) += delta;
        if (*(u16 *) (sub + 0x2c) & 3) {
            *(f32 *) (sub + 0x20) = lbl_8029D994;
            *(u16 *) (sub + 0x56) = 2;
        }
        break;
    case 2: {
        f32 t = (*(f32 *) (sub + 0x20) += delta);
        f32 cosVal = CosPoly(t / lbl_8029D998);
        s32 tableIdx = *(s16 *) ((u8 *) b + 0x14);
        void *tableEntry = *(void **) ((u8 *) *(void **) ((u8 *) g_scene + 0x4c) + tableIdx * 8 + 8);
        f32 blended;

        fn_800851E0(sub, tableEntry, cosVal);
        blended = fn_800851B8(b, *(s16 *) (sub + 0x54));
        blended = *(f32 *) (b + 0x6c) * blended + *(f32 *) (b + 0x3c);
        attached->posY = blended;
        *(f32 *) (sub + 0x4c) = blended;

        if (t >= lbl_8029D9A4) {
            *(f32 *) (sub + 0x30) = *(f32 *) (sub + 0x34);
            *(u16 *) (sub + 0x56) = 3;
            if (b->flags & 0x800000) {
                fn_80134D70((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 3);
            }
        }
        break;
    }
    case 3:
        fn_80053310(a, b, sub);
        break;
    case 4:
        *(f32 *) (sub + 0x20) = lbl_8029D994;
        *(u16 *) ((u8 *) b + 0x14) = lbl_8029BD60;
        *(u16 *) (sub + 0x56) = 0;
        break;
    }

    if (attached != NULL) {
        f32 p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, lbl_8029D9AC);
        attached->posX = *(f32 *) (sub + 0x48) + lbl_8029D9A8 * p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, lbl_8029D9AC);
        attached->posY = *(f32 *) (sub + 0x4c) + lbl_8029D9A8 * p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, lbl_8029D9AC);
        attached->posZ = *(f32 *) (sub + 0x50) + lbl_8029D9A8 * p;
    }
}
