#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/Vec3NormalizeH.h"
#include "game/SetChannelMtx.h"
#include "game/Mtx44Identity.h"
#include "game/DrawEngineFlush.h"

extern ActorManager *g_actorManager;
extern f32 lbl_8029ED18;
extern f32 lbl_8029ED1C;
extern f32 lbl_8029ED20;

/* Real signature unconfirmed beyond arg count/types (derived from this
 * function's own call site: 4 live registers - r3/r4/r5/r6 - none
 * reloaded between setup and the `bl`). fn_800C98C0 itself is a tiny,
 * already-independently-decompiled-elsewhere GQR6-setup-then-forward
 * wrapper that touches only r3/LR (see this file's own top comment) -
 * it transparently forwards every argument to still-undecompiled
 * fn_800C7AFC, so the REAL argument count/types belong to that
 * function, not this one. Presumed to tessellate the 5 (x,y) corner
 * points into `vertexBuf`'s own vertex-record list (it's the only
 * thing that could plausibly explain `vertexBuf->unk8`/`unk14` being
 * populated immediately after this call with no other write in
 * between). */
extern void fn_800C98C0(s32 ctx, s32 count, f32 *corners, void *vertexBuf);

/* Real disasm uses `ps_abs` (not the scalar `fabs` opcode) for this
 * comparison - MWCC's own `__fabsf` intrinsic (confirmed real via
 * pikmin2's own include/stl/math.h) compiles to plain scalar `fabs`
 * here instead, so the abs itself is a small hand-written asm island
 * rather than reproduced from unassisted C. */
static f32 PsAbs(register f32 x) {
    register f32 result;
#ifdef __MWERKS__ // clang-format off
    asm {
        ps_abs result, x
    }
#endif // clang-format on
    return result;
}

