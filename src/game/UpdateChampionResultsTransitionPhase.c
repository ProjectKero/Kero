#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/GameSystem.h"
#include "game/BuildRotationMatrices.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/fn_801397D0.h"
#include "game/SetupAimTrailMarker.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* fn_801397D0's real 4-arg call shape confirmed via this function's own
 * single call site below (kind literal 6 matches game/MaybeDrawScrollingNameBannerPair.c's
 * own established 4-arg fn_801397D0(table, kind, out2, param) call, same
 * literal `6` "kind"). */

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
 * @note Match: 83.10%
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
 * players' pads" loop already documented in game/AdvanceChampionTurn.c's own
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
 *    game/SetupLevelStateTurn.c sets to 1 when it spawns a fresh aim-preview
 *    actor - cleared here to hide/deactivate it), computes a paired-
 *    single position-delta vector into a stack Vec3 (hand-transcribed
 *    from disasm, m2c can't decode `ps_sub`/`psq_l`), then calls
 *    `SetupAimTrailMarker(marker, refPos, dirVec, height)` (game/SetupAimTrailMarker.c's
 *    own real 4-argument signature, confirmed via that function's own
 *    ground-truth disasm), passing the active actor as `marker`,
 *    `ctx+0x2D0` as `refPos`, the just-computed stack delta as `dirVec`,
 *    and `lbl_8029C918` as `height`. UPDATE: this stack delta vector is
 *    NOT dead - a prior pass here mischaracterized it as a "leftover
 *    register, not a real argument" (this cluster's own
 *    `InitPadTriggerPopupRecord`/`fn_80134C74` pattern) before `SetupAimTrailMarker` itself
 *    had been decompiled; its real body forwards this exact vector into
 *    `fn_80140DE4` as a genuine normalize input, producing a live result
 *    written into the actor's own struct.
 *    Sets `ctx->778 = 0xA` (a "phase" byte shared with SetupLevelStateTurn/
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
 *    game/SetupLevelStateTurn.c also clears to 0.0f) and returns 0 (done) -
 *    the only sub-state with its own explicit return; every other
 *    sub-state (and the implicit default for any out-of-range value)
 *    falls to the function's single trailing `return -1`.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check: fixed the 1
 * `cror`-combined float comparison (state 3's `>=`), hand-transcribed
 * the 1 paired-single delta-vector island m2c couldn't decode (a real,
 * live `SetupAimTrailMarker` argument, not dead - see this file's own
 * state-0 writeup above), and corrected 2 call-argument shapes against
 * this project's own already-established real headers for
 * `SetupAimTrailMarker`/`fn_801397D0` (m2c's own raw output guessed
 * several extra spurious trailing arguments from leftover live
 * registers at both call sites, per this cluster's own recurring
 * gotcha).
 *
 * UPDATED 2026-09-10: found+fixed 4 real bugs via a full elfutil.py rawdiff
 * audit (raw_bytes_match word-diffs 222 -> 167; fuzzy_match_percent
 * 67.3% -> 82.7%; compiled size 936 (byte-exact but wrong content) -> 924,
 * 12 bytes short of retail's real 936):
 * 1) The pad-mask accumulation loop OR'd `->trg` (offset 0x8) - retail's
 *    disasm reads offset 0x4 (`->held`) instead. Unlike the structurally
 *    identical loop in game/AdvanceChampionTurn.c (confirmed via THAT file's own
 *    disasm to genuinely use `->trg`), this function's real retail
 *    instruction is `lwz r0, 0x4(r3)`, not 0x8 - a real, function-specific
 *    field choice, not a shared-idiom transcription slip.
 * 2) `quotient = raw / 11` (state 2's keyframe-index division) used signed
 *    division (`mulhw`+`srawi`+`srwi`+`add` sign-correction) - retail's
 *    disasm is the simpler unsigned-division magic sequence (`mulhwu`+
 *    `srwi`, no correction terms), reproduced by casting the dividend to
 *    `(u32)` before dividing (a `(u16)` cast alone does NOT reproduce this -
 *    tried first, only changes the load's extsh to clrlwi while the
 *    division itself stays signed, still wrong).
 * 3) The `kind==0x1D`/`kind==0x1C`/else if/else-if chain compiled as
 *    sequential equality tests - retail's real disasm is a switch-style
 *    range-check shape (`cmpwi 0x1D; beq; bge default; cmpwi 0x1C; bge
 *    case; b default`), reproduced by writing a real `switch` (case 0x1C
 *    declared before case 0x1D - declaration order controls which case
 *    body lands at the lower address in this range-check shape; the
 *    default order regressed 3 branch targets vs retail's real layout).
 * 4) The 9-word rotation-submatrix scatter (`mtx[i][j]` -> `actor+0xC..
 *    +0x2C`) used `f32`/`lfs`+`stfs` - retail's disasm is a pure bit-pattern
 *    copy via `u32`/`lwz`+`stw`, no float-pipe instructions at all for this
 *    whole block (the position scatter 3 lines above it, `out[0..2]` ->
 *    `actor+0x0/0x4/0x8`, correctly stays `f32` on both sides - only the
 *    matrix block was wrong).
 *
 * Also eliminated the previously-documented extra callee-saved GPR (r28):
 * `quotient`/`threshold` are now a real adjacent 2-element `s16` stack pair
 * (`buf[0]`/`buf[1]`, aliased via `#define` for readability) instead of 2
 * independent locals - matching retail's own real stack layout (`threshold`
 * is stored straight to sp+0xA right after its load and never held live in
 * a register, confirmed via disasm) and removing the register-pressure
 * source that previously forced a 4th callee-saved register beyond
 * retail's real 3 (`ctx`/`mask`/`actor` in r29/r30/r31 on both sides now,
 * modulo which physical register number each gets - a pure tie-break).
 *
 * Remaining gap: pure register-NUMBER tie-breaks throughout (r29/r30/r31
 * assigned to ctx/mask/actor in a different order than retail, cascading
 * through every field access), plus a 2-load/2-store-then-pair-of-stores
 * scheduling difference in the tail of the matrix-scatter block (retail
 * batches 2 `lwz`s before its 2 `stw`s in a couple of spots; ours is
 * strictly load-then-store per word) - not chased further, no C-level
 * restructuring found that reproduces retail's exact pairing without
 * regressing elsewhere. `ctx`'s own per-player/per-course sub-struct
 * shapes kept as raw offset casts (real field layout not independently
 * confirmed), matching this cluster's convention.
 */
