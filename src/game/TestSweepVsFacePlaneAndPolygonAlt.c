#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* per-dominant-axis "other two axes" index table - see game/TestSweepVsFacePlaneAndPolygon.c
 * for the confirmed real bytes/layout, reused identically here. */
extern u8 lbl_8029BDB8[8];
extern const f32 kSegmentIntersectEpsilon; /* small positive epsilon, 1e-7f */
extern const f32 kSegmentIntersectZero; /* 0.0f */

/**
 * @note Address: 0x800B3D4C
 * @note Size: 0x244
 * @note Match: 90.74% (fuzzy)
 *
 * Called once per face-record by game/fn_800B3C44.c's loop as
 * `TestSweepVsFacePlaneAndPolygonAlt(record, header, arrBase, normalPtr)` (fn_800B3C44's own
 * `cur`/`node` cursors, passed in swapped roles compared to
 * AccumulateSweepAgainstFaceRecordList.c/TestSweepVsFacePlaneAndPolygon.c's calling convention - here the SECOND
 * argument is the vertex-list header and the FOURTH is the face
 * normal). Otherwise an exact structural twin of game/TestSweepVsFacePlaneAndPolygon.c:
 * same segment(posA->posB)-vs-face-plane band test (here `record+0xb8`/
 * `record+0xc4` instead of TestSweepVsFacePlaneAndPolygon's `record+0x28`/`record+0x34` -
 * the two threshold tests are also emitted in the opposite order, not a
 * real difference) followed by the same dominant-axis-drop 2D point-in-
 * polygon test, writing its "remaining sweep" output to `record+0xa0`
 * instead of TestSweepVsFacePlaneAndPolygon's `record+0x10` (matching fn_800B3C44.c's own
 * delta-output field). See game/TestSweepVsFacePlaneAndPolygon.c's doc comment for the
 * full algorithm writeup - not repeated here.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 *
 * Hand-transcribed directly from ground-truth disasm (tools/elfutil.py
 * disasm_dol against orig/GKREB2/sys/main.dol @ 0x800B3D4C), same
 * technique/convention as game/TestSweepVsFacePlaneAndPolygon.c (see that file's own
 * comment for the full paired-single-idiom writeup - not repeated
 * here). One real structural difference from TestSweepVsFacePlaneAndPolygon.c beyond the
 * dotA/dotB order swap already noted above: `vtx0` is NOT kept live
 * across both threshold tests here - retail reloads it completely fresh
 * (`idxArr[0]` re-read, the vtx0 pointer and its 2 paired-single loads
 * all redone) for the 2nd (`dotB`) test rather than reusing the 1st
 * test's still-live registers the way TestSweepVsFacePlaneAndPolygon.c's own dotA/dotB
 * pair does; `normal.z` (TestSweepVsFacePlaneAndPolygon.c's `ps_6`) ends up parked in a
 * different physical register here (`ps_4`) as a real, direct
 * consequence of that extra reload's register pressure - both
 * confirmed by hand against the disasm, not a transcription choice.
 * Also real: the axis-index-table base and the `hit[]` scratch-buffer
 * base are the SAME reused register in retail here (one dies right as
 * the other is born), one register more efficient than TestSweepVsFacePlaneAndPolygon.c's
 * own 2 separate registers for the same 2 roles - this port still uses
 * 2 separate `register T *` locals for them (matching TestSweepVsFacePlaneAndPolygon.c's
 * own convention), so it does not reproduce that extra efficiency.
 *
 * Verified via tools/elfutil.py diff_symbol/raw_bytes_match against the
 * real DOL: 49/153 instructions mismatch (raw_bytes_match: 145 real
 * byte differences, not a display artifact - same "cascades past the
 * frame-size point" shape as TestSweepVsFacePlaneAndPolygon.c). NonMatching: real logic
 * and control flow confirmed correct via full instruction cross-check
 * (every branch condition, field offset, and paired-single op sequence
 * verified by hand against the ground-truth disasm); remaining gap is
 * the same register-allocation class residual as TestSweepVsFacePlaneAndPolygon.c (the
 * `hit[]`/table-base scratch pointers get promoted to non-volatile
 * registers by MWCC's inline-asm allocator once used as an indexed
 * lbzx/lfsx base, adding a real but retail-absent stw/lwz pair) plus 1
 * GPR-only table-lookup register-choice swap - not chased further given
 * the size of the remaining unclaimed cluster.
 */
