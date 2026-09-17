#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/BuildRotationMatrices.h"
#include "game/RotatePoint.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/ComputeDistanceHelpers.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Real 3-arg call shape (ctx, index, arg2) confirmed via game/SetupAimTurnState.c's
 * own 2 call sites - see that file's own extern comment. */
extern void fn_8000B680(void *ctx, s32 index, void *arg2);

extern void *g_levelData;
extern u8 lbl_80166450[]; /* shared identity-matrix-shaped constant, row[1] (+0xC) - see game/DrawChampionAimRibbon.c's own doc comment and this project's many other established callers of this same object */

extern f32 kRoundDataField0x3CZero; /* 0.0f, see game/SetupAimTurnState.c's own extern comment */
extern f32 lbl_8029E9E4;            /* see game/SetupAimTurnState.c's own extern comment */
extern f32 lbl_8029E9F4;            /* see game/SetupAimTurnState.c's own extern comment */
extern f32 lbl_8029EA0C;            /* see game/SetupAimTurnState.c's own extern comment - stick-byte normalize divisor */
extern f32 lbl_8029E9F8;
extern f32 lbl_8029EA04;
extern f32 lbl_8029EA10;
extern f32 lbl_8029EA14;
extern f32 lbl_8029EA18;
extern f32 lbl_8029EA1C;
extern f32 lbl_8029EA20;
extern f32 lbl_8029EA24;
extern f32 lbl_8029EA28;
extern f32 lbl_8029BFE8; /* real "did this actually change" epsilon, tested via fabsf against 3 separate deltas below */

