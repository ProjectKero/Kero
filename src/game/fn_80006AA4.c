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
extern f32 lbl_8029C8CC;
extern f32 lbl_8029C8D0;

/**
 * @note Address: 0x80006AA4
 * @note Size: 0x498
 *
 * Sudden Death throw-result "advance to outcome `kind`" step - called by
 * fn_80069BE0 (Sudden Death's slot-7 dispatch handler) with the +0x71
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
 * behind game/LevelStateUpdateSuddenDeath.c's own caption/texture draw
 * (`BindTextTexture(*(u16*)(sub+0x2E))`) - the ACTUAL text was already
 * composed once (at level-init time, into one of the 14 pre-spawned
 * per-outcome Actors) using this project's normal message/font-atlas
 * pipeline (see game/Message.c); this function only re-points which of
 * those 14 pre-composed captions the live overlay currently mirrors. The
 * bytecode-driven actor-event spawn call that originally populated
 * `lbl_80262AD8[302..315]` with those 14 Actors (and the real message-ID
 * argument each one was composed with) was NOT found in any already-
 * decompiled C source during this investigation - it is very likely
 * embedded in Sudden Death's own actor-event script data (a binary
 * bytecode stream, not a literal array), so the literal caption STRING
 * for each of the 14 codes could not be independently recovered from
 * static analysis alone within this pass.
 *
 * Real struct shapes not independently confirmed - kept as raw offset
 * casts, same convention as game/LevelStateUpdateSuddenDeath.c's own top
 * comment. Confirmed via m2c + ground-truth disasm
 * (build/GKREB2/asm/auto_01_80006AA4_text.s); NonMatching, first cut.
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
                if ((pending == 0xC) || (pending == 4) || (*(u32 *) (ctx + 4) & 0x200000)) {
                    *(f32 *) (ctx + 0x300) *= lbl_8029C8D0;
                }
                *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
                break;
            }
            *(s32 *) (ctx + 0x29C) = -1;
            {
                void *node = *(void **) (ctx + 0x298);
                *(u32 *) ((u8 *) node + 0x10) |= 0x20000040;
                MaybeUnlinkPoolNode(node);
                LinkPoolNode(NULL, node);
            }
        }
    }

    {
        void *channel = *(void **) (rec + 0x10);
        void *target = *(void **) ((u8 *) channel + 0x74);
        if ((*(u16 *) ((u8 *) target + 0x78) == 0xB) && (((u32) (kind - 1) <= 1U) || (kind == 3))) {
            return 1;
        }
    }

    if ((u32) kind <= 0x11U) {
        switch (kind) {
        case 1: {
            u8 c = *(u8 *) (rec + 0x67);
            if (c != 0) {
                c -= 1;
                *(u8 *) (rec + 0x67) = c;
                if (c != 0) {
                    c -= 1;
                    *(u8 *) (rec + 0x67) = c;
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
        }
        case 2: {
            u8 c = *(u8 *) (rec + 0x67);
            if (c != 0) {
                c -= 1;
                *(u8 *) (rec + 0x67) = c;
                if (c != 0) {
                    c -= 1;
                    *(u8 *) (rec + 0x67) = c;
                    if (c != 0) {
                        c -= 1;
                        *(u8 *) (rec + 0x67) = c;
                        if (c != 0) {
                            c -= 1;
                            *(u8 *) (rec + 0x67) = c;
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
        }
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
            *(f32 *) (ctx + 0x804) = *(f32 *) (ctx + 0x38C);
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
                void *node = *(void **) (ctx + 0x298);
                MaybeUnlinkPoolNode(node);
                LinkPoolNode(*(void **) (rec + 0x10), node);
                *(s32 *) (ctx + 0x29C) = kind;
                {
                    void *slot = (void *) lbl_80262AD8[kind + 0x12A];
                    *(u16 *) ((u8 *) node + 0x14) = *(u16 *) ((u8 *) slot + 0x14);
                }
                *(u32 *) ((u8 *) node + 0x10) &= 0xDFFFFFBF;
                {
                    u16 idx = *(u16 *) ((u8 *) node + 0x14);
                    u8 *item = *(u8 **) (*(u8 **) ((u8 *) g_actorManager + 0x4C) + idx * 8 + 8);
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
        case 4:
        case 12:
            *(f32 *) (ctx + 0x300) *= lbl_8029C8D0;
            *(f32 *) (ctx + 0x304) = *(f32 *) (ctx + 0x300);
            goto case4_12;
        }
    }
    return 0;
}
