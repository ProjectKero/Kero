#include <dolphin/types.h>
#include <dolphin/vec.h>
#include "game/fn_800CA24C.h"

/* fn_800C9F34: real signature confirmed via disasm - a real but unused
 * leading ABI parameter (forwarded straight through from this function's
 * own `arg0`, same "unused/forwarded" pattern as this function itself),
 * a pointer to a contiguous 6-float {min[3], max[3]} box (this function's
 * own local `box` below, min and max adjacent in memory), and a
 * caller-owned s32 out-flag. Still-undecompiled (0x800C9F34, size 0x2A8) -
 * left as an evidenced extern, outside this pass's own scope. */
extern s32 fn_800C9F34(void *arg0, Vec *box, s32 *outFlag);

/**
 * @note Address: 0x800CA24C
 * @note Size: 0xC4
 *
 * Builds an axis-aligned min/max box from 2 arbitrary points `ptA`/`ptB`
 * (bulk vector-copy first, matching retail's own struct-assignment word
 * copy), then sorts each axis independently - swapping in the ORIGINAL
 * point data via a fresh float reload, not the already-copied local, just
 * like retail - before forwarding the box to fn_800C9F34 and returning
 * whatever flag it writes. `box[0]` is min, `box[1]` is max - real disasm
 * proves these are one contiguous stack region (fn_800C9F34 is only ever
 * handed the address of the first). `arg0` (r3) is a real parameter at
 * this call's own ABI slot but is never read here - every real caller
 * found so far passes an actor pointer, unused by this function except to
 * forward straight through to fn_800C9F34's own identical unused slot.
 */
s32 fn_800CA24C(void *arg0, Vec *ptA, Vec *ptB) {
    Vec box[2];
    Vec *min = &box[0];
    Vec *max = &box[1];
    s32 outFlag = 0;

    *min = *ptA;
    *max = *ptB;

    if (min->x > max->x) {
        min->x = ptB->x;
        max->x = ptA->x;
    }
    if (min->y > max->y) {
        min->y = ptB->y;
        max->y = ptA->y;
    }
    if (min->z > max->z) {
        min->z = ptB->z;
        max->z = ptA->z;
    }

    fn_800C9F34(arg0, box, &outFlag);
    return outFlag;
}
