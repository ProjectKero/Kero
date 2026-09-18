#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8013B24C.h"
#include "game/GameHeap.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];
extern const f32 lbl_8029FED4;
extern const f32 lbl_8029FEE8;
extern const f32 lbl_8029FEEC;

/**
 * @note Address: 0x8013B24C
 * @note Size: 0x1C4
 * @note Match: 98%
 *
 * First-time decompile of a previously fully-unclaimed gap - the
 * `TrackedObj` constructor (game/TrackedObj.h), stored into
 * `ActorManager.trackedObj` by game/InitActorManager.c
 * (`fn_8013B24C(6, 8, ...)`). Allocates+zeroes a 0xC0-byte object,
 * frees its own 2 heap buffers if set (dead on a freshly-zeroed
 * object - always NULL - but real retail bytes have it, reproduced
 * exactly), zeroes it AGAIN, sets 2 default floats (0.1f/0.25f), frees
 * the 2 buffers again (also dead), resets texCacheSlots[0..4] to -1
 * then scans them (dead loop, same as game/fn_8013AFD4.c's own
 * destructor - the slots were just reset immediately above), resets
 * the Vec3/unk68/unk50/unk27 fields, then finally stores the 5 real
 * f32 constructor params (note: `g` is stored right after `c`, NOT in
 * c/d/e/f/g source order) and the 2 real s32 params truncated to u16.
 * Returns NULL if the allocation itself failed, the object otherwise.
 *
 * NonMatching, 2 real word diffs, SAME residual class as
 * game/fn_8013AFD4.c's own destructor: the scan loop's `p =
 * obj->texCacheSlots` computes the +0x54 array offset once at pointer
 * initialization, while retail's own compiled shape defers that
 * offset to each load inside the loop - not reproducible via any
 * legal C struct-member-access expression (see fn_8013AFD4.c's own
 * doc comment for the full analysis). Kept as real struct-field access
 * per this project's standing priority.
 */
TrackedObj *fn_8013B24C(s32 a, s32 b, f32 c, f32 d, f32 e, f32 f, f32 g) {
    s32 i;
    void *base;
    s32 *p;
    TrackedObj *obj = (TrackedObj *) GameHeapAlloc(0xC0);

    if (obj != NULL) {
        memset(obj, 0, 0xC0);

        if (obj->buffer0 != NULL) {
            GameHeapFree(obj->buffer0);
            obj->buffer0 = NULL;
        }
        if (obj->buffer1 != NULL) {
            GameHeapFree(obj->buffer1);
            obj->buffer1 = NULL;
        }

        memset(obj, 0, 0xC0);

        obj->unk00 = lbl_8029FEE8;
        obj->unk04 = lbl_8029FEEC;

        if (obj->buffer0 != NULL) {
            GameHeapFree(obj->buffer0);
            obj->buffer0 = NULL;
        }
        if (obj->buffer1 != NULL) {
            GameHeapFree(obj->buffer1);
            obj->buffer1 = NULL;
        }

        obj->texCacheSlots[0] = -1;
        obj->texCacheSlots[1] = -1;
        obj->texCacheSlots[2] = -1;
        obj->texCacheSlots[3] = -1;
        obj->texCacheSlots[4] = -1;

        base = ((RenderState *) lbl_8029A810)->messageTexCacheBase;
        p = obj->texCacheSlots;
        for (i = 0; i < 5; i++, p++) {
            s32 slot = *p;
            if (slot >= 0) {
                s32 *entry = (s32 *) GetMessageTexCacheSlot(base, slot);
                *entry = -1;
            }
        }

        obj->posX = lbl_8029FED4;
        obj->posY = lbl_8029FED4;
        obj->posZ = lbl_8029FED4;
        obj->unk68 = -1;
        obj->unk50 = 0;
        obj->unk27 = 0;

        obj->paramC = c;
        obj->paramG = g;
        obj->paramD = d;
        obj->paramE = e;
        obj->paramF = f;
        obj->paramA = (u16) a;
        obj->paramB = (u16) b;
    }

    return obj;
}
