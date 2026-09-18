#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* per-dominant-axis "other two axes" index table, real bytes confirmed via
 * disasm of .sdata @ 0x8029BDB8: {2,1}, {0,2}, {1,0}, plus 2 trailing pad
 * bytes (size 0x8, only 6 bytes used). Index [axis][0]/[1] give the two
 * axes to project onto once `axis` (the dominant/largest-magnitude
 * component of the face normal) is dropped - standard technique for a 2D
 * point-in-polygon test on an arbitrarily-oriented 3D face. */
extern u8 lbl_8029BDB8[8];
extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */

/**
 * @note Address: 0x800B30A0
 * @note Size: 0x230
 * @note Match: 90.41% (fuzzy)
 *
 * Called once per face-record by game/AccumulateSweepAgainstFaceRecordList.c's loop as
 * `TestSweepVsFacePlaneAndPolygon(record, node, arrBase, cur)`. `record` (built by the
 * caller) carries a threshold at `+4` and two query points: `+0x28`
 * (`posA`, copied from the caller's `b->0x38`) and `+0x34` (`posB`, the
 * caller's running accumulated position `c`). `node` is a per-face
 * header: a u16 vertex count at `+0`, followed by a u16 vertex-index
 * array at `+2` (indices into `arrBase`'s 0xc-stride record array,
 * co-located with TestPointInsideConvexFaceRegion.c/fn_800B3C44.c's own arrBase). `cur` is
 * that same face's plane normal, stored as a plain 3-float Vec3 at the
 * memory AccumulateSweepAgainstFaceRecordList.c's caller-side cursor advanced to.
 *
 * Tests whether the segment from `posA` to `posB` crosses this face's
 * plane within `threshold` of the face's first listed vertex (dot(posB
 * - vtx0, normal) must not exceed +threshold; dot(posA - vtx0, normal)
 * must not fall below -threshold - a segment/plane-band overlap test),
 * then finds the segment/plane intersection point (`posB` swept back by
 * `dotB` along `normal`) and runs a classic dominant-axis-drop 2D
 * point-in-polygon test against the face's vertex list (cross-product
 * sign test between consecutive vertex-list edges and the intersection
 * point, winding-corrected by the normal's sign along its own dominant
 * axis). Returns 0 immediately on any failing test. On full success,
 * writes `normal * (threshold - dotB)` to `record->0x10` (a "remaining
 * sweep" vector AccumulateSweepAgainstFaceRecordList.c's own MaybeAccumulateRecordOutput folds
 * back into the running position) and returns 1.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 *
 * Hand-transcribed directly from ground-truth disasm (tools/elfutil.py
 * disasm_dol against orig/GKREB2/sys/main.dol @ 0x800B30A0) as one
 * continuous asm{} sequence (established convention - see
 * game/ClipSegmentAgainstAabbPlanes.c/game/SegmentIntersect2D.c), since the real
 * function is Gekko paired-single from top to bottom: both threshold
 * dot-products use the same 3-term ps_mul+ps_madd+ps_sum0 idiom as
 * ClipSegmentAgainstAabbPlanes.c's own sibling use of it (each posA/posB delta from vtx0
 * is spilled to a small dead scratch buffer - `delta` below - right
 * after being computed; never read back, but a real store retail itself
 * emits and this port reproduces byte-for-byte), the axis-drop's own
 * |normal.x|/|normal.y|/|normal.z| dominant-axis compare runs on
 * lfs-duplicated (both paired-single lanes hold the same scalar) values,
 * `hit = posB - dotB*normal` is a single `ps_madds0` broadcasting -dotB
 * across both lanes, and the final output scale-and-store is the same
 * `ps_muls0` broadcast idiom. The one non-obvious real structural
 * finding: the loop's `prevX`/`prevY` aren't reassigned at the bottom of
 * each iteration the way this port's very first scalar-C pass did it -
 * retail copies `cur` (the previous iteration's just-computed point,
 * kept resident in 2 stack slots referenced here via `pc`) to `prev` (2
 * MORE stack slots) as one raw 2-word struct copy (`lwz`/`lwz`/`stw`/
 * `stw`, no FPU at all) at the TOP of each iteration, before overwriting
 * `cur` with the new point - i.e. real source almost certainly had a
 * `Vec2 prev = cur;` struct assignment there, not a pair of scalar
 * reassignments after the cross-product test. `hit[axisA]`/
 * `hit[axisB]` are loaded ONCE before the loop and kept live in
 * registers (`ps_7`/`ps_9` below) for every iteration, never reloaded
 * from the hit buffer's own stack slot inside the loop.
 *
 * Retail's own `hit[]`/`lbl_8029BDB8` table bases are both plain reused
 * dead volatile registers (`r7`, and another dead temp) - this port
 * instead gives them their own named `register f32 *hit`/
 * `register u8 *pTable` locals (both otherwise-required per the
 * established `register T *` scratch-buffer convention - see
 * ClipSegmentAgainstAabbPlanes.c's own "must be a pointer, not a raw array" gotcha).
 * Real, confirmed residual found doing this: a `register T *` that gets
 * used as the GPR base of an INDEXED (X-form, e.g. `lbzx`/`lfsx`) access
 * - unlike one only ever used at a fixed D-form displacement, which
 * folds straight to an `r1`-relative access with no dedicated register
 * at all (`delta`/`pc` here) - gets promoted by MWCC's own inline-asm
 * register allocator to a non-volatile register (`r30`/`r31`), forcing a
 * real, retail-absent `stw`/`addi`/`stw` prologue and matching `lwz`/
 * `lwz` epilogue (the function's whole real frame grows from retail's
 * 0x30 to 0x40 bytes as a result). Tried reassigning `hit`/`pTable`'s
 * role onto this function's own already-dead parameter registers
 * (`node`/`delta`) instead of fresh locals, hoping an already-volatile
 * register would stay volatile once repurposed - it does not; MWCC
 * promotes the WHOLE variable (every use across its full lifetime, not
 * just the indexed one) to non-volatile the moment any one use is
 * X-form, so this made things worse (3 spilled registers, not 2) and was
 * reverted. Also real: `result`'s own register doesn't coalesce with
 * `record`'s (r3, needed again for the final store) the way
 * ClipSegmentAgainstAabbPlanes.c's identical `mr result, r3` idiom did there - one real
 * extra `mr r3, r5` survives at the very end.
 *
 * Verified via tools/elfutil.py diff_symbol/raw_bytes_match against the
 * real DOL: 49/148 instructions mismatch (raw_bytes_match: 140 real
 * byte differences, not a display artifact - the mismatch cascades past
 * the frame-size point since every later `r1`-relative displacement
 * shifts by 0x10). NonMatching: real logic and control flow confirmed
 * correct via full instruction cross-check (every branch condition,
 * field offset, and paired-single op sequence verified by hand against
 * the ground-truth disasm) - the entire remaining gap is the
 * register-allocation-class issue above plus 1 GPR-only table-lookup
 * register-choice swap (`r7`/`r9` picked oppositely from retail in the
 * `normal[axis] <= 0` branch) - not chased further given the size of the
 * remaining unclaimed cluster.
 */
