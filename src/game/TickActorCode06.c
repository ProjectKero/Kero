#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/SharedConstants.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "m2c_macros.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/MTRandom.h"
#include "game/SinCosPoly.h"
#include "game/ActorCode6ExtraData.h"
#include "game/RenderSlotAnim.h"
#include "game/ActorType8ExtraData.h"
#include "game/FastSqrt.h"
#include "game/TickActorCode06TryPull.h"
#include "game/TickActorCode06TryGrabPlayerState6.h"
#include "game/TickActorCode06TryGrab.h"
#include "game/fn_80036C98.h"
#include "game/CosPoly.h"
#include "game/ResetWalkerForLaunch.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


#include "game/ReleaseActorPoolNode.h" /* real 1-arg signature, game/ReleaseActorPoolNode.c (True 100%) - this
                                         file's own m2c guess kept a spurious 2nd arg from a field still
                                         register-resident right before both call sites, same bug class as
                                         this file's own already-fixed ResetWalkerForLaunch/PlaySfxAtPositionB
                                         calls. */
#include "game/OctreeCollision.h"
#include "game/BindActorEventRecord.h"
#include "game/TickActorCode06.h"
#include "game/ActorTick.h"
#include "game/MathConstants.h"

/**
 * 3-iteration Newton-Raphson-refined `sqrt(x)`, used by TickActorCode06's own
 * proximity-radius checks - a higher-precision variant of the
 * single-iteration idiom in game/ComputeDistanceHelpers.c (same
 * kRsqrtNRCoeffs {3.0f, 0.5f} pair, same fnmsubs/ps_muls1 shape run 3
 * times instead of once). Real Gekko paired-single SIMD, m2c can't decode
 * it - hand-transcribed directly from disasm (0x800358F0-0x8003592C and
 * its 2 sibling occurrences at 0x80035D6C-0x80035DA4/0x80036008-0x80036040).
 */
static inline f32 RefineSqrt3(f32 xArg) {
    register f32 x = xArg;
    register f32 y, tmp, coef;
    register const f32 *pCoef = &kRsqrtNRCoeffs;
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    coef, 0(pCoef), 0, 0
        ps_rsqrte y, x
        fmuls    tmp, y, y
        ps_muls1 y, y, coef
        fnmsubs  tmp, tmp, x, coef
        fmuls    y, tmp, y
        fmuls    tmp, y, y
        ps_muls1 y, y, coef
        fnmsubs  tmp, tmp, x, coef
        fmuls    y, tmp, y
        fmuls    tmp, y, y
        ps_muls1 y, y, coef
        fnmsubs  tmp, tmp, x, coef
        fmuls    tmp, tmp, y
        fmuls    tmp, tmp, x
    }
#endif // clang-format on
    return tmp;
}