s32 TestSweepVsFacePlaneAndPolygonAlt(register void *record, register void *header, register void *arrBase, register void *normalPtr) {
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
        addi     r7, header, 2
        lhz      r0, 2(header)
        lfs      ps_2, 4(record)
        mulli    r0, r0, 0xc
        psq_l    ps_6, 0xb8(record), 0, 0
        psq_l    ps_5, 0xc0(record), 1, 0
        fneg     ps_1, ps_2
        psq_l    ps_7, 0(normalPtr), 0, 0
        add      r8, arrBase, r0
        psq_l    ps_4, 0(r8), 0, 0
        psq_l    ps_3, 8(r8), 1, 0
        ps_sub   ps_6, ps_6, ps_4
        psq_l    ps_4, 8(normalPtr), 1, 0
        ps_sub   ps_5, ps_5, ps_3
        lhz      r9, 0(header)
        ps_mul   ps_8, ps_6, ps_7
        psq_st   ps_6, 0(delta), 0, 0
        psq_st   ps_5, 8(delta), 1, 0
        ps_madd  ps_3, ps_5, ps_4, ps_8
        ps_sum0  ps_8, ps_3, ps_8, ps_8
        fcmpo    cr0, ps_8, ps_1
        bge      after_dotA
        li       r3, 0
        mr       result, r3
        b        done
    after_dotA:
        lhz      r0, 0(r7)
        psq_l    ps_6, 0xc4(record), 0, 0
        mulli    r0, r0, 0xc
        psq_l    ps_5, 0xcc(record), 1, 0
        add      r4, arrBase, r0
        psq_l    ps_3, 0(r4), 0, 0
        psq_l    ps_1, 8(r4), 1, 0
        ps_sub   ps_6, ps_6, ps_3
        ps_sub   ps_5, ps_5, ps_1
        ps_mul   ps_8, ps_6, ps_7
        psq_st   ps_6, 0(delta), 0, 0
        psq_st   ps_5, 8(delta), 1, 0
        ps_madd  ps_1, ps_5, ps_4, ps_8
        ps_sum0  ps_8, ps_1, ps_8, ps_8
        fcmpo    cr0, ps_8, ps_2
        ble      after_dotB
        li       r3, 0
        mr       result, r3
        b        done
    after_dotB:
        lfs      ps_10, 0(normalPtr)
        fneg     ps_9, ps_8
        lfs      ps_11, 4(normalPtr)
        psq_l    ps_2, 0xc4(record), 0, 0
        ps_abs   ps_10, ps_10
        psq_l    ps_1, 0xcc(record), 1, 0
        ps_abs   ps_11, ps_11
        ps_madds0 ps_2, ps_7, ps_9, ps_2
        lfs      ps_12, 8(normalPtr)
        ps_madds0 ps_1, ps_4, ps_9, ps_1
        fcmpo    cr0, ps_10, ps_11
        ps_abs   ps_12, ps_12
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
            lfsx     ps_2, normalPtr, r0
            fcmpo    cr0, ps_2, ps_1
            ble      normal_le0
            slwi     r0, r4, 1
            add      r4, pTable, r0
            lbzx     r8, pTable, r0
            lbz      r10, 1(r4)
            b        after_axis_table
        normal_le0:
            slwi     r0, r4, 1
            add      r4, pTable, r0
            lbzx     r10, pTable, r0
            lbz      r8, 1(r4)
        after_axis_table:
            slwi     r0, r9, 1
            slwi     r11, r8, 2
            add      r4, r7, r0
            lhz      r0, -2(r4)
            slwi     r12, r10, 2
            mr       r10, r7
            lfsx     ps_7, hit, r11
            mulli    r0, r0, 0xc
            lfsx     ps_9, hit, r12
        }
#endif // clang-format on
    }
    {
        register const f32 *pEps = &kSegmentIntersectEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_1, 0(pEps)
            add      r4, arrBase, r0
            lfsx     ps_3, r4, r11
            lfsx     ps_2, r4, r12
            stfs     ps_3, 8(pc)
            stfs     ps_2, 0xc(pc)
            mtctr    r9
            cmpwi    r9, 0
            ble      loop_done_ok
        loop_top:
            lhz      r0, 0(r10)
            lwz      r7, 8(pc)
            mulli    r0, r0, 0xc
            lwz      r4, 0xc(pc)
            stw      r7, 0(pc)
            add      r0, arrBase, r0
            stw      r4, 4(pc)
            lfsx     ps_4, r12, r0
            lfs      ps_10, 4(pc)
            lfs      ps_5, 0(pc)
            lfsx     ps_6, r11, r0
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
            addi     r10, r10, 2
            bdnz     loop_top
        loop_done_ok:
            li       r0, 1
        loop_check:
            cmpwi    r0, 0
            beq      fail
            lfs      ps_1, 4(record)
            psq_l    ps_2, 0(normalPtr), 0, 0
            fsubs    ps_0, ps_1, ps_8
            psq_l    ps_1, 8(normalPtr), 1, 0
            ps_muls0 ps_2, ps_2, ps_0
            ps_muls0 ps_1, ps_1, ps_0
            psq_st   ps_2, 0xa0(record), 0, 0
            psq_st   ps_1, 0xa8(record), 1, 0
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
