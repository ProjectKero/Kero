#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011320C.h"

/* fn_80112F14 is still unclaimed (another agent's own address range, out
 * of scope here) - declared as a plain extern matching the identical,
 * already-established precedent in game/ActorEventFieldOpCluster_
 * 8010FAB4.c's own `extern void fn_80112F14(u32 index);` for this same
 * function. */
extern void fn_80112F14(u32 index);

extern void *lbl_8029C5D8;   /* real, established base of the 0x404-byte-
                               * stride slot-record array (game/
                               * ActorEventFieldOpCluster_8010FAB4.c, game/
                               * fn_801101C0.c, game/AllocAndInitSlotRecord.c, game/
                               * SlotRecordFreeListCluster_80111BEC.c) */
extern u8 lbl_8027DBB0[0x214]; /* +0x210 is the real record count byte,
                                 * same field game/
                                 * SlotRecordFreeListCluster_80111BEC.c's
                                 * own fn_80111BEC loop bound uses */

/**
 * @note Address: 0x8011320C
 * @note Size: 0x15C
 * @note Match: 89.3%
 *
 * No caller found project-wide (its own known call site, 0x80114ca8, is
 * itself inside a still-unclaimed function) - signature and behavior
 * both derived directly from this function's own ground-truth disasm,
 * not m2c's raw guess alone.
 *
 * First pass: for every slot record (0..count-1), if the record is
 * inactive (+0x34 == 0) AND its own +0x11C byte is clear, runs
 * fn_80112F14 on it - an "opportunistic sweep" of already-inactive
 * records with a pending +0x11C condition.
 *
 * Second pass: walks `arg0` as a cursor over a packed, 0xFFFF-terminated
 * stream of u16 "event type cancel" entries. Each entry is either:
 *  - a RANGE (top bit 0x8000 set): low 14 bits are the first type, the
 *    NEXT u16 in the stream is the last type (inclusive) - for every
 *    type value in that inclusive range, scans every ACTIVE record
 *    (+0x34 != 0) whose own +0x102 type field matches and runs
 *    fn_80112F14 on it. Cursor advances by 4 bytes (2 u16s).
 *  - a single value (top bit clear): scans every active record whose own
 *    +0x102 matches that raw entry value and runs fn_80112F14 on it.
 *    Cursor advances by 2 bytes (1 u16).
 *
 * "Cancel every active slot record currently using one of these event
 * types" - a bulk variant of the sentinel-index lookup game/
 * fn_80113148.c's own comment describes, driven by a caller-supplied
 * type list instead of a single freelist-key chain.
 *
 * Real logic and control flow confirmed instruction-by-instruction against
 * ground-truth disasm - after removing every cached local in favor of a
 * fresh M2C_FIELD reload each use (retail never caches the record count,
 * the range's end value, or the cursor's own dereferenced entry across a
 * `bl fn_80112F14` call) and using `arg0` itself as the walking cursor
 * (instead of a separate local, which cost a redundant register/copy),
 * every instruction matches retail except the prologue/epilogue's choice
 * of register-save mechanism: retail calls the shared `_savegpr_26`/
 * `_restgpr_26` runtime helpers to save/restore r26-r31, this compile
 * inlines the same 6-register save/restore via `stmw`/`lmw` instead - the
 * same register SET, just a different MWCC code-size heuristic for
 * encoding it, not reproduced via any source-level change tried (loop
 * shape, cached-vs-fresh locals, declaration order). Not chased via the
 * permuter given how localized and mechanical this specific residual is.
 */
void fn_8011320C(void *arg0) {
    u32 i;
    u16 entry;

    for (i = 0; i < M2C_FIELD(lbl_8027DBB0, u8 *, 0x210); i++) {
        void *rec = (u8 *) lbl_8029C5D8 + (i * 0x404);
        if (M2C_FIELD(rec, u32 *, 0x34) == 0 && M2C_FIELD(rec, u8 *, 0x11C) == 0) {
            fn_80112F14(i);
        }
    }

    entry = M2C_FIELD(arg0, u16 *, 0x0);
    while (entry != 0xFFFF) {
        if (entry & 0x8000) {
            u32 type = entry & 0x3FFF;

            while ((u16) type <= M2C_FIELD(arg0, u16 *, 0x2)) {
                for (i = 0; i < M2C_FIELD(lbl_8027DBB0, u8 *, 0x210); i++) {
                    void *rec = (u8 *) lbl_8029C5D8 + (i * 0x404);
                    if (M2C_FIELD(rec, u32 *, 0x34) != 0 && (u16) type == M2C_FIELD(rec, u16 *, 0x102)) {
                        fn_80112F14(i);
                    }
                }
                type++;
            }
            arg0 = (u8 *) arg0 + 4;
        } else {
            for (i = 0; i < M2C_FIELD(lbl_8027DBB0, u8 *, 0x210); i++) {
                void *rec = (u8 *) lbl_8029C5D8 + (i * 0x404);
                if (M2C_FIELD(rec, u32 *, 0x34) != 0 &&
                    M2C_FIELD(arg0, u16 *, 0x0) == M2C_FIELD(rec, u16 *, 0x102)) {
                    fn_80112F14(i);
                }
            }
            arg0 = (u8 *) arg0 + 2;
        }
        entry = M2C_FIELD(arg0, u16 *, 0x0);
    }
}