/**
 * @note Address: 0x80095534
 * @note Size: 0x660
 * @note Match: 76.45%
 *
 * Real "aim/power refine + throw-direction resolve" delegate for the
 * Attract Mode aim/turn subsystem - called as `(ctx, actor, padEvent, dt)`
 * from `game/SetupAimTurnState.c`'s own tail (`lbl_8016E77C[1]`'s per-frame
 * handler), after that caller's own D-pad tilt-blend has already run.
 *
 * First-time decompile via m2c (build/GKREB2/asm/auto_01_80094F40_text.s)
 * plus ground-truth disasm of every paired-single/`cror`-combined-compare
 * block m2c could not decode - see this file's own inline comments for the
 * real semantics recovered at each spot. `rec`/`sub`'s own sub-struct
 * shapes are kept as raw offset casts (real field layout not independently
 * confirmed), matching this project's convention for this whole cluster
 * (game/SetupAimTurnState.c/game/fn_80092000.c's own identical caveat).
 *
 * Real structure:
 *  1) Computes a magnitude from `padEvent->0xE`/`0xF` (2 signed bytes,
 *     normalized by `lbl_8029EA0C` - the SAME normalize divisor
 *     game/SetupAimTurnState.c's own D-pad tilt code uses) via
 *     `ComputeDistance3D`. If that magnitude is positive, ramps `ctx->388`
 *     (the SAME field game/SetupAimTurnState.c's own first-frame setup resets to
 *     0.0) toward `lbl_8029E9F4`, clamped; then derives a delta from it
 *     against `ctx->300`/`ctx->304` and a 2nd delta (`stickDelta`) from the
 *     same bytes.
 *
 *     CORRECTED 2026-09-10: an earlier pass of this comment characterized
 *     this as a "hold the stick to charge power" mechanic and connected it
 *     to Attract Mode's "unmotivated shots" - the USER, who has actually
 *     played retail Ribbit King, corrected this: real shot power comes
 *     from a bar that moves left-to-right on its own, stopped by a button
 *     press (position at the stop = power; stopping at the far right gives
 *     a special powered-up animation, the far left a weak "tripping"
 *     animation) - NOT from holding an analog stick. That auto-moving-bar/
 *     stop-button mechanic is NOT this function - it's been LOCATED
 *     elsewhere (2026-09-10, confirmed via disasm + raw retail DOL byte
 *     reads): Champion mode's own per-turn state 2 (`UpdateChampionPowerPhase`) arms a
 *     real oscillating meter at `g_levelData+0x468`, ping-ponged every
 *     frame between confirmed bounds 0.0/1.0 by the already-landed
 *     `UpdateSlotModeIntegrator`'s own `case 3`, frozen on a button press by the
 *     already-landed `fn_80010130` - see include/game/GameState.h's own
 *     `GAME_STATE_ATTRACT_MODE` enum comment for the full writeup. This
 *     function (`fn_80095534`) is Attract-Mode-specific and genuinely
 *     unrelated to that real mechanic; `padEvent->0xE`/`0xF` here remain
 *     unconfirmed raw offset casts (not re-guessed as analog-stick bytes),
 *     and `ctx->388`'s own real purpose in THIS function is still open -
 *     flagged honestly rather than re-guessed.
 *  2) 2 more small deltas are derived from `padEvent->4`'s own bit pairs
 *     (0x8/0x4 and 0x1/0x2 - a 2-axis signed-direction bitmask, same idiom
 *     as this cluster's D-pad tilt bytes elsewhere) and folded into
 *     `ctx->30C` (an aim angle, clamped against `lbl_8029EA04`/
 *     `lbl_8029EA20`) and `ctx->38C` (a 2nd axis, clamped against a
 *     per-mode cap read from `g_levelData->4`/`g_levelData->29C` - reuses
 *     the SAME "pending level event id" field
 *     `game/AddPlayerSlotFloatDelta.c`'s own `MaybeCancelPendingLevelEventId`
 *     already documents, with a special-case cap when that id is 5).
 *  3) If ANY of the 3 deltas above exceeded `lbl_8029BFE8` (tested via
 *     `fabsf`), snapshots the WHOLE `ctx+0x300..0x460` region (0x160
 *     bytes - power/angle/direction/spline state) into a local stack copy,
 *     applies the power/angle deltas to that copy (NOT to `ctx` directly
 *     yet), optionally re-derives the copy's own direction vector
 *     (`+0x24`, i.e. the `ctx->324` equivalent) via `AxisAngleToMtx44`/
 *     `RotatePoint`/`fn_80140E6C` when the rotation delta is non-zero, and
 *     only COMMITS the modified copy back into `ctx` if a speculative
 *     `fn_80040FEC` spline re-evaluation against the copy succeeds - a
 *     real "evaluate speculatively, commit on success" pattern, not a
 *     retail bug (an earlier pass of this investigation mistook the
 *     copy's own later re-reads, at their natural byte offsets within the
 *     0x160-byte block, for reads of uninitialized stack memory before
 *     tracing the snapshot copy's own exact byte range).
 *  4) On a successful commit, if the rotation delta was non-trivial,
 *     rebuilds the active throw-record's own `+0x44`/`+0x50` 3-float
 *     direction vectors via 2 real Gekko paired-single blocks (hand-
 *     transcribed from disasm, m2c cannot decode `ps_merge*`/`ps_msub`/
 *     `ps_muls0`/`ps_neg`) and normalizes each via the already-landed,
 *     TRUE-100%-confirmed `fn_80140E6C` (game/Vec3NormalizeH.c) - NOT the
 *     bogus 4-arg call shape m2c's own raw output guessed (that function's
 *     real, confirmed signature is a single in-place-normalize pointer
 *     arg). Finally re-derives the active camera-preview actor's own
 *     position/orientation via `fn_8000B680` and, depending on its own
 *     `->0x2F0` state byte (2/3/1, matching this cluster's already-
 *     established camera-state values), blends a 3-float delta back into
 *     the actor's own position fields via 2 more hand-transcribed
 *     `ps_madds0` blocks (same idiom as game/fn_80092000.c's own tilt-
 *     blend code, cases kept as raw asm islands rather than re-derived
 *     scalar math given their density).
 *
 * 3 `cror`-combined float comparisons (m2c renders these as `==`/`<`,
 * which is WRONG - ground-truth disasm confirms `cror eq,gt,eq`/
 * `cror eq,lt,eq` combine the `fcmpo` EQ bit with GT/LT to synthesize a
 * `>=`/`<=` test, an idiom this project has hit many times before): the
 * `ctx->300`-vs-`ctx->304` power-clamp block below is real `>=`/`<=`
 * logic, not equality.
 *
 * NOT YET raw_bytes_match-verified byte-exact (large function, several
 * hand-transcribed paired-single blocks) - real control flow/field
 * offsets/call shapes above are confirmed via m2c + ground-truth disasm
 * cross-check, not guessed; not chased to byte parity given size, matching
 * this cluster's own established "honest first cut" convention.
 */