/**
 * @note Address: 0x80035650
 * @note Size: 0xD58
 * @note Match: 84.46% (fuzzy)
 *
 * Per-frame update for one of `actor`'s own sub-states (a byte at
 * actor+0x74+0x1C, gated by a "paused" flag at actor+0x74+0x1D): a
 * ~20-case switch implementing a chase/attack-style state machine against
 * the current hole's level object (g_levelData+0x294). Most cases count
 * down a per-state timer (actor's own sub-state block, offset 0x20) by
 * `tick`'s own delta value (tick+0x4), transition to the next sub-state
 * once it expires or a proximity check against g_levelData's own actor
 * (positions at +0x38/+0x3C/+0x40) passes, and forward the transition via
 * BindActorEventRecord. 3 of the proximity checks use a real 3-iteration
 * Newton-Raphson-refined inverse-sqrt (RefineSqrt3 above) to test the
 * planar distance against a radius curve. Sub-states 0/3/6/7/10/14
 * delegate to the handlers below it (TickActorCode06TryGrab,
 * TickActorCode06TryGrabPlayerState6, TickActorCode06TryPull). The user
 * thinks code 6 is the ice stage's tornado gimmick (it picks the player up
 * and carries it); not confirmed yet.
 *
 * ResetWalkerForLaunch/AppendActorHistoryEntry/fn_8002F588/FindNearestNodeAndStoreResult/BindActorEventRecord/
 * PlaySfxAtPositionB/SetActorExtraDataShortField0x28 are
 * likely animation/motion-blend and marker-callback helpers going by
 * their established call shapes elsewhere in the project; ResetWalkerForLaunch's
 * real arity is confirmed here as 4 args (ptr, s32, f32, f32) via all 4
 * of its call sites in this function - see include/game/ResetWalkerForLaunch.h
 * (RESOLVED 2026-09-18: game/TickActorCode0C.c's own case-9 call site had a
 * genuine m2c bug, not a real per-call-site 6-arg variant - its extra
 * `dst`/`&kRsqrtNRCoeffs` args were stale live registers from an
 * unrelated preceding computation, confirmed via disasm at that call
 * site; fixed and consolidated onto this file's own 4-arg shape via a
 * shared header). 3 call sites (one each for
 * ResetWalkerForLaunch and PlaySfxAtPositionB, plus - found 2026-09-10 via
 * tools/scan_scattered_externs.py - all 3 real MTRandom() calls) had
 * extra bogus arguments in m2c's raw output (stale live registers from
 * unrelated preceding scratch computations, not real call arguments) -
 * removed after cross-checking the real disassembly. The MTRandom fix
 * confirms this function really does call the genuine 0-arg MTRandom
 * (game/MTRandom.h), masking its own output to [0,0x7FFF) by hand rather
 * than calling the dedicated MTRandomSmall.
 *
 * The real jump table (jumptable_80167DC8, game/sweep_data/
 * sweep_data_80167448.c) covers case values 0-21 (22 entries); 3 of them
 * (11, 15, 21) share the same "no-op, fall out of the switch" target as
 * the implicit default and have no case body of their own - included here
 * as empty `case` labels purely to reproduce the real 0-21 bounds check
 * (a plain 20-label switch infers a narrower bound from its own case set).
 *
 * NonMatching first pass: control flow, field offsets, and the 3
 * RefineSqrt3 call sites verified against the real disassembly; not yet
 * chased to byte parity. Residual gaps are the same 2 accepted classes as
 * fn_80033380/fn_800343F8 (an extra callee-saved GPR cascading into a
 * register rotation) plus one specific to this function: our compile
 * necessarily emits its own fresh switch jump table rather than reusing
 * jumptable_80167DC8's real address, since that table is a separately-
 * claimed data symbol in a different source file.
 */