s32 UpdateChampionResultsTransitionPhase(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 count = ctx[0xC];
    u8 *player = ctx;
    void *actor = g_actorManager->primaryWidget;
    u32 mask = 0;

    for (; count > 0; count--) {
        s8 slot = *(s8 *) (player + 0x91);
        if (slot != -1) {
            /* BUG FIX: unlike the structurally-identical loop in
             * game/AdvanceChampionTurn.c (which ORs `->trg`, confirmed via that
             * file's own disasm at offset 0x8), retail's disasm HERE reads
             * offset 0x4 (`held`), not 0x8 (`trg`) - confirmed via
             * tools/elfutil.py diff (`lwz r0, 0x4(r3)` vs the sibling's
             * `lwz r0, 0x8(r3)`). A real, function-specific field choice,
             * not a transcription slip. */
            mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->held;
        }
        player += 0xA0;
    }

    switch (ctx[2]) {
    case 0: {
        u8 kind = *(u8 *) ((u8 *) g_levelData + 0x85F0);
        s32 idx;

        switch (kind) {
        case 0x1C:
            idx = 4;
            break;
        case 0x1D:
            idx = 0;
            break;
        default:
            idx = (s32) (kind - 8) / 4;
            break;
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

        /* Real 4th argument to SetupAimTrailMarker below (its own `dirVec`
         * param, r5) - NOT dead: SetupAimTrailMarker forwards this exact stack
         * vector whole into fn_80140DE4 as a real normalize input,
         * writing a live result into `actor+0x18` that later feeds its
         * own perpendicular-vector computation at `actor+0xc` - see
         * game/SetupAimTrailMarker.c's own top comment for the full ground-truth
         * disasm writeup. (This file's own top comment previously
         * mischaracterized this as a dead "leftover register" value -
         * corrected here once SetupAimTrailMarker itself was decompiled and its
         * real body confirmed the 3rd GPR argument IS read.) Hand-
         * transcribed from disasm, m2c can't decode ps_sub/psq_l. */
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
            SetupAimTrailMarker(actor, ctx + 0x2D0, sp10, lbl_8029C918);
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
                void *mgr44 = g_actorManager->eventRecords;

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
        /* real retail stack layout: quotient/threshold are 2 adjacent s16
         * scratch slots (sp+0x8/sp+0xA, confirmed via disasm - `threshold`
         * is stored directly to sp+0xA right after its load, never held in
         * a dedicated register, unlike this function's own previous plain-
         * local version which forced an extra callee-saved GPR (r28) to
         * keep it alive through to the later `truncated > threshold`
         * check). */
        s16 buf[2];
        u8 *record;
        f32 out[6];
        Mtx44 mtx;
        f32 scaledTimer;
        s32 truncated;
#define quotient buf[0]
#define threshold buf[1]

        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        scaledTimer = lbl_8029C914 * *(f32 *) (ctx + 0x70C);

        raw = (s16) (*table);
        quotient = (u32) raw / 11;
        record = (u8 *) (table + 1) + quotient * 0x2C;
        threshold = (s16) (*(s32 *) (record - 0x14));

        fn_801397D0(&buf[0], 6, out, scaledTimer);

        *(f32 *) ((u8 *) actor + 0x0) = out[0];
        *(f32 *) ((u8 *) actor + 0x4) = out[1];
        *(f32 *) ((u8 *) actor + 0x8) = out[2];

        fn_801421E8(mtx, out[3], out[4], out[5]);

        /* BUG FIX: retail copies these 9 rotation-submatrix words as raw
         * u32 (lwz/stw), not f32 (lfs/stfs) - confirmed via disasm (no
         * float-pipe instructions at all for this whole block). A pure
         * bit-pattern copy, not floating-point motion. */
        *(u32 *) ((u8 *) actor + 0xC) = *(u32 *) &mtx[0][0];
        *(u32 *) ((u8 *) actor + 0x10) = *(u32 *) &mtx[0][1];
        *(u32 *) ((u8 *) actor + 0x14) = *(u32 *) &mtx[0][2];
        *(u32 *) ((u8 *) actor + 0x18) = *(u32 *) &mtx[1][0];
        *(u32 *) ((u8 *) actor + 0x1C) = *(u32 *) &mtx[1][1];
        *(u32 *) ((u8 *) actor + 0x20) = *(u32 *) &mtx[1][2];
        *(u32 *) ((u8 *) actor + 0x24) = *(u32 *) &mtx[2][0];
        *(u32 *) ((u8 *) actor + 0x28) = *(u32 *) &mtx[2][1];
        *(u32 *) ((u8 *) actor + 0x2C) = *(u32 *) &mtx[2][2];

        truncated = (s32) scaledTimer;
        if (truncated > threshold) {
            *(f32 *) (ctx + 0x70C) = lbl_8029C8D8;
            ctx[2] = 3;
        }

        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;
#undef quotient
#undef threshold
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