s32 TestSweepVsFacePlaneAndPolygon(register void *record, register void *node, register void *arrBase, register void *cur) {
    f32 deltaBuf[4] __attribute__((aligned(8)));
    f32 hitBuf[4] __attribute__((aligned(8)));
    f32 pcBuf[4] __attribute__((aligned(8)));
    register f32 *delta = deltaBuf;
    register f32 *hit = hitBuf;
    register f32 *pc = pcBuf;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11, ps_12;
    register s32 result;

#ifdef __MWERKS__ // clang-format off
    ASM {
        addi     r12, node, 2
        lhz      r0, 2(node)
        psq_l    ps_5, 0x34(record), 0, 0
        mulli    r0, r0, 0xc
        psq_l    ps_4, 0x3c(record), 1, 0
        psq_l    ps_7, 0(cur), 0, 0
        psq_l    ps_6, 8(cur), 1, 0
        add      r7, arrBase, r0
        lfs      ps_1, 4(record)
        psq_l    ps_3, 0(r7), 0, 0
        psq_l    ps_2, 8(r7), 1, 0
        ps_sub   ps_5, ps_5, ps_3
        lhz      r8, 0(node)
        ps_sub   ps_4, ps_4, ps_2
        ps_mul   ps_8, ps_5, ps_7
        psq_st   ps_5, 0(delta), 0, 0
        psq_st   ps_4, 8(delta), 1, 0
        ps_madd  ps_4, ps_4, ps_6, ps_8
        ps_sum0  ps_8, ps_4, ps_8, ps_8
        fcmpo    cr0, ps_8, ps_1
        ble      after_dotB
        li       r3, 0
        mr       result, r3
        b        done
    after_dotB:
        psq_l    ps_5, 0x28(record), 0, 0
        fneg     ps_1, ps_1
        psq_l    ps_4, 0x30(record), 1, 0
        ps_sub   ps_5, ps_5, ps_3
        ps_sub   ps_4, ps_4, ps_2
        ps_mul   ps_3, ps_5, ps_7
        psq_st   ps_5, 0(delta), 0, 0
        psq_st   ps_4, 8(delta), 1, 0
        ps_madd  ps_2, ps_4, ps_6, ps_3
        ps_sum0  ps_3, ps_2, ps_3, ps_3
        fcmpo    cr0, ps_3, ps_1
        bge      after_dotA
        li       r3, 0
        mr       result, r3
        b        done
    after_dotA:
        lfs      ps_10, 0(cur)
        fneg     ps_9, ps_8
        lfs      ps_11, 4(cur)
        psq_l    ps_2, 0x34(record), 0, 0
        ps_abs   ps_10, ps_10
        psq_l    ps_1, 0x3c(record), 1, 0
        ps_abs   ps_11, ps_11
        ps_madds0 ps_2, ps_7, ps_9, ps_2
        lfs      ps_12, 8(cur)
        ps_madds0 ps_1, ps_6, ps_9, ps_1
        fcmpo    cr0, ps_10, ps_11
        ps_abs   ps_12, ps_12
    }
#endif // clang-format on

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_st   ps_2, 0(hit), 0, 0
        psq_st   ps_1, 8(hit), 1, 0
        ble      ax_le_ay
        fcmpo    cr0, ps_10, ps_12
        ble      axis_is_2a
        li       r4, 0
        b        axis_done
    axis_is_2a:
        li       r4, 2
        b        axis_done
    ax_le_ay:
        fcmpo    cr0, ps_11, ps_12
        ble      axis_is_2b
        li       r4, 1
        b        axis_done
    axis_is_2b:
        li       r4, 2
    axis_done:
        slwi     r0, r4, 2
    }
