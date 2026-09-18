#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_80113368.h"
#include "game/fn_801133DC.h"
#include "game/fn_80113430.h"

/**
 * @file
 * 3 functions (0x80113368-0x801134A4) forming a real Test/Claim/Release
 * triad over 2 shared static "claim" tables:
 * - `lbl_8028BDB0` (0x40 bytes) - a flat, 1D self-indexed table: entry
 *   `[idx]` holding `idx` itself means "claimed by idx", any other value
 *   means unclaimed. Used when a record's own +0x122 byte is 0xFF (no
 *   real "column" selector).
 * - `lbl_8028BDF0` (0x80 bytes) - a real 2D table, 8 columns x 16 rows
 *   (stride 0x10): entry `[col][row]` holding `idx` means "claimed by
 *   idx". `col`/`row` come from a record's own +0x122/+0x121 bytes.
 *
 * All 3 functions share the same "resolve ctx to (idx, row, col)" prelude
 * (real ground-truth disasm, all 3 bodies confirmed byte-identical for
 * this shared part): `idx` is the low byte of ctx's own +0xF4 packed
 * field (same field game/AllocAndInitSlotRecord.c's own comment documents as
 * `idx | (bank<<8) | (type<<0x10)`); if that whole 32-bit field is the -1
 * sentinel, or ctx's own +0x121 byte ("row") is 0xFF, none of the 3
 * functions do anything further (test returns 0, claim/release are
 * no-ops). `col` is ctx's own +0x122 byte; 0xFF selects the flat
 * `lbl_8028BDB0[idx]` table, anything else selects
 * `lbl_8028BDF0[(col << 4) + row]`.
 *
 * Both `game/fn_801101C0.c` (fn_80113368, confirmed 1-arg via its own
 * disasm - see game/ActorEventVoiceHandlerCluster_8010D730.c's own
 * comment for the real m2c call-argument-count bug fixed there) and
 * game/SlotRecordFreeListCluster_80111BEC.c (fn_80113430, called from
 * its own fn_80111D34 "detach a slot record" cleanup - releasing
 * whatever claim table slot the record held) are real confirmed callers.
 * No independent caller confirmed yet for fn_801133DC (the "claim" half
 * of the pair) - fn_80111D34 releasing on detach strongly implies some
 * other still-unclaimed function claims the same slot on activation, not
 * chased further here.
 */

extern u8 lbl_8028BDB0[0x40]; /* real backing storage: game/
                                * PersistentGameState.c's own
                                * `u8 lbl_8028BDB0[0x40];` */
extern u8 lbl_8028BDF0[0x80]; /* real backing storage: game/
                                * PersistentGameState.c's own
                                * `u8 lbl_8028BDF0[0x80];` */

/**
 * @note Address: 0x80113368
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Returns 1 if `ctx` currently holds the claim table slot its own
 * +0xF4/+0x121/+0x122 fields resolve to (the stored table entry equals
 * `ctx`'s own resolved index), else 0.
 */
u32 fn_80113368(void *ctx) {
    u32 key = M2C_FIELD(ctx, u32 *, 0xF4);
    u8 row, col, idx;

    if ((u32) (key + 0x10000) == 0xFFFF) {
        goto notClaimed;
    }
    row = M2C_FIELD(ctx, u8 *, 0x121);
    if (row == 0xFF) {
        goto notClaimed;
    }
    col = M2C_FIELD(ctx, u8 *, 0x122);
    idx = (u8) key;

    if (col == 0xFF) {
        if (lbl_8028BDB0[idx] == idx) {
            return 1;
        }
    } else {
        if (lbl_8028BDF0[(col << 4) + row] == idx) {
            return 1;
        }
    }
notClaimed:
    return 0;
}

/**
 * @note Address: 0x801133DC
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Unconditionally claims the table slot `ctx`'s own +0xF4/+0x121/+0x122
 * fields resolve to on `ctx`'s own behalf (stores `ctx`'s own resolved
 * index into the entry).
 */
void fn_801133DC(void *ctx) {
    u32 key = M2C_FIELD(ctx, u32 *, 0xF4);
    u8 row, col, idx;

    if ((u32) (key + 0x10000) == 0xFFFF) {
        return;
    }
    row = M2C_FIELD(ctx, u8 *, 0x121);
    if (row == 0xFF) {
        return;
    }
    col = M2C_FIELD(ctx, u8 *, 0x122);
    idx = (u8) key;

    if (col == 0xFF) {
        lbl_8028BDB0[idx] = idx;
    } else {
        lbl_8028BDF0[(col << 4) + row] = idx;
    }
}

/**
 * @note Address: 0x80113430
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Releases the table slot `ctx`'s own +0xF4/+0x121/+0x122 fields resolve
 * to, but only if `ctx` is the current claimant (matches fn_80113368's
 * own test) - clears the entry to the 0xFF "unclaimed" sentinel in that
 * case, otherwise a no-op (some other index already re-claimed the slot).
 */
void fn_80113430(void *ctx, s32 selfIndex) {
    u32 key = M2C_FIELD(ctx, u32 *, 0xF4);
    u8 row, col, idx;

    if ((u32) (key + 0x10000) == 0xFFFF) {
        return;
    }
    row = M2C_FIELD(ctx, u8 *, 0x121);
    if (row == 0xFF) {
        return;
    }
    col = M2C_FIELD(ctx, u8 *, 0x122);
    idx = (u8) key;

    if (col == 0xFF) {
        if (lbl_8028BDB0[idx] == idx) {
            lbl_8028BDB0[idx] = 0xFF;
        }
    } else {
        if (lbl_8028BDF0[(col << 4) + row] == idx) {
            lbl_8028BDF0[(col << 4) + row] = 0xFF;
        }
    }
}