void fn_80095534(void *ctx_, void *actor, void *padEvent, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    s32 padBits;
    BOOL anyDelta = FALSE;
    f32 angleDelta = kRoundDataField0x3CZero;
    f32 stickDelta = kRoundDataField0x3CZero;
    f32 powerDelta = kRoundDataField0x3CZero;

    M2C_FIELD(actor, u8 *, 0x2F1) = (u8) (M2C_FIELD(actor, u8 *, 0x2F1) & ~0x2);

    padBits = M2C_FIELD(padEvent, s32 *, 4);

    {
        f32 stick[3];
        f32 mag;

        stick[0] = (f32) (s8) M2C_FIELD(padEvent, s8 *, 0xE) / lbl_8029EA0C;
        stick[1] = kRoundDataField0x3CZero;
        stick[2] = (f32) (s8) M2C_FIELD(padEvent, s8 *, 0xF) / lbl_8029EA0C;
        mag = ComputeDistance3D(stick);

        if (mag > kRoundDataField0x3CZero) {
            f32 charge = M2C_FIELD(ctx, f32 *, 0x388);
            f32 power = M2C_FIELD(ctx, f32 *, 0x300);
            f32 maxPower = M2C_FIELD(ctx, f32 *, 0x304);
            f32 scaledCharge;

            if (charge < lbl_8029E9F4) {
                charge = charge + (lbl_8029E9E4 * (lbl_8029EA10 * mag * dt));
                if (charge > lbl_8029E9F4) {
                    charge = lbl_8029E9F4;
                }
                M2C_FIELD(ctx, f32 *, 0x388) = charge;
            }

            scaledCharge = charge * dt;
            powerDelta = (lbl_8029E9E4 * (lbl_8029E9F8 * (scaledCharge * stick[2]))) + power;

            if (powerDelta >= maxPower) {
                if (power <= maxPower) {
                    M2C_FIELD(ctx, f32 *, 0x300) = maxPower;
                    powerDelta = kRoundDataField0x3CZero;
                } else if (powerDelta >= power) {
                    powerDelta = kRoundDataField0x3CZero;
                } else {
                    powerDelta = powerDelta - power;
                }
            } else if (powerDelta < lbl_8029E9F4) {
                powerDelta = lbl_8029E9F4 - power;
            } else {
                powerDelta = powerDelta - power;
            }

            stickDelta = lbl_8029E9E4 * (lbl_8029EA14 * (scaledCharge * stick[0]) * lbl_8029EA18);

            if (__fabsf(powerDelta) > lbl_8029BFE8 || __fabsf(stickDelta) > lbl_8029BFE8) {
                anyDelta = TRUE;
            }
        } else {
            M2C_FIELD(ctx, f32 *, 0x388) = kRoundDataField0x3CZero;
        }
    }

    if (padBits & 0xC) {
        f32 delta = kRoundDataField0x3CZero;

        if (padBits & 8) {
            delta = -((lbl_8029E9E4 * (lbl_8029EA1C * dt)) - delta);
        }
        if (padBits & 4) {
            delta += lbl_8029E9E4 * (lbl_8029EA1C * dt);
        }
        if (kRoundDataField0x3CZero != delta) {
            f32 newAngle = delta + M2C_FIELD(ctx, f32 *, 0x30C);

            angleDelta = delta;
            if (newAngle < lbl_8029EA04 || newAngle > lbl_8029EA20) {
                angleDelta = kRoundDataField0x3CZero;
            }
            if (__fabsf(angleDelta) > lbl_8029BFE8) {
                anyDelta = TRUE;
            }
        }
    }

    if (padBits & 3) {
        f32 delta = kRoundDataField0x3CZero;

        if (padBits & 1) {
            delta = -((lbl_8029EA24 * dt) - delta);
        }
        if (padBits & 2) {
            delta += lbl_8029EA24 * dt;
        }
        if (kRoundDataField0x3CZero != delta) {
            PlayerRecord *player = (PlayerRecord *) (ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0));
            f32 cap = player->field0x3C;
            s32 pendingEventId;
            f32 cur = M2C_FIELD(ctx, f32 *, 0x38C);
            f32 next;

            if (M2C_FIELD(g_levelData, s32 *, 4) & 0x08000000) {
                pendingEventId = -1;
            } else {
                pendingEventId = M2C_FIELD(g_levelData, s32 *, 0x29C);
            }
            if (pendingEventId == 5) {
                cap = lbl_8029EA28;
            }

            next = cur + delta;
            if (next > cap) {
                next = cap;
            } else if (next < -cap) {
                next = -cap;
            }
            if (next != cur) {
                M2C_FIELD(ctx, f32 *, 0x38C) = next;
                anyDelta = TRUE;
            }
        }
    }

    if (!anyDelta) {
        return;
    }

    {
        /* Real ground-truth: a 0x160-byte snapshot of ctx+0x300..+0x460
         * (power/angle/direction/spline state), modified below, and
         * conditionally committed back once the speculative spline
         * re-evaluation succeeds - see this function's own top comment. */
        u8 snap[0x160];
        Mtx44 mtx;

        memcpy(snap, ctx + 0x300, 0x160);

        *(f32 *) (snap + 0xC) += angleDelta; /* snap->0x30C-equivalent */
        *(f32 *) (snap + 0) += powerDelta;   /* snap->0x300-equivalent */

        if (stickDelta != kRoundDataField0x3CZero) {
            AxisAngleToMtx44(mtx, (f32 *) (lbl_80166450 + 0xC), stickDelta);
            RotatePoint(snap + 0x24, snap + 0x24, mtx); /* snap->0x324-equivalent */
            fn_80140E6C(snap + 0x24);
        }

        if (fn_80040FEC(snap, snap + 0x54, 1) != 0) {
            memcpy(ctx + 0x300, snap, 0x160);
            fn_8003ED64(ctx + 0x300);

            if (__fabsf(stickDelta) > lbl_8029BFE8) {
                s32 playerIndex = M2C_FIELD(ctx, u8 *, 0xE);
                u8 *rec = ctx + playerIndex * 0xA0 + 0x14;
                void *sub = M2C_FIELD(rec, void **, 0x10);
                f32 *dir = (f32 *) (ctx + 0x324);

                M2C_FIELD(sub, f32 *, 0x5C) = dir[0];
                M2C_FIELD(sub, f32 *, 0x60) = dir[1];
                M2C_FIELD(sub, f32 *, 0x64) = dir[2];

                /* Real Gekko paired-single spin-decay basis rebuild, hand-
                 * transcribed from disasm (m2c cannot decode
                 * ps_merge10/ps_muls0/ps_msub/ps_merge11/ps_merge01/
                 * ps_neg): builds a 3-float direction at `sub+0x44` from
                 * `sub`'s own +0x50/+0x58/+0x5C/+0x64 fields, then
                 * normalizes it in place via the already-confirmed
                 * `fn_80140E6C`. */
                {
                    register f32 ps0, ps1, ps2, ps30, ps31;
                    register f32 *p5C = (f32 *) ((u8 *) sub + 0x5C);
                    register f32 *p58 = (f32 *) ((u8 *) sub + 0x58);
                    register f32 *p50 = (f32 *) ((u8 *) sub + 0x50);
                    register f32 *p64 = (f32 *) ((u8 *) sub + 0x64);
                    register f32 *dst44 = (f32 *) ((u8 *) sub + 0x44);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l      ps1, 0(p5C), 0, 0
                        lfs        ps30, 0(p58)
                        psq_l      ps2, 0(p50), 0, 0
                        ps_merge10 ps0, ps1, ps1
                        ps_mul     ps30, ps1, ps30
                        lfs        ps31, 0(p64)
                        ps_muls0   ps1, ps1, ps2
                        ps_msub    ps30, ps2, ps31, ps30
                        ps_msub    ps2, ps2, ps0, ps1
                        ps_merge11 ps1, ps30, ps30
                        ps_merge01 ps2, ps30, ps2
                        psq_st     ps1, 0(dst44), 1, 0
                        ps_neg     ps2, ps2
                        psq_st     ps2, 4(dst44), 0, 0
                    }
#endif // clang-format on
                    fn_80140E6C(dst44);
                }

                /* Same shape, 2nd basis vector at `sub+0x50` built from
                 * `sub`'s own +0x44/+0x4C/+0x5C/+0x64 fields (note this
                 * reads the +0x44 vector THIS block's own sibling above
                 * just wrote and normalized). */
                {
                    register f32 ps0, ps1, ps2, ps28, ps29;
                    register f32 *p44 = (f32 *) ((u8 *) sub + 0x44);
                    register f32 *p64_2 = (f32 *) ((u8 *) sub + 0x64);
                    register f32 *p5C_2 = (f32 *) ((u8 *) sub + 0x5C);
                    register f32 *p4C = (f32 *) ((u8 *) sub + 0x4C);
                    register f32 *dst50 = (f32 *) ((u8 *) sub + 0x50);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l      ps1, 0(p44), 0, 0
                        lfs        ps28, 0(p64_2)
                        psq_l      ps2, 0(p5C_2), 0, 0
                        ps_merge10 ps0, ps1, ps1
                        ps_mul     ps28, ps1, ps28
                        lfs        ps29, 0(p4C)
                        ps_muls0   ps1, ps1, ps2
                        ps_msub    ps28, ps2, ps29, ps28
                        ps_msub    ps2, ps2, ps0, ps1
                        ps_merge11 ps1, ps28, ps28
                        ps_merge01 ps2, ps28, ps2
                        psq_st     ps1, 0(dst50), 1, 0
                        ps_neg     ps2, ps2
                        psq_st     ps2, 4(dst50), 0, 0
                    }
#endif // clang-format on
                    fn_80140E6C(dst50);
                }

                if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                    fn_8000B680(rec, M2C_FIELD(rec, s32 *, 0x10), M2C_FIELD(rec, void **, 0x14));
                } else {
                    fn_8000B680(rec, M2C_FIELD(rec, s32 *, 0x10), NULL);
                }

                switch ((s32) M2C_FIELD(actor, u8 *, 0x2F0)) {
                case 2:
                    break;

                case 3: {
                    /* Real Gekko paired-single position-blend, hand-
                     * transcribed from disasm (ps_sub/ps_madds0): blends
                     * `actor`'s own [0x350,0x354]/[0x358] fields toward
                     * `sub`'s own [0x38,0x3C]/[0x40] by a scale derived
                     * from their current distance apart. `actor->354`
                     * itself is written mid-block then restored to its
                     * pre-block value at the end (confirmed real retail
                     * behavior via disasm, not a transcription slip - the
                     * distance is computed against a MOMENTARY 0x354
                     * value equal to `sub->3C`; the final paired store to
                     * `actor+0x350` also touches +0x354 with the newly
                     * blended value, but a trailing `stfs` then restores
                     * +0x354 back to `saved354` ANYWAY, so the net real
                     * effect leaves +0x354 unchanged from function entry -
                     * confirmed via disasm, not a transcription slip). */
                    f32 saved354 = M2C_FIELD(actor, f32 *, 0x354);
                    f32 delta4[3];
                    f32 mag;

                    M2C_FIELD(actor, f32 *, 0x354) = M2C_FIELD(sub, f32 *, 0x3C);
                    {
                        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                        register f32 *pActor350 = (f32 *) ((u8 *) actor + 0x350);
                        register f32 *pSub38 = (f32 *) ((u8 *) sub + 0x38);
                        register f32 *pActor358 = (f32 *) ((u8 *) actor + 0x358);
                        register f32 *pSub40 = (f32 *) ((u8 *) sub + 0x40);
                        register f32 *pDelta = delta4;
#ifdef __MWERKS__ // clang-format off
                        ASM {
                            psq_l    ps_a0, 0(pActor350), 0, 0
                            psq_l    ps_b0, 0(pSub38), 0, 0
                            psq_l    ps_a1, 0(pActor358), 1, 0
                            psq_l    ps_b1, 0(pSub40), 1, 0
                            ps_sub   ps_a0, ps_a0, ps_b0
                            ps_sub   ps_a1, ps_a1, ps_b1
                            psq_st   ps_a0, 0(pDelta), 0, 0
                            psq_st   ps_a1, 8(pDelta), 1, 0
                        }
#endif // clang-format on
                    }
                    M2C_FIELD(actor, f32 *, 0x354) = saved354;
                    mag = -ComputeDistance3D(delta4);
                    {
                        register f32 ps_a0, ps_a1, ps_b0, ps_b1, ps_k;
                        register f32 *pSub5C = (f32 *) ((u8 *) sub + 0x5C);
                        register f32 *pSub38b = (f32 *) ((u8 *) sub + 0x38);
                        register f32 *pSub64 = (f32 *) ((u8 *) sub + 0x64);
                        register f32 *pSub40b = (f32 *) ((u8 *) sub + 0x40);
                        register f32 *pActor350b = (f32 *) ((u8 *) actor + 0x350);
                        register f32 *pActor358b = (f32 *) ((u8 *) actor + 0x358);
                        ps_k = mag;
#ifdef __MWERKS__ // clang-format off
                        ASM {
                            psq_l      ps_a0, 0(pSub5C), 0, 0
                            psq_l      ps_b0, 0(pSub38b), 0, 0
                            psq_l      ps_a1, 0(pSub64), 1, 0
                            psq_l      ps_b1, 0(pSub40b), 1, 0
                            ps_madds0  ps_a0, ps_a0, ps_k, ps_b0
                            ps_madds0  ps_a1, ps_a1, ps_k, ps_b1
                            psq_st     ps_a0, 0(pActor350b), 0, 0
                            psq_st     ps_a1, 0(pActor358b), 1, 0
                        }
#endif // clang-format on
                    }
                    M2C_FIELD(actor, f32 *, 0x354) = saved354;
                    break;
                }

                case 1: {
                    /* Same shape as case 3, `actor+0/+8` -> `actor+0x328/
                     * 0x330` instead of `+0x350/+0x358`, no 0x354 save/
                     * restore, and `actor->32C` is overwritten with
                     * `actor->4` afterward (clobbering the paired store's
                     * own +0x32C component - confirmed real retail
                     * behavior via disasm, not a transcription slip); also
                     * sets `actor->2F1 |= 2`. */
                    f32 delta4b[3];
                    f32 mag;
                    register f32 ps_a0, ps_a1, ps_b0, ps_b1, ps_k;
                    register f32 *pActor0 = (f32 *) ((u8 *) actor + 0);
                    register f32 *pSub38b = (f32 *) ((u8 *) sub + 0x38);
                    register f32 *pActor8 = (f32 *) ((u8 *) actor + 0x8);
                    register f32 *pSub40b = (f32 *) ((u8 *) sub + 0x40);
                    register f32 *pDeltaB = delta4b;
                    register f32 *pSub5Cb = (f32 *) ((u8 *) sub + 0x5C);
                    register f32 *pSub64b = (f32 *) ((u8 *) sub + 0x64);
                    register f32 *pActor328 = (f32 *) ((u8 *) actor + 0x328);
                    register f32 *pActor330 = (f32 *) ((u8 *) actor + 0x330);

#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l    ps_a0, 0(pActor0), 0, 0
                        psq_l    ps_b0, 0(pSub38b), 0, 0
                        psq_l    ps_a1, 0(pActor8), 1, 0
                        psq_l    ps_b1, 0(pSub40b), 1, 0
                        ps_sub   ps_a0, ps_a0, ps_b0
                        ps_sub   ps_a1, ps_a1, ps_b1
                        psq_st   ps_a0, 0(pDeltaB), 0, 0
                        psq_st   ps_a1, 8(pDeltaB), 1, 0
                    }
#endif // clang-format on
                    mag = -ComputeDistance3D(delta4b);
                    ps_k = mag;
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        psq_l      ps_a0, 0(pSub5Cb), 0, 0
                        psq_l      ps_b0, 0(pSub38b), 0, 0
                        psq_l      ps_a1, 0(pSub64b), 1, 0
                        psq_l      ps_b1, 0(pSub40b), 1, 0
                        ps_madds0  ps_a0, ps_a0, ps_k, ps_b0
                        ps_madds0  ps_a1, ps_a1, ps_k, ps_b1
                        psq_st     ps_a0, 0(pActor328), 0, 0
                        psq_st     ps_a1, 0(pActor330), 1, 0
                    }
#endif // clang-format on
                    M2C_FIELD(actor, f32 *, 0x32C) = M2C_FIELD(actor, f32 *, 4);
                    M2C_FIELD(actor, u8 *, 0x2F1) = (u8) (M2C_FIELD(actor, u8 *, 0x2F1) | 2);
                    break;
                }
                }
            }
        }
    }
}
