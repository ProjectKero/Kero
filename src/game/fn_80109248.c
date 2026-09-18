#include <dolphin/types.h>
#include "game/ActorNodeListCluster_80111268.h"
#include "game/LookupSlotRecordFreelistNode.h"

extern u8 g_debugMarkerEnabled;
extern void *lbl_8029C5D8; /* real shape unconfirmed - base of a 0x404-byte-stride per-voice record array */

/**
 * @note Address: 0x80109248
 * @note Size: 0x88
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Gated by
 * g_debugMarkerEnabled (returns 0 immediately if clear). Walks a
 * chain of per-voice records (lbl_8029C5D8, 0x404-byte stride,
 * indexed by the low byte of a "voice index"-shaped value starting at
 * LookupSlotRecordFreelistNode's own return, following each record's own +0xEC
 * "next index" field, terminating at -1 via the same
 * `(idx + 0x10000) == 0xFFFF` idiom game/GetValidVoiceIndex.c's
 * own comment already documents). For each record whose own +0xF4
 * field equals the current (full, unmasked) index value, calls the
 * still-undecompiled fn_80111314(record) and sets the return value to
 * 1.
 *
 * Real 1-arg signature, NOT the 0-arg guess this file's own header
 * previously (wrongly) claimed was independently confirmed: this
 * function's own disasm never sets r3 before calling LookupSlotRecordFreelistNode
 * (which does take a real 1-arg parameter - see game/LookupSlotRecordFreelistNode.c),
 * but its sole confirmed caller (game/UnlinkDebugMarkerEventNode.c)
 * does NOT call it with genuinely arbitrary/undefined r3 either - its
 * own disasm (0x80119C3C, `lwz r3, 0x3c(r31)`) shows r3 is freshly
 * loaded from `node`'s own +0x3C field immediately before the `bl`,
 * the exact same field just tested against the sentinel in that
 * caller's own guard. The previous "confirmed 0-arg, not a
 * register-residency coincidence" claim was itself the mistake - a
 * TRUE 100% match proves the CALLER's bytes are correct, not that the
 * callee has no real parameter; it's equally consistent with "this
 * really is a 1-arg function and the caller already happens to pass
 * the right value," which is what ground-truth disasm now confirms.
 */
s32 fn_80109248(s32 arg0) {
    s32 result = 0;
    s32 idx;

    if (g_debugMarkerEnabled) {
        idx = LookupSlotRecordFreelistNode(arg0);
        while ((u32) (idx + 0x10000) != 0xFFFF) {
            u8 *record = (u8 *) lbl_8029C5D8 + (u8) idx * 0x404;

            if ((u32) idx == *(u32 *) (record + 0xF4)) {
                fn_80111314(record);
                result = 1;
            }
            idx = *(s32 *) ((u8 *) lbl_8029C5D8 + (u8) idx * 0x404 + 0xEC);
        }
    }
    return result;
}
