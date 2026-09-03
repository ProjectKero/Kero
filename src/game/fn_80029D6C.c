#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern void *fn_800BC6D0(void *a);
extern void fn_800BC53C(void *a, s32 b, void *c, s32 d);
extern void fn_800BC450(void *a, s32 b, s32 c);
extern void fn_800BC158(void *a, s32 b, s32 c, s32 d);
extern void fn_800BC148(void *a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x80029D6C
 * @note Size: 0xF0
 *
 * Entry 130 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Resolves `res = ResolveRelOffsetEntry(
 * record->ownerPtr, list[-1])`, then `obj = fn_800BC6D0(res)`. `res`'s
 * first word is a count; for each of `res`'s following words, resolves
 * it via `ResolveRelOffsetEntry(record->ownerPtr, res[i+1])` and calls
 * `fn_800BC53C(obj, i, resolvedElem, 0)`. Then `fn_800BC450(obj,
 * list[-2], 8)`, stashes `obj` into `record->ptr0x24`, computes `half =
 * (0x1E0 - ptr0x24->unkd * ptr0x24->unk34) / 2` (byte * halfword,
 * signed division), calls `fn_800BC158(ptr0x24, 0xC0, half, 1)` then
 * `fn_800BC148(ptr0x24, 0xC0, half, 1)` (ptr0x24 re-read fresh for the
 * second call), zeroes `record->field0x18`, and sets bit 8 of
 * `record->flags1`.
 *
 * NonMatching: call sequence/field-offset logic confirmed correct via
 * disasm (every call target, argument, and field offset matches); the
 * `stmw`-saved r26-r31 register set gets a different variable-to-
 * register assignment than retail across the loop and the 2 post-loop
 * calls - a register-allocation difference not resolved by the pointer
 * vs array-index loop-shape variants tried, not chased further given
 * batch size.
 */
void fn_80029D6C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 arg2 = args[-2];
    s32 res = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-1]);
    void *obj = fn_800BC6D0((void *) res);
    s32 *resArr = (s32 *) res;
    s32 count = resArr[0];
    s32 *p = &resArr[1];
    s32 i;
    s32 half;

    for (i = 0; i < count; i++) {
        s32 val = *p;
        s32 elem;

        p++;
        elem = ResolveRelOffsetEntry((s32) record->ownerPtr, val);
        fn_800BC53C(obj, i, (void *) elem, 0);
    }

    fn_800BC450(obj, arg2, 8);
    record->ptr0x24 = obj;

    {
        u8 b = *(u8 *) ((u8 *) record->ptr0x24 + 0xd);
        u16 h = *(u16 *) ((u8 *) record->ptr0x24 + 0x34);

        half = (0x1e0 - b * h) / 2;
    }
    fn_800BC158(record->ptr0x24, 0xc0, half, 1);
    fn_800BC148(record->ptr0x24, 0xc0, half, 1);

    record->field0x18 = 0;
    record->flags1 |= 8;
}
