#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GameSystem.h"
#include "game/BuildRotationMatrices.h"
#include "game/ResolveRelOffsetEntry.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void fn_800BD990(void *dst, void *src, f32 a);
/* Real 4-arg call shape confirmed via this function's own single call
 * site below (kind literal 6 matches game/MaybeDrawScrollingNameBannerPair.c's
 * own established 4-arg fn_801397D0(table, kind, out2, param) call, same
 * literal `6` "kind"). */
extern void fn_801397D0(void *table, s32 kind, f32 *out2, f32 param);

extern void *g_actorManager;
extern void *g_levelData;
extern s32 g_textClearColor;
extern u32 lbl_80164824[3]; /* see game/sweep_data/sweep_data_80164714.c's own declaration */

extern f32 lbl_8029C8D8; /* 0.0f */
extern f32 lbl_8029C900;
extern f32 lbl_8029C914;
extern f32 lbl_8029C918;
extern f32 lbl_8029C91C;

/**
 * @note Address: 0x800086E4
 * @note Size: 0x3A8
 *
 * `lbl_80164760+0x14`'s own state 10 - Champion mode's real "round/course
 * results transition" state: a themed background-color fade-in followed
 * by a scripted keyframe move of the current actor manager's own active
 * actor (`*(g_actorManager+0xC)`, the same "active actor" field the
 * `ActorEventHandlerCluster_*` op handlers scatter position/rotation
 * into - see game/ActorEventHandlerCluster_80028138.c's own top comment
 * for the same scatter idiom, though this function's own scatter order
 * is row-major, not that file's column-major shape). Called `(ctx, dt)`
 * - no `pad`/`table`, matching this cluster's established convention of
 * writing only the params a given state actually reads (see
 * game/fn_80008A8C.c's own top comment for the same 2-arg pattern off
 * the same 4-arg `LevelSubStateFn`).
 *
 * A per-player pad-event mask (`mask`, OR'd across every connected
 * player's own assigned pad slot - the SAME "OR across all active
 * players' pads" loop already documented in game/fn_80009F24.c's own
 * top comment, here using `!= -1` for the "no pad assigned" sentinel
 * check instead of that sibling's `>= 0`, confirmed via disasm not a
 * transcription slip) is computed unconditionally up front, then used by
 * every one of the 5 sub-states below as a "skip the rest of this
 * transition, force-advance now" escape hatch.
 *
 * Sub-states (`ctx->2`):
 *  - 0: picks `g_textClearColor` from 4 fixed RGBA constants keyed off
 *    `g_levelData->0x85F0` (the current course index) via the SAME
 *    "0x1D->0, 0x1C->4, else (courseIndex-8)/4" special-case mapping
 *    documented in game/LevelStateAttractMode.c's own top comment for
 *    its sibling `fn_800063B4` (a real, separately-named helper there -
 *    here the identical logic is duplicated inline instead of called,
 *    the same per-TU-duplicate class as this cluster's other siblings).
 *    Clears the active actor's own `+0x2F0` flag (the SAME field
 *    game/fn_8000BAFC.c sets to 1 when it spawns a fresh aim-preview
 *    actor - cleared here to hide/deactivate it), computes a genuinely
 *    dead paired-single position-delta vector (hand-transcribed from
 *    disasm, m2c can't decode `ps_sub`/`psq_l` - confirmed dead: never
 *    read after being stored, a real compiler-retained side effect of
 *    `fn_800BD990`'s call-site setup, not logic this function depends
 *    on), then calls the ALREADY-ESTABLISHED `fn_800BD990(dst, src, f32)`
 *    (game/fn_80092000.c/game/fn_800966BC.c's own confirmed 3-arg shape)
 *    - the dead vector's own stack address happens to still be live in
 *    the 3rd GPR at the call site but is not read by the callee, the
 *    SAME "leftover register, not a real argument" pattern this
 *    cluster's own `fn_800BC59C`/`fn_80134C74` sites already document.
 *    Sets `ctx->778 = 0xA` (a "phase" byte shared with fn_8000BAFC/
 *    fn_80008A8C's own use of the same field) and advances to state 1.
 *  - 1: accumulates `ctx->70C` by `dt`; once it exceeds `lbl_8029C900`,
 *    resolves a per-course keyframe-table entry via
 *    `ResolveRelOffsetEntry` (indexed through a small fixed 12-byte
 *    lookup table, `lbl_80164824`, by 2 as-yet-unnamed `ctx` byte
 *    fields) if `ctx->85F8` is non-NULL, storing the result at
 *    `ctx->85FC` and advancing to state 2; otherwise advances directly
 *    to state 3. Resets the timer either way.
 *  - 2: accumulates the SAME `ctx->70C` timer, scales it by
 *    `lbl_8029C914` into a "keyframe cursor" value, looks up the current
 *    keyframe record from `ctx->85FC` (stride 0x2C, index = cursor/11)
 *    and calls the ALREADY-ESTABLISHED `fn_801397D0(table, kind, f32*,
 *    f32)` (game/MaybeDrawScrollingNameBannerPair.c's own confirmed
 *    4-arg shape, same literal `kind=6`) to evaluate a 6-float
 *    position+angle output, writing the position into the active
 *    actor's own `+0x0/0x4/0x8` fields and the angles through
 *    `fn_801421E8` (game/BuildRotationMatrices.h's own established
 *    4-arg signature) into the actor's own `+0xC..+0x2C` 3x3 rotation
 *    submatrix (row-major scatter, skipping each row's own 4th/
 *    translation column - see this file's own top comment). Once the
 *    truncated cursor exceeds a per-keyframe threshold read from the
 *    current record, resets the timer and advances to state 3.
 *  - 3: accumulates `ctx->70C` again; once it reaches `lbl_8029C91C`
 *    advances to state 4. Confirmed via disasm: the real comparison is
 *    `>=` (`cror eq,gt,eq` synthesizing it from `fcmpo`), not `==` as
 *    m2c's own raw output rendered it - the same idiom this project has
 *    hit many times before.
 *  - 4: sets `ctx->778 = 6` and `ctx->8604 = 0.0f` (the SAME field
 *    game/fn_8000BAFC.c also clears to 0.0f) and returns 0 (done) -
 *    the only sub-state with its own explicit return; every other
 *    sub-state (and the implicit default for any out-of-range value)
 *    falls to the function's single trailing `return -1`.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check: fixed the 1
 * `cror`-combined float comparison (state 3's `>=`), hand-transcribed
 * the 1 dead paired-single delta-vector island m2c couldn't decode, and
 * corrected 2 call-argument shapes against this project's own already-
 * established real headers for `fn_800BD990`/`fn_801397D0` (m2c's own
 * raw output guessed several extra spurious trailing arguments from
 * leftover live registers at both call sites, per this cluster's own
 * recurring gotcha).
 *
 * NonMatching, 67.3% fuzzy match, byte-exact size (936 bytes) - correct
 * control flow/field offsets/branch conditions throughout (confirmed via
 * a full ground-truth disasm side-by-side: the leading pad-mask loop and
 * every switch-case's branch targets/instruction shapes exactly match
 * retail's own). The bulk of the remaining gap is a single extra
 * callee-saved GPR (retail keeps only 3 values - `ctx`/`mask`/`actor` -
 * live across the whole switch in r29/r30/r31; our compile spills a 4th
 * into r28), which cascades a 4-byte register-save/restore pair through
 * every subsequent instruction offset in the function - tried
 * reordering the leading locals' declaration order (ctx/count/player/
 * actor/mask, matching retail's own apparent computation order), no
 * effect. Not chased further given this function's size (0x3A8 bytes,
 * one of the largest states in this dispatch table) - a genuine
 * permuter/structural-rewrite candidate, not a quick win. `ctx`'s own
 * per-player/per-course sub-struct shapes kept as raw offset casts (real
 * field layout not independently confirmed), matching this cluster's
 * convention.
 */