s32 TickActorCode06(ActorTick *tick, Actor *actor) {
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f30;
    f32 var_f31;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r3;
    u8 temp_r0;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r31_2;
    u8 *temp_r31_3;
    u8 *temp_r31_4;
    u8 *temp_r31_5;
    u8 *temp_r31_6;
    u8 *temp_r31_7;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r6;

    temp_r5 = actor->extraData;
    temp_r30 = (u8 *) temp_r5 + 0x1C;
    if ((u8) M2C_FIELD(temp_r5, u8 *, 0x1D) == 0) {
        temp_r0 = M2C_FIELD(temp_r5, u8 *, 0x1C);
        switch (temp_r0) {
        case 0:
            TickActorCode06TryGrab(tick, actor, (ActorCode6Body *) temp_r30);
            break;
        case 1:
            temp_r31 = (u8 *) g_levelData->player;
            M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) - M2C_FIELD(tick, f32 *, 4));
            if (M2C_FIELD(temp_r30, f32 *, 0x20) < 0.0f) {
                M2C_FIELD(temp_r30, f32 *, 0x20) = 1.0f;
                if (FindNearestNodeAndStoreResult(g_scene->field0x1C, temp_r31 + 0x38, &sp14) != 0) {
                    M2C_FIELD(temp_r31, f32 *, 0x3C) = sp14;
                }
                ResetWalkerForLaunch((Actor *) temp_r31, 0, 2.0f, -1.0f);
                temp_r31_2 = M2C_FIELD(temp_r30, void **, 0x68);
                temp_r4 = M2C_FIELD(temp_r30, void **, 0x64);
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 0x15U;
                M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) & 0xFFFFFFBF);
                actor->flags = (s32) (actor->flags | 0x40);
                fn_8002F588(temp_r31_2);
                AppendActorHistoryEntry(temp_r31_2, M2C_FIELD(temp_r30, u16 *, 0x6C), 3, 0.2f);
                AppendActorHistoryEntry(temp_r31_2, M2C_FIELD(temp_r30, u16 *, 0x74), 3, 0.1f);
                AppendActorHistoryEntry(temp_r31_2, M2C_FIELD(temp_r30, u16 *, 0x72), 3, 0.2f);
                AppendActorHistoryEntry(temp_r31_2, M2C_FIELD(temp_r30, u16 *, 0x6C), 3, 0.0f);
                SetActorExtraDataShortField0x28((Actor *) temp_r31_2, 1);
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 2U;
                M2C_FIELD(temp_r30, u8 *, 2) = 0U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 2);
            } else {
                temp_f0 = M2C_FIELD(temp_r30, f32 *, 0x44);
                sp14 = temp_f0;
                M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) (2.0f * (M2C_FIELD(temp_r30, f32 *, 0x60) * M2C_FIELD(temp_r30, f32 *, 0x20)));
                M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x3C) + (M2C_FIELD(temp_r30, f32 *, 0x44) - temp_f0));
            }
            break;
        case 2:
            temp_r3 = (u8 *) g_levelData->player;
            temp_cr0_eq = temp_r3 == NULL;
            if (temp_cr0_eq != 0) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 0U;
                temp_r4_2 = M2C_FIELD(temp_r30, void **, 0x64);
                temp_r3_2 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x68), void **, 0x74);
                M2C_FIELD(temp_r3_2, s32 *, 0xC8) = 0;
                M2C_FIELD(temp_r3_2, s32 *, 0xCC) = 0;
                actor->flags = (s32) (actor->flags & 0xFFFFFFBF);
                M2C_FIELD(temp_r4_2, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4_2, s32 *, 0x10) | 0x40);
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x12);
            } else {
                M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) - M2C_FIELD(tick, f32 *, 4));
                if (temp_cr0_eq != 0) {
                    var_r0 = 0;
                } else if (actor == NULL) {
                    var_r0 = 0;
                } else {
                    temp_f1 = M2C_FIELD(temp_r3, f32 *, 0x40) - actor->pos.z;
                    temp_f4 = M2C_FIELD(temp_r3, f32 *, 0x38) - actor->pos.x;
                    temp_r3_3 = actor->extraData;
                    temp_f6 = (temp_f4 * temp_f4) + (temp_f1 * temp_f1);
                    M2C_FIELD(temp_r3_3, f32 *, 0x7C) = 0.2f;
                    if (M2C_FIELD(temp_r3_3, f32 *, 0x7C) < 0.0f) {
                        M2C_FIELD(temp_r3_3, f32 *, 0x7C) = 0.0f;
                    }
                    var_r3 = 0;
                    if (((M2C_FIELD(temp_r3, f32 *, 0x3C) - actor->pos.y) < 0.2f) && (RefineSqrt3(temp_f6) < 2.3f)) {
                        var_r3 = 1;
                    }
                    var_r0 = var_r3 != 0;
                }
                if (var_r0 == 0) {
                    M2C_FIELD(temp_r30, f32 *, 0x20) = 0.0f;
                    M2C_FIELD(temp_r30, f32 *, 0x44) = 0.0f;
                    M2C_FIELD(temp_r5, u8 *, 0x1C) = 3U;
                    temp_r6 = M2C_FIELD(temp_r30, void **, 0x64);
                    temp_r5_2 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x68), void **, 0x74);
                    M2C_FIELD(temp_r5_2, s32 *, 0xC8) = 0;
                    M2C_FIELD(temp_r5_2, s32 *, 0xCC) = 0;
                    actor->flags = (s32) (actor->flags & 0xFFFFFFBF);
                    M2C_FIELD(temp_r6, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r6, s32 *, 0x10) | 0x40);
                    PlaySfxAtPositionB(0xCF, (u8 *) actor + 0x38, 20.0f);
                    BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 3);
                } else {
                    temp_f0_2 = M2C_FIELD(temp_r30, f32 *, 0x44);
                    M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) -((0.2f * temp_f0_2) - temp_f0_2);
                }
            }
            break;
        case 3:
            TickActorCode06TryGrabPlayerState6(tick, actor, (ActorCode6Body *) temp_r30);
            break;
        case 4:
            temp_f0_3 = M2C_FIELD(tick, f32 *, 4) * M2C_FIELD(temp_r30, f32 *, 0x60);
            temp_r31_3 = (u8 *) g_levelData->player;
            sp10 = temp_f0_3;
            temp_f1_2 = M2C_FIELD(temp_r30, f32 *, 0x44);
            temp_f2 = M2C_FIELD(temp_r30, f32 *, 0x60);
            if ((temp_f0_3 + temp_f1_2) >= temp_f2) {
                var_r0_2 = 1;
                sp10 = temp_f2 - temp_f1_2;
            } else {
                var_r0_2 = 0;
            }
            M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x44) + sp10);
            M2C_FIELD(temp_r31_3, f32 *, 0x3C) = (f32) (M2C_FIELD(temp_r31_3, f32 *, 0x3C) - sp10);
            if (var_r0_2 != 0) {
                if (FindNearestNodeAndStoreResult(g_scene->field0x1C, temp_r31_3 + 0x38, &sp10) != 0) {
                    M2C_FIELD(temp_r31_3, f32 *, 0x3C) = sp10;
                }
                ResetWalkerForLaunch((Actor *) temp_r31_3, 0, M2C_FIELD(temp_r30, f32 *, 0x5C), -1.0f);
                M2C_FIELD(temp_r30, u8 *, 2) = 0U;
                M2C_FIELD(temp_r30, f32 *, 0x20) = 1.0f;
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 5U;
                PlaySfxAtPositionB(0xCF, (u8 *) actor + 0x38, 20.0f);
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 5);
            }
            break;
        case 5:
            temp_f1_3 = M2C_FIELD(temp_r30, f32 *, 0x44);
            M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) -((0.3f * temp_f1_3) - temp_f1_3);
            if (M2C_FIELD(temp_r30, f32 *, 0x44) < 0.01f) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 6U;
                temp_r4_3 = M2C_FIELD(temp_r30, void **, 0x64);
                temp_r3_4 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x68), void **, 0x74);
                M2C_FIELD(temp_r3_4, s32 *, 0xC8) = 0;
                M2C_FIELD(temp_r3_4, s32 *, 0xCC) = 0;
                actor->flags = (s32) (actor->flags & 0xFFFFFFBF);
                M2C_FIELD(temp_r4_3, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4_3, s32 *, 0x10) | 0x40);
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 6);
            }
            break;
        case 6:
            if ((void *) g_levelData->player == NULL) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 0U;
                temp_r4_4 = M2C_FIELD(temp_r30, void **, 0x64);
                temp_r3_5 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x68), void **, 0x74);
                M2C_FIELD(temp_r3_5, s32 *, 0xC8) = 0;
                M2C_FIELD(temp_r3_5, s32 *, 0xCC) = 0;
                actor->flags = (s32) (actor->flags & 0xFFFFFFBF);
                M2C_FIELD(temp_r4_4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4_4, s32 *, 0x10) | 0x40);
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x13);
            } else {
                TickActorCode06TryGrab(tick, actor, (ActorCode6Body *) temp_r30);
            }
            break;
        case 7:
            TickActorCode06TryPull(tick, actor, (ActorCode6Body *) temp_r30);
            break;
        case 12:
            temp_r4_5 = (u8 *) g_levelData->player;
            M2C_FIELD(temp_r4_5, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4_5, s32 *, 0x10) | 0x40);
            M2C_FIELD(temp_r30, f32 *, 0x40) = 0.0f;
            M2C_FIELD(temp_r5, u8 *, 0x1C) = 0xFU;
            temp_r4_6 = M2C_FIELD(temp_r30, void **, 0x64);
            temp_r28 = M2C_FIELD(temp_r30, void **, 0x68);
            temp_r31_4 = M2C_FIELD(temp_r28, void **, 0x74);
            M2C_FIELD(temp_r4_6, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4_6, s32 *, 0x10) & 0xFFFFFFBF);
            actor->flags = (s32) (actor->flags | 0x40);
            fn_8002F588(temp_r28);
            AppendActorHistoryEntry(temp_r28, M2C_FIELD(temp_r30, u16 *, 0x70), 3, (1.0f / 30.0f));
            AppendActorHistoryEntry(temp_r28, M2C_FIELD(temp_r30, u16 *, 0x70), 3, 0.0f);
            M2C_FIELD(temp_r31_4, void (**)(s32, Actor *), 0xC8) = fn_80036C98;
            M2C_FIELD(temp_r31_4, void **, 0xCC) = actor;
            SetActorExtraDataShortField0x28((Actor *) temp_r28, 1);
            break;
        case 13:
            temp_r31_5 = (u8 *) g_levelData->player;
            if (temp_r31_5 == NULL) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 7U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x14);
            } else {
                M2C_FIELD(temp_r30, f32 *, 0x40) = (f32) -((0.4f * M2C_FIELD(tick, f32 *, 4)) - M2C_FIELD(temp_r30, f32 *, 0x40));
                M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) ((M2C_FIELD(temp_r31_5, f32 *, 0x3C) - actor->pos.y) * (0.17241378f * (2.5f * (M2C_FIELD(temp_r30, f32 *, 0x40) * CosPoly(PI_F * (10.0f * (1.0f - M2C_FIELD(temp_r30, f32 *, 0x40))))))));
                if (M2C_FIELD(temp_r30, f32 *, 0x40) <= 0.0f) {
                    M2C_FIELD(temp_r30, f32 *, 0x40) = 0.0f;
                    if (temp_r31_5 == NULL) {
                        var_r0_3 = 0;
                    } else if (actor == NULL) {
                        var_r0_3 = 0;
                    } else {
                        temp_f1_4 = M2C_FIELD(temp_r31_5, f32 *, 0x40) - actor->pos.z;
                        temp_f5_2 = M2C_FIELD(temp_r31_5, f32 *, 0x38) - actor->pos.x;
                        temp_f30 = (temp_f5_2 * temp_f5_2) + (temp_f1_4 * temp_f1_4);
                        temp_f2_2 = M2C_FIELD(temp_r31_5, f32 *, 0x3C) - actor->pos.y;
                        if (temp_f2_2 > 5.8f) {
                            var_f0 = -0.0f;
                        } else if (temp_f2_2 < 0.0f) {
                            var_f0 = -0.0f;
                        } else if (temp_f2_2 < 0.9f) {
                            var_f0 = 0.45f;
                        } else if (temp_f2_2 > 5.2f) {
                            var_f0 = 0.95f - ((0.36f * (temp_f2_2 - 5.2f)) / 0.6f);
                        } else if (temp_f2_2 > 3.7f) {
                            var_f0 = 0.95f;
                        } else {
                            var_f0 = 0.45f + ((0.5f * (temp_f2_2 - 0.9f)) / 2.8f);
                        }
                        if ((RefineSqrt3(temp_f30) < var_f0)) {
                            var_r0_3 = 1;
                        } else {
                            var_r0_3 = 0;
                        }
                    }
                    if (var_r0_3 == 0) {
                        M2C_FIELD(temp_r5, u8 *, 0x1C) = 0xEU;
                        BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 9);
                    }
                }
            }
            break;
        case 14:
            if ((void *) g_levelData->player == NULL) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 7U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x14);
            } else {
                TickActorCode06TryPull(tick, actor, (ActorCode6Body *) temp_r30);
            }
            break;
        case 8:
            temp_r31_6 = (u8 *) g_levelData->player;
            M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) - M2C_FIELD(tick, f32 *, 4));
            if (M2C_FIELD(temp_r30, f32 *, 0x20) < 0.0f) {
                temp_r5_3 = M2C_FIELD(M2C_FIELD(temp_r31_6, void **, 0x74), void **, 0x110);
                M2C_FIELD(temp_r30, f32 *, 0x20) = 0.0f;
                M2C_FIELD(temp_r5_3, f32 *, 0x24) = (f32) -M2C_FIELD(temp_r5_3, f32 *, 0x24);
                M2C_FIELD(temp_r5_3, f32 *, 0x2C) = (f32) -M2C_FIELD(temp_r5_3, f32 *, 0x2C);
                ResetWalkerForLaunch((Actor *) temp_r31_6, 0, 2.0f, -0.7f);
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 9U;
                M2C_FIELD(temp_r30, u8 *, 2) = 0U;
                PlaySfxAtPositionB(0xCF, (u8 *) actor + 0x38, 20.0f);
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0xB);
            }
            temp_f3_4 = M2C_FIELD(temp_r30, f32 *, 0x44);
            M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) (2.0f * (M2C_FIELD(temp_r30, f32 *, 0x60) * M2C_FIELD(temp_r30, f32 *, 0x20)));
            M2C_FIELD(temp_r31_6, f32 *, 0x3C) = (f32) (M2C_FIELD(temp_r31_6, f32 *, 0x3C) + (M2C_FIELD(temp_r30, f32 *, 0x44) - temp_f3_4));
            break;
        case 9:
            temp_r3_6 = (u8 *) g_levelData->player;
            temp_cr0_eq_2 = temp_r3_6 == NULL;
            if (temp_cr0_eq_2 != 0) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 7U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x15);
            } else {
                if (temp_cr0_eq_2 != 0) {
                    var_r0_4 = 0;
                } else if (actor == NULL) {
                    var_r0_4 = 0;
                } else {
                    temp_f1_8 = M2C_FIELD(temp_r3_6, f32 *, 0x40) - actor->pos.z;
                    temp_f4_2 = M2C_FIELD(temp_r3_6, f32 *, 0x38) - actor->pos.x;
                    temp_f6_3 = (temp_f4_2 * temp_f4_2) + (temp_f1_8 * temp_f1_8);
                    temp_f3_5 = M2C_FIELD(temp_r3_6, f32 *, 0x3C) - actor->pos.y;
                    if (temp_f3_5 > 0.6f) {
                        var_f0_2 = -0.0f;
                    } else if (temp_f3_5 < 0.0f) {
                        var_f0_2 = -0.0f;
                    } else {
                        var_f0_2 = 2.1f - ((1.5f * temp_f3_5) / 0.6f);
                    }
                    if ((RefineSqrt3(temp_f6_3) < var_f0_2)) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 0;
                    }
                }
                if (var_r0_4 == 0) {
                    M2C_FIELD(temp_r5, u8 *, 0x1C) = 0xAU;
                    BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0xC);
                }
            }
            break;
        case 10:
            if ((void *) g_levelData->player == NULL) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 7U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x15);
            } else {
                TickActorCode06TryPull(tick, actor, (ActorCode6Body *) temp_r30);
            }
            break;
        case 16:
            M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) - M2C_FIELD(tick, f32 *, 4));
            if (M2C_FIELD(temp_r30, f32 *, 0x20) <= 2.0f) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 0x11U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0xE);
            }
            break;
        case 17:
            M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) - M2C_FIELD(tick, f32 *, 4));
            if (M2C_FIELD(temp_r30, f32 *, 0x20) <= 1.0f) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 0x12U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0xF);
            }
            break;
        case 18:
            M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x20) - M2C_FIELD(tick, f32 *, 4));
            if (M2C_FIELD(temp_r30, f32 *, 0x20) <= 0.0f) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 0x13U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x10);
            }
            break;
        case 19:
            temp_r31_7 = (u8 *) g_levelData->player;
            M2C_FIELD(temp_r5, u8 *, 0x1C) = 0x14U;
            M2C_FIELD(temp_r31_7, f32 *, 0x3C) = (f32) (6.8f + actor->pos.y);
            M2C_FIELD(temp_r31_7, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r31_7, s32 *, 0x10) & 0xFFFFFFBF);
            var_f30 = M2C_FIELD(temp_r30, f32 *, 0x10);
            var_f31 = M2C_FIELD(temp_r30, f32 *, 0xC);
            if ((u8) M2C_FIELD(temp_r30, u8 *, 3) != 0) {
                temp_r3_7 = M2C_FIELD(temp_r31_7, void **, 0x74);
                temp_r29 = M2C_FIELD(temp_r3_7, void **, 0x110);
                SinCosPoly(&spC, &sp8, (M2C_FIELD(temp_r30, f32 *, 0x14) / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000));
                temp_f3_6 = M2C_FIELD(temp_r30, f32 *, 8);
                temp_f4_3 = M2C_FIELD(temp_r30, f32 *, 4);
                M2C_FIELD(temp_r29, f32 *, 0x24) = (f32) ((temp_f4_3 * sp8) - (temp_f3_6 * spC));
                M2C_FIELD(temp_r29, f32 *, 0x28) = 0.0f;
                M2C_FIELD(temp_r29, f32 *, 0x2C) = (f32) ((temp_f3_6 * sp8) + (temp_f4_3 * spC));
                temp_f1_9 = (f32) ((MTRandom() & 0x7FFF) - 0x4000);
                var_f31 += (M2C_FIELD(temp_r30, f32 *, 0x18) / 16384.0f) * temp_f1_9;
                var_f30 += (M2C_FIELD(temp_r30, f32 *, 0x1C) / 16384.0f) * (f32) ((MTRandom() & 0x7FFF) - 0x4000);
            }
            ResetWalkerForLaunch((Actor *) temp_r31_7, 0, var_f31, var_f30);
            M2C_FIELD(temp_r30, u8 *, 2) = 0U;
            break;
        case 20:
            if ((void *) g_levelData->player == NULL) {
                M2C_FIELD(temp_r5, u8 *, 0x1C) = 7U;
                BindActorEventRecord(g_scene->eventRecords, M2C_FIELD(temp_r30, s32 *, 0x8C), actor, (void *) 0x11);
            }
            break;
        case 11:
        case 15:
        case 21:
            break;
        }
    }
    if ((u8) M2C_FIELD(temp_r30, u8 *, 2) != 0) {
        M2C_FIELD(M2C_FIELD(g_levelData->player, void **, 0x74), s8 *, 0x7A) = 8;
    }
    return 0;
}