#endif // clang-format on
    {
        register const f32 *pZero = &kSegmentIntersectZero;
        register u8 *pTable = lbl_8029BDB8;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_1, 0(pZero)
            lfsx     ps_2, cur, r0
            fcmpo    cr0, ps_2, ps_1
            ble      normal_le0
            slwi     r0, r4, 1
            add      r4, pTable, r0
            lbzx     r7, pTable, r0
            lbz      r9, 1(r4)
            b        after_axis_table
        normal_le0:
            slwi     r0, r4, 1
            add      r4, pTable, r0
            lbzx     r9, pTable, r0
            lbz      r7, 1(r4)
        after_axis_table:
            slwi     r0, r8, 1
            slwi     r10, r7, 2
            add      r4, r12, r0
            lhz      r0, -2(r4)
            slwi     r11, r9, 2
            mr       r9, r12
            lfsx     ps_7, hit, r10
            mulli    r0, r0, 0xc
            lfsx     ps_9, hit, r11
        }
#endif // clang-format on
    }
    {
        register const f32 *pEps = &kSegmentIntersectEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_1, 0(pEps)
            add      r4, arrBase, r0
            lfsx     ps_3, r4, r10
            lfsx     ps_2, r4, r11
            stfs     ps_3, 8(pc)
            stfs     ps_2, 0xc(pc)
            mtctr    r8
            cmpwi    r8, 0
            ble      loop_done_ok
        loop_top:
            lhz      r0, 0(r9)
            lwz      r7, 8(pc)
            mulli    r0, r0, 0xc
            lwz      r4, 0xc(pc)
            stw      r7, 0(pc)
            add      r0, arrBase, r0
            stw      r4, 4(pc)
            lfsx     ps_4, r11, r0
            lfs      ps_10, 4(pc)
            lfs      ps_5, 0(pc)
            lfsx     ps_6, r10, r0
            fsubs    ps_3, ps_4, ps_10
            fsubs    ps_2, ps_7, ps_5
            stfs     ps_4, 0xc(pc)
            fsubs    ps_5, ps_6, ps_5
            fsubs    ps_4, ps_9, ps_10
            stfs     ps_6, 8(pc)
            fmuls    ps_2, ps_3, ps_2
            fmsubs   ps_2, ps_5, ps_4, ps_2
            fcmpo    cr0, ps_2, ps_1
            ble      loop_continue
            li       r0, 0
            b        loop_check
        loop_continue:
            addi     r9, r9, 2
            bdnz     loop_top
        loop_done_ok:
            li       r0, 1
        loop_check:
            cmpwi    r0, 0
            beq      fail
            lfs      ps_1, 4(record)
            psq_l    ps_2, 0(cur), 0, 0
            fsubs    ps_0, ps_1, ps_8
            psq_l    ps_1, 8(cur), 1, 0
            ps_muls0 ps_2, ps_2, ps_0
            ps_muls0 ps_1, ps_1, ps_0
            psq_st   ps_2, 0x10(record), 0, 0
            psq_st   ps_1, 0x18(record), 1, 0
            li       r3, 1
            mr       result, r3
            b        done
        fail:
            li       r3, 0
            mr       result, r3
        }
#endif // clang-format on
    }
done:
    return result;
}
