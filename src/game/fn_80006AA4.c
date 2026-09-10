#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_80006AA4.h"
#include "game/fn_80041A14.h"
#include "game/fn_80011418.h"
#include "game/fn_800112CC.h"
#include "game/PoolNodeList.h"

extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern void *g_actorManager;
extern f32 lbl_8016900C[8]; /* per-"unk67 countdown value" volume/pitch-style scale table */
extern const f32 lbl_8029C8CC;
extern const f32 lbl_8029C8D0;

/* Register-tiebreak struct-index helper for the `g_actorManager+0x4C`
 * entry table this function's own trailing block reads - not a claim
 * about the real field semantics (see kero_register_tiebreak_playbook). */
typedef struct { void *item; void *unused; } ActorManagerEntryPair;

/**
 * @note Address: 0x80006AA4
 * @note Size: 0x498
 *
 * Attract Mode throw-result "advance to outcome `kind`" step - called by
 * fn_80069BE0 (Attract Mode's slot-7 dispatch handler) with the +0x71
 * per-throw outcome code (4-17), or with a small handful of other
 * internal codes (0-3) meaning "cancel"/"rewind the pending swap".
 *
 * If a PREVIOUS outcome swap is still pending (`g_levelData+0x29C >= 0`,
 * i.e. an earlier call installed a value there that hasn't been
 * "confirmed" yet) and `kind` isn't 1/2/3, this finalizes it first: kind
 * 5 restores a saved value, kinds 4/12 recompute a fade-speed value via
 * `fn_80041A14` scaled by `lbl_8016900C[unk67]` (and again by
 * `lbl_8029C8D0` under a couple of extra conditions), then always resets
 * the pending flag and un/re-links the caption actor's pool node.
 *
 * Kinds 1/2/3 are a 3-level "cancel/rewind" - each decrements the
 * record's own countdown byte (`+0x67`) by 1, 2, or (kind 3) forces it to
 * 3 if it was already >= 4, recomputing the same fade-speed value and
 * forwarding it to the channel's own target via `fn_80011418`.
 *
 * Every other in-range kind (4, 6-17; 5 first restores a saved value,
 * 4/12 first re-scale by `lbl_8029C8D0`) re-links the caption Actor
 * pool node (`g_levelData+0x298`) onto the record's own channel, stores
 * `kind` into `g_levelData+0x29C` (the "pending outcome" flag consumed
 * above), then MIRRORS one of 14 consecutive pre-existing render-slot
 * handles (`lbl_80262AD8[kind + 0x12A]`, i.e. slots 302-315, one per
 * outcome code 4-17) onto the caption actor: copies that slot's own
 * actor-index field (`+0x14`) so the live caption actor now points at
 * whichever pre-composed per-outcome message/caption Actor matches
 * `kind`, then copies 6 more floats (position/orientation, presumably)
 * from that mirrored actor's own record. This is the real mechanism
 * behind game/LevelStateUpdateAttractMode.c's own caption/texture draw
 * (`BindTextTexture(*(u16*)(sub+0x2E))`) - the ACTUAL text was already
 * composed once (at level-init time, into one of the 14 pre-spawned
 * per-outcome Actors) using this project's normal message/font-atlas
 * pipeline (see game/Message.c); this function only re-points which of
 * those 14 pre-composed captions the live overlay currently mirrors. The
 * bytecode-driven actor-event spawn call that originally populated
 * `lbl_80262AD8[302..315]` with those 14 Actors (and the real message-ID
 * argument each one was composed with) was NOT found in any already-
 * decompiled C source during this investigation - it is very likely
 * embedded in Attract Mode's own actor-event script data (a binary
 * bytecode stream, not a literal array), so the literal caption STRING
 * for each of the 14 codes could not be independently recovered from
 * static analysis alone within this pass.
 *
 * Real struct shapes not independently confirmed - kept as raw offset
 * casts, same convention as game/LevelStateUpdateAttractMode.c's own top
 * comment. Confirmed via m2c + ground-truth disasm
 * (build/GKREB2/asm/auto_01_80006AA4_text.s).
 *
 * INVESTIGATED 2026-09-06 (full ground-truth disasm pass): the m2c first
 * cut had several real structural gaps, all fixed here (82.7% ->
 * matched_functions_percent 100%):
 *   1) `*(ctx+0x298)` (the caption pool node) is NEVER cached in a local
 *      anywhere in this function - retail re-reads it fresh from memory
 *      at every single use (confirmed: separate `lwz` at each site, even
 *      across statements with no intervening call). The first cut cached
 *      it once per block, which forced `kind` into a SECOND callee-saved
 *      register (r28) for the whole function instead of staying resident
 *      in one (r29, matching retail) the entire time.
 *   2) Cases 1/2's `rec+0x67` countdown byte was similarly cached in a
 *      local instead of re-read fresh via `lbz` before every check/
 *      decrement - same "don't cache a scalar field" pattern.
 *   3) The post-call re-check of the pending-outcome field (`ctx+0x29C
 *      == 0xC/4`) must be a FRESH re-read, not a reuse of the `pending`
 *      local from the earlier switch dispatch - `pending`'s register
 *      (r0) is caller-saved and doesn't survive the intervening
 *      `fn_80041A14` call, so reusing the named local forces an extra
 *      spill register; retail's real disasm reloads via `lwz` instead.
 *   4) case 5 and case 4/12 physically swap layout position: retail
 *      places case 5's store OUT OF LINE (right after case 3's body)
 *      and jumps into the shared dispatch body with an explicit branch,
 *      while case 4/12's scaling code sits immediately adjacent to that
 *      shared body and falls into it with no branch at all - the
 *      opposite of a naive top-to-bottom case-value source order.
 *   5) `*(ctx+0x804) = *(ctx+0x38C)` in case 5 is a raw `u32` word copy
 *      (`lwz`/`stw`), not `f32` (`lfs`/`stfs`) - the OTHER copy direction
 *      elsewhere in this function IS a real float load/store as-is.
 *   6) The final per-outcome Actor mirror's item-table lookup is a real
 *      array-of-2-word-struct index (`ActorManagerEntryPair`), not raw
 *      `idx*8+8` pointer arithmetic - the struct shape forces retail's
 *      real 2-stage address computation (an array-index `add`, then a
 *      separate immediate-offset load for the struct's 2nd field)
 *      instead of one folded index.
 *   7) `lbl_8029C8CC`/`lbl_8029C8D0` need `extern const` (not a bare
 *      `extern`) - closed a 1-instruction-pair scheduling swap in case 3
 *      (see kero_register_tiebreak_playbook's pooled-constant lever).
 *   8) Removed a redundant outer `if (kind <= 17)` range guard before the
 *      switch - retail's switch generates its own jumptable bounds
 *      check; the extra guard compiled to a genuine duplicate `bgt`.
 * Only remaining residual: `jumptable_801648C0`'s own generated table
 * compiles as an anonymous local MWCC pool blob (`@74`) instead of
 * resolving to the real named data symbol (game/sweep_data/
 * sweep_data_80164714.c) - the accepted "compiler-synthesized switch
 * jumptable with no direct symbols.txt claim" residual class, same as
 * MaybeUpdateSuddenDeathThrowResult's own jumptable_8016C2D8/
 * jumptable_8016C310 (confirmed byte-identical content, size 0x48/18
 * entries, only the symbol name/scope differs). matched_functions_percent
 * 100%.
 */
