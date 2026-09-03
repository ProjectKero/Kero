#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern s32 lbl_80262678[];
extern void *fn_80134B2C(void *a, s32 b);
extern void fn_800BA7E8(void *a, void *b, void *c);

/**
 * @note Address: 0x80029BA0
 * @note Size: 0x1CC
 *
 * Entry 128 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `n = list[0]` (a count, stored FORWARD of the
 * dispatcher's own `list` pointer - the source pushes its args then a
 * trailing count). A plain for-loop (MWCC auto-unrolls it 8-wide, per
 * the kero_unrolled_loop_ctr_plateau pattern) copies `list[i-n+1]` for
 * `i` in `[0,n)` into the fixed scratch table `lbl_80262678` (so the
 * table ends up holding `n-1` reversed pushed values followed by `n`
 * itself as the last slot). If `n >= 1`: calls
 * `fn_80134B2C(record->ownerPtr, 0)`; if that returns non-NULL, resolves
 * `ResolveRelOffsetEntry(record->ownerPtr, list[-n])`, sets bit 0x10 of
 * `record->flags1`, bit 0xC0 of `record->flags2`, bit 0x8000 of the
 * returned object's own `+0x20` field, then calls `fn_800BA7E8(obj,
 * resolved, lbl_80262678)`.
 *
 * NonMatching: loop body logic confirmed correct (values/table layout
 * verified by hand from the raw disasm) but MWCC's auto-unroller
 * computes a slightly different trip-count threshold for the 8-wide
 * unrolled block and its scalar remainder loop than retail (an
 * `n` vs `n-1` off-by-one in the unroll-boundary comparison) - tried
 * ascending/descending/do-while loop-shape variants, none reproduced
 * retail's exact threshold; not chased further given batch size. Tail
 * (fn_80134B2C/ResolveRelOffsetEntry/fn_800BA7E8 calls) is otherwise
 * byte-identical once reached.
 */
void OpCopyArgsAndInvokeHandler(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 n = args[0];
    s32 i;

    if (n >= 1) {
        void *obj;

        for (i = 1; i <= n; i++) {
            lbl_80262678[i - 1] = args[i - n];
        }

        obj = fn_80134B2C(record->ownerPtr, 0);
        if (obj != NULL) {
            void *resolved = (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, args[-n]);

            record->flags1 |= 0x10;
            record->flags2 |= 0xc0;
            *(u16 *) ((u8 *) obj + 0x20) |= 0x8000;
            fn_800BA7E8(obj, resolved, lbl_80262678);
        }
    }
}
