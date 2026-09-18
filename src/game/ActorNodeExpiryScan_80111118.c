#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/IsSlotRecordLinked.h"
#include "game/ActorNodeListCluster_80111268.h"
#include "game/fn_801101C0.h"

/**
 * @file
 * @note Address: 0x80111118
 * @note Size: 0x150
 * @note Match: 66.17% (fuzzy)
 *
 * Per-frame maintenance pass over both of ActorNodeListCluster_80111268.c's
 * linked lists, plus the shared 64-bit "current time" counter
 * (`lbl_8029C648`/`lbl_8029C64C`, same globals fn_80111BEC resets and
 * AllocAndInitSlotRecord/fn_80111D34 read via ctx+0xA0/0xA4's own snapshot).
 *
 * 1. Walks the sorted list (`lbl_8029C650`, next=+0x44, key=ctx+0x98:0x9C
 *    as a big-endian u64 - see ActorNodeListCluster_80111268.c's own
 *    fn_8011150C for the same key/list convention) from the front,
 *    evicting (fn_801115B0) every node whose key has "expired" (now the
 *    counter is >= the node's own key), snapshotting the evicted key
 *    into ctx+0xA0/0xA4 - a 64-bit unsigned compare, confirmed via
 *    disasm's subfc/subfe/subfe/neg carry-chain idiom (same class as
 *    fn_8011150C's own).
 * 2. Walks the LIFO list (`lbl_8029C654`, next=+0x3C) unconditionally,
 *    promoting each node's pending handle (ctx+0x54, gated on ctx+0x68,
 *    the ctx+0x118 bit 0x20 latch, and `IsSlotRecordLinked` being false)
 *    exactly like ActorNodeListCluster_80111268.c's own "promote"
 *    handlers, then invoking fn_801101C0(node) (game/fn_801101C0.c, the
 *    master per-actor (ctx,event) dispatcher for this whole gap) on
 *    every node regardless of whether it was promoted.
 * 3. Advances the global 64-bit counter by `arg0` (added to the low
 *    word only, with carry into the high word - `arg0` is NOT sign-
 *    extended into the high word, confirmed via disasm's plain
 *    `addc`/`addze` pair).
 *
 * NonMatching (no permuter/codegen-tuning pass run). Logic confirmed
 * correct via direct disasm cross-check of every field/offset/carry-chain
 * above.
 */

extern s32 lbl_8029C648;
extern s32 lbl_8029C64C;
extern void *lbl_8029C650;
extern void *lbl_8029C654;

void fn_80111118(s32 arg0) {
    void *cur = lbl_8029C650;
    u64 now = (((u64) (u32) lbl_8029C648) << 32) | (u32) lbl_8029C64C;
    u64 v;

    while (cur != NULL && now >= M2C_FIELD(cur, u64 *, 0x98)) {
        void *next = M2C_FIELD(cur, void **, 0x44);
        s32 hi = M2C_FIELD(cur, s32 *, 0x98);
        s32 lo = M2C_FIELD(cur, s32 *, 0x9C);
        fn_801115B0(cur);
        M2C_FIELD(cur, s32 *, 0xA4) = lo;
        M2C_FIELD(cur, s32 *, 0xA0) = hi;
        cur = next;
    }

    cur = lbl_8029C654;
    while (cur != NULL) {
        u32 wantPromote = (M2C_FIELD(cur, u8 *, 0x68) != 0) && (M2C_FIELD(cur, u32 *, 0x54) != 0);

        if (wantPromote &&
            ((M2C_FIELD(cur, s32 *, 0x118) & 0x20) | (M2C_FIELD(cur, s32 *, 0x114) & 0)) == 0 &&
            IsSlotRecordLinked(M2C_FIELD(cur, s32 *, 0xF4)) == 0 &&
            M2C_FIELD(cur, u8 *, 0x68) != 0 && M2C_FIELD(cur, u32 *, 0x54) != 0) {
            M2C_FIELD(cur, s32 *, 0x38) = M2C_FIELD(cur, s32 *, 0x60);
            M2C_FIELD(cur, u32 *, 0x34) = M2C_FIELD(cur, u32 *, 0x54);
            M2C_FIELD(cur, u32 *, 0x54) = 0;
            fn_801115B0(cur);
        }
        fn_801101C0(cur);
        cur = M2C_FIELD(cur, void **, 0x3C);
    }

    v = (((u64) (u32) lbl_8029C648) << 32) | (u32) lbl_8029C64C;
    v += (u32) arg0;
    lbl_8029C64C = (s32) (u32) v;
    lbl_8029C648 = (s32) (u32) (v >> 32);
}