s32 fn_80006AA4(s32 kind) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *rec = ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x14;

    if ((kind != 1) && (kind != 2) && (kind != 3)) {
        s32 pending = *(s32 *) (ctx + 0x29C);
        if (pending >= 0) {
            switch (pending) {
            case 5:
                *(f32 *) (ctx + 0x38C) = *(f32 *) (ctx + 0x804);
                break;
            case 12:
            case 4:
                *(f32 *) (ctx + 0x300) = fn_80041A14(lbl_8029C8CC * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
                *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
                /* Re-read `*(ctx+0x29C)` fresh here rather than reusing
                 * `pending` - r0 (which holds `pending` across the
                 * switch dispatch above) is caller-saved and doesn't
                 * survive the `fn_80041A14` call, so keeping this as
                 * the SAME named local forces the compiler to spill it
                 * into an extra callee-saved register (confirmed via
                 * ground-truth disasm: retail reloads via a fresh `lwz`
                 * here instead). */
                if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                    *(f32 *) (ctx + 0x300) *= lbl_8029C8D0;
                }
                *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
                break;
            }
            *(s32 *) (ctx + 0x29C) = -1;
            /* Retail re-reads `*(ctx+0x298)` fresh at every single use
             * below (confirmed via ground-truth disasm: 3 separate lwz
             * of the same address, not one cached register) rather than
             * caching it in a local - this holds throughout the WHOLE
             * function, which is what lets `kind` stay resident in one
             * register (r29 in retail) the entire time instead of
             * needing a second callee-saved register. */
            *(u32 *) ((u8 *) (*(void **) (ctx + 0x298)) + 0x10) |= 0x20000040;
            MaybeUnlinkPoolNode(*(void **) (ctx + 0x298));
            LinkPoolNode(NULL, *(void **) (ctx + 0x298));
        }
    }

    {
        void *channel = *(void **) (rec + 0x10);
        void *target = *(void **) ((u8 *) channel + 0x74);
        if ((*(u16 *) ((u8 *) target + 0x78) == 0xB) && (((u32) (kind - 1) <= 1U) || (kind == 3))) {
            return 1;
        }
    }

    /* No separate range pre-check here - retail's switch generates its
     * own bounds test for the jumptable, and adding a redundant outer
     * `if (kind <= 17)` guard compiles to a genuine DUPLICATE `bgt`
     * (confirmed via ground-truth disasm) that retail doesn't have. */
    switch (kind) {
    case 1:
        /* Retail re-reads `*(rec+0x67)` fresh via `lbz` before every
         * check/decrement instead of caching it in a local (same
         * "don't cache a scalar field" pattern as the `node` fix
         * above) - a cached local here computes the 2nd decrement as
         * `c-2` directly from the pre-decrement value instead of
         * re-reading the just-stored result. */
        if (*(u8 *) (rec + 0x67) != 0) {
            *(u8 *) (rec + 0x67) -= 1;
            if (*(u8 *) (rec + 0x67) != 0) {
                *(u8 *) (rec + 0x67) -= 1;
            }
            *(f32 *) (ctx + 0x300) = fn_80041A14(lbl_8029C8CC * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
            if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                *(f32 *) (ctx + 0x300) *= lbl_8029C8D0;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
            {
                void *channel = *(void **) (rec + 0x10);
                fn_80011418(channel, *(void **) ((u8 *) channel + 0x74));
            }
            return 1;
        }
        break;
    case 2:
        if (*(u8 *) (rec + 0x67) != 0) {
            *(u8 *) (rec + 0x67) -= 1;
            if (*(u8 *) (rec + 0x67) != 0) {
                *(u8 *) (rec + 0x67) -= 1;
                if (*(u8 *) (rec + 0x67) != 0) {
                    *(u8 *) (rec + 0x67) -= 1;
                    if (*(u8 *) (rec + 0x67) != 0) {
                        *(u8 *) (rec + 0x67) -= 1;
                    }
                }
            }
            *(f32 *) (ctx + 0x300) = fn_80041A14(lbl_8029C8CC * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
            if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                *(f32 *) (ctx + 0x300) *= lbl_8029C8D0;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
            {
                void *channel = *(void **) (rec + 0x10);
                fn_80011418(channel, *(void **) ((u8 *) channel + 0x74));
            }
            return 1;
        }
        break;
    case 3:
        if (*(u8 *) (rec + 0x67) >= 4U) {
            *(u8 *) (rec + 0x67) = 3;
            *(f32 *) (ctx + 0x300) = fn_80041A14(lbl_8029C8CC * *(f32 *) (rec + 0x24), *(f32 *) (ctx + 0x30C), *(f32 *) (ctx + 0x310));
            *(f32 *) (ctx + 0x300) *= lbl_8016900C[*(u8 *) (rec + 0x67)];
            if ((*(s32 *) (ctx + 0x29C) == 0xC) || (*(s32 *) (ctx + 0x29C) == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                *(f32 *) (ctx + 0x300) *= lbl_8029C8D0;
            }
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
            {
                void *channel = *(void **) (rec + 0x10);
                fn_80011418(channel, *(void **) ((u8 *) channel + 0x74));
            }
            return 1;
        }
        break;
    case 5:
        /* Retail physically places this store OUT OF LINE (right after
         * case 3's own body) and jumps into the shared dispatch body
         * below with an explicit branch, while the case 4/12 scaling
         * code (below) sits immediately adjacent to that shared body
         * and falls into it with no branch at all - so the two must
         * swap physical/source position from a naive top-to-bottom
         * case-value order to reproduce that layout (confirmed via
         * ground-truth disasm: case 5's store is placed after case 3,
         * ending in an unconditional `b`, and case 4/12's scale code
         * falls straight through with no branch). Also a raw `u32`
         * word copy here (not `f32`) - retail compiles this specific
         * direction as `lwz`/`stw`, not `lfs`/`stfs` (the OTHER
         * direction, in the pending-restore switch above, IS a real
         * float load/store as-is). */
        *(u32 *) (ctx + 0x804) = *(u32 *) (ctx + 0x38C);
        goto case4_12;
    case 4:
    case 12:
        *(f32 *) (ctx + 0x300) *= lbl_8029C8D0;
        *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
        /* fallthrough */
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case4_12:
        if (fn_800112CC(*(void **) (rec + 0x10), *(void **) (ctx + 0x298)) != 0) {
            /* Same "always re-read fresh" pattern as above - retail
             * reloads `*(ctx+0x298)` independently for each of these
             * uses (confirmed: separate `lwz` at every site, even
             * across statements with no intervening call), except the
             * final block below where one load feeds several
             * immediately-following field stores with nothing else in
             * between. */
            MaybeUnlinkPoolNode(*(void **) (ctx + 0x298));
            LinkPoolNode(*(void **) (rec + 0x10), *(void **) (ctx + 0x298));
            *(s32 *) (ctx + 0x29C) = kind;
            {
                void *slot = (void *) lbl_80262AD8[kind + 0x12A];
                *(u16 *) ((u8 *) (*(void **) (ctx + 0x298)) + 0x14) = *(u16 *) ((u8 *) slot + 0x14);
            }
            *(u32 *) ((u8 *) (*(void **) (ctx + 0x298)) + 0x10) &= 0xDFFFFFBF;
            {
                void *node = *(void **) (ctx + 0x298);
                u16 idx = *(u16 *) ((u8 *) node + 0x14);
                /* Array-of-2-word-struct indexing, not raw pointer
                 * arithmetic - matches retail's real address shape
                 * (confirmed via disasm: a register `add` for the
                 * array-index term, then a separate immediate-offset
                 * load for the struct's 2nd field, not one folded
                 * `idx*8+8` index). */
                ActorManagerEntryPair *entries = *(ActorManagerEntryPair **) ((u8 *) g_actorManager + 0x4C);
                u8 *item = (u8 *) entries[idx + 1].item;
                *(f32 *) ((u8 *) node + 0x20) = *(f32 *) (item + 0x0);
                *(f32 *) ((u8 *) node + 0x24) = *(f32 *) (item + 0x4);
                *(f32 *) ((u8 *) node + 0x28) = *(f32 *) (item + 0x8);
                *(f32 *) ((u8 *) node + 0x2C) = *(f32 *) (item + 0x10);
                *(f32 *) ((u8 *) node + 0x30) = *(f32 *) (item + 0x14);
                *(f32 *) ((u8 *) node + 0x34) = *(f32 *) (item + 0x18);
            }
            return 1;
        }
        break;
    }
    return 0;
}