s32 fn_800086E4(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 count = ctx[0xC];
    u8 *player = ctx;
    void *actor = *(void **) ((u8 *) g_actorManager + 0xC);
    u32 mask = 0;

    for (; count > 0; count--) {
        s8 slot = *(s8 *) (player + 0x91);
        if (slot != -1) {
            mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->trg;
        }
        player += 0xA0;
    }

    switch (ctx[2]) {
    case 0: {
        u8 kind = *(u8 *) ((u8 *) g_levelData + 0x85F0);
        s32 idx;

        if (kind == 0x1D) {
            idx = 0;
        } else if (kind == 0x1C) {
            idx = 4;
        } else {
            idx = (s32) (kind - 8) / 4;
        }

        switch (idx) {
        case 0:
            g_textClearColor = 0x1D8832FF;
            break;
        case 2:
            g_textClearColor = 0x9F9799FF;
            break;
        case 3:
            g_textClearColor = 0x2F4CB9FF;
            break;
        }

        *(u8 *) ((u8 *) actor + 0x2F0) = 0;

        /* Genuinely dead paired-single position-delta vector - see this
         * file's own top comment. Hand-transcribed from disasm, m2c
         * can't decode ps_sub/psq_l. */
        {
            f32 sp10[3];
            register f32 ps_a, ps_b;
            register f32 *pA = (f32 *) (ctx + 0x2D0);
            register f32 *pB = (f32 *) (ctx + 0x2DC);
            register f32 *pC = (f32 *) (ctx + 0x2E4);
            register f32 *pD = (f32 *) (ctx + 0x2D8);
            register f32 *pOut = sp10;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l    ps_a, 0(pB), 0, 0
                psq_l    ps_b, 0(pA), 0, 0
                ps_sub   ps_a, ps_a, ps_b
                psq_st   ps_a, 0(pOut), 0, 0
                psq_l    ps_a, 0(pC), 1, 0
                psq_l    ps_b, 0(pD), 1, 0
                ps_sub   ps_a, ps_a, ps_b
                psq_st   ps_a, 8(pOut), 1, 0
            }
#endif // clang-format on
            fn_800BD990(actor, ctx + 0x2D0, lbl_8029C918);
        }

        ctx[0x778] = 0xA;
        ctx[2] = 1;
        break;
    }

    case 1: {
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;

        if (*(f32 *) (ctx + 0x70C) > lbl_8029C900) {
            void **table = *(void ***) (ctx + 0x85F8);

            if (table != NULL) {
                u8 group = ctx[0x2CE];
                u8 sub = ctx[0x2CF];
                u8 idx = ((u8 *) lbl_80164824)[group * 3 + sub];
                void *entry = table[idx];
                void *mgr44 = *(void **) ((u8 *) g_actorManager + 0x44);

                *(s32 **) (ctx + 0x85FC) =
                    (s32 *) ResolveRelOffsetEntry((s32) mgr44, (s32) entry);
                ctx[2] = 2;
            } else {
                ctx[2] = 3;
            }
            *(f32 *) (ctx + 0x70C) = lbl_8029C8D8;
        }

        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;
    }

    case 2: {
        s32 *table = *(s32 **) (ctx + 0x85FC);
        s16 raw;
        s16 quotient;
        u8 *record;
        s16 threshold;
        f32 out[6];
        Mtx44 mtx;
        f32 scaledTimer;
        s32 truncated;

        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        scaledTimer = lbl_8029C914 * *(f32 *) (ctx + 0x70C);

        raw = (s16) (*table);
        quotient = raw / 11;
        record = (u8 *) (table + 1) + quotient * 0x2C;
        threshold = (s16) (*(s32 *) (record - 0x14));

        fn_801397D0(&quotient, 6, out, scaledTimer);

        *(f32 *) ((u8 *) actor + 0x0) = out[0];
        *(f32 *) ((u8 *) actor + 0x4) = out[1];
        *(f32 *) ((u8 *) actor + 0x8) = out[2];

        fn_801421E8(mtx, out[3], out[4], out[5]);

        *(f32 *) ((u8 *) actor + 0xC) = mtx[0][0];
        *(f32 *) ((u8 *) actor + 0x10) = mtx[0][1];
        *(f32 *) ((u8 *) actor + 0x14) = mtx[0][2];
        *(f32 *) ((u8 *) actor + 0x18) = mtx[1][0];
        *(f32 *) ((u8 *) actor + 0x1C) = mtx[1][1];
        *(f32 *) ((u8 *) actor + 0x20) = mtx[1][2];
        *(f32 *) ((u8 *) actor + 0x24) = mtx[2][0];
        *(f32 *) ((u8 *) actor + 0x28) = mtx[2][1];
        *(f32 *) ((u8 *) actor + 0x2C) = mtx[2][2];

        truncated = (s32) scaledTimer;
        if (truncated > threshold) {
            *(f32 *) (ctx + 0x70C) = lbl_8029C8D8;
            ctx[2] = 3;
        }

        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;
    }

    case 3:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029C91C || (mask & 0xF00)) {
            ctx[2] = 4;
        }
        break;

    case 4:
        ctx[0x778] = 6;
        *(f32 *) (ctx + 0x8604) = lbl_8029C8D8;
        return 0;
    }

    return -1;
}