/**
 * @note Address: 0x800363A8
 * @note Size: 0x40C
 *
 * State handler of TickActorCode06: while the level has a player and no
 * input lock, tests whether the player is within a flat radius that depends
 * on how far above `actor` it is, first for the grab (state 8) and then
 * for the second test that turns `actor` towards the player (state 12).
 */
void TickActorCode06TryPull(ActorTick *tick, Actor *actor, ActorCode6Body *body) {
    Actor *player = g_levelData->player;

    if (player != NULL && !(g_levelData->flags & 0x820)) {
        s32 near;

        if (player == NULL) {
            near = 0;
        } else if (actor == NULL) {
            near = 0;
        } else {
            f32 dz = player->pos.z - actor->pos.z;
            f32 dx = player->pos.x - actor->pos.x;
            f32 dy = player->pos.y - actor->pos.y;
            f32 dist = FastSqrt(dx * dx + dz * dz);
            f32 radius;

            if (dy > 0.6f) {
                radius = -0.0f;
            } else if (dy < 0.0f) {
                radius = -0.0f;
            } else {
                radius = 2.1f - ((1.5f * dy) / 0.6f);
            }
            if (dist < radius) {
                near = 1;
            } else {
                near = 0;
            }
        }
        if (near) {
            ((u8 *) player->extraData)[0x7A] = 8;
            body->state = 8;
            body->unk20 = 0.5f;
            body->unk02 = 1;
            PlaySfxAtPositionB(0xCE, &actor->pos, 20.0f);
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0xA);
            return;
        }
        if (player == NULL) {
            near = 0;
        } else if (actor == NULL) {
            near = 0;
        } else {
            f32 dz = player->pos.z - actor->pos.z;
            f32 dx = player->pos.x - actor->pos.x;
            f32 dy = player->pos.y - actor->pos.y;
            f32 dist = FastSqrt(dx * dx + dz * dz);
            f32 radius;

            if (dy > 5.8f) {
                radius = -0.0f;
            } else if (dy < 0.0f) {
                radius = -0.0f;
            } else if (dy < 0.9f) {
                radius = 0.45f;
            } else if (dy > 5.2f) {
                radius = 0.95f - ((0.36f * (dy - 5.2f)) / 0.6f);
            } else if (dy > 3.7f) {
                radius = 0.95f;
            } else {
                radius = 0.45f + ((0.5f * (dy - 0.9f)) / 2.8f);
            }
            if (dist < radius) {
                near = 1;
            } else {
                near = 0;
            }
        }
        if (near) {
            f32 dz = actor->pos.z - player->pos.z;
            f32 dx = actor->pos.x - player->pos.x;
            f32 inv = FastInvSqrt(dx * dx + dz * dz);
            ActorType8Kind12Data *childExtra;

            body->unk54 = dx * inv;
            body->unk58 = dz * inv;
            actor->param2 = body->frames[0][2];
            ((u8 *) player->extraData)[0x7A] = 8;
            body->unk02 = 1;
            body->state = 0xC;
            body->unk44 = 0.0f;
            body->unk40 = 0.0f;
            body->unk34 = player->pos.x;
            body->unk38 = player->pos.z;
            body->unk24 = player->rot[2].x;
            body->unk28 = player->rot[2].z;
            body->unk30 = body->unk28 * actor->rot[2].z + body->unk24 * actor->rot[2].x;
            body->unk2C = body->unk24 * actor->rot[2].z - body->unk28 * actor->rot[2].x;
            body->unk3C = player->pos.y - actor->pos.y;
            childExtra = (ActorType8Kind12Data *) body->child->extraData;
            childExtra->callback = NULL;
            childExtra->callbackArg = NULL;
            actor->flags &= ~0x40;
            body->copy->flags |= 0x40;
            PlaySfxAtPositionB(0xDA, &actor->pos, 20.0f);
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 7);
        }
    }
}