/**
 * @note Address: 0x800ADB64
 * @note Size: 0x460
 *
 * First-time decompile (m2c + hand-disasm). Address-contiguous gap
 * right after game/InitActorManager.c, previously wrongly swept into
 * that file's own claimed range at 0% match. Sole caller is
 * game/MaybeFlushActorMarkerQueue.c's own MaybeFlushActorMarkerQueue (confirmed via elfutil.py
 * find_bl_callers - only 1 hit).
 *
 * No-ops if g_actorManager->0x1c is NULL. Otherwise:
 *
 * 1. Picks 2 unit-length 3D direction vectors A/B (both with a forced-
 *    zero-ish middle component, `lbl_8029ED18` - effectively XZ-plane
 *    directions) from `node`'s own float fields, via the same
 *    fn_80140E6C in-place normalizer game/InitActorManager.c/
 *    MaybeResetActorManager.c both already use:
 *      A = normalize(|node->0x54| >= |node->0x60|
 *                     ? (node->0x5c, ED18, node->0x64)
 *                     : (node->0x50, ED18, node->0x58))
 *      B = normalize(node->0x44, ED18, node->0x4c)
 * 2. Builds a local list of 5 (x,y) "corner" points from A/B and
 *    `node`'s own +0x38 (Vec2 "right") / +0x40 (scalar "up") fields,
 *    using `scale` (this function's own 3rd argument) as a radius -
 *    hand-derived from the real disasm's dot-product idiom
 *    (`ps_madd`+`ps_sum0` computing `DOT(A-or-B, (right.x,right.y,up))`
 *    lane-by-lane - see this function's own git history for the full
 *    per-instruction derivation):
 *      R = (right.x, right.y, up)
 *      corner[0] = (-A.x, scale + DOT(A,R))
 *      corner[1] = (-B.x, scale + DOT(B,R))
 *      corner[2] = ( A.x, scale - DOT(A,R))
 *      corner[3] = ( B.x, scale - DOT(B,R))
 *      corner[4] = (ED18, scale - (ED18*(up+right.x) + ED1C*right.y))
 * 3. Resets `vertexBuf`'s own +8 (count) to 0, then hands the 5
 *    corners to fn_800C98C0 (see that extern's own comment - real
 *    argument count/types belong to still-undecompiled fn_800C7AFC,
 *    which this transparently forwards to) along with `g_actorManager
 *    ->0x1c` and `vertexBuf` itself; presumed to tessellate the
 *    corners into concrete draw commands appended to `vertexBuf`'s own
 *    +0x14 list and `vertexBuf`'s own +8 count (in WORDS, not shape
 *    count - confirmed by the draw loop's own word-based bookkeeping
 *    below).
 * 4. If that produced any words, sets up a default channel matrix/TEV
 *    state (Mtx44Identity + SetChannelMtx(0, ...), then 3 TEV stage-7
 *    params + MaybeFlushChannelState - the same DrawEngineFlush.h
 *    calls used project-wide) and drains `vertexBuf`'s own +0x14 list:
 *    each entry is a kind word (3=triangle, 4=quad) followed by that
 *    many 0x14-byte vertex records (3 f32 position + 3 raw s16
 *    attributes, real per-attribute meaning unconfirmed - no other
 *    GX_VTXFMT7 caller exists project-wide to cross-check against),
 *    streamed straight to the GX FIFO via GXBegin(GX_TRIANGLES/
 *    GX_QUADS, GX_VTXFMT7, ...). Per vertex, 2 more f32 values are
 *    computed and appended after the position/attribute writes - a
 *    radial fade/gradient value along each of the 2 basis directions
 *    (hand-derived the same way as step 2's dot products):
 *      rel = (record.x - right.x, record.y - right.y, record.z - up)
 *      out_A = lbl_8029ED20 - step * DOT(rel, A)
 *      out_B = lbl_8029ED20 - step * DOT(rel, B)
 *    where `step = lbl_8029ED20 / scale`, computed once before the
 *    drain loop.
 *
 * NonMatching: was 44.1% fuzzy / 193 raw_bytes_match diffs after 3 earlier
 * fixes (using a hand-written `ps_abs` asm island instead of a ternary/
 * `__fabsf` for the orientation compare - retail's own disasm uses `ps_abs`,
 * not the scalar `fabs` opcode MWCC's `__fabsf` intrinsic compiles to here;
 * re-reading `node`'s own +0x38/+0x3c/+0x40 fields fresh at each use site
 * instead of caching them in function-scope locals; and removing an extra
 * locally-cached `node` byte-pointer that cost this function a whole extra
 * saved float register pair).
 *
 * THIS PASS found a real, previously-mischaracterized structural bug: the
 * earlier "kind 3/4 dispatch...confirmed correct" claim above was wrong -
 * retail does NOT share one runtime-parameterized loop for both primitive
 * kinds. Real disasm shows a genuine `switch (kind) { case 3: ...; case 4:
 * ...; }`-shaped branch-and-range-check chain (`cmpwi kind,4; beq quadCase;
 * bge skip; cmpwi kind,3; bge triCase; b skip` - a dense small-switch lowering,
 * not simple double-`beq` if/else), with the ENTIRE per-vertex tessellation
 * loop body physically DUPLICATED once per case - separate `GXBegin` calls
 * each with a compile-time LITERAL vertex count (`li r5,3`/`li r0,3` for the
 * triangle case, `li r5,4`/`li r0,4` for the quad case), each its own
 * `mtctr`+`bdnz` counted loop. The previous port used one shared block with
 * a `kind == 3 ? GX_TRIANGLES : GX_QUADS` ternary and a runtime `(u16) kind`
 * vertex count needing a `cmpwi/ble` zero-guard before `mtctr` - a real
 * source-shape mismatch (see kero_register_tiebreak_playbook's "switch vs
 * chained if/else" and "mtctr requires a compile-time literal bound" levers),
 * not just a register tie-break. Splitting into a real `switch` with the
 * loop body duplicated per case (matching retail exactly) fixed the branch
 * chain and both `GXBegin` call shapes to byte-identical, raising fuzzy
 * match to 47.1% (verified via fresh tools/elfutil.py diff - the branch
 * chain, both `li r5,N`/`li r0,N`/`mtctr` triples, and both `GXBegin` calls
 * are now confirmed instruction-for-instruction identical to retail).
 *
 * Remaining gaps, all accepted residuals (re-verified against fresh disasm
 * this pass):
 * 1. Retail's own prologue uses a DYNAMICALLY-aligned stack frame
 *    (`clrlwi`/`subfic`/`stwux`, real frame size 0x120) vs this
 *    function's plain `stwu` with a fixed 0xb0 frame - retail's real
 *    source evidently needs more/differently-aligned stack-resident
 *    data than this reconstruction uses; not chased further (would
 *    likely require correctly guessing the exact real corner/vertex
 *    staging buffer shape and size).
 * 2. `vertexBuf`/`node` (this function's own 1st/2nd parameters) land
 *    in r28/r27 here vs retail's r27/r30 - a
 *    kero_register_tiebreak_playbook-class tie, likely downstream of
 *    residual 1's different overall register budget; not chased
 *    further.
 * 3. The corner-list and per-vertex fade math (now duplicated per-case,
 *    matching retail's real shape) are a hand-derived reconstruction of
 *    retail's real paired-single dot-product idiom (ps_madd/ps_sum0
 *    chains, with the corner list even staged through a dedicated local
 *    buffer read back via `psq_l`/stride-1 loads), written here as plain
 *    scalar C rather than reproduced instruction-for-instruction - MWCC's
 *    -O4 auto-vectorizer does not reliably reproduce the exact same ps_
 *    scheduling from this source shape; a real hand-transcribed asm-block
 *    port of the vectorized dot products (matching this project's existing
 *    ps_madd/ps_sum0 asm-island convention elsewhere) is the plausible next
 *    step here but was not attempted this pass.
 * 4. The exact per-vertex GX_VTXFMT7 attribute meaning for the 3 raw
 *    shorts is unconfirmed (no other GX_VTXFMT7 caller exists project-
 *    wide to cross-check against), and the corner-to-draw-command
 *    tessellation itself happens inside still-undecompiled
 *    fn_800C7AFC, not here.
 *
 * 2026-09-10: a project-wide GXVert.h AT_ADDRESS fix (this file's own
 * heavy GXWGFifo.s16/.f32 use is directly affected) shifted this
 * function's register/stack pressure, regressing fuzzy_match_percent
 * 47.1% -> 39.9%. Root-caused and partially recovered to 42.0%: the
 * local `Mtx44 identity` needed `__attribute__((aligned(16)))` (same
 * fix as game/fn_80088198.c) to reproduce retail's real dynamic
 * stack-realignment prologue (clrlwi/subfic/stwux) - confirmed via
 * direct disasm comparison, the shape now matches. Real remaining gap:
 * retail ALSO saves a 2nd nonvolatile float register (f30, alongside
 * the already-matching f31) and uses a bigger frame (0x120 vs our
 * 0xd0) - some 2nd long-lived float value is resident across the whole
 * function in retail that isn't modeled here, also shifting r30/r31's
 * register roles. Not identified this pass - a concrete lead for a
 * future dedicated pass.
 */
