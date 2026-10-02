#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/TickAttachedProjectile.h"
#include "game/fn_80053310.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/CosPoly.h"
#include "game/GetShapeVertexHeight.h"
#include "game/StartActorEvent.h"
#include "game/JitteredWaves.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_800851E0.h"
#include "game/RingShapeIndices.h"

extern const f32 lbl_8029D9A4;  /* 0.8f */
extern const f32 lbl_8029D9A8;  /* 0.2f */
extern const f32 lbl_8029D9AC;  /* 1.0f */

/**
 * @note Address: 0x800530D8
 * @note Size: 0x238
 * @note Match: 100.00% (fuzzy)
 *
 * The per-frame companion to game/HitActorCode13.c's own init: drives the
 * "attached projectile" record (`b`'s own extraData, `sub`) through
 * its own `+0x56` phase state (0-4) and applies a small per-axis
 * jittered wobble to the attached actor (`sub->0x1c`) afterward.
 *
 * State 0: no-op (record not yet armed).
 * State 1: accumulates `sub->0x20` by `delta`; once either of
 * `sub->0x2c`'s own near/far flag bits (set by HitActorCode13) is set,
 * resets `sub->0x20` to 0 and advances to state 2 (retail tests the two
 * bits as two separate branches with the same body).
 * State 2: accumulates `sub->0x20` by `delta`, computes a
 * `CosPoly(sub->0x20 / 0.8)`-based value forwarded to the still-
 * unclaimed `fn_800851E0` (a per-table-entry setter) and to
 * `GetShapeVertexHeight` (blended into the attached actor's own `+0x3c`/
 * `sub->0x4c`, with the actor's Y scale as the weight); once `sub->0x20 >= 0.8`, restarts the timer, caches `sub->0x34` into
 * `sub->0x30` and advances to state 3, dispatching event 3.
 * State 3: delegates entirely to `fn_80053310(a, b, sub)`.
 * State 4: resets `sub->0x20` to 0, `b->0x14` (the shape index) to the
 * cached ring shape index lbl_8029BD60, and the state back to 0.
 *
 * Tail (only if `sub->0x1c`'s attached actor is non-NULL and bit 2 of
 * `sub->0x2c` is set): offsets
 * the attached actor's own position by `b->0x48/+0x4c/+0x50` plus a
 * `SampleJitteredSquareWave(a->0x0, ...)` per axis - the same jitter
 * idiom as game/JitteredWaves.c.
 */
void TickAttachedProjectile(void *a, Actor *b) {
    Actor *attached;
    u8 *sub = (u8 *) b->extraData;
    u16 phase = *(u16 *) (sub + 0x56);

    attached = *(Actor **) (sub + 0x1c);

    switch (phase) {
    case 0:
        break;
    case 1:
        *(f32 *) (sub + 0x20) += *(f32 *) ((u8 *) a + 0x4);
        if (*(u16 *) (sub + 0x2c) & 2) {
            *(f32 *) (sub + 0x20) = lbl_8029D994;
            *(u16 *) (sub + 0x56) = 2;
        } else if (*(u16 *) (sub + 0x2c) & 1) {
            *(f32 *) (sub + 0x20) = lbl_8029D994;
            *(u16 *) (sub + 0x56) = 2;
        }
        break;
    case 2: {
        f32 cosVal;
        void *tableEntry;
        f32 blended;

        *(f32 *) (sub + 0x20) += *(f32 *) ((u8 *) a + 0x4);
        cosVal = CosPoly(*(f32 *) (sub + 0x20) / lbl_8029D9A4);
        tableEntry = g_scene->shapeTable->entries[b->param2].shape;

        fn_800851E0(sub, tableEntry, *(u16 *) (sub + 0x54), *(f32 *) (sub + 0x34) * cosVal);
        blended = GetShapeVertexHeight(b, *(u16 *) (sub + 0x54));
        blended = b->scale.y * blended + b->pos.y;
        attached->pos.y = blended;
        *(f32 *) (sub + 0x4c) = attached->pos.y;

        if (*(f32 *) (sub + 0x20) >= lbl_8029D9A4) {
            *(f32 *) (sub + 0x20) = lbl_8029D994;
            *(f32 *) (sub + 0x30) = *(f32 *) (sub + 0x34);
            *(u16 *) (sub + 0x56) = 3;
            if (b->flags & 0x800000) {
                StartActorEvent((s32) g_scene->eventRecords, *(s16 *) ((u8 *) b + 0x18), b, 3);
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
        *(u16 *) ((u8 *) b + 0x14) = lbl_8029BD60;
        break;
    }

    if (attached != NULL && (*(u16 *) (sub + 0x2c) & 2)) {
        f32 p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, lbl_8029D9AC);
        attached->pos.x = *(f32 *) (sub + 0x48) + lbl_8029D9A8 * p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, lbl_8029D9AC);
        attached->pos.y = *(f32 *) (sub + 0x4c) + lbl_8029D9A8 * p;

        p = SampleJitteredSquareWave(*(f32 *) a, lbl_8029D994, lbl_8029D994, lbl_8029D9AC);
        attached->pos.z = *(f32 *) (sub + 0x50) + lbl_8029D9A8 * p;
    }
}