/**
 * @note Address: 0x800367B4
 * @note Size: 0x270
 *
 * State handler of TickActorCode06 for its state 3: with no player the actor
 * goes back to state 0 and the callbacks of its child are dropped; otherwise
 * it tests whether the player is within reach (a flat radius of 2.3 and a
 * height of at most 0.2 above it) and starts the grab.
 */
void TickActorCode06TryGrabPlayerState6(ActorTick *tick, Actor *actor, ActorCode6Body *body) {
    Actor *player = g_levelData->player;
    s32 near;

    if (player == NULL) {
        ActorType8Kind12Data *childExtra;

        body->state = 0;
        childExtra = (ActorType8Kind12Data *) body->child->extraData;
        childExtra->callback = NULL;
        childExtra->callbackArg = NULL;
        actor->flags &= ~0x40;
        body->copy->flags |= 0x40;
        BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 0x12);
        return;
    }
    if (player == NULL) {
        near = 0;
    } else if (actor == NULL) {
        near = 0;
    } else {
        f32 dz = player->pos.z - actor->pos.z;
        f32 dx = player->pos.x - actor->pos.x;
        f32 dy = player->pos.y - actor->pos.y;
        f32 distSq = dx * dx + dz * dz;
        u8 *actorExtra = (u8 *) actor->extraData;
        f32 dist;
        s32 reached;

        *(f32 *) (actorExtra + 0x7C) = 0.2f;
        dist = FastSqrt(distSq);
        if (*(f32 *) (actorExtra + 0x7C) < 0.0f) {
            *(f32 *) (actorExtra + 0x7C) = 0.0f;
        }
        reached = 0;
        if (dy < 0.2f && dist < 2.3f) {
            reached = 1;
        }
        near = reached != 0;
    }
    if (near) {
        u8 *playerExtra = (u8 *) player->extraData;

        body->unk24 = player->pos.x - actor->pos.x;
        body->unk28 = player->pos.z - actor->pos.z;
        body->unk44 = (actor->pos.y + body->unk60) - player->pos.y;
        if (body->unk44 < 0.0f) {
            body->unk44 = 0.0f;
        }
        {
            f32 ax = body->unk24;
            f32 az = body->unk28;
            f32 hx = actor->rot[2].x;
            f32 hz = actor->rot[2].z;

            body->unk30 = az * hz + ax * hx;
            body->unk2C = ax * hz - az * hx;
        }
        if (playerExtra[0x7A] == 6) {
            if (body->unk44 < 0.0f) {
                body->unk44 = 0.0f;
            } else if (body->unk44 > body->unk60) {
                body->unk44 = body->unk60;
            }
            playerExtra[0x7A] = 8;
            body->unk02 = 1;
            *(u32 *) playerExtra |= 0x10000000;
            SwitchAnimChannel(player, 0);
            body->unk4C = 1.5f;
            body->state = 1;
            body->unk20 = 0.5f;
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 1);
        }
    }
}