void MaybeDrawActorMarkerGeometry(void *vertexBuf, void *node, f32 scale) {
    f32 a[3];
    f32 b[3];
    f32 corners[10];
    f32 dotA, dotB;

    if (g_actorManager->field0x1C == NULL) {
        return;
    }

    if (PsAbs(*(f32 *) ((u8 *) node + 0x54)) >= PsAbs(*(f32 *) ((u8 *) node + 0x60))) {
        a[0] = *(f32 *) ((u8 *) node + 0x5c);
        a[1] = lbl_8029ED18;
        a[2] = *(f32 *) ((u8 *) node + 0x64);
    } else {
        a[0] = *(f32 *) ((u8 *) node + 0x50);
        a[1] = lbl_8029ED18;
        a[2] = *(f32 *) ((u8 *) node + 0x58);
    }
    b[0] = *(f32 *) ((u8 *) node + 0x44);
    b[1] = lbl_8029ED18;
    b[2] = *(f32 *) ((u8 *) node + 0x4c);

    fn_80140E6C(a);
    fn_80140E6C(b);

    dotA = a[0] * *(f32 *) ((u8 *) node + 0x38) + a[1] * *(f32 *) ((u8 *) node + 0x3c) + a[2] * *(f32 *) ((u8 *) node + 0x40);
    dotB = b[0] * *(f32 *) ((u8 *) node + 0x38) + b[1] * *(f32 *) ((u8 *) node + 0x3c) + b[2] * *(f32 *) ((u8 *) node + 0x40);

    corners[0] = -a[0];
    corners[1] = scale + dotA;
    corners[2] = -b[0];
    corners[3] = scale + dotB;
    corners[4] = a[0];
    corners[5] = scale - dotA;
    corners[6] = b[0];
    corners[7] = scale - dotB;
    corners[8] = lbl_8029ED18;
    corners[9] = scale - (lbl_8029ED18 * (*(f32 *) ((u8 *) node + 0x40) + *(f32 *) ((u8 *) node + 0x38)) + lbl_8029ED1C * *(f32 *) ((u8 *) node + 0x3c));

    *(s32 *) ((u8 *) vertexBuf + 8) = 0;
    fn_800C98C0((s32) g_actorManager->field0x1C, 5, corners, vertexBuf);

    if (*(s32 *) ((u8 *) vertexBuf + 8) > 0) {
        s32 wordsTotal = *(s32 *) ((u8 *) vertexBuf + 8);
        u8 *p = *(u8 **) ((u8 *) vertexBuf + 0x14);
        s32 wordsConsumed = 0;
        f32 step;
        Mtx44 identity __attribute__((aligned(16)));

        Mtx44Identity(identity);
        SetChannelMtx(0, identity);
        MaybeResetTevStage(7);
        MaybeSetTevStageParam(7, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(7, 0xA, 1, 0, 3, 0);
        MaybeSetTevStageParam(7, 0xD, 1, 1, 4, 0);
        MaybeFlushChannelState();

        step = lbl_8029ED20 / scale;

        while (wordsConsumed < wordsTotal) {
            s32 kind = *(s32 *) p;
            s32 i;

            p += 4;
            switch (kind) {
            case 3:
                GXBegin(GX_TRIANGLES, GX_VTXFMT7, 3);
                for (i = 0; i < 3; i++) {
                    f32 vx = *(f32 *) (p + 0x0);
                    f32 vy = *(f32 *) (p + 0x4);
                    f32 vz = *(f32 *) (p + 0x8);
                    s16 vu = *(s16 *) (p + 0xC);
                    s16 vv = *(s16 *) (p + 0xE);
                    s16 vw = *(s16 *) (p + 0x10);
                    f32 relX, relY, relZ;

                    GXPosition3f32(vx, vy, vz);
                    GXWGFifo.s16 = vu;
                    GXWGFifo.s16 = vv;
                    GXWGFifo.s16 = vw;

                    p += 0x14;

                    relX = vx - *(f32 *) ((u8 *) node + 0x38);
                    relY = vy - *(f32 *) ((u8 *) node + 0x3c);
                    relZ = vz - *(f32 *) ((u8 *) node + 0x40);

                    GXWGFifo.f32 = lbl_8029ED20 - step * (relX * a[0] + relY * a[1] + relZ * a[2]);
                    GXWGFifo.f32 = lbl_8029ED20 - step * (relX * b[0] + relY * b[1] + relZ * b[2]);
                }
                GXEnd();
                break;
            case 4:
                GXBegin(GX_QUADS, GX_VTXFMT7, 4);
                for (i = 0; i < 4; i++) {
                    f32 vx = *(f32 *) (p + 0x0);
                    f32 vy = *(f32 *) (p + 0x4);
                    f32 vz = *(f32 *) (p + 0x8);
                    s16 vu = *(s16 *) (p + 0xC);
                    s16 vv = *(s16 *) (p + 0xE);
                    s16 vw = *(s16 *) (p + 0x10);
                    f32 relX, relY, relZ;

                    GXPosition3f32(vx, vy, vz);
                    GXWGFifo.s16 = vu;
                    GXWGFifo.s16 = vv;
                    GXWGFifo.s16 = vw;

                    p += 0x14;

                    relX = vx - *(f32 *) ((u8 *) node + 0x38);
                    relY = vy - *(f32 *) ((u8 *) node + 0x3c);
                    relZ = vz - *(f32 *) ((u8 *) node + 0x40);

                    GXWGFifo.f32 = lbl_8029ED20 - step * (relX * a[0] + relY * a[1] + relZ * a[2]);
                    GXWGFifo.f32 = lbl_8029ED20 - step * (relX * b[0] + relY * b[1] + relZ * b[2]);
                }
                GXEnd();
                break;
            }
            wordsConsumed += (kind * 0x14 >> 2) + 1;
        }
    }
}