/**
 * @note Address: 0x80036A24
 * @note Size: 0x274
 *
 * State handler of TickActorCode06 for its state 0: the same reach test as
 * TickActorCode06TryGrabPlayerState6, but a player in reach is grabbed at once (state 4 when the
 * byte at +0x44 of its extra data is clear, else state 1).
 */
void TickActorCode06TryGrab(ActorTick *tick, Actor *actor, ActorCode6Body *body) {
    Actor *player = g_levelData->player;
    s32 near;

    if (player != NULL && !(g_levelData->flags & 0x820)) {
        if (player == NULL) {
            near = 0;
        } else if (actor == NULL) {
            near = 0;
        } else {
            f32 dz = player->pos.z - actor->pos.z;
            f32 dx = player->pos.x - actor->pos.x;
            f32 dy = player->pos.y - actor->pos.y;
            f32 distSq = dx * dx + dz * dz;
            u8 *actorExtra = (u8 *) actor->extraData;
            f32 dist;
            s32 reached;

            *(f32 *) (actorExtra + 0x7C) = 0.2f;
            dist = FastSqrt(distSq);
            if (*(f32 *) (actorExtra + 0x7C) < 0.0f) {
                *(f32 *) (actorExtra + 0x7C) = 0.0f;
            }
            reached = 0;
            if (dy < 0.2f && dist < 2.3f) {
                reached = 1;
            }
            near = reached != 0;
        }
        if (near) {
            u8 *playerExtra = (u8 *) player->extraData;

            body->unk24 = player->pos.x - actor->pos.x;
            body->unk28 = player->pos.z - actor->pos.z;
            body->unk44 = (actor->pos.y + body->unk60) - player->pos.y;
            if (body->unk44 < 0.0f) {
                body->unk44 = 0.0f;
            }
            {
                f32 ax = body->unk24;
                f32 az = body->unk28;
                f32 hx = actor->rot[2].x;
                f32 hz = actor->rot[2].z;

                body->unk30 = az * hz + ax * hx;
                body->unk2C = ax * hz - az * hx;
            }
            if (playerExtra[0x44] == 0) {
                playerExtra[0x7A] = 8;
                body->state = 4;
                body->unk02 = 1;
                PlaySfxAtPositionB(0xCE, &actor->pos, 20.0f);
                BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 4);
                return;
            }
            if (body->unk44 < 0.0f) {
                body->unk44 = 0.0f;
            } else if (body->unk44 > body->unk60) {
                body->unk44 = body->unk60;
            }
            playerExtra[0x7A] = 8;
            body->unk02 = 1;
            *(u32 *) playerExtra |= 0x10000000;
            SwitchAnimChannel(player, 0);
            body->unk4C = 1.5f;
            body->state = 1;
            body->unk20 = 0.5f;
            BindActorEventRecord(g_scene->eventRecords, body->param, actor, (void *) 1);
        }
    }
}
