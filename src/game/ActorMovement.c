#include <dolphin/types.h>
#include "game/RefreshCourseBasis.h"
#include "game/RebuildCourseBasis.h"
#include "game/fn_80011418.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/RewindSnapshotRing.h"
#include "game/AllocSnapshotRingSlot.h"
#include "game/ActorSnapshot.h"
#include "game/RewindActorSnapshot.h"
#include "game/GetSweepPathApexPoint.h"
#include "game/IndexedElementArray.h"
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/GroundProbe.h"
#include "game/OctreeCollision.h"
#include "game/Scene.h"
#include "game/TestVerticalProbeVsActor.h"
#include "game/FindSurfacesAboveAndBelow.h"
#include "game/fn_800B6FE0.h"
#include "game/FindGroundHeightForActor.h"
#include "game/FindGroundHeightFromActorPos.h"
#include "game/fabsf.h"
#include "game/FindGroundHeightWithOctree.h"
#include "game/FindGroundHeight.h"
#include "game/FindFirstGroundHit.h"
#include "game/MovementKindParams.h"
#include "game/PsVec.h"
#include "game/RenderSlotExtraData.h"
#include "game/BuildAabbCorners.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/CollectSweepQueryNodes.h"
#include "game/EnsureProbeOffset.h"
#include "game/FindGroundReachFraction.h"
#include "game/FindSteppableNodeAhead.h"
#include "game/SweepQuery.h"
#include "game/TestAabbAgainstFrustum.h"
#include "game/TestPointWithinScaledRadiusOfAabb.h"
#include "game/TestSphereVsOrientedBoxNode.h"
#include "game/TransformPoints.h"
#include "game/fn_8001267C.h"
#include "game/RotatePoint.h"
#include "game/ProbeNodeGroundHeight.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/AbandonGroundMovement.h"
#include "game/FireActorMovementEvent.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PSMathAsm.h"


#include "game/fn_8004F678.h" /* real canonical 0-arg signature - see that header's own doc comment */
#include "game/UnitAxes.h"
#include "game/fn_80012BD4.h"
#include "game/RefineActorGroundY.h"
#include "game/AdvanceTrackCursor.h"
#include "game/RenderSlotAnim.h"
#include "game/MTRandomFloat.h"
#include "game/BuildRotationMatrices.h"
#include "game/Vec3NormalizeH.h"
#include "game/StartActorEvent.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"
#include "game/CalcProjectileRange.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/UpdateHitReactionMovementState.h"
#include "game/PoolNodeList.h"
#include "game/ResolvedCourseHandle.h"

#include "game/DispatchActorMovementState.h"



/* Still-undecompiled siblings in this dispatch table, OUTSIDE this
 * pass's 4 assigned targets. Real disasm shows several of them invoked
 * with NO explicit register reload before their `bl` (r3/r4/f1 simply
 * carry the switch's own (arg0, arg1, farg0) unchanged) - correlated
 * exactly with which jump-table index is UNIQUE vs SHARED between 2+
 * case labels (shared targets DO get an explicit reload); given the 5
 * already-landed siblings above share this exact (void*, void*, f32)
 * signature regardless of whether their own call sites here reload,
 * the same signature/argument shape is used uniformly below and MWCC's
 * own codegen is left to decide the reload, matching the fact that
 * UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateYWindowMovementState/UpdateYBlendMovementState/UpdateSwingRotationMovementState (already
 * confirmed 3-arg) are ALSO among the "no reload" call sites here. */
#include "game/UpdateCorridorFallbackSearchMovementState.h"
/* a DIFFERENT, materially different ground/ledge-probe subsystem per this pass's own scope note - not chased, only called from here */
#include "game/UpdateGroundLedgeProbeMovementState.h"
#include "game/UpdateCorridorGroundNormalMovementState.h"

#include "game/GetAttachPointPositions.h"
#include "game/AddPlayerSlotFloatDelta.h"
#include "game/IncrementStickyErrorCounter.h"
#include "game/UpdateGroundProbeMovementState.h"
#include "game/UpdateHoleCompletionMovementState.h"
#include "game/UpdateSwingCorridorMovementState.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/UpdateYWindowMovementState.h"
#include "game/UpdateYBlendMovementState.h"
#include "game/UpdateCorridorFollowMovementState.h"
#include "game/UpdateCorridorFollowVariantMovementState.h"
#include "game/UpdateGroundSlideMovementState.h"
#include "game/UpdateSurfaceSlideMovementState.h"
#include "game/UpdateScrollSurfaceMovementState.h"
#include "game/UpdateCorridorFollowDelayedMovementState.h"
#include "game/UpdateCorridorLandingSearchMovementState.h"
#include "game/UpdateTexturedSurfaceRollMovementState.h"
#include "game/UpdateCorridorFollowQuickSoundMovementState.h"
#include "game/UpdateCorridorFollowQuickMovementState.h"
#include "game/fn_8003E3D4.h"
#include "game/SpawnSpark.h"
#include "game/PushSweepEndOutOfNode.h"
#include "game/FindNodeHitBySweep.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/FloatSplitUtil.h"
#include "game/DispatchActorHit.h"
#include "game/GetReflectionAngle.h"
#include "game/NormalizeVec3Into.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/ActorProbeTail.h"
#include "game/TryCollectMotionSweep.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/StartSceneViewFollow.h"


/* Still-undecompiled callees OUTSIDE this pass's own scope - signatures
 * inferred strictly from THIS function's own real disasm at each call
 * site (registers actually populated immediately before each `bl`), not
 * independently confirmed against their own bodies. */
#include "game/sweep_800B7C14.h"
#include "game/AccumulateSweepAgainstFaceRecordList.h"
#include "game/GroundPlane.h"
#include "game/LaunchLedgeMarker.h"
#include "game/ActorPairEffectExtraData.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/GetScrollSurfaceVelocity.h"
#include "game/MTRandom.h"
#include "game/MotionSweep.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/AlignToTrackSegment.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/CopySceneSlotView.h"
#include "game/ActivateSceneView.h"
#include "game/ActorGroundFrame.h"


/* Still-undecompiled callees OUTSIDE this pass's own scope - signatures
 * inferred strictly from THIS function's own real disasm at each call
 * site, not independently confirmed against their own bodies. */
#include "game/RefineActorGroundY.h"
#include "game/fn_8004F678.h"
/* SetVec3.h/SetupVec3AddPairedSingle.h - real headers, used directly (was flagged
 * by a scattered-extern scan: local externs here disagreed with both on
 * type AND arg count - see the SetupVec3AddPairedSingle call site's own comment for the
 * real bug this uncovered). */
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SceneCamera.h"
/* StartActorEvent.h - real header (confirmed via other real callers
 * FinishHitReaction.c/ObjectTriggerCheck.c). Ground-truth disasm at both
 * of this file's own call sites (0x80017178/0x800174d0) confirms retail
 * really does pass the `g_resolvedCourseHandle.hazardSoundSlot` s16 value already being read
 * for the surrounding `!= 0` gate as the real 2nd argument, plus a 3rd
 * `(void *) 2` and a 4th `0` - this file's local extern/call sites were
 * missing that 2nd argument entirely (dropping the gate value on the
 * floor instead of forwarding it), a real bug now fixed. */
#include "game/StartActorEvent.h"
/* Real 6-arg signature (game/InitRumbleChannelPattern.h) - this file's own
 * local extern/call sites were missing the real 2nd argument (the channel
 * index, `(s8) *(slot+0x91)` - already being read for the surrounding
 * `>= 0` gate but dropped on the floor instead of forwarded), confirmed
 * via ground-truth disasm at both of this file's own call sites
 * (0x800171e0/0x8001766c: r4 stays live from the `lbz`/`extsb.` gate
 * check straight through to the `bl`), same class of bug as the
 * StartActorEvent call sites above. Fixed. */
#include "game/InitRumbleChannelPattern.h"
#include "game/CommitSwingHitReaction.h"
#include "game/AddPlayerSlotCounterDelta.h"
#include "game/GroundProbeAsm.h"
#include "game/fn_8004F6A4.h"
#include "game/GetStickWorldDirection.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/TestPointVsActor.h"
#include "game/StepRootMotionOnGround.h"
#include "game/GroundHeightAbove.h"
#include "game/TransformPoint.h"
#include "game/FloorBoundAt.h"
#include "game/fn_8004FA08.h"




#include "game/RefineActorGroundY.h" /* real confirmed 4-arg signature (see that header's own doc comment) - was a stale local void-return/void*-param extern here, harmless since this call site's own result was always discarded, but now uses the real header instead */
/* FindGroundReachFraction/FindSteppableNodeAhead/StepRootMotionOnGround/UpdateSwingCorridorMovementState sit inside this pass's
 * own 0x80011000-0x80021000 span but are not among its 11 assigned
 * targets - left as evidenced externs, not decompiled here. */

/* FindFirstGroundHit/StepRootMotionOnGround: both now canonicalized to their real widest-
 * evidence signatures (game/FindFirstGroundHit.h/game/StepRootMotionOnGround.h). MWCC hard-
 * errors on a block-scope extern that redeclares a visible file-scope one
 * with a different type, so none of these stay at file scope here - each
 * function below carries its own function-local extern (same fix class
 * as this project's DebugMarkerEventUtils.c fusion). */

#include "game/NormalizeVec3Into.h"
#include "game/LerpVec3.h"
#include "game/UpdateGroundLedgeProbeMovementState.h"
#include "game/fn_8004F858.h"
#include "game/fn_8004F884.h"
#include "game/UpdateCorridorFallbackSearchMovementState.h"
#include "game/UnlockBottleCap.h"
#include "game/FinishHitReaction.h"
#include "game/fn_8004D4B8.h"

#include "game/GetAttachPointPositions.h" /* real 5-arg call confirmed at both call sites - the extra 2 GPRs m2c saw at one site are leftover node-copy registers, not real args */




/* Still-undecompiled callees OUTSIDE this pass's assigned address range -
 * left as evidenced externs rather than chased transitively. Signatures
 * below are inferred strictly from THIS function's own real disasm at
 * each call site (registers actually populated immediately before each
 * `bl`), matching the already-confirmed real signatures used by
 * game/UpdateCorridorFollowMovementState.c's own sibling movement-state handler where the same
 * callees are shared. */

#include "game/RefineActorGroundY.h" /* real confirmed 4-arg signature (see that header's own doc comment) - matches both real call sites below exactly */


/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
/* returns a small player/mode index used both as a bool and as a table column selector */
#include "game/FindGroundHeight.h" /* real 3rd arg is void **hitOut (see its own header); this call site always passes literal 0 (NULL), confirmed - compiles identically either way */
#include "game/fn_80021620.h"
#include "game/fn_8004F7E4.h"
#include "game/fn_8004F8B4.h"
/* real out-param shape confirmed at 3 call sites (a 3-word position plus a trailing s32) */
#include "game/fn_8004F678.h"





/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
#include "game/FindGroundHeight.h" /* real 3rd arg is void **hitOut (see its own header); this call site always passes literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
#include "game/fn_8001267C.h" /* real 5th arg is void **hitOut (see its own header); this file's 3 call sites always pass literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
#include "game/SaveSlotState.h"

/* Still-undecompiled callees OUTSIDE this pass's assigned address range
 * (all well below 0x80011000) - left as evidenced externs rather than
 * chased transitively, per this pass's own scope. Signatures below are
 * inferred strictly from THIS function's own real disasm at each call
 * site (registers actually populated immediately before each `bl`), not
 * independently confirmed against FindFirstGroundHit/FindNodeHitBySweep/PushSweepEndOutOfNode's
 * own bodies. */

/* FindFirstGroundHit: `out` is a pointer into the MIDDLE of a caller-
 * owned scratch record - confirmed via disasm because the SAME physical
 * stack bytes get read at both NEGATIVE and POSITIVE offsets relative to
 * different calls' own `out` argument in this very function (see the
 * `st` scratch frame below, modeled as one flat buffer rather than
 * several named locals specifically to preserve that real aliasing).
 * Returns a 0-4 band code that the caller uses to pick one of the
 * fields `out` wrote. Real canonical signature is 3-arg (game/
 * FindFirstGroundHit.h); 2nd param genuinely unread, filled with 0 at these
 * 2-arg-only call sites. */

/* FindNodeHitBySweep/PushSweepEndOutOfNode: both take 4 pointer args (GPR r3-r6) then one
 * float, the sweep threshold (f1). Neither reads f2/f3 on entry (each
 * loads them fresh before first use). PushSweepEndOutOfNode additionally takes a
 * leading node pointer (the hit result from a prior FindNodeHitBySweep call)
 * ahead of `self`. */

#include "game/InitRumbleChannelPattern.h"

/* UpdateCorridorFallbackSearchMovementState now has a real confirmed header
 * (game/UpdateCorridorFallbackSearchMovementState.h, f32 return - the
 * function itself has since been landed in
 * game/GroundProbeAndHitReactionMovementStates.c) - was a stale local
 * void-return extern here, harmless since both call sites below discard
 * the result, now uses the real header instead. */
#include "game/UpdateCorridorFallbackSearchMovementState.h"


/* GetAttachPointPositions: real output-struct shape unconfirmed (out of this pass's
 * scope) - `vecA`/`vecB` below are the Vec slots retail's cross/dot
 * math reads. */
#include "game/GetAttachPointPositions.h"
#include "game/StartWalkerLaunch.h"
#include "game/ActorStateContext.h"
#include "game/Atan2Poly.h"
#include "game/FastSqrt.h"
#include "game/StartJumpToward.h"
#include "game/StartRandomLob.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/StartWalkerSweep.h"
#include "game/StartWalkerSweepUnscaled.h"
#include "game/SetActorStateAndForward.h"
#include "game/InvokeMarker.h"

extern const f32 lbl_8029CB0C;
extern const f32 lbl_8029CB1C;
extern const f32 lbl_8029CB20;
extern const f32 lbl_8029CB04;
extern const f32 lbl_8029CAD0;
extern const f32 lbl_8029CADC;
extern const f32 lbl_8029CAE8;
extern const f32 lbl_8029CAF0;
extern const f32 lbl_8029CAF8;
extern const f32 kProbeForwardScale;
extern const f32 kProbeBoxScale;
extern const f32 lbl_8029CB10;
extern const f32 lbl_8029CB14;
extern const f32 lbl_8029CB18;
extern const f32 lbl_8029CB34;
extern const f32 lbl_8029CB38;
extern const f32 lbl_8029CB3C;
extern const f32 lbl_8029CB40;
extern const f32 lbl_8029CB58;
extern const f32 lbl_8029CB5C;
extern const f32 lbl_8029CB60;
extern const f32 lbl_8029CB64;
extern const f32 lbl_8029CB6C;
extern const f32 lbl_8029CB74;
extern const f32 lbl_8029CB78;
extern const f32 lbl_8029CB7C;
extern const f32 lbl_8029CB80;
extern const f32 lbl_8029CB44;
extern const f32 lbl_8029CB48;
extern const f32 lbl_8029CB4C;
extern const f32 lbl_8029CB9C;
extern const f32 lbl_8029CBA0;
extern const f32 lbl_8029CBA4;
extern const f32 lbl_8029CBA8;


extern const f32 lbl_8029CAEC;


extern const f32 lbl_8029CAF8; /* 0.75f */

extern const f32 lbl_8029CB24;


extern const f32 lbl_8029CB28;


extern const f32 lbl_8029CB2C;


extern const f32 lbl_8029CB30;


extern f32 lbl_8029BC48;


extern s16 lbl_80169554[]; /* per-hazard marker-callback-index table, indexed by GetCoursePlanetIndex()'s own return - real element count/shape unconfirmed */


extern const f32 lbl_8029CAD8;


extern const f32 lbl_8029CB68;


extern const f32 lbl_8029CB70;





















extern const f32 lbl_8029CB84;


extern const f32 lbl_8029CAD4;


extern const f32 lbl_8029CAF0;


extern const f32 lbl_8029CAF4;


extern const f32 lbl_8029CB08;


extern const f32 lbl_8029CB88;


extern const f32 lbl_8029CB8C;





























extern const f32 lbl_8029CB90;




extern const f32 lbl_8029CB94;




extern const f32 lbl_8029CB98;









extern s16 lbl_80169534[]; /* 2-column-per-row lookup table, indexed [state*0xA + GetCoursePlanetIndex()*2] below */


extern const f32 lbl_8029CBAC; /* pi */


extern const f32 lbl_8029CBB0; /* 45.0f */


extern const f32 lbl_8029CBB4; /* 180.0f */


extern const f32 lbl_8029CBB8; /* 70 degrees, in radians */


extern const f32 lbl_8029CBBC; /* 10 degrees, in radians */

/**
 * @note Address: 0x800112CC
 * @note Size: 0x14C
 * @note Match: 91.27% (fuzzy)
 *
 * The out-of-line copy of RefreshCourseBasis: rebuilds the course state's
 * frame from the actor's first three node points. Returns whether the
 * points were available.
 */
s32 RebuildCourseBasis(void *actor, void *courseState) {
    return RefreshCourseBasis((Actor *) actor, (u8 *) courseState);
}

/**
 * @note Address: 0x80011418
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is dead (retail's own body never reads it). If `b`'s own +0x118
 * pointer is non-NULL: walks `b->0xD0`'s own +4/+8 pointer chain to
 * read a texture id halfword at +0x2E, looks up a texture cache slot
 * via GetTextureCacheSlot(g_renderState->0x1168, texId) (same helper
 * game/ActorEventHandlerCluster_80026A30.c's own OpSetMessageTexCache-
 * SlotField0x8 uses), and if that slot's own +0x1E byte is nonzero,
 * writes `b->0x118`'s own +0x27 byte plus `b`'s own +0xE0 halfword
 * into the slot's own +0x20 pointer's own +0x8 halfword field (same
 * "slot->0x20->0x8" write target as that other function). Was
 * previously unclaimed; no real caller found via static analysis yet -
 * the pre-existing header's real 2-arg signature already correct.
 * Real struct/field names unconfirmed - kept as raw offsets.
 */
void fn_80011418(void *a, void *b) {
    u8 *bB = (u8 *) b;
    u8 *extra = *(void **) (bB + 0x118);

    if (extra != NULL) {
        u8 *root = *(void **) (bB + 0xd0);
        u8 *arrBase = *(void **) (root + 4);
        u8 *elem = *(void **) (arrBase + 8);
        s32 texId = *(u16 *) (elem + 0x2e);
        void *base = g_renderState.texBindingCache;
        u8 *slot = (u8 *) GetTextureCacheSlot(base, texId);

        if (slot != NULL && slot[0x1e] != 0) {
            u16 val = (u16) (extra[0x27] + *(u16 *) (bB + 0xe0));
            *(u16 *) ((u8 *) *(void **) (slot + 0x20) + 8) = val;
        }
    }
}

/**
 * @note Address: 0x8001149C
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Clamps a scroll/index position (arg1) against a bounded window derived from
 * arg0+0x74's own +0x110 nested struct: a 13-bit count field (+0x7E, bits
 * 3..15) minus 1 is the max valid index (returns -1 if arg1 is out of range,
 * or if the +0x80/+0x7E gap is under 0x78); otherwise clamps arg1 so it never
 * sits within 0xF of the max. Real struct/field names unconfirmed.
 */
s32 fn_8001149C(void *arg0, s32 arg1) {
    s32 temp_r3;
    s32 var_r4;
    u16 temp_r5;
    void *temp_r6;

    var_r4 = arg1;
    temp_r6 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), void **, 0x110);
    temp_r5 = M2C_FIELD(temp_r6, u16 *, 0x7E);
    temp_r3 = ((temp_r5 >> 3U) & 0x1FFF) - 1;
    if ((temp_r3 < 0) || (temp_r3 <= var_r4)) {
        return -1;
    }
    if ((s32) (M2C_FIELD(temp_r6, u16 *, 0x80) - temp_r5) < 0x78) {
        return -1;
    }
    if ((s32) (temp_r3 - var_r4) < 0xF) {
        var_r4 = temp_r3 - 0xF;
    }
    return var_r4;
}

/**
 * @note Address: 0x800114F4
 * @note Size: 0xA4
 *
 * Clamps `rank` to at most `anim`'s own extraData->0x110 sub-object's
 * own +0x7E u16 field divided by 8, minus 1 (floored at 0), then calls
 * SaveActorSnapshot(g_levelData+0x7C0, anim, extraData), RewindSnapshotRing(clamped
 * rank + 1), and AllocSnapshotRingSlot() to pop a ring-buffer slot - if a slot
 * was available, forwards it to RestoreActorSnapshot(slot, anim, extraData) and
 * ORs flag bit 0x80 into extraData's own +0x0 flags word.
 *
 * Confirmed callers: game/AttractMode.c and
 * game/UpdateChampionSwingPhase.c (both `RewindActorSnapshot(anim, rank)`).
 *
 * @note Match: 100% (TRUE) - widening the +0x7E field's local from u16
 * to u32 at load time (keeping the `>>3` fully in the unsigned domain)
 * was needed to get retail's own `srwi` instead of a sign-extending
 * `srawi` for that shift.
 */
void RewindActorSnapshot(void *anim, s32 rank) {
    u8 *extraData = *(u8 **) ((u8 *) anim + 0x74);
    u8 *sub = *(u8 **) (extraData + 0x110);
    u32 raw = *(u16 *) (sub + 0x7E);
    s32 maxRank = (s32) (raw >> 3) - 1;
    void *slot;

    if (maxRank < 0) {
        maxRank = 0;
    }
    if (maxRank < rank) {
        rank = maxRank;
    }

    SaveActorSnapshot((ActorSnapshot *) ((u8 *) g_levelData + 0x7C0), (Actor *) anim, (RenderSlotExtraData *) extraData);
    RewindSnapshotRing(rank + 1);

    slot = AllocSnapshotRingSlot();
    if (slot != NULL) {
        RestoreActorSnapshot((ActorSnapshot *) slot, (Actor *) anim, (RenderSlotExtraData *) extraData);
        *(u32 *) extraData |= 0x80;
    }
}

/**
 * @note Address: 0x80011598
 * @note Size: 0x8C
 * @note Match: 93.51% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (10/36-instruction
 * residual, exact instruction count match), accepted as honest.
 *
 * Given `a`'s own +0x74->+0x110 track struct (`tr`): reads a clamp
 * target index from `tr->0x7C` (a signed halfword) - if it's -1, uses
 * index 0 (unclamped indicator); otherwise clamps it to at most
 * `tr->0x80 - 1` (an unsigned halfword count), setting a "clamped"
 * flag if it had to reduce it. Looks up the (possibly clamped) index
 * via `GetIndexedElement(tr->0x78, index)`, copies the
 * returned 12-byte record into `dest`, and returns the "clamped" flag
 * (1 if the index had to be reduced, 0 otherwise). Was previously
 * unclaimed; no real caller found via static analysis - may be
 * reached via a still-unidentified indirect call.
 */
s32 GetSweepPathApexPoint(Actor *a, Vec *dest) {
    u8 *tr = *(void **) ((u8 *) a->extraData + 0x110);
    s32 idx;
    s32 clamped = 0;
    void *record;
    s32 w1, w0;

    if (*(s16 *) (tr + 0x7c) == -1) {
        idx = 0;
    } else {
        idx = *(s16 *) (tr + 0x7c);

        if (idx < *(u16 *) (tr + 0x80)) {
            /* no clamp needed */
        } else {
            idx = *(u16 *) (tr + 0x80) - 1;
            clamped = 1;
        }
    }

    record = GetIndexedElement(*(void **) (tr + 0x78), idx);

    w1 = *(s32 *) ((u8 *) record + 4);
    w0 = *(s32 *) record;
    *(s32 *) dest = w0;
    *(s32 *) ((u8 *) dest + 4) = w1;
    *(s32 *) ((u8 *) dest + 8) = *(s32 *) ((u8 *) record + 8);

    return clamped;
}

/**
 * @note Address: 0x80011624
 * @note Size: 0x188
 * @note Match: 100% (fuzzy)
 *
 * Sibling of FindGroundHeight: the height of the ground under `pos` for `actor`
 * (`obj` holds its reach: +0x80 for the node search, +0xF0 as the highest a
 * steppable surface may be). Starts from the octree's nearest surface
 * (-1 when there is none), then takes the highest steppable node below that
 * reach, then the floor and the ceiling of the ground probe when they are
 * within half a unit of the current height. Stores the height back in
 * pos[1], gives the node the result came from to `hitOut` (if not NULL) and
 * returns the kind of surface found.
 */
s32 FindGroundHeightForActor(void *actor, void *obj, f32 *pos, Actor **hitOut) {
    s32 code;
    Actor *node;
    Actor *hit;
    GroundProbe probe;
    f32 best;
    f32 out[3];
    s32 bits;

    hit = NULL;
    code = 0;
    probe.pos = *(Vec *) pos;
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &probe.pos, &best) == 0) {
        code = -1;
        best = lbl_8029CAE0;
    }
    node = fn_800B6FE0(actor, &probe.pos, *(f32 *) ((u8 *) obj + 0x80));
    for (; node != NULL; node = node->resultNext) {
        if ((node->flags & ACTOR_FLAG_STEPPABLE) &&
            TestVerticalProbeVsActor(node, actor, &probe.pos.x, out, lbl_8029CAE4) != 0 &&
            best < out[1] && out[1] < *(f32 *) ((u8 *) obj + 0xF0)) {
            best = out[1];
            hit = node;
            code = 3;
        }
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if ((bits & 1) && best < probe.floorY && pos[1] - probe.floorY < lbl_8029CAE8) {
        best = probe.floorY;
        code = 1;
        hit = probe.floorNode;
    }
    if ((bits & 2) && best < probe.ceilY && probe.ceilY - pos[1] < lbl_8029CAE8) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if (hitOut != NULL) {
        *hitOut = hit;
    }
    pos[1] = best;
    return code;
}

/**
 * @note Address: 0x800117AC
 * @note Size: 0x198
 * @note Match: 100% (fuzzy)
 *
 * Sibling of FindGroundHeightForActor that probes from `actor`'s own position and takes
 * the floor, ceiling and platform surfaces of the ground probe when they lie
 * below the reach in `obj` (+0xF0) and above the best height so far. Stores
 * the height found in `heightOut`, gives the node it came from to `hitOut`
 * (if not NULL) and returns the kind of surface found.
 */
s32 FindGroundHeightFromActorPos(void *actor, void *obj, f32 *heightOut, Actor **hitOut) {
    s32 code;
    Actor *node;
    Actor *hit;
    GroundProbe probe;
    f32 best;
    f32 out[3];
    s32 bits;

    hit = NULL;
    code = 0;
    probe.pos = ((Actor *) actor)->pos;
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, &probe.pos, &best) == 0) {
        code = -1;
        best = lbl_8029CAE0;
    }
    node = fn_800B6FE0(actor, &probe.pos, *(f32 *) ((u8 *) obj + 0x80));
    for (; node != NULL; node = node->resultNext) {
        if ((node->flags & ACTOR_FLAG_STEPPABLE) &&
            TestVerticalProbeVsActor(node, actor, &probe.pos.x, out, lbl_8029CAE4) != 0 &&
            best < out[1] && out[1] < *(f32 *) ((u8 *) obj + 0xF0)) {
            best = out[1];
            hit = node;
            code = 3;
        }
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if ((bits & 1) && best < probe.floorY) {
        best = probe.floorY;
        code = 1;
        hit = probe.floorNode;
    }
    if ((bits & 2) && probe.ceilY < *(f32 *) ((u8 *) obj + 0xF0) && best < probe.ceilY) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if ((bits & 4) && probe.platformY < *(f32 *) ((u8 *) obj + 0xF0) && best < probe.platformY) {
        best = probe.platformY;
        code = 2;
    }
    if (hitOut != NULL) {
        *hitOut = hit;
    }
    *heightOut = best;
    return code;
}

/**
 * @note Address: 0x80011944
 * @note Size: 0x264
 * @note Match: 95.9% (fuzzy)
 *
 * Ground lookup for `actor` that also reports a hit on the octree's own
 * surface (code 5) and stays inside the state `obj`'s reach: the octree gives
 * the starting height (or -1 when it holds nothing there), and the surface
 * hit under `actor` is recorded in lbl_8029C088 when it is within obj+0x80
 * and below lbl_8029CAEC. Steppable nodes near `actor` (code 3), then the
 * ground probe's floor and ceiling (code 1) and platform (code 2) surfaces
 * replace it when higher and below the reach in obj+0xF0. Fails (-1) unless
 * the best height is at or above `actor`'s own and within lbl_8029CAF0 of it;
 * otherwise stores the height in `heightOut`, the node it came from in
 * `hitOut` (if not NULL) and returns the code.
 *
 * NonMatching: register allocation - retail keeps the query point's address
 * in a saved register and re-adds obj+0xEC at each use, where this compile
 * holds obj+0xEC in one; and retail's absolute value is a paired-single
 * ps_abs where fabsf compiles to an fabs.
 */
s32 FindGroundHeightWithOctree(void *actor, void *obj, f32 *heightOut, Actor **hitOut) {
    s32 code;
    OctreeNode *leaves;
    OctreeRoot *root;
    Actor *node;
    Actor *hit;
    Vec *surface;
    GroundProbe probe;
    Vec hitPos;
    f32 best;
    f32 dist;
    f32 out[3];
    s32 bits;

    probe.pos = ((Actor *) actor)->pos;
    hit = NULL;
    code = 0;
    root = g_scene->field0x1C;
    leaves = CollectLeavesInBox(root, (Vec *) ((u8 *) obj + 0xEC), &probe.pos);
    if (leaves != NULL) {
        surface = FindNearestFaceInLeaves(root, leaves, &probe.pos, &dist);
        if (surface != NULL && fabsf(dist) < *(f32 *) ((u8 *) obj + 0x80) && surface->y < lbl_8029CAEC) {
            lbl_8029C088 = surface;
            code = 5;
        }
        if (SegmentHitsLeafFaces(root, leaves, (Vec *) ((u8 *) obj + 0xEC), &probe.pos, &hitPos) != 0) {
            best = hitPos.y;
        } else {
            FindClosestGroundPlane(root, leaves, &probe.pos, &best);
        }
    } else {
        code = -1;
        best = lbl_8029CAE0;
    }
    node = fn_800B6FE0(actor, &probe.pos, *(f32 *) ((u8 *) obj + 0x80));
    for (; node != NULL; node = node->resultNext) {
        if ((node->flags & ACTOR_FLAG_STEPPABLE) &&
            TestVerticalProbeVsActor(node, actor, &probe.pos.x, out, lbl_8029CAE4) != 0 &&
            best < out[1] && out[1] < *(f32 *) ((u8 *) obj + 0xF0)) {
            best = out[1];
            hit = node;
            code = 3;
        }
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if ((bits & 1) && best < probe.floorY) {
        best = probe.floorY;
        code = 1;
        hit = probe.floorNode;
    }
    if ((bits & 2) && probe.ceilY < *(f32 *) ((u8 *) obj + 0xF0) && best < probe.ceilY) {
        best = probe.ceilY;
        code = 1;
        hit = probe.ceilNode;
    }
    if ((bits & 4) && probe.platformY < *(f32 *) ((u8 *) obj + 0xF0) && best < probe.platformY) {
        best = probe.platformY;
        code = 2;
    }
    if (((Actor *) actor)->pos.y <= best && lbl_8029CAF0 + ((Actor *) actor)->pos.y > best) {
        if (hitOut != NULL) {
            *hitOut = hit;
        }
        *heightOut = best;
        return code;
    }
    return -1;
}

/**
 * @note Address: 0x80011BA8
 * @note Size: 0x228
 * @note Match: 93.73% (fuzzy)
 *
 * Real signature derived from its own richest caller
 * (game/UpdateHoleCompletionMovementState.c) - see include/game/FindGroundHeight.h's own comment.
 *
 * A ground/ledge-probe classifier: tries a handful of already-existing
 * (still-unclaimed) search helpers against `g_scene->field0x1C`'s
 * collision context, then walks the `Actor` result list returned
 * by `fn_800B6FE0` looking for the highest-Y steppable node
 * (`TestVerticalProbeVsActor`'s own `out[1]`), then runs one more
 * search (`FindSurfacesAboveAndBelow`) whose 3-bit result mask can either return `1`
 * immediately (a hard "hazard" classification) or feed 2 more
 * best-so-far updates. The whole thing funnels into a single running
 * `best` (highest Y value seen) plus `code` (the classification to
 * return), gated at the very end by whether `actor`'s own Y sits in the
 * half-open `[best, best + lbl_8029CAF0)` band - i.e. `code` is only
 * actually returned when `best` is a close, slightly-above match for the
 * actor's current Y; otherwise the whole search reports "no match" (-1).
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/FindGroundHeight.s / the retail DOL directly).
 */
s32 FindGroundHeight(void *actor, void *obj, void **hitOut) {
    Actor *self = actor;
    GroundProbe probe;
    f32 best = lbl_8029CAE0;
    s32 code = -1;
    void *candidate;
    Actor *node;
    s32 bits;
    void *ctx;

    probe.pos = self->pos;
    ctx = g_scene->field0x1C;

    candidate = CollectLeavesInBox(ctx, (Vec *) ((u8 *) obj + 0xec), &self->pos);
    if (candidate != NULL) {
        void *hit = FindNearestFaceInLeaves(ctx, candidate, &self->pos, NULL);
        if (hit != NULL && *(f32 *) ((u8 *) hit + 4) < lbl_8029CAD4) {
            code = 5;
        } else {
            /* Real 3-float buffer, not a single f32 - confirmed via this
             * file's own disasm (0x80011C50/0x80011C60: `addi r7,r1,0x18`
             * passes a 0xc-byte stack slot, and only `lfs f0,0x1c(r1)`
             * (offset+4, the Y component) is read back afterward):
             * FindSegmentFaceHitInLeaf (game/OctreeCollision.c) writes a segment hit
             * point (a Vec), not a distance, into this pointer. */
            Vec tmp;
            if (SegmentHitsLeafFaces(ctx, candidate, (Vec *) ((u8 *) obj + 0xec), &self->pos, &tmp) != 0) {
                best = tmp.y;
                code = 0;
            } else if (FindClosestGroundPlane(ctx, candidate, &self->pos, &best) != 0) {
                code = 0;
            }
        }
    }

    node = fn_800B6FE0(actor, &probe.pos, *(f32 *) ((u8 *) obj + 0x80));

    for (; node != NULL; node = node->resultNext) {
        if (node->flags & ACTOR_FLAG_STEPPABLE) {
            f32 out[3];
            if (TestVerticalProbeVsActor(node, actor, &probe.pos.x, out, lbl_8029CAE4) != 0) {
                if (best < out[1]) {
                    if (hitOut != NULL) {
                        *hitOut = node;
                    }
                    best = out[1];
                    code = 3;
                }
            }
        }
    }

    bits = FindSurfacesAboveAndBelow(&probe);

    if (bits & 1) {
        if (best < probe.floorY) {
            best = probe.floorY;
            code = 1;
        }
    }

    if (bits & 2) {
        if (*(f32 *) ((u8 *) obj + 0xf0) >= probe.ceilY) {
            return 1;
        }
    }

    if (bits & 4) {
        if (best < probe.platformY) {
            best = probe.platformY;
            if (probe.platformNode->flags & 0x1000) {
                code = 4;
            } else {
                code = 2;
            }
        }
    }

    if (self->pos.y <= best && self->pos.y + lbl_8029CAF0 > best) {
        return code;
    }

    return -1;
}

/**
 * @note Address: 0x80011DD0
 * @note Size: 0x34C
 * @note Match: 96.08% (fuzzy)
 *
 * How far along the actor's facing (rot[2]) the ground stays under it, as a
 * fraction of `reach`: the distance runs from its movement kind's distance
 * limit to that limit plus `reach`. Probes the point at the far end, then
 * bisects (four halvings, or three quarter steps when the far end is blocked
 * by a platform) toward the edge of the ground, a nearest octree surface or
 * an overhead surface deciding which side each probe falls on. Stores the
 * fraction in `dst` (0 when it comes out negative) and returns whether a
 * bisection ran.
 */
s32 FindGroundReachFraction(Actor *actor, RenderSlotExtraData *extra, f32 *dst, f32 reach) {
    GroundProbe probe;
    f32 nearest;
    f32 limit;
    f32 span;
    f32 fraction;
    f32 step;
    f32 distance;
    OctreeRoot *root;
    s32 bits;
    s32 found;
    s32 i;

    limit = lbl_80168EE0[extra->modelKind].unk08;
    span = reach + limit;
    ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], span, &actor->pos);
    root = g_scene->field0x1C;
    if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0) {
        nearest = lbl_8029CAE0;
    }
    bits = FindSurfacesAboveAndBelow(&probe);
    if (bits & 4) {
        if (probe.platformY < nearest) {
            step = lbl_8029CAE8;
            fraction = step;
            for (i = 0; i < 4; i++) {
                step = step * lbl_8029CAE8;
                distance = fraction * reach + limit;
                ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
                if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) != 0) {
                    if (nearest < probe.pos.y) {
                        fraction += step;
                    } else {
                        fraction -= step;
                    }
                } else {
                    fraction += step;
                }
            }
            found = 1;
        } else if ((bits & 2) && probe.ceilY - probe.pos.y <= lbl_8029CAF4) {
            step = lbl_8029CAE8;
            fraction = step;
            for (i = 0; i < 4; i++) {
                step = step * lbl_8029CAE8;
                distance = fraction * reach + limit;
                ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
                if (FindSurfacesAboveAndBelow(&probe) & 2) {
                    fraction -= step;
                } else {
                    fraction += step;
                }
            }
            found = 1;
        } else {
            found = 0;
            fraction = lbl_8029CAF8;
            for (i = 0; i < 3; i++) {
                distance = fraction * span;
                ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
                if (!(FindSurfacesAboveAndBelow(&probe) & 4)) {
                    found = 1;
                    break;
                }
                if (FindNearestNodeAndStoreResult(root, &probe.pos, &nearest) == 0 || !(nearest < probe.platformY)) {
                    fraction -= lbl_8029CAF0;
                } else {
                    break;
                }
            }
            if (found) {
                distance = span * fraction - limit;
                if (distance <= lbl_8029CAD4) {
                    fraction = lbl_8029CAD4;
                } else {
                    fraction = distance / reach;
                }
            }
        }
    } else {
        step = lbl_8029CAE8;
        fraction = step;
        for (i = 0; i < 4; i++) {
            step = step * lbl_8029CAE8;
            distance = fraction * reach + limit;
            ScaleAddVec(&probe.pos, (Vec *) &actor->rot[2], distance, &actor->pos);
            if (FindFirstGroundHit(&probe) != 0) {
                fraction += step;
            } else {
                fraction -= step;
            }
        }
        found = 1;
    }
    *dst = fraction;
    return found;
}

/**
 * @note Address: 0x8001211C
 * @note Size: 0x560
 * @note Match: 97.53% (fuzzy)
 *
 * Looks for a steppable collision node ahead of `actor`: the box of its extents
 * grown `reach` along its facing (rot[2]) is made the frame of a SweepQuery
 * (CollectSweepQueryNodes finds the nodes around a wider, 4 times larger box
 * grown half as far again) and each node found that touches the box is tested
 * by what it is (a box or a capsule against the corners, a sphere by the
 * distance to the box). The last steppable (flag 0x100) one is kept as the
 * extra data's supportNode, which starts out cleared. Returns whether there
 * is one.
 *
 * NonMatching: EnsureProbeOffset's three uses of the extra data's +0x104 share
 * one hoisted address here where retail forms it separately (4 instructions
 * more), and the registers that follow are numbered differently.
 */
s32 FindSteppableNodeAhead(Actor *actor, f32 reach) {
    RenderSlotExtraData *extra = actor->extraData;
    SweepQuery query;
    AlignedMtx44 mtx;
    Vec corners[8];
    Vec scaledMin;
    Vec scaledMax;
    f32 grow;
    Actor *node;
    s32 hit;
    s32 i;

    EnsureProbeOffset(actor, (u8 *) extra);
    AddVec(&query.origin, &extra->probeOffset, &actor->pos);
    grow = kProbeForwardScale * reach;
    *(Vec *) query.axes[0] = actor->rot[0];
    *(Vec *) query.axes[1] = actor->rot[1];
    *(Vec *) query.axes[2] = actor->rot[2];
    query.frameMin = actor->extentMin;
    query.frameMax.x = actor->extentMax.x;
    query.frameMax.y = actor->extentMax.y;
    query.frameMax.z = actor->extentMax.z + grow;
    BuildNodeLocalToWorldMtx(mtx.m, actor);
    ScaleVec(&scaledMin, &actor->extentMin, kProbeBoxScale);
    ScaleVec(&scaledMax, &actor->extentMax, kProbeBoxScale);
    scaledMax.z = actor->extentMax.z + grow;
    BuildAabbCorners(corners, &scaledMin.x, &scaledMax.x, mtx.m);
    query.boxMin.x = lbl_8029CB04;
    query.boxMin.y = lbl_8029CB04;
    query.boxMin.z = lbl_8029CB04;
    query.boxMax.x = lbl_8029CAE0;
    query.boxMax.y = lbl_8029CAE0;
    query.boxMax.z = lbl_8029CAE0;
    for (i = 0; i < 8; i++) {
        if (query.boxMin.x > corners[i].x) {
            query.boxMin.x = corners[i].x;
        }
        if (query.boxMin.y > corners[i].y) {
            query.boxMin.y = corners[i].y;
        }
        if (query.boxMin.z > corners[i].z) {
            query.boxMin.z = corners[i].z;
        }
        if (query.boxMax.x < corners[i].x) {
            query.boxMax.x = corners[i].x;
        }
        if (query.boxMax.y < corners[i].y) {
            query.boxMax.y = corners[i].y;
        }
        if (query.boxMax.z < corners[i].z) {
            query.boxMax.z = corners[i].z;
        }
    }
    query.hasToLocal = 0;
    if (CollectSweepQueryNodes(&query)) {
        ((RenderSlotExtraData *) actor->extraData)->supportNode = NULL;
        query.frameMax.z = actor->extentMax.z + reach;
        BuildSweepQueryCorners(&query);
        TransformPoints(query.toWorld, query.frameCorners, query.frameCorners, 8);
        for (node = query.hits; node != NULL; node = node->resultNext) {
            switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
            case 0:
            case 1:
                hit = TestAabbAgainstFrustum(node, query.frameCorners);
                break;
            case 3:
                hit = TestSphereVsOrientedBoxNode(node, query.frameCorners);
                break;
            case 2:
                BuildSweepQueryToLocal(&query, lbl_8029CAD4, lbl_8029CAE4);
                hit = TestPointWithinScaledRadiusOfAabb(node, &query.frameMin, query.toLocal);
                break;
            }
            if (hit != 0 && (node->flags & ACTOR_FLAG_STEPPABLE)) {
                ((RenderSlotExtraData *) actor->extraData)->supportNode = node;
            }
        }
        if (((RenderSlotExtraData *) actor->extraData)->supportNode != NULL) {
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x8001267C
 * @note Size: 0x27C
 * @note Match: 90.87% (fuzzy)
 *
 * Ground/ledge-probe search helper - see include/game/fn_8001267C.h's own
 * comment for the real signature derivation. `obj->0x110` owns the same
 * `track` descriptor documented across this cluster's siblings (`track->
 * 0x78` an indexed Vec3 array context passed to `GetIndexedElement`,
 * `track->0x7e` the current cursor, `track->0x80` its count, `track->0x94`
 * a 2nd, distinct loop-iteration count).
 *
 * 2 early-out paths, both ending in the same "fetch a track Vec3 and copy
 * it into `*pos` (a Vec copy), return 3" shape: one when the next
 * cursor position (`track->0x7e + kind`) would run past `track->0x80`'s
 * count (fetches the LAST element instead), one when `track->0x94` is
 * <= 0 (returns 0 with no fetch at all).
 *
 * Otherwise fetches the `track->0x7e + kind`'th Vec3 into `*pos`, lazily
 * builds a per-node local-to-world transform the first time this object is
 * touched (`obj->0 & 0x2000` guard, same `average 4 corners via kHalf then
 * BuildNodeLocalToWorldMtx/RotatePoint` idiom as game/DispatchActorMovementState.c's
 * own case 33/UpdateCorridorFallbackSearchMovementState.c's sibling copies - independent
 * duplicate per the established branch-duplication pattern, with a real
 * extra pointer indirection this copy alone has:
 * `*(void **) (*(void **) (*(void **) (obj + 0xd0) + 4))` vs the 2-deep
 * chain those other copies use), combines `obj->0x104` (the just-built
 * transformed Vec3) with `*pos` into a local Vec3, then loops
 * `track->0x94` fixed-stride (0x14-byte) elements starting at `track`
 * itself, probing each element's `+0xa8` collision node at that point
 * with `ProbeNodeGroundHeight`. A floor (1) or ceiling (2) hit moves `*pos` onto the
 * hit height less `obj->0x80` and returns a classification from the hit
 * node's flags; anything else continues the loop; falling off the end
 * returns 0.
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/fn_8001267C.s / the retail DOL directly).
 */
s32 fn_8001267C(void *actor, void *obj, s32 kind, Vec *pos, void **hitOut) {
    u8 *track = *(u8 **) ((u8 *) obj + 0x110);
    u16 cursor = *(u16 *) (track + 0x7e);
    u16 count = *(u16 *) (track + 0x80);
    s32 nextIdx = (s32) cursor + kind;

    if (nextIdx >= (s32) count) {
        void *ctx = *(void **) (track + 0x78);
        *pos = *(Vec *) GetIndexedElement(ctx, (u32) (count - 1));
        return 3;
    }

    if (*(s32 *) (track + 0x94) <= 0) {
        return 0;
    }

    {
        void *ctx = *(void **) (track + 0x78);
        *pos = *(Vec *) GetIndexedElement(ctx, (u32) nextIdx);
    }

    if (!(*(u32 *) obj & 0x2000)) {
        u8 *mid = *(u8 **) (*(u8 **) ((u8 *) obj + 0xd0) + 4);
        u8 *node = *(u8 **) mid;

        *(u32 *) obj |= 0x2000;

        {
            register void *p = node;
            register void *out = (u8 *) obj + 0x104;
            register const f32 *pHalf = &kHalf;
            ASM { psq_l f3, 0x0(p), 0, 0 ; psq_l f1, 0x10(p), 0, 0 ; psq_l f2, 0x8(p), 1, 0 ; ps_add f3, f3, f1 ; \
                  psq_l f0, 0x18(p), 1, 0 ; lfs f1, 0(pHalf) ; ps_add f2, f2, f0 ; \
                  ps_mul f3, f3, f1 ; ps_mul f2, f2, f1 ; \
                  psq_st f3, 0x0(out), 0, 0 ; psq_st f2, 0x8(out), 1, 0 }
        }
        {
            Mtx44 mtx;
            BuildNodeLocalToWorldMtx(mtx, actor);
            RotatePoint((u8 *) obj + 0x104, (u8 *) obj + 0x104, mtx);
        }
    }

    {
        Vec vec;
        u8 *elem;
        s32 i;
        GroundProbe probe;

        {
            register void *a = (u8 *) obj + 0x104;
            register void *b = pos;
            register void *out = &vec;
            ASM { psq_l f3, 0x0(a), 0, 0 ; psq_l f1, 0x0(b), 0, 0 ; psq_l f2, 0x8(a), 1, 0 ; \
                  psq_l f0, 0x8(b), 1, 0 ; ps_add f3, f3, f1 ; ps_add f2, f2, f0 ; \
                  psq_st f3, 0x0(out), 0, 0 ; psq_st f2, 0x8(out), 1, 0 }
        }

        elem = track;
        for (i = 0; i < *(s32 *) (track + 0x94); i++, elem += 0x14) {
            probe.node = *(Actor **) (elem + 0xa8);
            probe.pos = vec;

            switch (ProbeNodeGroundHeight(&probe)) {
            case 1: {
                if (hitOut != NULL) {
                    *hitOut = probe.node;
                }

                pos->x = probe.pos.x;
                pos->y = probe.floorY - *(f32 *) ((u8 *) obj + 0x80);
                pos->z = probe.pos.z;

                if (!(vec.y - probe.floorY <= *(f32 *) ((u8 *) obj + 0x80))) {
                    continue;
                }

                return ((probe.node->flags & 0x00200000) != 0) + 1;
            }
            case 2: {
                if (hitOut != NULL) {
                    *hitOut = probe.node;
                }

                pos->x = probe.pos.x;
                pos->y = probe.ceilY - *(f32 *) ((u8 *) obj + 0x80);
                pos->z = probe.pos.z;

                if (probe.node->flags & 0x800) {
                    if (probe.ceilY - vec.y <= lbl_8029CAF8) {
                        return 2;
                    }
                } else {
                    if (probe.ceilY - vec.y <= lbl_8029CAE8) {
                        return 1;
                    }
                }
                continue;
            }
            default:
                continue;
            }
        }
    }

    return 0;
}

/**
 * @note Address: 0x800128F8
 * @note Size: 0x2DC
 * @note Match: 100% (fuzzy)
 *
 * One of the ground/ledge-probe cluster's shared "abandon current
 * movement, dispatch a fallback state-transition event" helpers - called
 * whenever a sibling movement-state handler (game/UpdateGroundLedgeProbeMovementState.c,
 * game/UpdateCorridorGroundNormalMovementState.c, game/UpdateGroundProbeMovementState.c,
 * game/UpdateHoleCompletionMovementState.c, game/UpdateSwingCorridorMovementState.c) decides the
 * actor needs to fall back to a "no ground"/state-transition path instead
 * of continuing its own update.
 *
 * Clears g_levelData's own 0x04000000 dispatch-in-progress bit and calls
 * fn_8004F678, then re-tests 2 more g_levelData flag bits. If bit 0x20 is
 * already set, unconditionally fires event 6 and returns. Otherwise,
 * inspects `obj`'s own cached hit-node chain (`obj+0x1C` - the same
 * "hitTrack" pointer game/UpdateCorridorGroundNormalMovementState.c's own
 * `fn_80012BD4` caches there): if present and its own `+0x74` sub-node's
 * kind byte (`+0x16`) is 8, forwards event 0x18 only when that sub-node's
 * own further `+0x74` chain byte is also 0x18 (otherwise does nothing);
 * if the hit-node chain is absent/mismatched, falls back to firing a
 * plain event 6.
 *
 * If `obj+0x1C` is NULL entirely, instead dispatches on `obj->0x8`
 * (nonzero -> event 6) and then on `obj->0x114`'s own high byte (the
 * same `sel2`-style dispatch byte game/UpdateCorridorGroundNormalMovementState.c/
 * game/UpdateGroundProbeMovementState.c switch on): values 0x700/0x400/0x300 map to
 * events 0x1D/0x1C/0x1A respectively, but only actually reachable when
 * `obj->0x7A`'s own state byte does NOT already equal that mapped index
 * (when it DOES match, fires a plain event 6 instead); the mapped path
 * then gates on a real 3-float dot product (`actor->rot[2] . obj(0xAC,
 * 0xB0,0xB4)`, the shared `PS_DOT_FOLD3` idiom) against `lbl_8029CB08`
 * - below threshold fires event 6, otherwise re-derives `obj`'s own
 * lean vector from `actor`'s own basis and resets its own velocity
 * fields (`+0x6C/+0x70/+0x74`) to 0.0f before firing the mapped event.
 * `sel2 == 0x8000` ("no ground found") is a separate special case:
 * fires a UI marker callback once (guarded by g_levelData's own 0x20
 * bit) and always fires event 6. The true default case (no recognized
 * `sel2` value) runs a 2nd dot-product gate (`actor->rot[1] .
 * g_unitAxes[0xC,0x10,0x14]`) against `lbl_8029CB10` and, if it
 * passes, re-derives `obj`'s own lean fields (`+0x2C..+0x38`,
 * `+0x6C..+0x78`) from `actor`'s own basis via a hand-scheduled
 * paired-single blend before firing event 0x19.
 *
 * `actor`'s own field reads (`+0x38`/`+0x50`/`+0x5C`/`+0x64`) confirm
 * it's a real `Actor*` (`Actor.posX`/`Actor.rot[1]`/`Actor.rot[2]`,
 * see include/game/Actor.h) - retyped 2026-09-19, byte-identical to
 * the pre-retype baseline. `obj+0x1C`'s own hit-node chain fields
 * (`+0x74`/`+0x16`/`+0x74`/`+0x4`) are left as raw offset casts - no
 * confirmed struct exists yet for that chain (it is NOT
 * game/Actor.h's own `Actor`, whose own layout has no
 * `+0x74` field).
 */
void AbandonGroundMovement(Actor *actor, void *obj) {
    u8 *objb = (u8 *) obj;

    g_levelData->flags &= ~0x04000000;
    fn_8004F678();

    if (g_levelData->flags & 0x400) {
        g_levelData->flags &= ~0x400;
    }

    if (g_levelData->flags & 0x20) {
        FireActorMovementEvent(actor, 6);
        return;
    }

    {
        u8 *hitTrack = *(u8 **) (objb + 0x1C);

        if (hitTrack != NULL) {
            u8 *node = *(u8 **) (hitTrack + 0x74);

            if (node != NULL && *(u8 *) (node + 0x16) == 8) {
                u8 *node2 = *(u8 **) (node + 0x74);

                if (*(u8 *) (node2 + 0x4) == 0x18) {
                    FireActorMovementEvent(actor, 0x18);
                }
            } else {
                FireActorMovementEvent(actor, 6);
            }
            return;
        }

        if (*(u32 *) (objb + 0x8) != 0) {
            FireActorMovementEvent(actor, 6);
            return;
        }

        {
            u16 sel2 = *(u16 *) (objb + 0x114) & 0xFF00;
            s32 idx;

            switch (sel2) {
            case 0x400:
                idx = 0x1C;
                break;
            case 0x700:
                idx = 0x1D;
                break;
            case 0x300:
                idx = 0x1A;
                break;
            case 0x8000:
                goto sel2_no_ground;
            default:
                goto sel2_unrecognized;
            }

            if (idx == *(u8 *) (objb + 0x7A)) {
                FireActorMovementEvent(actor, 6);
                return;
            }

            {
                register f32 *p1 = &actor->rot[2].x;
                register f32 *p2 = (f32 *) (objb + 0xAC);
                register f32 *p3 = (f32 *) &actor->rot[2].z;
                register f32 *p4 = (f32 *) (objb + 0xB4);
                register f32 ps_0, ps_1, ps_2, ps_3;
                f32 dot1, dot1abs;

#ifdef __MWERKS__ // clang-format off
                asm {
                    psq_l    ps_3, 0x0(p1), 0, 0
                    psq_l    ps_0, 0x0(p2), 0, 0
                    psq_l    ps_2, 0x0(p3), 1, 0
                    ps_mul   ps_3, ps_3, ps_0
                    psq_l    ps_1, 0x0(p4), 1, 0
                    PS_DOT_MADD_SUM0(ps_3, ps_2, ps_3, ps_2, ps_1)
                    ps_abs   ps_1, ps_3
                }
#endif // clang-format on
                dot1 = ps_3;
                dot1abs = ps_1;

                if (dot1abs < lbl_8029CB08) {
                    FireActorMovementEvent(actor, 6);
                    return;
                }

                {
                    f32 scale = dot1 * lbl_8029CAE8;
                    register f32 *pa3 = &actor->rot[2].x;
                    register f32 *pa4 = (f32 *) &actor->rot[2].z;
                    register f32 *dst2C = (f32 *) (objb + 0x2C);
                    register f32 *dst34 = (f32 *) (objb + 0x34);
                    register f32 sc = scale;
                    register f32 zero;

#ifdef __MWERKS__ // clang-format off
                    asm {
                        psq_l    ps_2, 0x0(pa3), 0, 0
                        psq_l    ps_1, 0x0(pa4), 1, 0
                        lfs      zero, lbl_8029CAD4
                        ps_muls0 ps_2, ps_2, sc
                        ps_muls0 ps_1, ps_1, sc
                        psq_st   ps_2, 0x0(dst2C), 0, 0
                        psq_st   ps_1, 0x0(dst34), 1, 0
                    }
#endif // clang-format on

                    *(f32 *) (objb + 0x6C) = zero;
                    *(f32 *) (objb + 0x70) = zero;
                    *(f32 *) (objb + 0x74) = zero;
                }

                FireActorMovementEvent(actor, idx);
            }
            return;

sel2_no_ground:
            if (!(g_levelData->flags & 0x20)) {
                PlaySfxAtPositionB(0x118, &actor->pos.x, lbl_8029CB0C);
                g_levelData->flags |= 0x20;
            }
            FireActorMovementEvent(actor, 6);
            return;

sel2_unrecognized: {
                /* True default: no recognized sel2 value. */
                register f32 *pa = &actor->rot[1].x;
                register f32 *ptable = &g_unitAxes[1].x;
                register f32 ps_0, ps_1, ps_2, ps_3;
                f32 dot2;
                register f32 zero;

#ifdef __MWERKS__ // clang-format off
                asm {
                    psq_l    ps_3, 0x0(pa), 0, 0
                    psq_l    ps_2, 0x8(pa), 1, 0
                    psq_l    ps_0, 0x0(ptable), 0, 0
                    psq_l    ps_1, 0x8(ptable), 1, 0
                    PS_DOT_FOLD3(ps_3, ps_2, ps_3, ps_2, ps_1, ps_3, ps_0)
                }
#endif // clang-format on
                dot2 = ps_3;

                if (dot2 > lbl_8029CB10) {
                    FireActorMovementEvent(actor, 6);
                    return;
                }

                {
                    f32 weight = lbl_8029CB14 * *(f32 *) (objb + 0x18);
                    register f32 *pa2 = &actor->rot[1].x;
                    register f32 *dst6C = (f32 *) (objb + 0x6C);
                    register f32 *dst74 = (f32 *) (objb + 0x74);
                    register f32 wr = weight;
                    /* sp+0x08/sp+0x0C: (0.0f, weight). sp+0x10/sp+0x14:
                     * (0.0f, real retail garbage here - never initialized;
                     * its lane is multiplied against a 0.0f term
                     * everywhere it is used, so any value here is
                     * equivalent). sp+0x14/sp+0x18 and sp+0x1C: genuine
                     * dead register-pressure spill targets the asm block
                     * below writes and never reads again (retail's own
                     * -O4 allocator spills ps_3/ps_0 back to the stack
                     * right after each is consumed by its ps_sub, even
                     * though nothing downstream reads the spill). */
                    f32 spScratch[6];
                    register f32 *pTmp = spScratch;
                    register f32 *pTmp2 = spScratch + 2;
                    register f32 *pDead1 = spScratch + 3;
                    register f32 *pDead2 = spScratch + 5;
                    register f32 ps_0, ps_1, ps_3, ps_4, ps_5, ps_6, ps_7;

                    zero = lbl_8029CAD4;
                    spScratch[2] = zero;
                    spScratch[0] = zero;
                    spScratch[1] = wr;

#ifdef __MWERKS__ // clang-format off
                    asm {
                        psq_l    ps_3, 0x0(pa2), 0, 0
                        psq_l    ps_1, 0x8(pa2), 1, 0
                        psq_l    ps_4, 0x0(pTmp2), 1, 0
                        ps_mr    ps_5, ps_4
                        psq_l    ps_0, 0x0(pTmp), 0, 0
                        ps_mr    ps_6, ps_0
                        ps_mul   ps_0, ps_0, ps_3
                        ps_madd  ps_4, ps_4, ps_1, ps_0
                        ps_sum0  ps_0, ps_4, ps_0, ps_0
                        fneg     ps_7, ps_0
                        ps_muls0 ps_3, ps_3, ps_7
                        ps_muls0 ps_0, ps_1, ps_7
                        ps_sub   ps_6, ps_6, ps_3
                        psq_st   ps_3, 0x0(pDead1), 0, 0
                        ps_sub   ps_5, ps_5, ps_0
                        psq_st   ps_0, 0x0(pDead2), 1, 0
                        psq_st   ps_6, 0x0(dst6C), 0, 0
                        psq_st   ps_5, 0x0(dst74), 1, 0
                    }
#endif // clang-format on
                }

                *(f32 *) (objb + 0x2C) = zero;
                *(f32 *) (objb + 0x30) = zero;
                *(f32 *) (objb + 0x34) = zero;
                FireActorMovementEvent(actor, 0x19);
                return;
            }
        }
    }
}

/**
 * @note Address: 0x80012BD4
 * @note Size: 0x230
 * @note Match: 98.7% (fuzzy)
 *
 * The ground lookup of the corridor movement states. If the state (`obj`)
 * still tracks a node (obj+8) and it holds, uses it: `outNormal` is the
 * actor's second basis row, pos->y the probe height plus obj+0x9C, and the
 * node is returned. Otherwise forgets it and takes the octree's nearest
 * surface (marking the octree "no ground" with 0x8000 when there is none),
 * then tries the single-node ground probe of each entry under obj+0x110
 * (count at +0x94, nodes from +0xA8, 0x14 bytes apart): a floor surface wins
 * when it is closer to `pos` than the current best, a ceiling one when it is
 * within the state's reach (obj+0xF0) or closer too. The winner's normal goes
 * to `outNormal`. Stores the octree's mark in obj+0x114 (0 when a node won),
 * moves pos->y to the best height plus obj+0x9C and returns the winning
 * node. Real struct names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: register numbering and the switch's compare order (retail
 * tests for 1 first, this compile for 2), plus retail's absolute value is a
 * paired-single ps_abs where fabsf here compiles to an fabs.
 */
void *fn_80012BD4(Actor *actor, void *obj, Vec *pos, Vec *outNormal) {
    u8 *state = (u8 *) obj;
    Actor *tracked = *(Actor **) (state + 8);
    u8 *entries = *(u8 **) (state + 0x110);
    Actor *found;
    f32 out[3];
    f32 best;
    GroundProbe probe;
    u8 *entry;
    s32 i;
    f32 distance;

    if (tracked != NULL) {
        if (TestVerticalProbeVsActor(tracked, actor, &pos->x, out, lbl_8029CAE4) != 0) {
            *outNormal = actor->rot[1];
            pos->y = out[1] + *(f32 *) (state + 0x9C);
            return tracked;
        }
        *(Actor **) (state + 8) = NULL;
    }
    found = NULL;
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, pos, &best) == 0) {
        *(u16 *) ((u8 *) g_scene->field0x1C + 0x370) = 0x8000;
        best = lbl_8029CAE0;
    }
    entry = entries;
    for (i = 0; i < *(s32 *) (entries + 0x94); i++) {
        probe.node = *(Actor **) (entry + 0xA8);
        probe.pos = *pos;
        switch (ProbeNodeGroundHeight(&probe)) {
        case 1:
            distance = pos->y - probe.floorY;
            if (distance < fabsf(best - pos->y)) {
                best = probe.floorY;
                *outNormal = probe.normal;
                found = probe.node;
            }
            break;
        case 2:
            if (probe.ceilY <= *(f32 *) (state + 0xF0) || probe.ceilY - pos->y < fabsf(best - pos->y)) {
                best = probe.ceilY;
                *outNormal = probe.normal;
                found = probe.node;
            }
            break;
        }
        entry += 0x14;
    }
    if (found != NULL) {
        *(u16 *) (state + 0x114) = 0;
    } else {
        *(u16 *) (state + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
    }
    if (best > lbl_8029CAE0) {
        pos->y = best + *(f32 *) (state + 0x9C);
    }
    return found;
}

/**
 * @note Address: 0x80012E04
 * @note Size: 0x220
 * @note Match: 100% (fuzzy)
 *
 * Ground-probe "adopt/refine the actor's real Y position at `pos`"
 * helper shared by this whole ground/ledge-probe + swing-corridor
 * cluster (game/UpdateGroundLedgeProbeMovementState.c/game/DispatchActorMovementState.c/
 * game/UpdateHoleCompletionMovementState.c/game/UpdateSwingCorridorMovementState.c all call it as
 * `RefineActorGroundY(actor, obj, pos, weight)`).
 *
 * If `obj->0x8` (a cached collision-node pointer) is set, runs
 * TestVerticalProbeVsActor against `pos`; on a hit, blends
 * `pos[1]` (Y) toward the probe's own found height by `weight` whenever
 * the gap exceeds `lbl_8029CAE8` in either direction, and returns 8. On
 * a miss, it clears `obj->0x8` and falls through into the same re-search
 * block used when no cached node exists at all.
 *
 * The re-search block calls FindNearestNodeAndStoreResult against
 * `g_scene->field0x1C`'s own collision tree, defaulting the found
 * distance to `lbl_8029CAE0` on a miss and OR-ing flag bit 0x10 in on a
 * hit. It copies `pos`'s own 3 words into a local scratch struct and
 * runs FindSurfacesAboveAndBelow against it, OR-ing its own low 2 result bits into the
 * same flag word as a 2-bit "which refinement rule" code. Codes 0/1/2
 * each independently nudge the search distance (weighted toward either
 * a fixed constant, the probe's floor height, or a
 * per-actor `+0x24`/`+0x30`-derived threshold vs the probe's ceiling
 * height), caching an intermediate word into `obj->0x1C` (the same
 * "hitTrack" slot game/AbandonGroundMovement.c's own doc comment also reads) on 2
 * of those 3 paths; code 3 is not a 4th independent rule - it branches
 * into code 2's or code 1's own shared code, picked by which of the 2
 * output fields is closer to `pos[1]`. A final bias check (identical
 * shape to the `obj->0x8` path above) then adjusts `pos[1]` toward the
 * resulting distance and returns a masked combination of the
 * search-found flag and FindSurfacesAboveAndBelow's own status bits.
 */
s32 RefineActorGroundY(void *actor, void *obj, f32 *pos, f32 weight) {
    u8 *a = (u8 *) actor;
    u8 *objb = (u8 *) obj;
    void *node = *(void **) (objb + 0x8);

    if (node != NULL) {
        f32 out[3];

        if (TestVerticalProbeVsActor(node, actor, pos, out, lbl_8029CAE4) != 0) {
            if (lbl_8029CAE8 + pos[1] > out[1] && out[1] > pos[1] - lbl_8029CAE8) {
                pos[1] = out[1] + weight;
            }
            return 8;
        }

        *(void **) (objb + 0x8) = NULL;
        /* falls through to the re-search below, same as node == NULL */
    }

    {
        s32 flags = 0;
        f32 outDist;
        GroundProbe probe;
        s32 code;
        s32 found;

        found = FindNearestNodeAndStoreResult(g_scene->field0x1C, pos, &outDist);
        if (found == 0) {
            outDist = lbl_8029CAE0;
        }
        if (found != 0) {
            flags = 0x10;
        }

        probe.pos = *(Vec *) pos;
        flags |= FindSurfacesAboveAndBelow(&probe);

        code = flags & 3;

        switch (code) {
        case 0:
            if (outDist > lbl_8029CAE0) {
                outDist += weight;
            }
            break;
        case 1:
        doCode1:
            if (probe.floorY > outDist) {
                outDist = probe.floorY + weight;
                *(Actor **) (objb + 0x1C) = probe.floorNode;
            } else {
                outDist += weight;
                flags &= ~3;
            }
            break;
        case 2:
        doThreshold:
            {
                f32 threshold = pos[1] + *(f32 *) (a + 0x30) - *(f32 *) (a + 0x24);

                if (probe.ceilY <= threshold) {
                    outDist = probe.ceilY + weight;
                    *(Actor **) (objb + 0x1C) = probe.ceilNode;
                }
            }
            break;
        case 3:
            if ((probe.ceilY - pos[1]) < (pos[1] - probe.floorY)) {
                goto doThreshold;
            }
            goto doCode1;
        }
        if (lbl_8029CAE8 + pos[1] > outDist && outDist > pos[1] - lbl_8029CAE8) {
            pos[1] = outDist;
            return flags;
        }

        return flags & 0x14;
    }
}

/**
 * @note Address: 0x80013024
 * @note Size: 0xE20
 * @note Match: 92.65% (fuzzy)
 *
 * Top-level per-state dispatcher for the actor movement/collision
 * cluster filling this whole 0x800114F4-0x80021000 span: switches on
 * `obj->0x7A` (via `jumptable_80166498`) to one of ~30 movement-state
 * handlers, including the already-landed siblings UpdateCorridorFollowMovementState/
 * UpdateCorridorFollowVariantMovementState/UpdateYWindowMovementState/UpdateYBlendMovementState/UpdateSwingRotationMovementState/UpdateSwingCorridorMovementState/
 * UpdateGroundProbeMovementState/UpdateHoleCompletionMovementState.
 *
 * On entry, if `obj->0x0` bit 0x80 is set, forwards to RestoreActorSnapshot
 * (either with `AllocSnapshotRingSlot()`'s own non-null return as the first arg,
 * or `g_levelData+0x7C0` as a fallback) and, if the level's own course-
 * state (`g_levelData->0x298`) isn't flagged done (bit 0x20000000),
 * derives a local reference/out pair via GetAttachPointPositions(count=3)/
 * ComputeNormalizedDelta and writes 2 chained cross-product axes into that
 * course-state's own 0x50/0x54/0x58 and 0x44/0x48 fields, then returns
 * immediately (never reaching the switch below).
 *
 * Otherwise, dispatches on `obj->0x7A`. Cases 0/4 tick the anim clock
 * and reset a pending "reduce accuracy" flag. Cases 16 and 5 each
 * independently re-derive the same "advance to next corridor node,
 * cross-product-rotate `self->0x44` if the delta clears a threshold,
 * then dispatch on fn_8001267C's own classification" shape (real
 * retail duplication, not shared here either). Case 33 blends `self`'s
 * position toward a fixed target using `self->0x50/0x58`/`self->0x5C/
 * 0x64` weights, then runs the exact same collision-dispatch tail as
 * UpdateSwingRotationMovementState.c's own ending. After the switch, if the level has a
 * hazard sound slot (`g_resolvedCourseHandle.hazardSoundSlot`) and the state is one of
 * 0x11/0x13/0x18/0x1E, accumulates farg0 into `obj->0x11C` and fires
 * `StartActorEvent` once it crosses a threshold; if `obj->0x7A>=7`, checks
 * `ComputeXZDistance` against `kFloatEpsilon` for `AddPlayerSlotFloatDelta`;
 * if this actor owns the level's "active" slot, re-derives the same
 * course-state cross-product axes as the entry block and checks
 * `g_levelData->0x85F0` against several difficulty-scaled Y thresholds
 * to flag a sticky-error counter; finally releases `obj->0x120`'s pool
 * node once the state leaves 0x18/0x19.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s) and the self-relative
 * `jumptable_80166498` (game/GameStates_2.c).
 */
void DispatchActorMovementState(Actor *arg0, RenderSlotExtraData *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x80) {
        s32 slot = (s32) AllocSnapshotRingSlot();

        if (slot != 0) {
            RestoreActorSnapshot((ActorSnapshot *) slot, (Actor *) arg0, (RenderSlotExtraData *) arg1);
            *(u32 *) (obj + 0) |= 0x80;
        } else {
            RestoreActorSnapshot((ActorSnapshot *) ((u8 *) g_levelData + 0x7C0), (Actor *) arg0, (RenderSlotExtraData *) arg1);
        }

        {
            u8 *courseState = *(u8 **) ((u8 *) g_levelData + 0x298);

            if (!(*(u32 *) (courseState + 0x10) & 0x20000000)) {
                RefreshCourseBasis((Actor *) arg0, courseState);
            }
        }
        return;
    }

    *(Vec *) (obj + 0xec) = *(Vec *) (self + 0x38);
    *(u32 *) (obj + 0) &= ~0x2000;

    switch (*(u8 *) (obj + 0x7a)) {
    case 0:
    case 4:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));
        if (g_levelData->flags & 0x400) {
            g_levelData->flags &= ~0x400;
        }
        break;

    case 9:
        UpdateCorridorFollowQuickMovementState(arg0, arg1, farg0);
        break;
    case 10:
        UpdateCorridorFollowVariantMovementState(arg0, arg1, farg0);
        break;
    case 11:
        UpdateCorridorFollowMovementState(arg0, arg1, farg0);
        break;
    case 3:
        UpdateCorridorFollowQuickSoundMovementState(arg0, arg1, farg0);
        break;
    case 12:
    case 13:
        UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
        break;
    case 14:
    case 15:
        UpdateCorridorGroundNormalMovementState(arg0, arg1, farg0);
        break;
    case 6:
    case 32:
        UpdateTexturedSurfaceRollMovementState(arg0, arg1, farg0);
        break;
    case 31:
        UpdateHitReactionMovementState(arg0, arg1, farg0);
        break;
    case 25:
        UpdateGroundLedgeProbeMovementState(arg0, arg1, farg0);
        break;

    case 16: {
        u8 *node;
        s32 atEnd;
        Vec pos;

        node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

        pos = *(Vec *) node;
        *(Vec *) (self + 0x38) = pos;

        {
            Vec vecA;
            Vec vecB;
            Vec delta2;

            GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &vecB, 0);
            ComputeNormalizedDelta(&vecA, &vecB, &delta2);

            SubVec(&delta2, &vecA, &delta2);
            if (!(NormalizeVec3(&delta2) < lbl_8029CB08)) {
                Vec axis;
                f32 angle;

                CrossVec(&vecA, &delta2, &axis);
                NormalizeVec3(&axis);
                angle = GetReflectionAngle(DotVec(&vecA, &delta2));
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, &axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }
        }

        {
            void *hitOut;
            s32 kind;

            kind = fn_8001267C(arg0, arg1, 4, &pos, &hitOut);
            if (kind == 2 || kind == 3) {
                if (kind == 2 && !(*(u8 *) (*(u8 **) (obj + 0x118) + 0x26) & 2) && (((g_levelData->flags & 0x08000000) ? -1 : g_levelData->pendingEvent) != 0xA) && hitOut != NULL && (*(u32 *) ((u8 *) hitOut + 0x10) & 0x1000)) {
                    FireActorMovementEvent(arg0, 0x12);
                } else {
                    FireActorMovementEvent(arg0, 0x11);
                }

                NormalizeVec3Into(self + 0x5c, obj + 0xf8);
                CrossVec(&g_unitAxes[1], (Vec *) (obj + 0xf8), (Vec *) (self + 0x44));
                *(f32 *) (self + 0x50) = *(f32 *) (&g_unitAxes[1]);
                *(f32 *) (self + 0x54) = g_unitAxes[1].y;
                *(f32 *) (self + 0x58) = g_unitAxes[1].z;
            }
        }
        break;
    }

    case 17:
        UpdateYBlendMovementState(arg0, arg1, farg0);
        break;
    case 18:
        UpdateYWindowMovementState(arg0, arg1, farg0);
        break;
    case 19:
        UpdateSwingRotationMovementState(arg0, arg1, farg0);
        break;
    case 20:
    case 21:
        UpdateSwingCorridorMovementState(arg0, arg1, farg0);
        break;
    case 22:
        UpdateCorridorLandingSearchMovementState(arg0, arg1, farg0);
        break;
    case 23:
        UpdateHoleCompletionMovementState(arg0, arg1, farg0);
        break;

    case 1:
        *(u16 *) (obj + 0x7e) = 0;
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));
        break;

    case 2:
        UpdateCorridorFollowDelayedMovementState(arg0, arg1, farg0);
        break;

    case 5: {
        u8 *track = *(u8 **) (obj + 0x110);
        u16 cursor = *(u16 *) (track + 0x7E);

        if (cursor >= *(u32 *) (obj + 0x2c)) {
            *(Vec *) (self + 0x38) = *(Vec *) (obj + 0x20);
            *(u8 *) (obj + 0x7a) = 8;
            break;
        }

        *(Vec *) (self + 0x38) = *(Vec *) (*(u8 **) (*(u8 **) (track + 0x78) + 0x14) + cursor * 0xC);
        *(u16 *) (track + 0x7E) = cursor + 2;

        {
            Vec vecA;
            Vec vecB;
            Vec delta2;

            GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &vecB, 0);
            ComputeNormalizedDelta(&vecA, &vecB, &delta2);

            TrackSegmentDirection(obj, &delta2);
            if (!(NormalizeVec3(&delta2) < lbl_8029CB08)) {
                Vec axis;
                f32 angle;

                CrossVec(&vecA, &delta2, &axis);
                NormalizeVec3(&axis);
                angle = GetReflectionAngle(DotVec(&vecA, &delta2));
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, &axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }
        }
        break;
    }

    case 24:
        UpdateScrollSurfaceMovementState(arg0, arg1, farg0);
        break;
    case 26:
    case 29:
        UpdateSurfaceSlideMovementState(arg0, arg1, farg0);
        break;
    case 7:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        break;
    case 27:
        UpdateGroundSlideMovementState(arg0, arg1, farg0);
        break;
    case 28:
        UpdateGroundProbeMovementState(arg0, arg1, farg0);
        break;

    case 33: {
        f32 wB, wA;
        Vec moved;

        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        wB = *(f32 *) (obj + 0xa8);
        wA = *(f32 *) (obj + 0xa4);

        ScaleAddVec(&moved, (Vec *) (self + 0x50), wB, (Vec *) (self + 0x38));
        ScaleAddVec(&moved, (Vec *) (self + 0x5c), wA, &moved);
        *(Vec *) (self + 0x38) = moved;

        if (*(u32 *) (obj + 0) & 0x80000000U) {
            FireActorMovementEvent(arg0, *(u8 *) (obj + 0x7b));
        }

        EnsureProbeOffset((Actor *) arg0, obj);

        {
            u8 *hitNode = NULL;
            f32 vecB[3];
            u8 st[0x30];

            AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
            AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
            vecB[0] = *(f32 *) (st + 0x1c);
            vecB[1] = *(f32 *) (st + 0x20);
            vecB[2] = *(f32 *) (st + 0x24);

            if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

                switch (kind) {
                case 12: {
                    s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
                    u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                    if (!((sub == 2 || sub == 0x13) && r == 2)) {
                        hitNode = *(u8 **) (st + 0x8);
                    }
                    break;
                }
                case 4:
                    fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                    hitNode = *(u8 **) (st + 0x8);
                    break;
                default:
                    hitNode = *(u8 **) (st + 0x8);
                    break;
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7a);
                s32 skip = 0;

                if (state == 8 || state == 7) {
                    skip = 1;
                }

                if (!skip && ((*(u32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                    *(void **) (obj + 4) = hitNode;

                    EnsureProbeOffset((Actor *) arg0, obj);

                    {
                        f32 vecC[3];
                        u8 st2[0x30];
                        AddVec((Vec *) (st2 + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        AddVec((Vec *) (st2 + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                        vecC[0] = *(f32 *) (st2 + 0x1c);
                        vecC[1] = *(f32 *) (st2 + 0x20);
                        vecC[2] = *(f32 *) (st2 + 0x24);
                        if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, (Vec *) (st2 + 0x28), (Vec *) (st2 + 0x1c), *(f32 *) (obj + 0x80)) != 0) {
                            SubVec((Vec *) (self + 0x38), (Vec *) (st2 + 0x1c), (Vec *) (obj + 0x104));
                        }
                    }
                }
            }
        }
        break;
    }
    }

    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
        u8 state = *(u8 *) (obj + 0x7a);
        if (state == 0x11 || state == 0x13 || state == 0x18 || state == 0x1E) {
            f32 accum = *(f32 *) (obj + 0x11c) + farg0;

            f32 whole;

            SplitFloatToFloat(&whole, accum);
            if (whole > *(f32 *) (obj + 0x11c)) {
                s32 idx;

                if (state == 0x18) {
                    idx = 3;
                } else if (state == 0x1E) {
                    idx = 0xA;
                } else {
                    idx = 1;
                }
                StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) idx, (s32) whole);
            }
            *(f32 *) (obj + 0x11c) = accum;
        }
    }

    if ((u8) *(u8 *) (obj + 0x7a) >= 7U) {
        Vec delta;
        f32 dist;

        SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
        dist = ComputeXZDistance(&delta.x);

        if (dist > lbl_8029CB08) {
            AddPlayerSlotFloatDelta(0, dist);
            if ((u8) *(u8 *) (obj + 0x7a) == 0x13) {
                AddPlayerSlotFloatDelta(1, dist);
            }
        }
    }

    {
        u8 *activeSlot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;

        if (*(void **) (activeSlot + 0x24) == arg0) {
            u8 *courseState = *(u8 **) ((u8 *) g_levelData + 0x298);
            s32 nudge = 0;
            u8 diff;

            if (!(*(u32 *) (courseState + 0x10) & 0x20000000)) {
                RefreshCourseBasis((Actor *) arg0, courseState);
            }

            diff = *(u8 *) ((u8 *) g_levelData + 0x85F0);
            switch (diff) {
            case 0x14: {
                u8 state = *(u8 *) (obj + 0x7a);
                if (state != 8 && state != 7 && *(f32 *) (self + 0x3c) < lbl_8029CB24) {
                    IncrementStickyErrorCounter();
                }
                break;
            }
            case 0x15:
            case 0x16:
            case 0x17: {
                u8 state = *(u8 *) (obj + 0x7a);
                if (state != 8 && state != 7 && *(f32 *) (self + 0x3c) < lbl_8029CB28) {
                    IncrementStickyErrorCounter();
                }
                break;
            }
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1B:
            case 0x1C:
                if (*(f32 *) (self + 0x3c) < lbl_8029CB2C) {
                    nudge = 1;
                }
                break;
            default:
                if (*(f32 *) (self + 0x3c) < *(f32 *) ((u8 *) g_scene->field0x1C + 0x24) - lbl_8029CB30) {
                    nudge = 1;
                }
                break;
            }

            if (nudge) {
                u8 *am = (u8 *) g_scene->activeView;
                g_levelData->flags |= 0x420;
                if (*(u8 *) (am + 0x2F0) != 4) {
                    *(u8 *) (am + 0x2F0) = 4;
                }
            }

            PushActorSnapshot((Actor *) arg0, (RenderSlotExtraData *) arg1);
        }
    }

    if (*(void **) (obj + 0x120) != NULL) {
        u8 state = *(u8 *) (obj + 0x7a);
        if (state != 0x19 && state != 0x18) {
            ReleasePoolNode(*(void **) (self + 0xC), *(void **) (obj + 0x120));
            *(void **) (obj + 0x120) = NULL;
        }
    }
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x80013E44
 * @note Size: 0xAE4
 * @note Match: 88.82% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState (same actor movement/
 * collision cluster filling this whole 0x800114F4-0x80021000 span) -
 * shares their exact collision-dispatch tail verbatim.
 *
 * On entry, if `obj->0x0` bit 0x800 is set, clears bits 0x4810 and
 * fires StartSceneViewFollow(g_scene->0xC, self, 0). Ticks the anim clock
 * (AdvanceAnimTimerAndEvaluate), then scales `obj->0x2C...` (a velocity-shaped vec3) by
 * `lbl_8029CAD0 * dt` into a scratch (`velAccum`, NOT written back to
 * `obj->0x2C` yet). If bit 0x2000 isn't set, computes the midpoint of
 * the current track node into `obj->0x104...` and rotates it to world
 * space. Pushes a sphere moving by `velAccum` from `posAccum =
 * obj->0x104... + self->0x38...` out of the ground octree twice
 * (PushSphereOutOfOctree, radius `obj->0x108`, then `obj->0x80`), each
 * hit adding the push to `velAccum` and subtracting the radius from its Y. Recomputes
 * `posAccum = self->0x38... + velAccum`, then updates
 * `obj->0x2C... += velAccum * ((lbl_8029CAD0*dt) / obj->0x18)` (against
 * `obj->0x2C`'s own ORIGINAL, still-unscaled value) - and if `obj->0x0`
 * bit 0x100 is set (left over from a prior frame's reflection below),
 * damps it by `lbl_8029BC48`.
 *
 * Resets a second accumulator to 0 and, if the pool-node list is
 * non-empty, sweeps the collision tree around `posAccum`
 * (fn_800B7C14/QueryCollisionTreeRange/AccumulateSweepAgainstFaceRecordList),
 * each hit accumulating `hitPos - posAccum` into that accumulator and
 * advancing `posAccum` to the hit position. Looks up the final ground
 * node via FindNearestNodeAndCacheResult: if found, adopts `posAccum` as `self`'s new
 * position, computes a plane-intersection duration from the node's own
 * plane equation, and (if it beats `self->0x3C`) adopts the node as
 * `self`'s new ground normal (`self->0x50...`) and dots
 * `{0,lbl_8029CB14*obj->0x18,0}` against the normal; a dot whose
 * magnitude clears `lbl_8029CB08` projects a purely-vertical
 * reference vector onto the ground plane into `obj->0x6C.../0x74`,
 * scaling `obj->0x70` by `lbl_8029CAE8` if still positive, and sets
 * `obj->0x0` bit 0x100. If `obj->0x114`'s high byte reads 0x400 (no
 * ground found) and the leftover velocity is tiny (or the terminal
 * value 0x7F), or bit 0x100 was set and the accumulated slide distance
 * (ComputeDistance3D) exceeds threshold, fires AbandonGroundMovement or spawns a
 * hit-reaction node (CalcProjectileSpeed duration, SimulateProjectileLanding probe,
 * CollectSweepHits spawn, FireActorMovementEvent event 0xA) exactly like
 * UpdateCorridorFollowMovementState's own corridor-advance block.
 *
 * When a ground node is adopted, the tangent frame at self+0x44/+0x5c is
 * re-derived from the new normal (two cross products, each normalized), and
 * the slide result is offset by the sweep accumulator. The travel direction
 * across the ground (self position minus obj+0xec, Y flattened) is stored
 * at obj+0xf8, flipped when it runs against the tangent. The plane
 * intersection height is written into posAccum.y before RefineActorGroundY sees it.
 *
 * NonMatching: control flow/field offsets/call arguments cross-checked
 * against ground-truth disasm; the remaining gap is register allocation and
 * the order of the sweep-accumulator vector math.
 *
 * REAL BUG found and fixed (scattered-extern disagreement audit): the
 * hit-reaction SimulateProjectileLanding call had a spurious 4th argument
 * (`*(f32 *) (self + 0x38)`) that doesn't exist in retail - disasm at
 * this exact call site shows only r3/r4/r5 set immediately before the
 * `bl` (marker, marker+0x54, 0); the register a 4th arg would occupy
 * (r6) was already consumed by the preceding `marker->0x18 = self->0x38`
 * store and never reloaded for the call. Matches SimulateProjectileLanding's real
 * 3-arg header (include/game/SimulateProjectileLanding.h) and its other, already-
 * correct 3-arg call sites project-wide.
 */
void UpdateGroundProbeMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    Vec velAccum;
    f32 scale;

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x4810;
        StartSceneViewFollow(g_scene->activeView, arg0, 0);
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);
    scale = lbl_8029CAD0 * farg0;

    ScaleVec(&velAccum, (Vec *) (obj + 0x2c), scale);

    EnsureProbeOffset((Actor *) arg0, obj);

    {
        Vec posAccum;
        Vec push;

        AddVec(&posAccum, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));

        if (PushSphereOutOfOctree(g_scene->field0x1C, &posAccum, &velAccum, &push, *(f32 *) (obj + 0x108)) != 0) {
            AddVec(&velAccum, &velAccum, &push);
            velAccum.y -= *(f32 *) (obj + 0x108);
        }

        if (PushSphereOutOfOctree(g_scene->field0x1C, &posAccum, &velAccum, &push, *(f32 *) (obj + 0x80)) != 0) {
            AddVec(&velAccum, &velAccum, &push);
            velAccum.y -= *(f32 *) (obj + 0x80);
        }

        AddVec(&posAccum, (Vec *) (self + 0x38), &velAccum);

        ScaleAddVec((Vec *) (obj + 0x2c), (Vec *) (obj + 0x2c), scale / *(f32 *) (obj + 0x18), &velAccum);

        if (*(u32 *) (obj + 0) & 0x100) {
            ScaleVec((Vec *) (obj + 0x2c), (Vec *) (obj + 0x2c), lbl_8029BC48);
        }

        push.x = lbl_8029CAD4;
        push.y = lbl_8029CAD4;
        push.z = lbl_8029CAD4;

        {
            u8 *pool = (u8 *) g_scene->field0x2C[0];
            Actor *face = NULL;

            if (pool != NULL && *(u32 *) (pool + 8) != 0) {
                f32 dvec[3];
                f32 rangeOut[3];
                /* fn_800B7C14's return (radius) is intentionally unused: its
                 * value is real (drives dvec/the query box via side effect),
                 * but ground-truth disasm at this call site confirms
                 * QueryCollisionTreeRange's real prototype takes only 4 args
                 * (see its own header/definition) - the compiled leftover in
                 * f1 just happens to still be there going into the next
                 * `bl` since nothing else touches a float register in
                 * between, not a genuine 5th parameter. Verified via
                 * rawdiff after removing the phantom arg: no regression. */
                fn_800B7C14((f32 *) arg0, dvec, lbl_8029CAE4);

                face = QueryCollisionTreeRange(*(void **) (pool + 8), dvec, rangeOut, 0);

                while (face != NULL) {
                    Vec hitPos;
                    Vec delta;

                    if (AccumulateSweepAgainstFaceRecordList(face, arg0, &posAccum, &hitPos, *(f32 *) (obj + 0x80)) != 0) {
                        SubVec(&delta, &hitPos, &posAccum);
                        AddVecInPlace(&push, &delta);
                        posAccum = hitPos;
                    }
                    face = face->resultNext;
                }
            }
        }

        {
            u8 *hit = FindNearestNodeAndCacheResult(g_scene->field0x1C, &posAccum);

            *(u32 *) (obj + 0) &= ~0x100;
            *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
            *(f32 *) (obj + 0x70) = lbl_8029CAD4;
            *(f32 *) (obj + 0x74) = lbl_8029CAD4;

            if (hit != NULL) {
                *(Vec *) (self + 0x38) = posAccum;

                posAccum.y = -(*(f32 *) (hit + 0xC) + ((*(f32 *) (hit + 0) * posAccum.x) + (*(f32 *) (hit + 8) * posAccum.z))) / *(f32 *) (hit + 4);

                if (RefineActorGroundY(arg0, arg1, &posAccum.x, *(f32 *) (obj + 0x9c)) == 0x10) {
                    *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
                } else {
                    *(u16 *) (obj + 0x114) = 0;
                }

                if (posAccum.y > *(f32 *) (self + 0x3c)) {
                    Vec k;
                    Vec proj;
                    f32 dot;

                    *(Vec *) (self + 0x38) = posAccum;
                    *(Vec *) (self + 0x50) = *(Vec *) (hit + 0);

                    /* Re-derive the tangent frame from the new ground normal. */
                    CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5c), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                    CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5c));
                    NormalizeVec3(self + 0x5c);

                    k.x = lbl_8029CAD4;
                    k.y = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    k.z = lbl_8029CAD4;

                    dot = DotVec(&k, (Vec *) (self + 0x50));

                    if (fabsf(dot) > lbl_8029CB08) {
                        RejectVec((Vec *) (obj + 0x6c), &proj, &k, (Vec *) (self + 0x50));

                        if (*(f32 *) (obj + 0x70) > lbl_8029CAD4) {
                            *(f32 *) (obj + 0x70) *= lbl_8029CAE8;
                        }
                        *(u32 *) (obj + 0) |= 0x100;
                    }
                } else {
                    *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                }

                AddVecInPlace((Vec *) (obj + 0x6c), &push);

                /* Travel direction across the ground, flipped when it runs against the tangent. */
                {
                    Vec dir;

                    SubVecXZ(&dir, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
                    if (NormalizeVec3(&dir) > lbl_8029CB08) {
                        if (DotVec(&dir, (Vec *) (self + 0x5c)) < lbl_8029CAD4 && *(f32 *) (obj + 0xa4) < lbl_8029CAD4) {
                            *(f32 *) (obj + 0xf8) = -dir.x;
                            *(f32 *) (obj + 0xfc) = -dir.y;
                            *(f32 *) (obj + 0x100) = -dir.z;
                        } else {
                            *(Vec *) (obj + 0xf8) = dir;
                        }
                    }
                }
            } else {
                *(u16 *) (obj + 0x114) = 0x8000;
            }
        }

        *(s32 *) (obj + 0xac) = *(s32 *) (obj + 0x2c);
        *(s32 *) (obj + 0xb0) = *(s32 *) (obj + 0x30);
        *(s32 *) (obj + 0xb4) = *(s32 *) (obj + 0x34);

        if (*(u32 *) (obj + 0) & 0x100) {
            f32 dist3D = ComputeDistance3D((f32 *) (obj + 0x2c)) / lbl_8029CB34;
            if (dist3D > lbl_8029CAE4) {
                dist3D = lbl_8029CAE4;
            }
            /* Retail tests the absolute value of the 0.0 constant here (f25 is loaded from
             * lbl_8029CAD4), so this jitter never fires. */
            if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
                Mtx44 mtx;
                RotYToMtx44(mtx, lbl_8029CAD0 * (MTRandomFloat() - lbl_8029CAE8));
                RotatePoint(obj + 0xf8, obj + 0xf8, mtx);
            }
            {
                u8 *marker = *(u8 **) (obj + 0x110);
                f32 dur = MTRandomFloat();

                *(f32 *) (marker + 0xc) = lbl_8029CB38;
                *(f32 *) (marker + 0) = CalcProjectileSpeed((lbl_8029CAD0 * dist3D * dur) + lbl_8029CAE4, lbl_8029CB38, *(f32 *) (obj + 0x18));
                *(Vec *) (marker + 0x24) = *(Vec *) (obj + 0xf8);
                *(Vec *) (marker + 0x18) = *(Vec *) (self + 0x38);
                *(f32 *) (marker + 0x8c) = lbl_8029CAD4;

                if (TryCollectMotionSweep((MotionSweep *) marker)) {
                    FireActorMovementEvent(arg0, 0xA);
                } else {
                    AbandonGroundMovement(arg0, arg1);
                }
            }
        } else if ((*(u16 *) (obj + 0x114) & 0xff00) == 0x400) {
            f32 speedSq = *(f32 *) (obj + 0x2c) * *(f32 *) (obj + 0x2c) + *(f32 *) (obj + 0x34) * *(f32 *) (obj + 0x34);
            if (((speedSq < lbl_8029CB08) &&
                 (*(f32 *) (obj + 0x2c) * *(f32 *) (obj + 0x2c) + *(f32 *) (obj + 0x30) * *(f32 *) (obj + 0x30) < lbl_8029CB3C)) ||
                ((s8) (u8) *(u16 *) (obj + 0x114) == 0x7F)) {
                AbandonGroundMovement(arg0, arg1);
            }
        }
    }

    ActorProbeTail((Actor *) arg0, obj);
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x80014928
 * @note Size: 0x8C0
 * @note Match: 94.08% (fuzzy)
 *
 * The movement state of an actor sliding down a slope (movement kind 27), a
 * sibling of UpdateGroundLedgeProbeMovementState. Each frame it advances the
 * velocity by the slope acceleration, damps it by a factor read from the low
 * byte of the ground kind (obj + 0x114), and finds the ground plane under the
 * next position. On a plane it solves the height there (RefineActorGroundY); a
 * vertical hit that FindFirstGroundHit reports as a floor hands the actor to the swing
 * rotation state (event 0x13), anything else re-seats the actor's frame on the
 * plane and recomputes the slope acceleration (gravity less its component
 * along the normal) and the heading. Without ground it marks the kind
 * 0x8000. A rest check (small acceleration and speed, or a stop kind) or
 * leaving the 0x500 ground kind then launches the trail marker (event 0xA)
 * or falls back to AbandonGroundMovement, and the shared probe sweep closes the frame.
 */
void UpdateGroundSlideMovementState(void *arg0, void *arg1, f32 dt) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    Vec pos;
    Vec delta;
    f32 step;
    f32 damp;
    void *found;
    GroundPlane *plane;

    AdvanceAnimTimerAndEvaluate(arg0, dt);

    step = lbl_8029CAD0 * dt;
    ScaleAddVec(&pos, (Vec *) (obj + 0x2C), step, (Vec *) (self + 0x38));
    ScaleAddVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x6C), step, (Vec *) (obj + 0x2C));
    damp = lbl_8029CB40 * ((f32) (-(s32) (s8) (u8) *(u16 *) (obj + 0x114)) * lbl_8029CB44) + lbl_8029CB1C;
    ScaleVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C), damp);

    found = FindNearestNodeAndCacheResult(g_scene->field0x1C, &pos);
    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
    *(f32 *) (obj + 0x74) = lbl_8029CAD4;

    plane = found;
    if (plane != NULL) {
        s32 band;

        pos.y = -(plane->d + ((plane->normal.x * pos.x) + (plane->normal.z * pos.z))) / plane->normal.y;
        band = RefineActorGroundY(arg0, arg1, &pos.x, *(f32 *) (obj + 0x9C));

        if (band == 0x10) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
        } else {
            *(u16 *) (obj + 0x114) = 0;
        }

        if (band & 4) {
            GroundProbe probe;

            probe.pos = pos;
            if (FindFirstGroundHit(&probe) & 2) {
                *(Vec *) (self + 0x38) = pos;
                SubVecXZ(&pos, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                if (NormalizeVec3(&pos) >= lbl_8029CB08) {
                    *(Vec *) (self + 0x5C) = pos;
                    *(Vec *) (self + 0x50) = g_unitAxes[1];
                    CrossVec((Vec *) (self + 0x5C), (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                }
                FireActorMovementEvent(arg0, 0x13);
                UpdateSwingRotationMovementState(arg0, arg1, dt);
                return;
            }
        }

        *(Vec *) (self + 0x38) = pos;
        *(Vec *) (self + 0x50) = plane->normal;
        CrossVec((Vec *) (self + 0x5C), &plane->normal, (Vec *) (self + 0x44));
        NormalizeVec3(self + 0x44);
        CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x44), (Vec *) (self + 0x5C));
        NormalizeVec3(self + 0x5C);

        pos.z = lbl_8029CAD4;
        pos.x = lbl_8029CAD4;
        pos.y = lbl_8029CB14;
        {
            /* Dead scratch - retail stores the projection but never reads it back. */
            Vec proj;

            RejectVec((Vec *) (obj + 0x6C), &proj, &pos, (Vec *) (self + 0x50));
        }

        SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
        if (NormalizeVec3(&delta) > lbl_8029CB08) {
            if (DotVec(&delta, (Vec *) (self + 0x5C)) < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                *(f32 *) (obj + 0xF8) = -delta.x;
                *(f32 *) (obj + 0xFC) = -delta.y;
                *(f32 *) (obj + 0x100) = -delta.z;
            } else {
                *(Vec *) (obj + 0xF8) = delta;
            }
        }
    } else {
        *(u16 *) (obj + 0x114) = 0x8000;
    }

    *(Vec *) (obj + 0xAC) = *(Vec *) (obj + 0x2C);

    if ((*(u16 *) (obj + 0x114) & 0xFF00) != 0x500) {
        Mtx44 mtx;

        /* Retail tests the absolute value of a constant here, so this jitter never fires. */
        if (fabsf(lbl_8029CB48) > lbl_8029CB08) {
            RotYToMtx44(mtx, lbl_8029CB48 * (MTRandomFloat() - lbl_8029CAE8));
            RotatePoint(obj + 0xF8, obj + 0xF8, mtx);
        }
        if (!LaunchLedgeMarker(arg0, obj, lbl_8029CB38, lbl_8029CAE8, lbl_8029CAE4)) {
            AbandonGroundMovement(arg0, arg1);
        }
    } else {
        if ((DotVec((Vec *) (obj + 0x6C), (Vec *) (obj + 0x6C)) < lbl_8029CB08 && DotVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C)) < lbl_8029CB4C)
            || (s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
            AbandonGroundMovement(arg0, arg1);
        }
    }

    ActorProbeTail((Actor *) arg0, obj);
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x800151E8
 * @note Size: 0xA88
 * @note Match: 95.05% (fuzzy)
 *
 * The slope slide of movement kinds 26 and 29, the same ground follow as
 * UpdateGroundSlideMovementState: advance and damp the velocity, find the
 * plane under the next position, re-seat the frame on it (or hand over to the
 * swing rotation state on a floor hit, or mark the kind 0x8000 without
 * ground) and recompute the slope acceleration. What differs is the ending.
 * Kind 26 launches the trail marker (event 0xA) unless the ground kind is
 * already 0x300; kind 29, unless it is already 0x700, fires event 0x1C on a
 * 0x400 surface and otherwise launches the marker with a spread scaled by how
 * fast the actor is moving (capped at 1). Otherwise a rest check falls back to
 * AbandonGroundMovement. The probe sweep closes the frame, except for a kind-0x13 level
 * while the record's byte at +0x7B is 0x17.
 */
void UpdateSurfaceSlideMovementState(void *arg0, void *arg1, f32 dt) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    Vec pos;
    Vec delta;
    f32 step;
    f32 damp;
    void *found;
    GroundPlane *plane;
    u8 kind;
    s32 surface;

    AdvanceAnimTimerAndEvaluate(arg0, dt);

    step = lbl_8029CAD0 * dt;
    ScaleAddVec(&pos, (Vec *) (obj + 0x2C), step, (Vec *) (self + 0x38));
    step = step / *(f32 *) (obj + 0x18);
    ScaleAddVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x6C), step, (Vec *) (obj + 0x2C));
    damp = lbl_8029CB40 * ((f32) (-(s32) (s8) (u8) *(u16 *) (obj + 0x114)) * lbl_8029CB44) + lbl_8029CB1C;
    ScaleVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C), damp);

    found = FindNearestNodeAndCacheResult(g_scene->field0x1C, &pos);
    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
    *(f32 *) (obj + 0x74) = lbl_8029CAD4;

    plane = found;
    if (plane != NULL) {
        s32 band;

        pos.y = -(plane->d + ((plane->normal.x * pos.x) + (plane->normal.z * pos.z))) / plane->normal.y;
        band = RefineActorGroundY(arg0, arg1, &pos.x, *(f32 *) (obj + 0x9C));

        if (band == 0x10) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
        } else {
            *(u16 *) (obj + 0x114) = 0;
        }

        if (band & 4) {
            GroundProbe probe;

            probe.pos = pos;
            if (FindFirstGroundHit(&probe) & 2) {
                *(Vec *) (self + 0x38) = pos;
                SubVecXZ(&pos, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                if (NormalizeVec3(&pos) >= lbl_8029CB08) {
                    *(Vec *) (self + 0x5C) = pos;
                    *(Vec *) (self + 0x50) = g_unitAxes[1];
                    CrossVec((Vec *) (self + 0x5C), (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                }
                FireActorMovementEvent(arg0, 0x13);
                UpdateSwingRotationMovementState(arg0, arg1, dt);
                return;
            }
        }

        *(Vec *) (self + 0x38) = pos;
        *(Vec *) (self + 0x50) = plane->normal;
        CrossVec((Vec *) (self + 0x5C), &plane->normal, (Vec *) (self + 0x44));
        NormalizeVec3(self + 0x44);
        CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x44), (Vec *) (self + 0x5C));
        NormalizeVec3(self + 0x5C);

        if (DotVec((Vec *) (self + 0x50), &g_unitAxes[1]) <= lbl_8029CB10) {
            /* Dead scratch - retail stores the projection but never reads it back. */
            Vec proj;

            pos.z = lbl_8029CAD4;
            pos.x = lbl_8029CAD4;
            pos.y = lbl_8029CB14 * *(f32 *) (obj + 0x18);
            RejectVec((Vec *) (obj + 0x6C), &proj, &pos, (Vec *) (self + 0x50));
        }

        SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
        if (NormalizeVec3(&delta) > lbl_8029CB08) {
            if (DotVec(&delta, (Vec *) (self + 0x5C)) < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                *(f32 *) (obj + 0xF8) = -delta.x;
                *(f32 *) (obj + 0xFC) = -delta.y;
                *(f32 *) (obj + 0x100) = -delta.z;
            } else {
                *(Vec *) (obj + 0xF8) = delta;
            }
        }
    } else {
        *(u16 *) (obj + 0x114) = 0x8000;
    }

    *(Vec *) (obj + 0xAC) = *(Vec *) (obj + 0x2C);

    kind = obj[0x7A];
    surface = *(u16 *) (obj + 0x114) & 0xFF00;
    if (kind == 0x1A && surface != 0x300) {
        Mtx44 mtx;

        /* Retail tests the absolute value of a constant here, so this jitter never fires. */
        if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
            RotYToMtx44(mtx, lbl_8029CAD4 * (MTRandomFloat() - lbl_8029CAE8));
            RotatePoint(obj + 0xF8, obj + 0xF8, mtx);
        }
        if (!LaunchLedgeMarker(arg0, obj, lbl_8029CB38, lbl_8029CAE8, lbl_8029CAE4)) {
            AbandonGroundMovement(arg0, arg1);
        }
    } else if (kind == 0x1D && surface != 0x700) {
        if (surface == 0x400) {
            FireActorMovementEvent(arg0, 0x1C);
        } else {
            f32 speed = ComputeDistance3D((f32 *) (obj + 0x2C)) / lbl_8029CB34;
            Mtx44 mtx;

            if (speed > lbl_8029CAE4) {
                speed = lbl_8029CAE4;
            }
            if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
                RotYToMtx44(mtx, lbl_8029CAD4 * (MTRandomFloat() - lbl_8029CAE8));
                RotatePoint(obj + 0xF8, obj + 0xF8, mtx);
            }
            if (!LaunchLedgeMarker(arg0, obj, lbl_8029CB38, lbl_8029CAD0 * speed, lbl_8029CAE4)) {
                AbandonGroundMovement(arg0, arg1);
            }
        }
    } else {
        f32 accelSq = DotVec((Vec *) (obj + 0x6C), (Vec *) (obj + 0x6C));
        f32 speedSq = DotVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C));

        if ((accelSq < lbl_8029CB08 && speedSq < lbl_8029CB3C) || (s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
            AbandonGroundMovement(arg0, arg1);
        }
    }

    if ((s32) *(u8 *) ((u8 *) g_levelData + 0x85F0) != 0x13 || obj[0x7B] != 0x17) {
        ActorProbeTail((Actor *) arg0, obj);
    }
}

/* Looks `reach` ahead of `actor` along its aim for a scrolling surface and, if
 * the ground there is one, puts in `velocity` how fast it carries that
 * point, in the world. */
static inline BOOL SampleScrollSurface(Actor *actor, RenderSlotExtraData *obj, f32 reach, Vec *velocity) {
    Vec pos;
    Actor *hit;
    Actor *holder;
    ActorPairEffectExtraData *link;
    GroundProbe probe;
    AlignedMtx44 mtx;
    Vec local;

    ScaleAddVec(&pos, &obj->unkF8, reach, &actor->pos);
    if (FindGroundHeightForActor(actor, obj, &pos.x, &hit) == 1 && (holder = hit->extraData) != NULL && holder->type == 8
        && (link = holder->extraData)->code == 0x18) {
        probe.node = hit;
        probe.pos = pos;
        if (ProbeNodeGroundHeight(&probe) != 0 && GetScrollSurfaceVelocity(hit, link, &probe.local, probe.faceIndex, &local) != 0) {
            BuildNodeLocalToWorldMtx(mtx.m, hit);
            RotatePoint(velocity, &local, mtx.m);
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x80015C70
 * @note Size: 0x7F8
 * @note Match: 99.24% (fuzzy)
 *
 * A movement state for an actor standing on a texture-scrolling surface (a
 * conveyor): the surface carries it. The node it stands on (`groundNode`, found
 * again from its position when the probe misses it) is asked how fast its
 * surface moves under the actor (GetScrollSurfaceVelocity), the actor's basis
 * turns onto the surface's normal and the same is done for the ground a tenth
 * ahead of the actor and a tenth behind it, along its aim. When any of them
 * is a scrolling surface the actor is moved by the mean of their velocities
 * and turned toward it, the aim follows how it has moved and, if it has no
 * sound yet, a looping one starts on the course's two scrolling planets.
 * With no such ground it is launched along its aim like a walker leaving the
 * ground (a random speed, its arc simulated and event 10 fired) and, if that
 * fails, put to the state that comes next with the sound released.
 *
 * NonMatching: every instruction matches but for stack offsets and register
 * numbering (retail packs the probes, matrices and vectors by size, with the
 * sampling position shared by the two lookahead probes).
 */
void UpdateScrollSurfaceMovementState(Actor *actor, RenderSlotExtraData *obj, f32 dt) {
    Actor *ground = obj->groundNode;
    s32 count = 0;
    f32 cosine;
    Actor *holder;
    Vec total;
    Vec velocity;
    Vec dir;
    Vec axis;
    AlignedMtx44 turn;
    s32 launched;

    if (obj->flags & RENDER_SLOT_POSE_SET) {
        obj->flags &= ~RENDER_SLOT_POSE_SET;
        obj->stateTime = lbl_8029CAD4;
    }
    AdvanceAnimTimerAndEvaluate(actor, dt);
    total.x = lbl_8029CAD4;
    total.y = lbl_8029CAD4;
    total.z = lbl_8029CAD4;
    if (ground != NULL) {
        ActorPairEffectExtraData *link;

        holder = ground->extraData;
        if (holder != NULL && holder->type == 8 && (link = holder->extraData)->code == 0x18) {
            GroundProbe probe;
            s32 retried = 0;

            probe.node = ground;
            probe.pos = actor->pos;
            while (TRUE) {
                if (ProbeNodeGroundHeight(&probe) != 0) {
                    if (GetScrollSurfaceVelocity(ground, link, &probe.local, probe.faceIndex, &velocity) != 0) {
                        AlignedMtx44 mtx;

                        BuildNodeLocalToWorldMtx(mtx.m, ground);
                        RotatePoint(&total, &velocity, mtx.m);
                        RotatePoint(&probe.normal, &probe.normal, mtx.m);
                        cosine = DotVec(&actor->rot[1], &probe.normal);
                        if (cosine < lbl_8029CB58) {
                            CrossVec(&actor->rot[1], &probe.normal, &axis);
                            NormalizeVec3(&axis);
                            AxisAngleToMtx44(turn.m, &axis, GetReflectionAngle(cosine));
                            TransformAndNormalizeVectors(turn.m, actor->rot, actor->rot, 3);
                        }
                        count = 1;
                    }
                    break;
                }
                if (retried != 0) {
                    break;
                }
                retried = 1;
                if (FindGroundHeightFromActorPos(actor, obj, &cosine, &ground) == 1 && (holder = ground->extraData) != NULL
                    && holder->type == 8 && ground != obj->groundNode && (link = holder->extraData)->code == 0x18) {
                    obj->groundNode = ground;
                    continue;
                }
                obj->groundNode = NULL;
                break;
            }
        }
        if (SampleScrollSurface(actor, obj, lbl_8029CB40, &velocity)) {
            count++;
            AddVecInPlace(&total, &velocity);
        }
        if (SampleScrollSurface(actor, obj, lbl_8029CB5C, &velocity)) {
            count++;
            AddVecInPlace(&total, &velocity);
        }
        if (count > 0) {
            ScaleAddVec(&actor->pos, &total, dt / (f32) count, &actor->pos);
            NormalizeVec3(&total);
            cosine = DotVec(&actor->rot[2], &total);
            if (cosine < lbl_8029CB58) {
                CrossVec(&actor->rot[2], &total, &axis);
                NormalizeVec3(&axis);
                AxisAngleToMtx44(turn.m, &axis, GetReflectionAngle(cosine));
                TransformAndNormalizeVectors(turn.m, actor->rot, actor->rot, 3);
            }
            SubVecXZ(&dir, &actor->pos, &obj->unkEC);
            if (NormalizeVec3(&dir) > lbl_8029CB08) {
                if (DotVec(&dir, &actor->rot[2]) < lbl_8029CAD4 && obj->rootDelta.y < lbl_8029CAD4) {
                    obj->unkF8.x = -dir.x;
                    obj->unkF8.y = -dir.y;
                    obj->unkF8.z = -dir.z;
                } else {
                    obj->unkF8 = dir;
                }
            }
            RefineActorGroundY(actor, obj, &actor->pos.x, obj->rootPos.z);
            if (obj->sfxEmitter == NULL) {
                switch (GetCoursePlanetIndex()) {
                case 2:
                    obj->sfxEmitter = SpawnSfxEmitterActor(0x10A, actor, lbl_8029CB60);
                    break;
                case 3:
                    obj->sfxEmitter = SpawnSfxEmitterActor(0xEE, actor, lbl_8029CB60);
                    break;
                }
            }
            return;
        }
    }
    obj->groundNode = NULL;
    if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
        AlignedMtx44 yaw;

        RotYToMtx44(yaw.m, lbl_8029CAD4 * (MTRandomFloat() - lbl_8029CAE8));
        RotatePoint(&obj->unkF8, &obj->unkF8, yaw.m);
    }
    {
        f32 pace = MTRandomFloat();
        MotionSweep *sweep = obj->sweep;

        sweep->angle = lbl_8029CB38;
        sweep->speed = CalcProjectileSpeed(lbl_8029CAE4 * pace + lbl_8029CAD0, lbl_8029CB38, obj->scale);
        sweep->anchor = obj->unkF8;
        sweep->origin = actor->pos;
        sweep->sideAccel = lbl_8029CAD4;
        if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
            CollectSweepHits(sweep);
            launched = 1;
            sweep->unk7E = 0;
        } else {
            launched = 0;
        }
    }
    if (launched != 0) {
        FireActorMovementEvent(actor, 0xA);
        launched = 1;
    } else {
        launched = 0;
    }
    if (launched == 0) {
        AbandonGroundMovement(actor, obj);
        if (obj->sfxEmitter != NULL) {
            ReleasePoolNode(actor->poolBackLink, obj->sfxEmitter);
            obj->sfxEmitter = NULL;
        }
    }
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x80016468
 * @note Size: 0x674
 * @note Match: 88.61% (fuzzy)
 *
 * The movement state that follows the corridor while the frame counter
 * (obj->0xB8) is past 0x1D2, a sibling of UpdateCorridorFollowVariantMovementState.
 * Past the threshold: on the first frame (flag 0x800) it re-seeks the track
 * cursor to the nearest node at or below the actor's height and plays the
 * entry sound for the current course mode; then it walks the track one step
 * with the shared cursor helper, turns the heading onto the segment it landed
 * on, and past 0x258 hands off to event 0xC. Before the threshold it blends
 * the position along the two basis vectors and creeps the cursor forward
 * while the next node is closer. Both paths end in the shared probe sweep.
 */
void UpdateCorridorFollowDelayedMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if ((u32) *(u32 *) (obj + 0xB8) >= 0x1D2U) {
        if (*(s32 *) (obj + 0) & 0x800) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            s32 idx = *(u16 *) (track + 0x7e);
            u8 *node = *(u8 **) (trackDesc + 0x14) + idx * 0xC;
            s32 bestIdx = -1;
            f32 bestDist = lbl_8029CAE0;
            f32 y = *(f32 *) (self + 0x3c);
            f32 bound;
            s32 modeFlags;
            s32 sfx;

            *(s32 *) (obj + 0) &= ~0x800;

            while ((bound = *(f32 *) (node + 4) - y) < lbl_8029CAD4) {
                if (bound >= bestDist) {
                    bestIdx = idx;
                    bestDist = bound;
                }
                idx += 4;
                node += 0x30;
                if (idx >= (s32) *(u16 *) (track + 0x80)) {
                    if (bestIdx >= 0) {
                        idx = bestIdx;
                    }
                    break;
                }
            }
            *(u16 *) (track + 0x7e) = (u16) idx;

            modeFlags = *(s32 *) ((u8 *) g_levelData + 4);
            if (modeFlags & 0x80) {
                sfx = 0x146;
            } else {
                sfx = 0x145;
                if (modeFlags & 0x100) {
                    sfx = 0x147;
                }
            }
            PlaySfxAtPositionB(sfx, self + 0x38, lbl_8029CB0C);
        }

        {
            s32 atEnd;
            u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

            *(Vec *) (self + 0x38) = *(Vec *) node;
            AlignActorToMotion((Actor *) arg0, obj);
        }

        if ((u32) *(u32 *) (obj + 0xB8) >= 0x258U) {
            FireActorMovementEvent(arg0, 0xC);
        }
    } else {
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));

        {
            u8 *track = *(u8 **) (obj + 0x110);
            u16 cursor = *(u16 *) (track + 0x7e);
            u16 count = *(u16 *) (track + 0x80);
            u8 *cand = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
            s32 idx = cursor;

            if (cursor < count) {
                f32 best = lbl_8029CB04;
                s32 remain = count - cursor;

                do {
                    f32 dx = *(f32 *) (cand + 0) - *(f32 *) (self + 0x38);
                    f32 dz = *(f32 *) (cand + 8) - *(f32 *) (self + 0x40);
                    f32 distSq = dx * dx + dz * dz;

                    if (distSq >= best) {
                        break;
                    }
                    best = distSq;
                    idx++;
                    remain--;
                } while (remain != 0);
            }

            idx--;
            if (idx > (s32) *(u16 *) (track + 0x7e)) {
                *(u16 *) (track + 0x7e) = (u16) idx;
            }
        }
    }

    ActorProbeTail((Actor *) arg0, obj);
}

/**
 * @note Address: 0x80016ADC
 * @note Size: 0x1844
 * @note Match: 85.59% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState/UpdateGroundProbeMovementState/
 * UpdateSwingCorridorMovementState (same actor movement/collision cluster) - shares their
 * exact collision-dispatch tail verbatim.
 *
 * On entry, if `obj->0x0` bit 0x800 is set, resets the slide/velocity
 * fields (`obj->0x6C.../0x74`, `obj->0x2C.../0x34`) and, if the level
 * is in course-select mode (`g_levelData->0 == 3`), fires a UI-camera
 * pan effect (CopySceneSlotView/ActivateSceneView/SetVec3/SetupVec3AddPairedSingle/
 * SetSceneCameraLookAt). If bit 0x80000000 is set (a "final hole" state), adopts
 * the cached or freshly-queried ground node's normal into `arg0->0x50/
 * 0x54/0x58` (via SeatActorOnGroundNode / SeatActorOnCachedGround), dispatches on the
 * resulting duration bucket (`arg1->0x114`) to either fire a hazard
 * marker callback + FireActorMovementEvent event 6, or AbandonGroundMovement, and returns.
 *
 * Otherwise (the main per-frame path): if none of bits 0x1A are set,
 * advances the corridor cursor exactly like UpdateCorridorFollowVariantMovementState's own corridor-
 * advance block, normalizes the remaining delta into `arg1->0xF8...`,
 * and on cursor completion either finishes the hole (course-clear UI:
 * StartActorEvent/AddPlayerSlotCounterDelta/PlaySfxAtPositionB/
 * InitRumbleChannelPattern/fn_8004F678) or runs the shared collision-dispatch tail.
 * Then branches on `arg1->0xB8` (a frame/phase counter): below 0x425,
 * blends toward the cached target unless bit 0x10 is set, then runs
 * the shared tail; at/above it, if bit 2 isn't set, either (bit 8 clear)
 * spawns a splash/impact hit-reaction node (SimulateProjectileLanding/CollectSweepHits)
 * gated on the delta's dot sign, or (bit 8 set) re-scans the corridor
 * for the next node and runs a SECOND collision-dispatch tail variant,
 * or (bits 0x10/no-hit-node) calls RefineActorGroundY and forwards to
 * CommitSwingHitReaction or adopts the resulting ground normal. Finally, if bit 2
 * isn't set, classifies the shot via FindGroundHeight (0 = still short unless
 * `g_scene->0x1C->0x364` reads a fixed "hole sunk" marker value;
 * 3/4 = sunk, adopting the hit node on 3) and sets bit 2 once resolved.
 *
 * NonMatching: control flow/field offsets/call arguments cross-checked
 * against ground-truth disasm (build/GKREB2/asm/auto_01_80014928_text.s).
 *
 * REAL BUGS found and fixed 2026-09-10 (fresh rawdiff - "first pass"
 * had never actually been checked against retail bytes): 64.12% ->
 * 67.50% fuzzy from 3 real fixes:
 *  1) `g_levelData->0` (the course-select-mode dispatch byte) was read
 *     as `s32` in 2 places; retail's own `lbz`/`cmpwi` (not `cmplwi`)
 *     confirm it's `s8`, matching the surrounding actor struct's other
 *     narrow-field conventions.
 *  2) The `other == NULL` "no impact partner" fallback wrongly zeroed
 *     `delta`; ground truth shows a real blend (`obj->0x60 * lbl_8029CAD0
 *     + self->0x38`, via ScaleAddVec)
 *     - and the `other != NULL` branch was ALSO missing a 2nd pass of
 *     the exact same blend applied to `ComputeNormalizedXZDelta`'s own
 *     result (`delta = delta * lbl_8029CAD0 + self->0x38` again, not a
 *     one-shot normalize). `SetVec3`'s 3rd argument was also
 *     missing a `lbl_8029CADC +` bias on `delta.y`.
 *  3) The `g_levelData->0 == 3` "final hole" branch (`arg0->0x80000000`)
 *     had an entirely unimplemented block - ground truth disasm shows a
 *     real straight-line 0x30-byte (Mtx44-sized) word copy from
 *     `g_scene->0xC` into `ActivateSceneView(g_scene, 0)`'s
 *     return value (a per-slot UI course-clear stat copy), previously
 *     left as an empty `{}` with a "out of independent scope" comment
 *     that was simply wrong - it's very much in scope, just not
 *     reverse-engineered yet at the time that comment was written.
 *
 * The ground-node / cached-record normal adoption goes through the shared
 * ActorGroundFrame helpers (retail's inlined sequence), which cross the real
 * node normal rather than the old tangent. Remaining gap: register allocation
 * and per-call-site scheduling.
 */
void UpdateHoleCompletionMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    f32 pos0[3];

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x481A;
        *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
        *(f32 *) (obj + 0x70) = lbl_8029CB14 * *(f32 *) (obj + 0x18);
        *(f32 *) (obj + 0x74) = lbl_8029CAD4;
        *(f32 *) (obj + 0x2c) = lbl_8029CAD4;
        *(f32 *) (obj + 0x30) = lbl_8029CAD4;
        *(f32 *) (obj + 0x34) = lbl_8029CAD4;

        if (*(s8 *) g_levelData == 3) {
            u8 *other = *(u8 **) (obj + 4);
            Vec delta;
            SceneView *fx;

            if (other == NULL) {
                ScaleAddVec(&delta, (Vec *) (obj + 0x60), lbl_8029CAD0, (Vec *) (self + 0x38));
            } else {
                ComputeNormalizedXZDelta(&delta, (Vec *) (other + 0x38), (Vec *) (self + 0x38));
                ScaleAddVec(&delta, &delta, lbl_8029CAD0, (Vec *) (self + 0x38));
            }

            {
                Scene *scene = g_scene;

                CopySceneSlotView(scene, 2, 0);
                fx = ActivateSceneView(scene, 2);
            }
            /* Real bug fixed via ground-truth disasm at 0x80016c50: retail
             * passes (fx, arg0, ...) - r3 is ActivateSceneView's just-returned
             * value (fx), NOT the original arg0, and r4 (arg0, still live
             * in the callee-saved r30 from this function's own prologue)
             * is a real 2nd `srcVec` pointer argument that was missing
             * entirely - matches SetupVec3AddPairedSingle's real 5-arg header, used
             * identically at every OTHER call site in the project. */
            SetupVec3AddPairedSingle(fx, arg0, lbl_8029CAD4, lbl_8029CAD8, lbl_8029CAD4);
            SetVec3(&fx->camera.eye.x, delta.x, lbl_8029CADC + delta.y, delta.z);
            SetSceneCameraLookAt(&fx->camera, &fx->camera.eye, (Vec *) (self + 0x38), &g_unitAxes[1]);
            *(u8 *) ((u8 *) fx + 0x2f0) = 4;
        }
    }

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        u8 *hit;
        s32 kind;

        if (*(s8 *) g_levelData == 3) {
            u8 *src = (u8 *) g_scene->activeView;
            u8 *dst = (u8 *) ActivateSceneView(g_scene, 0);

            *(Vec *) (dst + 0x0) = *(Vec *) (src + 0x0);
            *(s32 *) (dst + 0xc) = *(s32 *) (src + 0xc);
            *(s32 *) (dst + 0x10) = *(s32 *) (src + 0x10);
            *(s32 *) (dst + 0x14) = *(s32 *) (src + 0x14);
            *(s32 *) (dst + 0x18) = *(s32 *) (src + 0x18);
            *(s32 *) (dst + 0x1c) = *(s32 *) (src + 0x1c);
            *(s32 *) (dst + 0x20) = *(s32 *) (src + 0x20);
            *(s32 *) (dst + 0x24) = *(s32 *) (src + 0x24);
            *(s32 *) (dst + 0x28) = *(s32 *) (src + 0x28);
            *(s32 *) (dst + 0x2c) = *(s32 *) (src + 0x2c);
        }

        hit = *(u8 **) (obj + 8);
        if (hit == NULL) {
            u8 *fresh = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
            if (fresh != NULL) {
                SeatActorOnGroundNode((Actor *) arg0, (Vec *) fresh);
                kind = 1;
            } else {
                kind = 0;
            }
        } else {
            SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
            kind = 2;
        }

        if (kind == 1) {
            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            if (*(u16 *) (obj + 0x114) == 0x8000) {
                if (!(g_levelData->flags & 0x20)) {
                    PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                    g_levelData->flags |= 0x20;
                }
                FireActorMovementEvent(arg0, 6);
                return;
            }
        }
        AbandonGroundMovement(arg0, arg1);
        return;
    }

    if (!(*(u32 *) (obj + 0) & 0x1A)) {
        u8 *node;
        s32 atEnd;

        node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

        pos0[0] = *(f32 *) (node + 0);
        pos0[1] = *(f32 *) (node + 4);
        pos0[2] = *(f32 *) (node + 8);

        if (!atEnd) {
            void *tree = g_scene->field0x1C;
            OctreeNode *list = CollectLeavesInBox(tree, (Vec *) (self + 0x38), (Vec *) pos0);
            if (list != NULL) {
                f32 planeY;
                Vec *plane = FindNearestFaceInLeaves(tree, list, pos0, &planeY);

                if (plane != NULL && planeY < lbl_8029CAD4) {
                    ScaleAddVec((Vec *) pos0, plane, -planeY, (Vec *) pos0);
                }
            }
            goto tail_common;
        }

        if (*(void **) (obj + 4) == NULL) {
            *(u32 *) (obj + 0) |= 0x10;

            if (!(g_levelData->flags & 0x820)) {
                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                    StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 2, 0);
                }
                AddPlayerSlotCounterDelta(2, 1);
            }

            {
                s16 markerIdx = lbl_80169554[GetCoursePlanetIndex()];
                if (markerIdx >= 0) {
                    PlaySfxAtPositionB((u16) markerIdx, self + 0x38, 100.0f);
                }
            }

            {
                u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;
                s8 idx = (s8) *(u8 *) (slot + 0x91);
                if (idx >= 0) {
                    InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB68, lbl_8029CB6C, lbl_8029CAD4);
                }
            }

            g_levelData->flags &= ~0x4000000;
            fn_8004F678();

            EnsureProbeOffset((Actor *) arg0, obj);
            {
                f32 vecB[3];
                u8 st[0x30];
                AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                vecB[0] = *(f32 *) (st + 0x1c);
                vecB[1] = *(f32 *) (st + 0x20);
                vecB[2] = *(f32 *) (st + 0x24);

                if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                    u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                    if (hkind == 12) {
                        DispatchActorHit(*(void **) (st + 0x8), self, st + 0x10);
                    } else if (hkind == 4) {
                        fn_8003E3D4(*(void **) (st + 0x8), self, st + 0x10);
                    }
                }

                {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state == 8 || state == 7) {
                        *(f32 *) (self + 0x38) = pos0[0];
                        *(f32 *) (self + 0x3c) = pos0[1];
                        *(f32 *) (self + 0x40) = pos0[2];
                        return;
                    }
                }
            }
            goto tail_common;
        }

    tail_common:
        if (*(void **) (obj + 4) != NULL) {
            EnsureProbeOffset((Actor *) arg0, obj);

            {
                u8 *hitNode = NULL;
                f32 vecB[3];
                u8 st[0x30];
                AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                vecB[0] = *(f32 *) (st + 0x1c);
                vecB[1] = *(f32 *) (st + 0x20);
                vecB[2] = *(f32 *) (st + 0x24);

                if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                    u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                    if (hkind == 12) {
                        s32 r = DispatchActorHit(*(void **) (st + 0x8), self, st + 0x10);
                        u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = *(u8 **) (st + 8);
                        }
                    } else if (hkind == 4) {
                        fn_8003E3D4(*(void **) (st + 0x8), self, st + 0x10);
                        hitNode = *(u8 **) (st + 8);
                    } else {
                        hitNode = *(u8 **) (st + 8);
                    }
                }

                if (hitNode != NULL) {
                    if (!(g_levelData->flags & 0x820)) {
                        if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                            StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 2, 0);
                        }
                        AddPlayerSlotCounterDelta(2, 1);
                    }
                    {
                        s16 markerIdx = lbl_80169554[GetCoursePlanetIndex()];
                        if (markerIdx >= 0) {
                            PlaySfxAtPositionB((u16) markerIdx, self + 0x38, 100.0f);
                        }
                    }

                    {
                        u8 state = *(u8 *) (obj + 0x7a);
                        if (state == 8 || state == 7) {
                            *(f32 *) (self + 0x38) = pos0[0];
                            *(f32 *) (self + 0x3c) = pos0[1];
                            *(f32 *) (self + 0x40) = pos0[2];
                            return;
                        }
                    }

                    *(u32 *) (obj + 0) |= 0x10;

                    EnsureProbeOffset((Actor *) arg0, obj);

                    {
                        f32 vecC[3];
                        u8 st2[0x30];
                        AddVec((Vec *) (st2 + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        AddVec((Vec *) (st2 + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                        vecC[0] = *(f32 *) (st2 + 0x1c);
                        vecC[1] = *(f32 *) (st2 + 0x20);
                        vecC[2] = *(f32 *) (st2 + 0x24);
                        if (PushSweepEndOutOfNode(*(void **) (obj + 4), arg0, (Vec *) (st2 + 0x28), (Vec *) (st2 + 0x1c), *(f32 *) (obj + 0x80)) != 0) {
                            SubVec((Vec *) (self + 0x38), (Vec *) (st2 + 0x1c), (Vec *) (obj + 0x104));
                        }
                    }

                    {
                        u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0;
                        s8 idx = (s8) *(u8 *) (slot + 0x91);
                        if (idx >= 0) {
                            InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB68, lbl_8029CB6C, lbl_8029CAD4);
                        }
                    }
                    g_levelData->flags &= ~0x4000000;
                    fn_8004F678();
                }
            }
        }

        *(f32 *) (self + 0x38) = pos0[0];
        *(f32 *) (self + 0x3c) = pos0[1];
        *(f32 *) (self + 0x40) = pos0[2];
    }

    if ((u32) *(u32 *) (obj + 0xb8) < 0x425U) {
        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        if (!(*(u32 *) (obj + 0) & 0x10)) {
            ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        }

        EnsureProbeOffset((Actor *) arg0, obj);

        {
            f32 vecB[3];
            u8 st[0x30];
            AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
            AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
            vecB[0] = *(f32 *) (st + 0x1c);
            vecB[1] = *(f32 *) (st + 0x20);
            vecB[2] = *(f32 *) (st + 0x24);

            if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                s32 skip = 0;
                if (hkind == 12) {
                    s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
                    u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                    if ((sub == 2 || sub == 0x13) && r == 2) {
                        skip = 1;
                    }
                } else if (hkind == 4) {
                    fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                }
                if (!skip) {
                    u8 state = *(u8 *) (obj + 0x7a);
                    if (state == 8 || state == 7) {
                        return;
                    }
                }
            }
        }
    } else if (!(*(u32 *) (obj + 0) & 2)) {
        if (!(*(u32 *) (obj + 0) & 8)) {
            if (*(void **) (obj + 4) == NULL || (*(u32 *) (obj + 0) & 0x10)) {
                f32 dot;
                f32 nudge[3];
                MotionSweep *marker;

                {
                    Vec *tangent = (Vec *) (self + 0x5c);

                    if (fabsf(*(f32 *) (self + 0x60)) > lbl_8029CB70) {
                        tangent = (Vec *) (self + 0x50);
                    }
                    dot = DotVec((Vec *) (obj + 0xf8), tangent);
                }
                if (dot < lbl_8029CAD4) {
                    nudge[0] = *(f32 *) (obj + 0xf8);
                    nudge[1] = lbl_8029CAD4;
                    nudge[2] = *(f32 *) (obj + 0x100);
                } else {
                    nudge[0] = -*(f32 *) (obj + 0xf8);
                    nudge[1] = lbl_8029CAD4;
                    nudge[2] = -*(f32 *) (obj + 0x100);
                }

                marker = *(MotionSweep **) (obj + 0x110);
                marker->angle = lbl_8029CAD4;
                marker->sideAccel = lbl_8029CAD4;
                NormalizeVec3Into(&marker->anchor, nudge);
                marker->origin = *(Vec *) (self + 0x38);
                marker->speed = lbl_8029CAE4;
                *(Vec *) (obj + 0xf8) = marker->anchor;
                *(Vec *) (obj + 0xec) = *(Vec *) (self + 0x38);

                if (SimulateProjectileLanding(marker, &marker->landing, 1) != 0) {
                    CollectSweepHits(marker);
                    marker->unk7E = 0;
                } else {
                    AbandonGroundMovement(arg0, arg1);
                    return;
                }
            }

            *(u32 *) (obj + 0) |= 0x10000008;
            *(u32 *) (obj + 0xb8) = 0x53F;
        }

        {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *arr = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7e);
            u8 *node;
            s32 atEnd = 0;

            if ((s32) cursor >= *(s32 *) (arr + 8)) {
                atEnd = 1;
                node = *(u8 **) (arr + 0x14) + (*(s32 *) (arr + 8) - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7e) = cursor + 8;
                node = *(u8 **) (arr + 0x14) + cursor * 0xC;

                if (*(u32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3c)) {
                        *(u32 *) (obj + 0) = (*(u32 *) (obj + 0) & ~4) | 1;
                    }
                }

                {
                    Vec delta;
                    SubVec(&delta, (Vec *) node, (Vec *) (self + 0x38));
                    if (NormalizeVec3(&delta) > lbl_8029CB08) {
                        *(f32 *) (obj + 0xf8) = delta.x;
                        *(f32 *) (obj + 0xfc) = delta.y;
                        *(f32 *) (obj + 0x100) = delta.z;
                    }
                }
            }

            pos0[0] = *(f32 *) (node + 0);
            pos0[1] = *(f32 *) (node + 4);
            pos0[2] = *(f32 *) (node + 8);

            if (!atEnd) {
                if ((u32) *(u32 *) (obj + 0xb8) < 0x960U) {
                    AdvanceAnimTimerAndEvaluate(arg0, farg0);
                    if ((u32) *(u32 *) (obj + 0xb8) > 0x960U) {
                        *(u32 *) (obj + 0xb8) = 0x960;
                    }
                }

                EnsureProbeOffset((Actor *) arg0, obj);

                {
                    u8 *hitNode = NULL;
                    f32 vecB[3];
                    u8 st[0x30];
                    AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                    AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                    vecB[0] = *(f32 *) (st + 0x1c);
                    vecB[1] = *(f32 *) (st + 0x20);
                    vecB[2] = *(f32 *) (st + 0x24);

                    if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                        u8 hkind = *(u8 *) (*(u8 **) (st + 8) + 0x16);
                        if (hkind == 12) {
                            s32 r = DispatchActorHit(*(void **) (st + 0x8), self, st + 0x10);
                            u8 sub = *(u8 *) (*(u8 **) (st + 8) + 0x17);
                            if (!((sub == 2 || sub == 0x13) && r == 2)) {
                                hitNode = *(u8 **) (st + 8);
                            }
                        } else if (hkind == 4) {
                            fn_8003E3D4(*(void **) (st + 0x8), self, st + 0x10);
                            hitNode = *(u8 **) (st + 8);
                        } else {
                            hitNode = *(u8 **) (st + 8);
                        }
                    }

                    if (hitNode != NULL) {
                        u8 state = *(u8 *) (obj + 0x7a);
                        if (state == 8 || state == 7) {
                            *(f32 *) (self + 0x38) = pos0[0];
                            *(f32 *) (self + 0x3c) = pos0[1];
                            *(f32 *) (self + 0x40) = pos0[2];
                            return;
                        }

                        EnsureProbeOffset((Actor *) arg0, obj);
                        {
                            f32 vecC[3];
                            u8 st2[0x30];
                            AddVec((Vec *) (st2 + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                            AddVec((Vec *) (st2 + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                            vecC[0] = *(f32 *) (st2 + 0x1c);
                            vecC[1] = *(f32 *) (st2 + 0x20);
                            vecC[2] = *(f32 *) (st2 + 0x24);
                            if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, (Vec *) (st2 + 0x28), (Vec *) (st2 + 0x1c), *(f32 *) (obj + 0x80)) != 0) {
                                SubVec((Vec *) (self + 0x38), (Vec *) (st2 + 0x1c), (Vec *) (obj + 0x104));
                            }
                        }
                    }
                }

                *(f32 *) (self + 0x38) = pos0[0];
                *(f32 *) (self + 0x3c) = pos0[1];
                *(f32 *) (self + 0x40) = pos0[2];
            } else {
                AdvanceAnimTimerAndEvaluate(arg0, farg0);
                {
                    f32 out[3];
                    s32 r = RefineActorGroundY(arg0, arg1, out, *(f32 *) (obj + 0x9c));
                    if (r == 0x10) {
                        *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
                    } else {
                        *(u16 *) (obj + 0x114) = 0;
                    }
                    if (r & 4) {
                        CommitSwingHitReaction(arg0, arg1, farg0);
                    } else {
                        u8 *hit = *(u8 **) (obj + 8);
                        if (hit == NULL) {
                            u8 *fresh = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                            if (fresh != NULL) {
                                SeatActorOnGroundNode((Actor *) arg0, (Vec *) fresh);
                            }
                        } else {
                            SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
                        }
                    }
                }
            }
        }
    } else {
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        {
            f32 out[3];
            s32 r = RefineActorGroundY(arg0, arg1, out, *(f32 *) (obj + 0x9c));
            if (r == 0x10) {
                *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            } else {
                *(u16 *) (obj + 0x114) = 0;
            }
            if (r & 4) {
                CommitSwingHitReaction(arg0, arg1, farg0);
            } else {
                u8 *hit = *(u8 **) (obj + 8);
                if (hit == NULL) {
                    u8 *fresh = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                    if (fresh != NULL) {
                        SeatActorOnGroundNode((Actor *) arg0, (Vec *) fresh);
                    }
                } else {
                    SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
                }
            }
        }
    }

    if (!(*(u32 *) (obj + 0) & 2)) {
        void *hitOut;
        s32 kind = FindGroundHeight(arg0, arg1, &hitOut);
        switch (kind) {
        case 0:
            if (*(f32 *) ((u8 *) g_scene->field0x1C + 0x364) == lbl_8029CB74) {
                *(u32 *) (obj + 0) |= 2;
                return;
            }
            break;
        case 3:
            *(void **) (obj + 8) = hitOut;
            /* fallthrough */
        case 4:
            *(u32 *) (obj + 0) |= 2;
            break;
        default:
            break;
        }
    }
}

/* FindFirstGroundHit's own real body (0x800AFFB4-0x800B0380, still
 * undecompiled, out of this pass's scope) immediately overwrites its
 * incoming r4 with g_scene without ever reading it - confirmed
 * via this project's own ground-truth disasm of FindFirstGroundHit itself,
 * not just inferred from a call site. Real canonical signature is
 * 3-arg (game/FindFirstGroundHit.h); this file's 2 call sites are 2-arg-only
 * (no 3rd register confirmed live), so the middle unused param is
 * filled with 0. */

/**
 * @note Address: 0x80018320
 * @note Size: 0x52C
 * @note Match: 88.78% (fuzzy)
 *
 * Swing-corridor cluster's shared "commit a hit reaction, maybe spawn a
 * swing-trail marker or hand off to UpdateSwingRotationMovementState"
 * helper (game/UpdateGroundLedgeProbeMovementState.c/
 * game/UpdateHoleCompletionMovementState.c/
 * game/UpdateSwingCorridorMovementState.c's own real caller). Runs
 * FindFirstGroundHit (out of scope, still undecompiled) against `self`'s own
 * position to classify it against the level's lean-node graph; if bit
 * 0x2 isn't set in the result, does nothing further and returns 0.
 *
 * Otherwise re-derives `self`'s own cached tangent vector
 * (`self->0x5c/0x60/0x64`) via the shared GROUND_PROBE_TANGENT_ROTATE
 * idiom (game/GroundProbeAsm.h). If the self-to-obj heading's own
 * normalized magnitude (NormalizeVec3's leftover return) is large
 * enough, rebuilds the tangent fresh from a fixed `g_unitAxes` row;
 * otherwise reuses (optionally negated, when `obj->0x7a==0x17` and
 * `obj->0` bit 0x10 are both set) `self`'s OWN pre-existing tangent
 * through 2 more chained rotate steps against that same fixed row.
 *
 * Then, if the hit node FindFirstGroundHit found has its own 0x1000 flag set
 * and the companion object's own linked node (`obj->0x118`) doesn't
 * already have flag 0x2 set (and the level isn't in the final-hole
 * "sunk" dispatch state), either bumps the "no-progress" shot counter
 * (`obj->0x7e`) toward a give-up bailout (event 0xe, once it exceeds
 * 4) or fires 2 hazard marker callbacks plus a fade-out trail-marker
 * re-aim (`fn_8004F6A4`/`GetStickWorldDirection`, falling back to a fixed-angle
 * `RotYToMtx44`/`RotatePoint` re-aim when that fails) before
 * re-deriving a swing-duration bound (FindFirstGroundHit's 2nd, differently-
 * shaped call, same case-1/2/3/default bound select as
 * game/UpdateYWindowMovementState.c's own sibling block) and spawning
 * a splash/impact hit-reaction node into `obj->0x110` (CalcProjectileSpeed
 * duration, SimulateProjectileLanding probe, CollectSweepHits spawn, FireActorMovementEvent event
 * 0xB, InitRumbleChannelPattern) - same shared shape as
 * game/UpdateGroundProbeMovementState.c's own sibling block. Returns 2.
 *
 * If that whole condition is false, instead fires event 0x13 and hands
 * off entirely to UpdateSwingRotationMovementState, returning 1.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80018320_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math) -
 * every GROUND_PROBE_TANGENT_ROTATE call site's own math instructions
 * verified byte-identical against retail. Remaining gap (84.42% fuzzy)
 * is register-allocation/instruction-scheduling noise around the 2
 * local `hp`-shaped out-buffers passed to FindFirstGroundHit and the
 * tangent-rebuild preambles - a genetic-mode permuter run (~350
 * candidates, best isolated score 5030) found one candidate that
 * improved the permuter's OWN isolated scorer but did NOT reduce the
 * real in-project instruction-mismatch count when reapplied and
 * rebuilt (kero-permuter-workflow's documented isolated-vs-real-build
 * divergence) - not chased further this pass. The 3 real
 * PlaySfxAtPositionB call sites in this function each pass a
 * genuine 3rd float argument (100.0f, confirmed via ground-truth
 * disasm at each site - all load the same literal sda2 constant).
 */
s32 CommitSwingHitReaction(void *actor, void *obj, f32 farg0) {
    u8 *companion = (u8 *) obj;
    u8 *self = (u8 *) actor;
    s32 flags;
    GroundProbe probe;

    probe.pos = *(Vec *) (self + 0x38);
    flags = FindFirstGroundHit(&probe);

    if (!(flags & 2)) {
        return 0;
    }

    {
        f32 delta[3];
        register void *a = self + 0x38;
        register void *b = companion + 0xec;
        register void *dst = delta;
        ASM {
            psq_l f3, 0x0(a), 1, 0
            psq_l f1, 0x0(b), 1, 0
            psq_l f2, 0x8(a), 1, 0
            psq_l f0, 0x8(b), 1, 0
            ps_sub f3, f3, f1
            ps_sub f2, f2, f0
            psq_st f3, 0x0(dst), 0, 0
            psq_st f2, 0x8(dst), 1, 0
        }

        if (NormalizeVec3(delta) >= lbl_8029CB08) {
            *(Vec *) (self + 0x5c) = *(Vec *) delta;
            *(Vec *) (self + 0x50) = g_unitAxes[1];
            {
                register void *pSelf = self + 0x5c;
                register void *pRow = self + 0x50;
                register void *dst2 = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst2, f30, f29)
                }
            }
            NormalizeVec3(self + 0x44);
        } else {
            if ((*(u8 *) (companion + 0x7a) == 0x17) && (*(s32 *) (companion + 0) & 0x10)) {
                *(f32 *) (self + 0x5c) = -*(f32 *) (self + 0x5c);
                *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x64);
            }
            {
                register void *pSelf = self + 0x5c;
                register void *pRow = &g_unitAxes[1];
                register void *dst2 = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst2, f29, f30)
                }
            }
            NormalizeVec3(self + 0x44);

            *(Vec *) (self + 0x50) = g_unitAxes[1];
            {
                register void *pSelf = &g_unitAxes[1];
                register void *pRow = self + 0x44;
                register void *dst2 = self + 0x5c;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst2, f28, f27)
                }
            }
            NormalizeVec3(self + 0x5c);
        }
    }

    if ((*(u32 *) ((u8 *) probe.platformNode + 0x10) & 0x1000) && !(*(u8 *) (*(u8 **) (companion + 0x118) + 0x26) & 2)) {
        s32 dispatch;

        if (g_levelData->flags & 0x08000000) {
            dispatch = -1;
        } else {
            dispatch = *(s32 *) ((u8 *) g_levelData + 0x29c);
        }

        if (dispatch != 0xa) {
            u8 shotCount = *(u8 *) (companion + 0x7e) + 1;
            *(u8 *) (companion + 0x7e) = shotCount;

            if (shotCount > 4) {
                g_levelData->flags &= ~0x04000000;
                g_levelData->flags |= 0x20;
                PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                FireActorMovementEvent((Actor *) self, 0xe);
            } else {
                s32 band;
                f32 bound;
                MotionSweep *marker;
                f32 dur;

                PlaySfxAtPositionB(0x14d, self + 0x38, 100.0f);
                PlaySfxAtPositionB(0xf4, self + 0x38, 100.0f);
                g_levelData->flags |= 0x04000000;
                fn_8004F6A4(self + 0x38, self, g_levelData, lbl_8029CB78);

                {
                    s32 aim[3];
                    if (GetStickWorldDirection((Vec *) aim) != 0) {
                        *(s32 *) (companion + 0xf8) = aim[0];
                        *(s32 *) (companion + 0xfc) = aim[1];
                        *(s32 *) (companion + 0x100) = aim[2];
                    } else {
                        Mtx44 mtx;
                        RotYToMtx44(mtx, lbl_8029CB7C * (MTRandomFloat() - lbl_8029CAE8));
                        RotatePoint(companion + 0xf8, companion + 0xf8, mtx);
                    }
                }

                {
                    GroundProbe probe2;
                    probe2.pos = *(Vec *) (self + 0x38);
                    band = FindFirstGroundHit(&probe2);

                    switch (band) {
                    case 1:
                        bound = probe2.floorY;
                        break;
                    case 2:
                        bound = probe2.ceilY;
                        break;
                    case 3:
                        bound = probe2.ceilY;
                        if (!((bound - *(f32 *) (self + 0x3c)) < lbl_8029CAF4)) {
                            bound = probe2.floorY;
                        }
                        break;
                    default:
                        bound = *(f32 *) (self + 0x3c);
                        break;
                    }
                }

                if (*(f32 *) (self + 0x3c) < bound) {
                    *(f32 *) (self + 0x3c) = bound;
                }

                dur = CalcProjectileSpeed(lbl_8029CAD0 + MTRandomFloat(), lbl_8029CB38, *(f32 *) (companion + 0x18));
                marker = *(MotionSweep **) (companion + 0x110);
                marker->angle = lbl_8029CB38;
                marker->speed = dur;
                marker->anchor = *(Vec *) (companion + 0xf8);
                marker->origin = *(Vec *) (self + 0x38);
                marker->sideAccel = lbl_8029CAD4;

                if (SimulateProjectileLanding(marker, &marker->landing, 0) != 0) {
                    CollectSweepHits(marker);
                    marker->unk7E = 0;

                    FireActorMovementEvent((Actor *) self, 0xb);
                    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                        StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                    }
                    {
                        u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xe) * 0xa0;
                        s8 rumbleIdx = *(s8 *) (slot + 0x91);
                        if (rumbleIdx >= 0) {
                            InitRumbleChannelPattern(g_padRumbleChannels, rumbleIdx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                        }
                    }
                }
            }

            return 2;
        }
    }

    FireActorMovementEvent((Actor *) self, 0x13);
    UpdateSwingRotationMovementState(self, companion, farg0);
    return 1;
}

/**
 * @note Address: 0x8001884C
 * @note Size: 0x6A4
 * @note Match: 94.44% (fuzzy)
 *
 * The movement state that walks the corridor towards its last node while
 * looking for a surface to land on. Each frame it steps the track cursor
 * (the shared helper), moves the actor onto the node and sweeps the probe box
 * (FindNodeHitBySweep); a hit on a steppable node ends the state with event 0x17.
 * Without a hit it looks ahead along the next eight track nodes for a node
 * whose box contains the point (TestPointVsActor). Finding one, it
 * checks the vertical probe on the node the cursor will reach next: when
 * that lands, the node becomes the contact and the actor's basis is turned
 * onto the world up axis (event 0xE); otherwise any node that is neither
 * kind 0xC nor kind 4 ends the state with event 0x17. With no node found at
 * all, a cursor that has run off the end falls back to AbandonGroundMovement.
 */
void UpdateCorridorLandingSearchMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u32 flags = *(u32 *) (obj + 0);
    s32 atEnd;
    u8 *node;
    Vec pos;
    void *hitNode;

    if (flags & 0x800) {
        *(u32 *) (obj + 0) = flags & ~0x4800;
    }

    node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);
    pos = *(Vec *) node;
    *(Vec *) (self + 0x38) = pos;

    EnsureProbeOffset((Actor *) arg0, obj);

    {
        Vec sp3C;
        Vec sp30;
        Actor *swept;

        AddVec(&sp30, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
        AddVec(&sp3C, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

        if (FindNodeHitBySweep((Actor *) arg0, &swept, &sp3C, &sp30, *(f32 *) (obj + 0x80)) != 0) {
            switch (*(u8 *) ((u8 *) swept + 0x16)) {
            case 12: {
                s32 r = DispatchActorHit((Actor *) swept, self, &pos);
                u8 sub = *(u8 *) ((u8 *) swept + 0x17);

                if ((sub == 2 || sub == 0x13) && r == 2) {
                    hitNode = NULL;
                } else {
                    hitNode = swept;
                }
                break;
            }
            case 4:
                fn_8003E3D4(swept, self, &pos);
                hitNode = swept;
                break;
            default:
                hitNode = swept;
                break;
            }
        } else {
            hitNode = NULL;
        }
    }

    if (hitNode != NULL) {
        u8 state = *(u8 *) (obj + 0x7A);
        s32 skip = 0;

        if (state == 8 || state == 7) {
            skip = 1;
        }

        if (!skip && ((*(u32 *) ((u8 *) hitNode + 0x10) & 0x200004) == 4)) {
            *(void **) (obj + 4) = hitNode;
            FireActorMovementEvent(arg0, 0x17);
        }
        return;
    }

    {
        u8 *track = *(u8 **) (obj + 0x110);
        s32 idx = *(u16 *) (track + 0x7E);
        s32 last = idx + 8;
        u8 *found;

        if (last >= (s32) *(u16 *) (track + 0x80)) {
            last = *(u16 *) (track + 0x80) - 1;
        }

        found = NULL;
        for (; idx <= last && found == NULL; idx++) {
            void *candidate = GetIndexedElement(*(void **) (track + 0x78), idx);
            u8 *list;
            Vec point;

            EnsureProbeOffset((Actor *) arg0, obj);
            AddVec(&point, (Vec *) (obj + 0x104), (Vec *) candidate);
            for (list = *(u8 **) (track + 0x90); list != NULL; list = *(u8 **) (list + 0x1C)) {
                if ((*(u32 *) (list + 0x10) & 4) && TestPointVsActor(arg0, list, &point, *(f32 *) (obj + 0x80)) != 0) {
                    found = list;
                    break;
                }
            }
        }

        if (found != NULL) {
            if (*(u32 *) (found + 0x10) & 0x100) {
                u32 next = *(u16 *) (track + 0x7E) + 8;
                void *candidate;
                Vec point;
                Vec out;

                if ((s32) next >= (s32) *(u16 *) (track + 0x80)) {
                    next = *(u16 *) (track + 0x80) - 1;
                }
                candidate = GetIndexedElement(*(void **) (track + 0x78), next);
                EnsureProbeOffset((Actor *) arg0, obj);
                AddVec(&point, (Vec *) (obj + 0x104), (Vec *) candidate);

                if (TestVerticalProbeVsActor(found, arg0, &point.x, &out.x, lbl_8029CAE4) != 0) {
                    f32 dot;

                    *(void **) (obj + 4) = found;
                    *(void **) (obj + 8) = NULL;
                    dot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                    if (dot > lbl_8029CB1C) {
                        *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                        *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                        *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                    } else if (dot < lbl_8029CB20) {
                        *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                    }
                    *(Vec *) (self + 0x50) = g_unitAxes[1];
                    CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                    CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                    NormalizeVec3(self + 0x5C);
                    FireActorMovementEvent(arg0, 0xE);
                }
            }

            {
                u8 kind = *(u8 *) (found + 0x16);

                if (kind != 0xC && kind != 4) {
                    *(void **) (obj + 4) = found;
                    FireActorMovementEvent(arg0, 0x17);
                }
            }
            return;
        }
    }

    if (atEnd) {
        AbandonGroundMovement(arg0, arg1);
    }
}

/* Points the movement texture's cache entry at the frame the record's
 * current texture offset (obj->0xE0) puts the owner's base frame on. */
static inline void ApplyMovementTextureFrame(u8 *obj, u8 *owner) {
    u8 *tex = (u8 *) GetTextureCacheSlot(g_renderState.texBindingCache, *(u16 *) (*(u8 **) (*(u8 **) (*(u8 **) (obj + 0xD0) + 4) + 8) + 0x2E));

    if (tex != NULL && *(u8 *) (tex + 0x1E) != 0) {
        *(u16 *) (*(u8 **) (tex + 0x20) + 8) = (u16) (*(u8 *) (owner + 0x27) + *(u16 *) (obj + 0xE0));
    }
}

/**
 * @note Address: 0x80018EF0
 * @note Size: 0x2E4
 * @note Match: 94.48% (fuzzy)
 *
 * The ball's state while it rolls along a surface that carries a texture
 * animation. On entry (flag 0x800) it settles onto the node it touches,
 * picks the course-mode sound state kept in the active player slot
 * (slot + 0x84, mirrored to slot + 0x7B once the sound plays) and points the
 * surface texture at the matching frame. Each frame it follows the ground
 * (RefineActorGroundY); when that finds nothing it launches the trail marker from the
 * actor's own record (event 0xD), and after the state timer (obj->0x10)
 * passes lbl_8029CAE4 it hands off to event 4.
 */
void UpdateTexturedSurfaceRollMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u32 flags = *(u32 *) (obj + 0);

    if (flags & 0x800) {
        u8 *slot;
        s32 courseMode;

        *(u32 *) (obj + 0) = flags & ~0x800;

        {
            void *hit = *(void **) (obj + 8);

            if (hit != NULL && *(u8 *) ((u8 *) hit + 0x16) == 0xC) {
                DispatchActorHit(hit, self, self + 0x38);
            }
        }

        slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0 + 0x14;
        if (g_levelData->flags & 0x08000000) {
            courseMode = -1;
        } else {
            courseMode = g_levelData->pendingEvent;
        }
        if (courseMode == 0xC) {
            *(u8 *) (slot + 0x70) = 7;
        }

        if (*(u16 *) (obj + 0x78) == 0xC) {
            u8 *owner;

            *(u8 *) (slot + 0x67) = 3;
            *(u8 *) (slot + 0x70) = 3;
            owner = *(u8 **) (obj + 0x118);
            if (owner != NULL) {
                ApplyMovementTextureFrame(obj, owner);
            }
        } else if (*(u8 *) (slot + 0x70) != *(u8 *) (slot + 0x67)) {
            u8 *owner;

            *(u8 *) (slot + 0x67) = *(u8 *) (slot + 0x70);
            PlaySfxAtPositionB(0x131 + ((u32) *(u8 *) (slot + 0x70) > 3U), self + 0x38, lbl_8029CB0C);
            owner = *(u8 **) (obj + 0x118);
            if (owner != NULL) {
                ApplyMovementTextureFrame(obj, owner);
            }
        }
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if (RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9C)) == 0) {
        u8 *record = *(u8 **) (self + 0x74);
        MotionSweep *marker = *(MotionSweep **) (record + 0x110);

        marker->angle = lbl_8029CAD4;
        marker->sideAccel = lbl_8029CAD4;
        NormalizeVec3Into(&marker->anchor, self + 0x5C);
        marker->origin = *(Vec *) (self + 0x38);
        marker->speed = lbl_8029CAD4;
        *(Vec *) (record + 0xF8) = marker->anchor;
        *(u8 *) (record + 0x44) = 0;
        *(u8 *) (record + 0x45) = (u8) (*(u8 *) (*(u8 **) (record + 0x118) + 0x25) + ((MTRandomSmall() & 1) - 1));
        *(Vec *) (record + 0xEC) = *(Vec *) (self + 0x38);

        if (SimulateProjectileLanding(marker, &marker->landing, 1) != 0) {
            CollectSweepHits(marker);
            marker->unk7E = 0;
            FireActorMovementEvent(arg0, 0xD);
        }
    }

    *(f32 *) (obj + 0x10) = *(f32 *) (obj + 0x10) + farg0;
    if (*(f32 *) (obj + 0x10) >= lbl_8029CAE4) {
        FireActorMovementEvent(arg0, 4);
    }
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x800191D4
 * @note Size: 0x15E4
 * @note Match: 92.44% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState/UpdateGroundProbeMovementState (same
 * actor movement/collision cluster) - shares their exact collision-
 * dispatch tail verbatim. On entry, if `obj->0x0` bit 0x800 is set,
 * clears bits 0x828 and resets `obj->0x45/0x46`. Dispatches on
 * `obj->0xBC`:
 *
 * - case 15: runs a swing-duration sub-state-machine (`obj->0x46/0x47`,
 *   same shape as UpdateSwingRotationMovementState.c's own), and once `obj->0xB8` clears the
 *   segment's own duration threshold, either finishes (spawns a
 *   hit-reaction node via CalcProjectileSpeed/SimulateProjectileLanding/CollectSweepHits,
 *   SwitchAnimChannel/SeekAnimChannel state transition, advances the corridor
 *   cursor) or blends toward the segment midpoint. Falls through into
 *   the shared collision-dispatch tail.
 * - case 5: advances the corridor cursor, re-derives a fallback ground
 *   height (FindNearestNodeAndStoreResult/FindFirstGroundHit), and if `obj->0x8`'s cached hit
 *   node is still valid, adopts its normal (else re-queries
 *   FindNearestNodeAndCacheResult) and dispatches on `obj->0x114`'s high byte to fire a
 *   terminal FireActorMovementEvent event or AbandonGroundMovement; otherwise runs the
 *   shared collision-dispatch tail with a vertical-probe check
 *   (TestVerticalProbeVsActor) against the cached hit node.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80014928_text.s).
 *
 * REAL BUG found and fixed 2026-09-10 (re-verified via fresh rawdiff -
 * the "first pass" comment above had never actually been checked
 * against retail bytes): the top-level dispatch read `obj->0xBC` via
 * `*(u8 *)`, but ground truth's very first instruction after the
 * switch value is loaded is `lwz r0, 0xbc(r30)` (a full word load), not
 * `lbz` - confirmed identical to the field's real type in
 * game/UpdateHitReactionMovementState.c's own `switch (*(s32 *) (obj + 0xBC))` on the same
 * actor struct. Fixed to `s32`; the switch's own compare/branch
 * sequence is now byte-identical to retail. 53.64% -> 53.68% fuzzy
 * (small - see below for the actual dominant residual).
 *
 * Remaining gap is NOT further byte-width/offset bugs - a full fresh
 * rawdiff pass found none - but a large genuine register-allocation
 * difference: retail's prologue saves r22-r31 (10 GPRs, via a single
 * `stmw r26,...` plus individual `stw`s for r22-r25) and f22-f31 (10
 * FPRs), while this compile only needs r28-r31 (4 GPRs) and f29-f31 (3
 * FPRs) - meaning retail's real source keeps roughly 6 more values
 * (very likely including `seg`, the `lbl_80168EE0`-indexed per-segment
 * record pointer, which retail computes once into a callee-saved
 * register and reuses via small-immediate loads like `lhz r0,
 * 0x12(r29)`, where this compile currently re-derives the same
 * `lis/addi/mulli/add` address sequence at each of its 2 separate use
 * sites instead) live across the function's several `bl` calls. This is
 * the same bug CLASS already fixed as `widgetBase` in
 * game/DrawChampionOverlay.c, but confirming and re-threading every one of the
 * ~6 missing persistent locals through this function's several switch
 * cases is a substantially larger undertaking than a single-field fix -
 * not chased further this pass; the positional diff desyncs heavily
 * past the early prologue given the frame-size gap, so any further pass
 * needs address-by-address ground-truth cross-referencing, not a
 * straight side-by-side diff.
 *
 * REAL BUG found and fixed (scattered-extern disagreement audit): the
 * hit-reaction SimulateProjectileLanding call had a spurious 4th argument
 * (`*(f32 *) (self + 0x38)`) that doesn't exist in retail - disasm at
 * this exact call site shows only r3/r4/r5 set immediately before the
 * `bl` (marker, marker+0x54, 0); the register a 4th arg would occupy
 * (r6) was already consumed by the preceding `marker->0x18 = self->0x38`
 * store and never reloaded. Matches SimulateProjectileLanding's real 3-arg header
 * (include/game/SimulateProjectileLanding.h) and its other, already-correct 3-arg call
 * sites project-wide. 53.89% -> 54.29% fuzzy.
 */
void UpdateSwingCorridorMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x828;
        *(u8 *) (obj + 0x45) = 0;
        *(u8 *) (obj + 0x46) = 0;
    }

    switch (*(s32 *) (obj + 0xbc)) {
    case 15: {
        AdvanceAnimTimerAndEvaluate(arg0, farg0);

        if (*(u8 *) (obj + 0x46) == 0 && (u32) *(u32 *) (obj + 0xb8) >= lbl_80168EE0[*(u16 *) (obj + 0x78)].unk10) {
            *(u8 *) (obj + 0x46) = 1;
            *(u8 *) (obj + 0x47) = 3;
        }

        if (*(u8 *) (obj + 0x47) != 0) {
            u8 *p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
            Vec mid;
            f32 bound;
            s32 band;
            GroundProbe probe;

            *(u8 *) (obj + 0x47) -= 1;

            MidpointVec(&mid, (Vec *) p2, (Vec *) (p2 + 0x10));
            mid.z = (mid.z + *(f32 *) (p2 + 0x18)) * lbl_8029CAE8;

            {
                Mtx44 mtx;
                BuildNodeLocalToWorldMtx(mtx, arg0);
                TransformPoint(&mid, &mid, mtx);
            }

            probe.pos = mid;
            band = FindFirstGroundHit(&probe);
            switch (band) {
            case 1:
                bound = probe.floorY;
                break;
            case 2:
                bound = probe.ceilY;
                break;
            case 3:
                bound = probe.ceilY;
                if (!((bound - mid.y) < lbl_8029CAF4)) {
                    bound = probe.floorY;
                }
                break;
            default:
                bound = mid.y;
                break;
            }
            mid.y = bound;
            SpawnSpark(&mid.x);
        }

        if ((u32) *(u32 *) (obj + 0xb8) >= lbl_80168EE0[*(u16 *) (obj + 0x78)].unk12) {
            f32 dur;

            if (*(u32 *) (obj + 0) & 0x1000) {
                *(u32 *) (obj + 0) &= ~0x1000;
            }
            *(u32 *) (obj + 0) |= 0x40000000;

            {
                u8 courseState = *(u8 *) ((u8 *) g_levelData + 0x85F0);
                dur = (courseState == 0x11 || courseState == 0x12) ? lbl_8029CB38 : lbl_8029CB84;
            }

            {
                MotionSweep *marker = *(MotionSweep **) (obj + 0x110);

                marker->angle = dur;
                marker->speed = CalcProjectileSpeed(kProbeForwardScale * lbl_80168EE0[*(u16 *) (obj + 0x78)].unk04, dur, *(f32 *) (obj + 0x18));
                marker->anchor = *(Vec *) (obj + 0xf8);
                marker->origin = *(Vec *) (self + 0x38);
                marker->sideAccel = lbl_8029CAD4;

                if (!TryCollectMotionSweep(marker)) {
                    SwitchAnimChannel(arg0, 4);
                } else {
                    SeekAnimChannel(arg0, 5, 0x64);

                    {
                        u8 *node;
                        s32 atEnd;

                        node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

                        *(Vec *) (self + 0x38) = *(Vec *) node;

                        {
                            Vec vecA;
                            Vec vecB;
                            Vec delta2;

                            GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &vecB, 0);
                            ComputeNormalizedDelta(&vecA, &vecB, &delta2);

                            TrackSegmentDirection(obj, &delta2);
                            if (!(NormalizeVec3(&delta2) < lbl_8029CB08)) {
                                Vec axis;
                                f32 angle;

                                CrossVec(&vecA, &delta2, &axis);
                                NormalizeVec3(&axis);
                                angle = GetReflectionAngle(DotVec(&vecA, &delta2));
                                {
                                    Mtx44 rotMtx;
                                    AxisAngleToMtx44(rotMtx, &axis, angle);
                                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                                }
                            }
                        }

                        PlaySfxAtPositionB(0x14C, self + 0x38, 100.0f);
                    }
                }
            }
        } else {
            Vec delta;
            f32 stepB = *(f32 *) (obj + 0xA8);

            ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x50), stepB, (Vec *) (self + 0x38));
            if (fabsf(*(f32 *) (obj + 0xA4)) > lbl_8029CB08) {
                f32 stepA = *(f32 *) (obj + 0xA4);

                ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), stepA, (Vec *) (self + 0x38));
            }
            SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
            if (NormalizeVec3(&delta) > lbl_8029CB08) {
                if (DotVec(&delta, (Vec *) (self + 0x5c)) < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                    *(f32 *) (obj + 0xF8) = -delta.x;
                    *(f32 *) (obj + 0xFC) = -delta.y;
                    *(f32 *) (obj + 0x100) = -delta.z;
                } else {
                    *(Vec *) (obj + 0xF8) = delta;
                }
            }
        }

        if (!(*(u32 *) (obj + 0) & 8)) {
            f32 candidate;

            if (GroundHeightAbove((Vec *) (self + 0x38), &candidate) && *(f32 *) (self + 0x3c) > candidate) {
                *(u32 *) (obj + 0) |= 8;
            }
        }

        ActorProbeTail((Actor *) arg0, obj);
        return;
    }

    case 5: {
        u8 *node;
        s32 atEnd;

        node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

        *(Vec *) (self + 0x38) = *(Vec *) node;

        if (!(*(u32 *) (obj + 0) & 8)) {
            f32 candidate;

            if (GroundHeightAbove((Vec *) (self + 0x38), &candidate) && *(f32 *) (self + 0x3c) > candidate) {
                *(u32 *) (obj + 0) |= 8;
            }
            goto ground_check;
        }

        {
            f32 candidate;

            if (GroundHeightAbove((Vec *) (self + 0x38), &candidate) && *(f32 *) (self + 0x3c) < candidate) {
                CommitSwingHitReaction(arg0, arg1, farg0);
                return;
            }
        }

    ground_check:
        if (atEnd) {
            u8 *hit = *(u8 **) (obj + 8);
            s32 seatKind;

            if (hit == NULL) {
                hit = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                if (hit != NULL) {
                    SeatActorOnGroundNode((Actor *) arg0, (Vec *) hit);
                    seatKind = 1;
                } else {
                    seatKind = 0;
                }
            } else {
                SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
                seatKind = 2;
            }

            if (seatKind == 1) {
                *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            }

            {
                u16 hi = *(u16 *) (obj + 0x114) & 0xff00;
                if (hi == 0x500) {
                    Vec *groundNormal = (Vec *) ((u8 *) g_scene->field0x1C + 0x360);

                    /* slide the stored velocity along the ground plane */
                    ProjectToPlaneVec((Vec *) (obj + 0x2c), (Vec *) (obj + 0xac), groundNormal);
                    *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    FireActorMovementEvent(arg0, 0x1B);
                    return;
                } else if (hi == 0x300 || hi == 0x700 || hi == 0x400 || (s8) (u8) *(u16 *) (obj + 0x114) < 0) {
                    s32 index;

                    /* keep half the stored velocity's component along the facing */
                    ScaleVec((Vec *) (obj + 0x2c), (Vec *) (self + 0x5c), DotVec((Vec *) (self + 0x5c), (Vec *) (obj + 0xac)) * lbl_8029CAE8);
                    *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    if (hi == 0x300) {
                        index = 0x1A;
                    } else if (hi == 0x700) {
                        index = 0x1D;
                    } else if (hi == 0x400) {
                        index = 0x1C;
                    } else {
                        index = 0x19;
                    }
                    FireActorMovementEvent(arg0, index);
                    return;
                } else {
                    AbandonGroundMovement(arg0, arg1);
                    return;
                }
            }
        }
        break;
    }

    default:
        break;
    }

tail:
    EnsureProbeOffset((Actor *) arg0, obj);

    {
        u8 *hitNode = NULL;
        f32 vecB[3];
        u8 st[0x30];

        AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
        AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
        vecB[0] = *(f32 *) (st + 0x1c);
        vecB[1] = *(f32 *) (st + 0x20);
        vecB[2] = *(f32 *) (st + 0x24);

        if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
            u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

            switch (kind) {
            case 12: {
                s32 r = DispatchActorHit(*(void **) (st + 0x8), self, st + 0x10);
                u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                if (!((sub == 2 || sub == 0x13) && r == 2)) {
                    hitNode = *(u8 **) (st + 0x8);
                }
                break;
            }
            case 4:
                fn_8003E3D4(*(void **) (st + 0x8), self, st + 0x10);
                hitNode = *(u8 **) (st + 0x8);
                break;
            default:
                hitNode = *(u8 **) (st + 0x8);
                break;
            }
        }

        if (hitNode != NULL) {
            u8 state = *(u8 *) (obj + 0x7a);
            s32 skip = 0;

            if (state == 8 || state == 7) {
                skip = 1;
            }

            if (!skip) {
                u32 flags = *(u32 *) (hitNode + 0x10);

                if (flags & 0x100) {
                    f32 rangeMin[3];
                    f32 rangeOut[0x30 / 4];

                    if (TestVerticalProbeVsActor(hitNode, arg0, rangeMin, rangeOut, lbl_8029CAE4) != 0) {
                        f32 span = *(f32 *) (hitNode + 0x30) + *(f32 *) (hitNode + 0x3c);

                        if (rangeMin[1] == span - lbl_8029CAF0 && rangeMin[1] < lbl_8029CAF0 + span) {
                            *(void **) (obj + 8) = hitNode;
                            {
                                u8 *hit = *(u8 **) (obj + 8);

                                if (hit == NULL) {
                                    hit = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                                    if (hit != NULL) {
                                        SeatActorOnGroundNode((Actor *) arg0, (Vec *) hit);
                                    }
                                } else {
                                    SeatActorOnCachedGround((Actor *) arg0, (Actor *) hit);
                                }
                            }
                            AbandonGroundMovement(arg0, arg1);
                            return;
                        }
                    }
                } else if ((flags & 0x200104) == 4) {
                    *(void **) (obj + 4) = hitNode;
                    FireActorMovementEvent(arg0, 0x17);
                    return;
                }
            }
        } else {
            Vec vecA;
            Vec vecB2;
            Vec delta2;

            GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &vecB2, 0);
            ComputeNormalizedDelta(&vecA, &vecB2, &delta2);

            SubVec(&delta2, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
            if (!(NormalizeVec3(&delta2) < lbl_8029CB08)) {
                Vec axis;
                f32 angle;

                CrossVec(&vecA, &delta2, &axis);
                NormalizeVec3(&axis);
                angle = GetReflectionAngle(DotVec(&vecA, &delta2));
                {
                    Mtx44 rotMtx;
                    AxisAngleToMtx44(rotMtx, &axis, angle);
                    TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                }
            }

            {
                f32 out[3];
                RefineActorGroundY(arg0, arg1, out, lbl_8029CAD4);
                if (*(f32 *) (self + 0x3c) < out[1]) {
                    *(f32 *) (self + 0x3c) = out[1];
                }
            }
        }
    }
}

/**
 * @note Address: 0x8001A7B8
 * @note Size: 0x758
 * @note Match: 88.82% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState (same "actor movement/collision"
 * cluster filling this whole 0x800114F4-0x80021000 span) - shares their
 * exact collision-dispatch tail verbatim.
 *
 * Unlike the corridor-follower siblings, this variant doesn't walk a
 * waypoint array: on entry, if `obj->0x0` bit 0x80000000 is set,
 * forwards to UpdateSwingCorridorMovementState (bit 0x1000 also set) or fires a
 * PlaySfxAtPositionB event (index 0x152/0x153 based on
 * `obj->0x78==4`) and falls through. If bit 0x800 is set, clears it and
 * tries FindGroundReachFraction then FindSteppableNodeAhead (both passed a per-segment
 * threshold from the shared `lbl_80168EE0` table, indexed by
 * `obj->0x78`), forwarding to UpdateSwingCorridorMovementState on success; otherwise resets
 * `obj->0x46` (a sub-phase byte) and `obj->0xC4` (from one of 2 level-
 * state-gated constants). Then ticks the anim clock and calls
 * StepRootMotionOnGround (its return latched for later), normalizes the
 * self-to-obj delta and mirrors it into `obj->0xf8.../0x100...`
 * (negated if it and `obj->0xa4` both point the "wrong way" against
 * `self->0x5c...`, a fixed heading vector). Runs `obj->0x46`'s own
 * 2-stage swing-duration state machine (gated by
 * `lbl_80168EE0[obj->0x78].0xC/0xE`), and while `obj->0x47`'s swing
 * counter is running, applies a scaled position nudge (segment
 * midpoint blended via FindFirstGroundHit's band classification) then
 * SpawnSpark. If StepRootMotionOnGround returned 0, computes a fixed-axis
 * (`g_unitAxes` row) cross-product/rotation step identical in shape
 * to UpdateCorridorFollowVariantMovementState's own GetAttachPointPositions-derived one, applied to `self->0x44`
 * when the dot product clears `lbl_8029CB18`.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s).
 */
void UpdateSwingRotationMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    s32 noRotate;

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        if (*(s32 *) (obj + 0) & 0x1000) {
            FireActorMovementEvent(arg0, 0x14);
            UpdateSwingCorridorMovementState(arg0, arg1, farg0);
            return;
        }
        FireActorMovementEvent(arg0, 0x13);
        PlaySfxAtPositionB((*(u16 *) (obj + 0x78) == 4) + 0x152, self + 0x38, 100.0f);
    }

    if (*(s32 *) (obj + 0) & 0x800) {
        f32 *radius = &lbl_80168EE0[*(u16 *) (obj + 0x78)].unk04;

        *(s32 *) (obj + 0) &= ~0x800;

        if (FindGroundReachFraction(arg0, arg1, (f32 *) (obj + 0x10), *radius) != 0) {
            *(s32 *) (obj + 0) |= 0x1000;
            if (*(f32 *) (obj + 0x10) < lbl_8029CAE8) {
                FireActorMovementEvent(arg0, 0x14);
                UpdateSwingCorridorMovementState(arg0, arg1, farg0);
                return;
            }
        } else if (FindSteppableNodeAhead(arg0, *radius) != 0) {
            *(s32 *) (obj + 0) |= 0x1000;
            FireActorMovementEvent(arg0, 0x14);
            UpdateSwingCorridorMovementState(arg0, arg1, farg0);
            return;
        }

        *(u8 *) (obj + 0x46) = 0;
        if (*(u8 *) ((u8 *) g_levelData + 0x85F0) == 0x13) {
            *(f32 *) (obj + 0xC4) = lbl_8029CADC;
        } else {
            *(f32 *) (obj + 0xC4) = kProbeForwardScale;
        }
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);
    noRotate = StepRootMotionOnGround(arg0, arg1, farg0) == 0;

    {
        Vec delta;

        SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
        if (NormalizeVec3(&delta) > lbl_8029CB08) {
            f32 dot = DotVec(&delta, (Vec *) (self + 0x5c));
            if (dot < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                *(f32 *) (obj + 0xF8) = -delta.x;
                *(f32 *) (obj + 0xFC) = -delta.y;
                *(f32 *) (obj + 0x100) = -delta.z;
            } else {
                *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
            }
        }
    }

    {
        u8 stage = *(u8 *) (obj + 0x46);
        MovementKindParams *seg = &lbl_80168EE0[*(u16 *) (obj + 0x78)];

        if (stage == 0) {
            if ((u32) *(u32 *) (obj + 0xB8) >= seg->unk0C) {
                *(u8 *) (obj + 0x46) = stage + 1;
                *(u8 *) (obj + 0x47) = (u8) ((MTRandomSmall() & 7) + 4);
            }
        } else if (stage == 1) {
            if ((u32) *(u32 *) (obj + 0xB8) >= seg->unk0E) {
                *(u8 *) (obj + 0x46) = stage + 1;
                *(u8 *) (obj + 0x47) = (u8) ((MTRandomSmall() & 7) + *(u8 *) (obj + 0x47) + 4);
            }
        }
    }

    if (*(u8 *) (obj + 0x47) != 0) {
        u8 *p2;
        Vec mid;
        f32 bound;
        s32 band;
        GroundProbe probe;

        *(u8 *) (obj + 0x47) -= 1;

        p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
        MidpointVec(&mid, (Vec *) p2, (Vec *) (p2 + 0x10));
        mid.z = (mid.z + *(f32 *) (p2 + 0x18)) * kHalf;

        {
            Mtx44 mtx;
            BuildNodeLocalToWorldMtx(mtx, arg0);
            TransformPoint(&mid, &mid, mtx);
        }

        probe.pos = mid;
            band = FindFirstGroundHit(&probe);
        switch (band) {
        case 1:
            bound = probe.floorY;
            break;
        case 2:
            bound = probe.ceilY;
            break;
        case 3:
            bound = probe.ceilY;
            if (!((bound - mid.y) < lbl_8029CAF4)) {
                bound = probe.floorY;
            }
            break;
        default:
            bound = mid.y;
            break;
        }
        mid.y = bound;
        SpawnSpark(&mid.x);
    }

    if (noRotate) {
        f32 dot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x50));
        if (dot < lbl_8029CB18) {
            Vec axis;

            CrossVec(&g_unitAxes[1], (Vec *) (self + 0x50), &axis);
            NormalizeVec3(&axis);
            if (axis.y > lbl_8029CB08) {
                Mtx44 rotMtx;
                f32 angle = -GetReflectionAngle(dot) * lbl_8029CAF0;
                AxisAngleToMtx44(rotMtx, &axis, angle);
                TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
            }
        }
    }

    EnsureProbeOffset((Actor *) arg0, obj);

    {
        u8 *hitNode = NULL;
        f32 vecB[3];
        u8 st[0x30];

        AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
        AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
        vecB[0] = *(f32 *) (st + 0x1c);
        vecB[1] = *(f32 *) (st + 0x20);
        vecB[2] = *(f32 *) (st + 0x24);

        if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
            u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

            switch (kind) {
            case 12: {
                s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
                u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                if (!((sub == 2 || sub == 0x13) && r == 2)) {
                    hitNode = *(u8 **) (st + 0x8);
                }
                break;
            }
            case 4:
                fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                hitNode = *(u8 **) (st + 0x8);
                break;
            default:
                hitNode = *(u8 **) (st + 0x8);
                break;
            }
        }

        if (hitNode != NULL) {
            u8 state = *(u8 *) (obj + 0x7a);
            s32 skip = 0;

            if (state == 8 || state == 7) {
                skip = 1;
            }

            if (!skip && ((*(u32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                *(void **) (obj + 4) = hitNode;

                EnsureProbeOffset((Actor *) arg0, obj);

                AddVec((Vec *) (st + 0x28), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                {
                    Vec vecC;
                    AddVec(&vecC, (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                    if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, &vecC, (Vec *) (st + 0x28), *(f32 *) (obj + 0x80)) != 0) {
                        SubVec((Vec *) (self + 0x38), (Vec *) (st + 0x28), (Vec *) (obj + 0x104));
                    }
                }

                FireActorMovementEvent(arg0, 0x17);
            }
        }
    }
}

/**
 * @note Address: 0x8001AF10
 * @note Size: 0x808
 * @note Match: 93.65% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState (same actor movement/
 * collision cluster) - shares UpdateSwingRotationMovementState's own delta-normalize/dot/
 * cross-product/tail-dispatch block verbatim (the `else` branch below),
 * and UpdateCorridorFollowMovementState's own trail-marker-spawn block verbatim (the `if`
 * branch), but gates between them on the ACTOR'S OWN cached Y position
 * vs a window (`self->0x3c` vs `self->0x3c+self->0x24`) rather than a
 * corridor-array cursor - this variant has no corridor array at all.
 *
 * On entry, if `arg1->0x0` bit 0x100000 is set, clears it and derives a
 * fixed local frame from `self->0x5c` (NormalizeVec3Into + a Gekko paired-
 * single cross-product against `g_unitAxes`'s row) into `self->0x44/
 * 0x48` and `self->0x50/0x54/0x58`. Ticks the anim clock, integrates
 * `self`'s own position by its cached velocity (`self->0xac...`
 * scaled by `dt`), then classifies the new Y against the movement band
 * (FindFirstGroundHit, out of scope) to pick a boundary. If that boundary
 * exceeds `self->0x3c+self->0x24`, spawns a fade-out trail-marker
 * record (same shape as game/UpdateCorridorFollowMovementState.c's own); otherwise
 * normalizes the self-to-obj delta, mirrors it (negated if pointing
 * the "wrong way") into `arg1->0xf8...`, and runs the same fixed-axis
 * cross-product/rotation step as UpdateSwingRotationMovementState before falling into the
 * shared collision-dispatch tail (FindNodeHitBySweep/PushSweepEndOutOfNode).
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8001AF10_text.s).
 *
 * Match improved 69.42% -> 70.98% (byte length 1936 -> 1908, closer to
 * retail's real 2056) purely from being fused into the same TU as its 3
 * real MovementState siblings above - no source line changed here, only
 * the file's own register-pressure/scheduling context, the same class of
 * effect this project's file-fusion backlog exists to recover (see
 * kero-file-fusion skill's own "Why bother" section).
 */
void UpdateYWindowMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(s32 *) (obj + 0) & 0x800) {
        *(s32 *) (obj + 0) &= ~0x800;
        NormalizeVec3Into(self + 0x5c, (f32 *) (obj + 0xf8));

        CrossVec(&g_unitAxes[1], (Vec *) (self + 0x5c), (Vec *) (self + 0x44));
        *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
        *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
        *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0xac), farg0, (Vec *) (self + 0x38));

    {
        s32 band;
        f32 bound;
        GroundProbe probe;

        probe.pos = *(Vec *) (self + 0x38);
        band = FindFirstGroundHit(&probe);
        switch (band) {
        case 1:
            bound = probe.floorY;
            break;
        case 2:
            bound = probe.ceilY;
            break;
        case 3:
            bound = probe.ceilY;
            if (!((bound - *(f32 *) (self + 0x3c)) < lbl_8029CAF4)) {
                bound = probe.floorY;
            }
            break;
        default:
            bound = *(f32 *) (self + 0x3c);
            break;
        }

        if (bound > *(f32 *) (self + 0x3c) + *(f32 *) (self + 0x24)) {
            /* Both sub-paths below fall through into the SAME "build and
             * spawn the trail marker" tail (real disasm: the counter>4
             * path's FireActorMovementEvent(0xE) is immediately followed by an
             * unconditional branch INTO the MTRandomFloat/marker-build
             * code, not a separate exit) - only the extra 0x14D/0xF4
             * events and the GetStickWorldDirection-vs-RotYToMtx44 reflect step are
             * skipped when the counter overflows. */
            u8 counter = *(u8 *) (obj + 0x7e) + 1;
            Mtx44 rotMtx;
            GroundProbe landingProbe;
            f32 bound;
            f32 angle;
            MotionSweep *marker;

            *(u8 *) (obj + 0x7e) = counter;

            if (counter > 4U) {
                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x20;
                PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                FireActorMovementEvent(arg0, 0xE);
            } else {
                s32 vecOut[3];

                PlaySfxAtPositionB(0x14D, self + 0x38, 100.0f);
                PlaySfxAtPositionB(0xF4, self + 0x38, 100.0f);
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                if (GetStickWorldDirection((Vec *) vecOut) != 0) {
                    *(s32 *) (obj + 0xf8) = vecOut[0];
                    *(s32 *) (obj + 0xfc) = vecOut[1];
                    *(s32 *) (obj + 0x100) = vecOut[2];
                } else {
                    RotYToMtx44(rotMtx, lbl_8029CB7C * (MTRandomFloat() - lbl_8029CAE8));
                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                }
            }

            bound = FloorBoundAt(&landingProbe, (Vec *) (self + 0x38));
            if (*(f32 *) (self + 0x3c) < bound) {
                *(f32 *) (self + 0x3c) = bound;
            }

            angle = MTRandomFloat();
            marker = *(MotionSweep **) (obj + 0x110);
            marker->angle = lbl_8029CB38;
            marker->speed = CalcProjectileSpeed(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
            marker->anchor = *(Vec *) (obj + 0xf8);
            marker->origin = *(Vec *) (self + 0x38);
            marker->sideAccel = lbl_8029CAD4;

            {
                s32 launched = 0;

                if (SimulateProjectileLanding(marker, &marker->landing, 0) != 0) {
                    CollectSweepHits(marker);
                    marker->unk7E = 0;
                    launched = 1;
                }

                if (launched) {
                    FireActorMovementEvent(arg0, 0xB);
                    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                        StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                    }
                    {
                        u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                        s8 idx = *(s8 *) (slot + 0x91);
                        if (idx >= 0) {
                            InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                        }
                    }
                }
            }
        } else {
            Vec delta;

            SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
            if (NormalizeVec3(&delta) > lbl_8029CB08) {
                f32 dot = DotVec(&delta, (Vec *) (self + 0x5c));
                if (dot < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                    *(f32 *) (obj + 0xF8) = -delta.x;
                    *(f32 *) (obj + 0xFC) = -delta.y;
                    *(f32 *) (obj + 0x100) = -delta.z;
                } else {
                    *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                    *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                    *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                }
            }

            {
                f32 rowDot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x50));
                if (rowDot < lbl_8029CB18) {
                    Vec axis;

                    CrossVec(&g_unitAxes[1], (Vec *) (self + 0x50), &axis);
                    NormalizeVec3(&axis);
                    if (axis.y > lbl_8029CB08) {
                        Mtx44 rotMtx;
                        f32 angle = -GetReflectionAngle(rowDot) * lbl_8029CAF0;
                        AxisAngleToMtx44(rotMtx, &axis, angle);
                        TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                    }
                }
            }

            EnsureProbeOffset((Actor *) arg0, obj);

            {
                u8 *hitNode = NULL;
                f32 vecB[3];
                u8 st2[0x30];

                AddVec((Vec *) (st2 + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec((Vec *) (st2 + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                vecB[0] = *(f32 *) (st2 + 0x1c);
                vecB[1] = *(f32 *) (st2 + 0x20);
                vecB[2] = *(f32 *) (st2 + 0x24);

                if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st2 + 0x8), (Vec *) (st2 + 0x1c), (Vec *) (st2 + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                    u8 kind = *(u8 *) ((u8 *) *(void **) (st2 + 0x8) + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = DispatchActorHit(*(void **) (st2 + 0x8), self, self + 0x38);
                        u8 sub = *(u8 *) ((u8 *) *(void **) (st2 + 0x8) + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = *(u8 **) (st2 + 0x8);
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(*(void **) (st2 + 0x8), self, self + 0x38);
                        hitNode = *(u8 **) (st2 + 0x8);
                        break;
                    default:
                        hitNode = *(u8 **) (st2 + 0x8);
                        break;
                    }
                }

                if (hitNode != NULL) {
                    u8 state = *(u8 *) (obj + 0x7a);
                    s32 skip = 0;

                    if (state == 8 || state == 7) {
                        skip = 1;
                    }

                    if (!skip && ((*(u32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                        *(void **) (obj + 4) = hitNode;

                        EnsureProbeOffset((Actor *) arg0, obj);

                        AddVec((Vec *) (st2 + 0x28), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        {
                            Vec vecC;
                            AddVec(&vecC, (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                            if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, &vecC, (Vec *) (st2 + 0x28), *(f32 *) (obj + 0x80)) != 0) {
                                SubVec((Vec *) (self + 0x38), (Vec *) (st2 + 0x28), (Vec *) (obj + 0x104));
                            }
                        }

                        FireActorMovementEvent(arg0, 0x17);
                    }
                }
            }
        }
    }
}

/**
 * @note Address: 0x8001B718
 * @note Size: 0xCA0
 * @note Match: 93.83% (fuzzy)
 *
 * Largest sibling of the actor movement/collision cluster filling this
 * whole 0x800114F4-0x80021000 span (UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/
 * UpdateSwingRotationMovementState/UpdateYWindowMovementState). Shares UpdateSwingRotationMovementState's own entry dispatch
 * shape (bit 0x80000000 forwards to UpdateSwingCorridorMovementState or UpdateSwingRotationMovementState; bit
 * 0x800 clears and re-derives a fixed local frame from `self->0x5c` via
 * a Gekko cross-product against `g_unitAxes`'s row, then tries
 * FindGroundReachFraction/FindSteppableNodeAhead against the shared `lbl_80168EE0` per-segment
 * table) and its own tail (fixed-axis cross-product/rotation, then the
 * standard collision-dispatch block).
 *
 * The middle section blends `self`'s cached Y toward `obj->0x9c` (a
 * target), scaled by `obj->0xa4*obj->0x10` when clamped by
 * `lbl_8029CB08`, classifies the blended position against the movement
 * band (FindFirstGroundHit, out of scope) twice (once to decide whether to
 * spawn a trail-marker record when the actor is moving the "wrong way"
 * relative to `obj->0xa8`'s sign, matching game/UpdateCorridorFollowMovementState.c's own
 * spawn block; once more - only when NOT spawning - to nudge the
 * blended Y toward one of 3 band-boundary candidates before committing
 * it and calling StepRootMotionOnGround), then runs the same normalized-delta /
 * negate-if-wrong-way mirroring and swing-counter position-nudge blocks
 * as UpdateSwingRotationMovementState.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8001B718_text.s).
 *
 * Match improved 70.05% -> 71.76% (byte length 3028 -> 3000, closer to
 * retail's real 3232) purely from being fused into the same TU as its 3
 * real MovementState siblings above - no source line changed here, only
 * the file's own register-pressure/scheduling context, the same class of
 * effect this project's file-fusion backlog exists to recover (see
 * kero-file-fusion skill's own "Why bother" section).
 */
void UpdateYBlendMovementState(void *arg0, void *arg1, f32 farg0) {
    /* FindFirstGroundHit's own `out` argument is a pointer into the MIDDLE of a
     * caller-owned scratch record (see game/UpdateCorridorFollowMovementState.c's
     * own doc comment for the full writeup of this cluster-wide idiom).
     * Real canonical signature is 3-arg (game/FindFirstGroundHit.h) - the 2nd
     * param is genuinely unread by the callee, filled with 0 here since
     * no real 3rd register was confirmed live at these specific call
     * sites. */
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~0x4211) | 0x20;
        *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
        fn_8004F678();
        if (*(s32 *) (obj + 0) & 0x1000) {
            FireActorMovementEvent(arg0, 0x14);
            UpdateSwingCorridorMovementState(arg0, arg1, farg0);
            return;
        }
        FireActorMovementEvent(arg0, 0x13);
        UpdateSwingRotationMovementState(arg0, arg1, farg0);
        return;
    }

    if (*(s32 *) (obj + 0) & 0x800) {
        *(s32 *) (obj + 0) &= ~0x811;
        NormalizeVec3Into(self + 0x5c, (f32 *) (obj + 0xf8));

        CrossVec(&g_unitAxes[1], (Vec *) (self + 0x5c), (Vec *) (self + 0x44));
        *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
        *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
        *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;

        if (FindGroundReachFraction(arg0, arg1, (f32 *) (obj + 0x10), lbl_80168EE0[*(u16 *) (obj + 0x78)].unk00) != 0 ||
            FindSteppableNodeAhead(arg0, lbl_80168EE0[*(u16 *) (obj + 0x78)].unk00) != 0) {
            *(s32 *) (obj + 0) |= 0x1000;
        }

        *(u8 *) (obj + 0x47) = (u8) ((MTRandomSmall() & 3) + 3);
        if (!(*(s32 *) (obj + 0) & 0x10)) {
            *(s32 *) (obj + 0) |= 0x10;
            fn_8004FA08(arg0);
            PlaySfxAtPositionB(0x150, self + 0x38, 100.0f);
        }
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    {
        Vec pos = *(Vec *) (self + 0x38);

        pos.y -= *(f32 *) (obj + 0x9c);
        if (fabsf(*(f32 *) (obj + 0xa4)) > lbl_8029CB08) {
            f32 scale = *(f32 *) (obj + 0xa4) * *(f32 *) (obj + 0x10);

            ScaleAddVec(&pos, (Vec *) (self + 0x5c), scale, &pos);
        }

        {
            s32 band;
            f32 bound;
            f32 stepB;
            GroundProbe probe;
            probe.pos = pos;
            band = FindFirstGroundHit(&probe);
            switch (band) {
            case 1:
                bound = probe.floorY;
                break;
            case 2:
                bound = probe.ceilY;
                break;
            case 3:
                bound = probe.ceilY;
                if (!((bound - pos.y) < lbl_8029CAF4)) {
                    bound = probe.floorY;
                }
                break;
            default:
                bound = pos.y;
                break;
            }

            stepB = *(f32 *) (obj + 0xa8);
            if ((stepB > lbl_8029CAD4 && bound < pos.y) ||
                (stepB < lbl_8029CAD4 && bound > pos.y)) {
                if (!(*(u8 *) ((u8 *) *(void **) (obj + 0x118) + 0x26) & 2)) {
                    s32 zone;
                    if (*(s32 *) ((u8 *) g_levelData + 4) & 0x08000000) {
                        zone = -1;
                    } else {
                        zone = g_levelData->pendingEvent;
                    }

                    if (zone != 0xA) {
                        s32 band2;
                        probe.pos = *(Vec *) (self + 0x38);
                        band2 = FindFirstGroundHit(&probe);

                        if (band2 != 0 && (*(s32 *) ((u8 *) probe.platformNode + 0x10) & 0x1000)) {
                            /* Both sub-paths below fall through into the
                             * SAME "build and spawn the trail marker" tail
                             * (real disasm: the counter>4 path's
                             * FireActorMovementEvent(0xE) is immediately followed by
                             * an unconditional branch INTO the
                             * MTRandomFloat/marker-build code, not a
                             * separate exit) - only the extra 0x14D/0xF4
                             * events and the GetStickWorldDirection-vs-RotYToMtx44
                             * reflect step are skipped when the counter
                             * overflows. The whole spawn (either sub-path)
                             * then returns immediately - real disasm
                             * branches straight to this function's own
                             * epilogue, skipping the collision-dispatch
                             * tail below entirely for this frame. */
                            u8 counter = *(u8 *) (obj + 0x7e) + 1;
                            Mtx44 rotMtx;
                            GroundProbe landingProbe;
                            f32 bound;
                            f32 angle;
                            MotionSweep *marker;

                            *(u8 *) (obj + 0x7e) = counter;

                            if (counter > 4U) {
                                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                                *(s32 *) ((u8 *) g_levelData + 4) |= 0x20;
                                PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                                FireActorMovementEvent(arg0, 0xE);
                            } else {
                                s32 vecOut[3];

                                PlaySfxAtPositionB(0x14D, self + 0x38, 100.0f);
                                PlaySfxAtPositionB(0xF4, self + 0x38, 100.0f);
                                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                                if (GetStickWorldDirection((Vec *) vecOut) != 0) {
                                    *(s32 *) (obj + 0xf8) = vecOut[0];
                                    *(s32 *) (obj + 0xfc) = vecOut[1];
                                    *(s32 *) (obj + 0x100) = vecOut[2];
                                } else {
                                    RotYToMtx44(rotMtx, lbl_8029CB7C * (MTRandomFloat() - lbl_8029CAE8));
                                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                                }
                            }

                            bound = FloorBoundAt(&landingProbe, (Vec *) (self + 0x38));
                            if (*(f32 *) (self + 0x3c) < bound) {
                                *(f32 *) (self + 0x3c) = bound;
                            }

                            angle = MTRandomFloat();
                            marker = *(MotionSweep **) (obj + 0x110);
                            marker->angle = lbl_8029CB38;
                            marker->speed = CalcProjectileSpeed(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
                            marker->anchor = *(Vec *) (obj + 0xf8);
                            marker->origin = pos;
                            marker->sideAccel = lbl_8029CAD4;

                            {
                                s32 launched = 0;

                                if (SimulateProjectileLanding(marker, &marker->landing, 0) != 0) {
                                    CollectSweepHits(marker);
                                    marker->unk7E = 0;
                                    launched = 1;
                                }
                                if (launched) {
                                    FireActorMovementEvent(arg0, 0xB);
                                    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                                        StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                                    }
                                    {
                                        u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                                        s8 idx = *(s8 *) (slot + 0x91);
                                        if (idx >= 0) {
                                            InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                                        }
                                    }
                                }
                            }
                            return;
                        }
                    }
                }
            } else {
                ScaleAddVec(&pos, (Vec *) (self + 0x50), stepB, &pos);
            }

            /* not spawning this frame - nudge the blended Y toward a
             * 2nd band-boundary classification before committing it */
            if ((u32) *(u32 *) (obj + 0xB8) >= 0x31FU) {
                s32 band3;
                probe.pos = pos;
                band3 = FindFirstGroundHit(&probe);
                switch (band3) {
                case 1:
                    if ((pos.y - probe.floorY) > lbl_8029CB08) {
                        pos.y += (probe.floorY - pos.y) * lbl_8029CAF0;
                    }
                    break;
                case 2: {
                    f32 d = probe.ceilY - pos.y;
                    if (d > lbl_8029CB08) {
                        pos.y += d * lbl_8029CAF0;
                    }
                    break;
                }
                case 3: {
                    f32 d = probe.ceilY - pos.y;
                    if (d < lbl_8029CAF4) {
                        pos.y += d * lbl_8029CAF0;
                    } else {
                        pos.y += (probe.floorY - pos.y) * lbl_8029CAF0;
                    }
                    break;
                }
                }
            }

            pos.y += *(f32 *) (obj + 0x9c);
            *(Vec *) (self + 0x38) = pos;

            {
                s32 noRotate = StepRootMotionOnGround(arg0, arg1, farg0) == 0;
                Vec delta;

                SubVecXZ(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
                if (NormalizeVec3(&delta) > lbl_8029CB08) {
                    f32 dot = DotVec(&delta, (Vec *) (self + 0x5c));
                    if (dot < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                        *(f32 *) (obj + 0xF8) = -delta.x;
                        *(f32 *) (obj + 0xFC) = -delta.y;
                        *(f32 *) (obj + 0x100) = -delta.z;
                    } else {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                    }
                }

                if (*(u8 *) (obj + 0x47) != 0) {
                    u8 *p2;
                    Vec mid;
                    f32 bound2;
                    s32 band4;

                    *(u8 *) (obj + 0x47) -= 1;

                    p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
                    MidpointVec(&mid, (Vec *) p2, (Vec *) (p2 + 0x10));
                    mid.z = (mid.z + *(f32 *) (p2 + 0x18)) * kHalf;

                    {
                        Mtx44 mtx;
                        BuildNodeLocalToWorldMtx(mtx, arg0);
                        TransformPoint(&mid, &mid, mtx);
                    }

                    probe.pos = mid;
                    band4 = FindFirstGroundHit(&probe);
                    switch (band4) {
                    case 1:
                        bound2 = probe.floorY;
                        break;
                    case 2:
                        bound2 = probe.ceilY;
                        break;
                    case 3:
                        bound2 = probe.ceilY;
                        if (!((bound2 - mid.y) < lbl_8029CAF4)) {
                            bound2 = probe.floorY;
                        }
                        break;
                    default:
                        bound2 = mid.y;
                        break;
                    }
                    mid.y = bound2;
                    SpawnSpark(&mid.x);
                }

                if (noRotate) {
                    f32 rowDot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x50));
                    if (rowDot < lbl_8029CB18) {
                        Vec axis;

                        CrossVec(&g_unitAxes[1], (Vec *) (self + 0x50), &axis);
                        NormalizeVec3(&axis);
                        if (axis.y > lbl_8029CB08) {
                            Mtx44 rotMtx;
                            f32 angle = -GetReflectionAngle(rowDot) * lbl_8029CAF0;
                            AxisAngleToMtx44(rotMtx, &axis, angle);
                            TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                        }
                    }
                }
            }

            if ((u32) *(u32 *) (obj + 0xB8) >= 0x3E7U) {
                if (*(s32 *) (obj + 0) & 0x1000) {
                    FireActorMovementEvent(arg0, 0x15);
                } else {
                    *(f32 *) (obj + 0xC4) = kProbeForwardScale;
                }
            }

            EnsureProbeOffset((Actor *) arg0, obj);

            {
                u8 *hitNode = NULL;
                f32 vecB[3];
                u8 st[0x30];

                AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                vecB[0] = *(f32 *) (st + 0x1c);
                vecB[1] = *(f32 *) (st + 0x20);
                vecB[2] = *(f32 *) (st + 0x24);

                if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
                    u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
                        u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = *(u8 **) (st + 0x8);
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                        hitNode = *(u8 **) (st + 0x8);
                        break;
                    default:
                        hitNode = *(u8 **) (st + 0x8);
                        break;
                    }
                }

                if (hitNode != NULL) {
                    u8 state = *(u8 *) (obj + 0x7a);
                    s32 skip = 0;

                    if (state == 8 || state == 7) {
                        skip = 1;
                    }

                    if (!skip && ((*(u32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                        *(void **) (obj + 4) = hitNode;

                        EnsureProbeOffset((Actor *) arg0, obj);

                        AddVec((Vec *) (st + 0x28), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        {
                            Vec vecC;
                            AddVec(&vecC, (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                            if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, &vecC, (Vec *) (st + 0x28), *(f32 *) (obj + 0x80)) != 0) {
                                SubVec((Vec *) (self + 0x38), (Vec *) (st + 0x28), (Vec *) (obj + 0x104));
                            }
                        }

                        FireActorMovementEvent(arg0, 0x17);
                    }
                }
            }
        }
    }
}

/**
 * @note Address: 0x8001C3B8
 * @note Size: 0x410
 * @note Match: 99.08% (fuzzy)
 *
 * Moves an actor along its facing by the forward distance its animation's root
 * bone covered this frame (`rootDelta.y` scaled by `unk10`) and settles it on
 * the ground: the point is probed (FindFirstGroundHit) and its height eased a
 * quarter of the way onto the floor under it (or the ceiling over it, or the
 * nearer of the two when both are found). On a surface steeper than
 * lbl_8029CB88 the actor is also pushed down the slope by `dt` (a random way
 * when it is flat), and turns to face down it (the facing is mixed a quarter
 * of the way, the basis rebuilt around the surface normal). Returns 1 when it
 * is on such a slope, 0 otherwise.
 *
 * NonMatching: register numbering only.
 */
s32 StepRootMotionOnGround(Actor *actor, RenderSlotExtraData *obj, f32 dt) {
    GroundProbe probe;
    Vec newPos;
    Vec normal;
    Vec slide;
    Vec facing;
    s32 onSlope = 0;
    s32 hit;

    if (fabsf(obj->rootDelta.y) > lbl_8029CB08) {
        f32 travel = obj->rootDelta.y * obj->unk10;

        ScaleAddVec(&newPos, &actor->rot[2], travel, &actor->pos);
    } else {
        newPos = actor->pos;
    }
    newPos.y = newPos.y - obj->rootPos.z;
    probe.pos = newPos;
    hit = FindFirstGroundHit(&probe);
    switch (hit) {
    case 1:
        if (newPos.y - probe.floorY > lbl_8029CB08) {
            newPos.y = (probe.floorY - newPos.y) * lbl_8029CAF0 + newPos.y;
        }
        normal = probe.normal;
        break;
    case 2: {
        f32 gap = probe.ceilY - newPos.y;

        if (gap > lbl_8029CB08) {
            newPos.y = gap * lbl_8029CAF0 + newPos.y;
        }
        normal = probe.normal;
        break;
    }
    case 3: {
        f32 gap = probe.ceilY - newPos.y;

        if (gap < lbl_8029CAF4) {
            newPos.y = gap * lbl_8029CAF0 + newPos.y;
        } else {
            newPos.y = (probe.floorY - newPos.y) * lbl_8029CAF0 + newPos.y;
        }
        normal = probe.normal;
        break;
    }
    }
    if (hit != 0 && normal.y <= lbl_8029CB88) {
        slide.x = lbl_8029CAD4;
        slide.y = lbl_8029CB8C;
        slide.z = lbl_8029CAD4;
        RejectVec(&slide, &facing, &slide, &normal);
        if (fabsf(slide.x) < lbl_8029CB08 && fabsf(slide.z) < lbl_8029CB08) {
            slide.x = slide.y * MTRandomFloat();
            slide.z = slide.y * MTRandomFloat();
        }
        ScaleAddVec(&newPos, &slide, dt, &newPos);
        if (NormalizeVec3(&slide) > lbl_8029CB08) {
            LerpVec3(&facing, &actor->rot[2], &slide, lbl_8029CAF0);
            if (NormalizeVec3(&facing) > lbl_8029CB08) {
                CrossVec(&normal, &facing, &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);
                CrossVec(&actor->rot[0], &normal, &actor->rot[2]);
                NormalizeVec3(&actor->rot[2]);
                actor->rot[1] = normal;
            }
        }
        onSlope = 1;
    }
    actor->pos.x = newPos.x;
    actor->pos.y = newPos.y + obj->rootPos.z;
    actor->pos.z = newPos.z;
    return onSlope;
}

/**
 * @note Address: 0x8001C7C8
 * @note Size: 0xB80
 * @note Match: 92.50% (fuzzy)
 *
 * One of a cluster of "ground/ledge probe" per-actor movement-state
 * handlers sharing the same 0x120+-byte per-actor movement record as
 * game/UpdateCorridorFollowMovementState.c's own corridor-follow sibling cluster (flags @0x0,
 * cached position @0x38/0x3c/0x40, direction @0x2c/0x30/0x34, target
 * anchor @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-
 * marker list head @0x110) - but this cluster ALSO probes the
 * FindNearestFaceInLeaves/CollectLeavesInBox/FindNearestNodeAndCacheResult/SpawnSfxEmitterActor ground/ledge search
 * helpers and drives its own state entirely through a 2-byte `+0x114`
 * field (high byte a state code compared against 0x200/0x300/0x400/
 * 0x700/0x800/0xA00/0xB00/0x8000, low byte a signed blend selector fed
 * through the retail int-to-float magic-constant conversion below) plus
 * a `+0x120` "already spawned a marker" cache.
 *
 * `arg0` is the actor, `arg1` the movement record, `farg0` the frame
 * delta time.
 *
 * Roughly: ticks the anim clock, projects a candidate probe point ahead
 * of the actor along the record's own direction vector, blends the
 * record's own direction with its accumulated "accel" field, re-scales
 * the direction by a state-dependent factor (byte-encoded in `+0x114`'s
 * low byte via the retail magic-constant int-to-float conversion), then
 * asks FindNearestNodeAndCacheResult to find the nearest ground/ledge node to the probe
 * point. If nothing is found, forces state 0x8000 ("no ground"). If the
 * found node is a legitimate candidate (either an "in-air" state or a
 * shallow-enough slope), solves a plane equation for the actor's real Y
 * position there via RefineActorGroundY, updates `+0x114` from the ground
 * node's own cached kind, and - unless fully airborne (`+0x1C` set) -
 * either commits the new position directly or (when close enough to the
 * current position) blends a rotated "lean" direction and possibly spawns
 * a fade-out trail marker (same SimulateProjectileLanding/CollectSweepHits shape as
 * game/DrawChampionAimRibbon.c's own trail-ribbon spawn) before dispatching a state
 * transition event. Otherwise (no usable found node initially), builds
 * an AABB from the candidate probe box via CollectLeavesInBox/FindNearestFaceInLeaves to
 * look for a nearby ledge and, if close enough, spawns its own trail
 * marker directly. Both marker-spawn paths converge on the same
 * `+0x114`-keyed event-dispatch switch, then the same
 * BuildNodeLocalToWorldMtx/RotatePoint + FindNodeHitBySweep/PushSweepEndOutOfNode
 * collision-probe tail already established in game/UpdateCorridorFollowMovementState.c (this
 * function keeps its own independent copy of that tail rather than
 * sharing one - see [[kero_branch_duplication_pattern]]). Finally lazily
 * spawns a "type 0x14F" companion actor via SpawnSfxEmitterActor the first time
 * `+0x120` is still zero.
 *
 * NonMatching: every field offset, branch and call argument is
 * cross-checked against ground-truth disasm. The control flow follows
 * retail's block order: the ledge search sits right after the drop test
 * and is also entered directly when the found node is too steep; the
 * "no ground found" 0x8000 assignment is the else of the found test. The
 * retail int-to-float magic-constant conversions are plain C casts.
 * Remaining gap: retail keeps three saved GPRs (actor, record, node) and
 * reads the conversion bias from a shared pool symbol.
 */
void UpdateGroundLedgeProbeMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *obj = (u8 *) arg1;
    u8 *self = (u8 *) arg0;
    f32 scale;
    Vec spProbe; /* candidate probe position, projected ahead along obj's own direction */
    void *found; /* FindNearestNodeAndCacheResult's own result: nearest ground/ledge node cache */
    f32 result = 0.0f;

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x800;
        }
    }
    *(u32 *) (obj + 0x1C) = 0;
    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    scale = lbl_8029CAD0 * farg0;
    ScaleAddVec(&spProbe, (Vec *) (obj + 0x2C), scale, (Vec *) (self + 0x38));

    scale = scale / *(f32 *) (obj + 0x18);
    ScaleAddVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x6C), scale, (Vec *) (obj + 0x2C));

    switch (*(u16 *) (obj + 0x114) & 0xFF00) {
    case 0x200:
    case 0x800:
    case 0xA00:
        scale = lbl_8029CB90 * ((f32) (-(s32) (s8) (u8) *(u16 *) (obj + 0x114)) * lbl_8029CB44) + lbl_8029CADC;
        break;
    default:
        scale = lbl_8029CB40 * ((f32) (-(s32) (s8) (u8) *(u16 *) (obj + 0x114)) * lbl_8029CB44) + lbl_8029CB1C;
        break;
    }
    ScaleVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0x2C), scale);

    found = FindNearestNodeAndCacheResult(g_scene->field0x1C, &spProbe);
    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
    *(f32 *) (obj + 0x74) = lbl_8029CAD4;

    if (found != NULL) {
        if (((*(u16 *) (obj + 0x114) & 0xFF00) != 0xB00) && (*(f32 *) ((u8 *) found + 4) < lbl_8029CB94)) {
            goto ledge_search;
        }

        {
            f32 nx = *(f32 *) ((u8 *) found + 0);
            f32 ny = *(f32 *) ((u8 *) found + 4);
            f32 nz = *(f32 *) ((u8 *) found + 8);
            f32 nd = *(f32 *) ((u8 *) found + 0xC);
            s32 band;

            spProbe.y = -(nd + ((nx * spProbe.x) + (nz * spProbe.z))) / ny;
            band = RefineActorGroundY(arg0, arg1, &spProbe.x, *(f32 *) (obj + 0x9C));

            if (band == 0x10) {
                *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            } else {
                *(u16 *) (obj + 0x114) = 0;
            }

            if (*(u32 *) (obj + 0x1C) != 0) {
                *(Vec *) (self + 0x38) = spProbe;
                AbandonGroundMovement(arg0, arg1);
                goto collision_tail;
            }

            if ((*(f32 *) (self + 0x3C) - spProbe.y) > lbl_8029CAE8) {
ledge_search:
                {
                    Vec sp64, sp70;

                    AddVec(&sp64, (Vec *) (self + 0x38), (Vec *) (self + 0x20));
                    AddVec(&sp70, (Vec *) (self + 0x38), (Vec *) (self + 0x2C));

                    {
                        void *actorNode = g_scene->field0x1C;
                        OctreeNode *boxList = CollectLeavesInBox(actorNode, &sp64, &sp70);
                        if (boxList != NULL) {
                            f32 spC;
                            u8 *ledge = FindNearestFaceInLeaves(actorNode, boxList, self + 0x38, &spC);
                            if (ledge != NULL
                                && *(f32 *) (ledge + 4) <= lbl_8029CB98
                                && spC < lbl_8029CAE8) {
                                *(f32 *) (obj + 0xF8) = *(f32 *) (ledge + 0);
                                *(f32 *) (obj + 0xFC) = lbl_8029CAD4;
                                *(f32 *) (obj + 0x100) = *(f32 *) (ledge + 8);
                                NormalizeVec3(obj + 0xF8);

                                if (LaunchLedgeMarker(arg0, obj, lbl_8029CAD4, lbl_8029CAE8, lbl_8029CAE8)) {
                                    return;
                                }
                            }
                        }
                    }

                    /* Retail tests the absolute value of the 0.0 constant here, so
                     * this jitter never fires. */
                    if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
                        Mtx44 mtx;

                        RotYToMtx44(mtx, lbl_8029CAD0 * (MTRandomFloat() - lbl_8029CAE8));
                        RotatePoint(obj + 0xF8, obj + 0xF8, mtx);
                    }

                    if (!LaunchLedgeMarker(arg0, obj, lbl_8029CB38, lbl_8029CAE8, lbl_8029CAE8)) {
                        AbandonGroundMovement(arg0, arg1);
                    }
                    return;
                }
            }

            *(Vec *) (self + 0x38) = spProbe;

            if ((band & 4) && CommitSwingHitReaction(arg0, arg1, farg0) > 0) {
                return;
            }

            *(Vec *) (self + 0x50) = *(Vec *) found;

            /* Re-derive the tangent frame from the new ground normal. */
            CrossVec((Vec *) found, (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
            NormalizeVec3(self + 0x44);
            CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
            NormalizeVec3(self + 0x5C);

            if (DotVec((Vec *) (self + 0x50), &g_unitAxes[1]) <= lbl_8029CB10) {
                u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
                f32 var_f27;

                if (sel == 0x200 || sel == 0x800 || sel == 0xA00) {
                    var_f27 = lbl_8029CADC * (lbl_8029CB14 * *(f32 *) (obj + 0x18));
                } else {
                    var_f27 = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                }

                spProbe.y = var_f27;
                spProbe.x = lbl_8029CAD4;
                spProbe.z = lbl_8029CAD4;
                {
                    /* Dead scratch - retail stores the projection
                     * but this function never reads it back. */
                    Vec proj;

                    RejectVec((Vec *) (obj + 0x6C), &proj, &spProbe, (Vec *) (self + 0x50));
                }
            }

            {
                Vec dir;

                SubVecXZ(&dir, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                if (NormalizeVec3(&dir) > lbl_8029CB08) {
                    if (DotVec(&dir, (Vec *) (self + 0x5C)) < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                        *(f32 *) (obj + 0xF8) = -dir.x;
                        *(f32 *) (obj + 0xFC) = -dir.y;
                        *(f32 *) (obj + 0x100) = -dir.z;
                    } else {
                        *(Vec *) (obj + 0xF8) = dir;
                    }
                }
            }
            goto state_switch;
        }
    } else {
        *(u16 *) (obj + 0x114) = 0x8000;
    }

state_switch:
    {
        u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
        switch (sel) {
        case 0x400:
            FireActorMovementEvent(arg0, 0x1C);
            break;
        case 0x300:
            FireActorMovementEvent(arg0, 0x1A);
            break;
        case 0x700:
            FireActorMovementEvent(arg0, 0x1D);
            break;
        default: {
            f32 dx = *(f32 *) (obj + 0x6C);
            f32 dz = *(f32 *) (obj + 0x74);
            f32 velSq = dx * dx + dz * dz + *(f32 *) (obj + 0x70) * *(f32 *) (obj + 0x70);
            f32 dirSq;

            dirSq = *(f32 *) (obj + 0x2C) * *(f32 *) (obj + 0x2C) + *(f32 *) (obj + 0x30) * *(f32 *) (obj + 0x30) + *(f32 *) (obj + 0x34) * *(f32 *) (obj + 0x34);

            if ((velSq < lbl_8029CB08 && dirSq < lbl_8029CB4C) || (s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
                AbandonGroundMovement(arg0, arg1);
            }
            if (fn_8004F884() != 0) {
                u16 sel2 = *(u16 *) (obj + 0x114) & 0xFF00;
                if ((sel2 != 0x200 && sel2 != 0x800) || dirSq < lbl_8029CB40) {
                    fn_8004F858();
                }
            }
            break;
        }
        }
    }

collision_tail:
    /* Shared collision-dispatch tail, byte-identical in shape to
     * game/UpdateCorridorFollowMovementState.c's own copy (kept independent here rather than
     * shared - see [[kero_branch_duplication_pattern]]). */
    {
        s32 flags = *(s32 *) (obj + 0);
        EnsureProbeOffset((Actor *) arg0, obj);

        {
            Vec sp8Vec, sp1CVec;
            void *hitNode = NULL;

            AddVec(&sp8Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
            AddVec(&sp1CVec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

            if (FindNodeHitBySweep((Actor *) arg0, (Actor **) &sp8Vec, &sp1CVec, &sp8Vec, *(f32 *) (obj + 0x80)) != 0) {
                void *hit = *(void **) &sp8Vec;
                u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                switch (kind) {
                case 12: {
                    s32 r = DispatchActorHit(hit, self, self + 0x38);
                    u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                    if (!((sub == 2 || sub == 0x13) && r == 2)) {
                        hitNode = hit;
                    }
                    break;
                }
                case 4:
                    fn_8003E3D4(hit, self, self + 0x38);
                    hitNode = hit;
                    break;
                default:
                    hitNode = hit;
                    break;
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = 0;

                if (state == 8 || state == 7) {
                    skip = 1;
                }

                if (!skip && ((*(s32 *) ((u8 *) hitNode + 0x10) & 0x200104) == 4)) {
                    *(void **) (obj + 4) = hitNode;

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        EnsureProbeOffset((Actor *) arg0, obj);
                    }

                    {
                        Vec sp24Vec, sp30Vec;

                        AddVec(&sp24Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                        AddVec(&sp30Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                        if (PushSweepEndOutOfNode(hitNode, arg0, &sp30Vec, &sp24Vec, *(f32 *) (obj + 0x80)) != 0) {
                            SubVec((Vec *) (self + 0x38), &sp24Vec, (Vec *) (obj + 0x104));
                        }
                    }
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = 0;

                if (state == 8 || state == 7) {
                    skip = 1;
                }

                if (!skip && ((*(s32 *) ((u8 *) hitNode + 0x10) & 0x200004) == 4)) {
                    RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9C));
                    FireActorMovementEvent(arg0, 6);
                }
            }
        }

        if (*(u32 *) (obj + 0x120) == 0) {
            *(u32 *) (obj + 0x120) = (u32) SpawnSfxEmitterActor(0x14F, arg0, lbl_8029CB0C);
        }
    }

    return;
}

/**
 * @note Address: 0x8001D348
 * @note Size: 0xE14
 * @note Match: 91.01% (fuzzy)
 *
 * Second of this cluster's ground/ledge-probe state handlers, sharing
 * the same per-actor movement record as game/UpdateGroundLedgeProbeMovementState.c. Unlike that
 * sibling, this one drives its own corridor-node walk directly (the same
 * `+0x110`-owned track descriptor as game/UpdateCorridorFollowMovementState.c's own corridor
 * cluster) while `+0xB8` stays below 0x4A7, advancing the cursor each
 * tick and re-deriving the actor's own velocity/lean fields from the
 * delta to each node; once `+0xB8` reaches 0x4A7 it instead re-derives
 * the actor's cached ground-node normal (either from `+0x8`'s own cached
 * node or by re-querying FindNearestNodeAndCacheResult) via CrossVec.
 * At `+0xB8` >= 0x443 it also
 * clamps `+0x3c` to the corridor node's own Y and runs the same
 * BuildNodeLocalToWorldMtx/RotatePoint + FindNodeHitBySweep collision-probe
 * dance as game/UpdateGroundLedgeProbeMovementState.c's own tail (kept as an independent copy,
 * per this cluster's established branch-duplication pattern) before
 * finally dispatching a `+0x114`-state-keyed marker/sound event and a
 * second state-transition event switch.
 *
 * NonMatching first pass, 77.9% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateCorridorGroundNormalMovementState.s) via m2c plus a full manual
 * disasm read; not byte-tuned this pass given the function's size. The
 * residuals are the same class as UpdateGroundLedgeProbeMovementState's
 * (register/instruction-scheduling ties, one control-flow-shape
 * difference).
 */
void UpdateCorridorGroundNormalMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    Vec spos;
    Vec normal; /* fn_80012BD4's surface normal */

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x810;
            if (*(u8 *) (obj + 0x7E) <= 4U) {
                *(u8 *) (obj + 0x7E) = 0;
                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                fn_8004F678();
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if (*(u32 *) (obj + 0xB8) < 0x4A7U) {
        if (*(void **) (obj + 8) == NULL) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            s32 atEnd = 0;
            u8 *node;

            if ((s32) cursor >= count) {
                atEnd = 1;
                node = nodeArr + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
                node = nodeArr + cursor * 0xC;

                if (*(s32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                    }
                }

                {
                    Vec delta;
                    SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
                    if (NormalizeVec3(&delta) > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                    }
                }
                SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / farg0);
            }

            spos = *(Vec *) node;

            if (!atEnd) {
                void *hitNode = NULL;

                {
                    s32 flags2 = *(s32 *) (obj + 0);
                    EnsureProbeOffset((Actor *) arg0, obj);
                }

                {
                    Vec sp8Vec, sp18Vec;

                    AddVec(&sp8Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                    AddVec(&sp18Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                    if (FindNodeHitBySweep((Actor *) arg0, (Actor **) &sp8Vec, &sp18Vec, &sp8Vec, *(f32 *) (obj + 0x80)) != 0) {
                        void *hit = *(void **) &sp8Vec;
                        u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                        switch (kind) {
                        case 12: {
                            s32 r = DispatchActorHit(hit, self, &spos);
                            u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                            if (!((sub == 2 || sub == 0x13) && r == 2)) {
                                hitNode = hit;
                            }
                            break;
                        }
                        case 4:
                            fn_8003E3D4(hit, self, &spos);
                            hitNode = hit;
                            break;
                        default:
                            hitNode = hit;
                            break;
                        }
                    }
                }

                if (hitNode != NULL) {
                    u8 state = *(u8 *) (obj + 0x7A);
                    s32 skip = 0;

                    if (state == 8 || state == 7) {
                        skip = 1;
                    }

                    if (!skip) {
                        if (hitNode == *(void **) (obj + 4) || (*(s32 *) ((u8 *) hitNode + 0x10) & 0x100)) {
                            f32 combinedH = *(f32 *) ((u8 *) hitNode + 0x30) + *(f32 *) ((u8 *) hitNode + 0x3C);

                            {
                                s32 flags2 = *(s32 *) (obj + 0);
                                EnsureProbeOffset((Actor *) arg0, obj);
                            }

                            /* Y-band check: (obj->0x108 + node.y) must land
                             * within lbl_8029CAF0 of `combinedH` - real
                             * disasm confirms the pair-add's SECOND lane
                             * (the Y component) is what's compared, not
                             * the pair as a whole. */
                            {
                                Vec sum;

                                AddVec(&sum, (Vec *) (obj + 0x104), &spos);
                                if (sum.y >= (combinedH - lbl_8029CAF0) && sum.y < (combinedH + lbl_8029CAF0)) {
                                    *(void **) (obj + 8) = hitNode;
                                }
                            }
                        } else if ((*(u32 *) ((u8 *) hitNode + 0x10) & 0x200104) == 4) {
                            *(void **) (obj + 4) = hitNode;
                            FireActorMovementEvent(arg0, 0x17);
                            return;
                        }
                    }
                }
            }

            if (atEnd) {
                *(Vec *) (self + 0x38) = spos;
            }
        } else {
            spos = *(Vec *) (self + 0x38);
        }

        fn_80012BD4((Actor *) arg0, arg1, &spos, &normal);
        if (*(f32 *) (self + 0x3C) < spos.y) {
            *(f32 *) (self + 0x3C) = spos.y;
        }

        if (*(u32 *) (obj + 0xB8) >= 0x443U) {
            void *cached = *(void **) (obj + 8);
            if (cached == NULL) {
                void *found = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                if (found != NULL) {
                    SeatActorOnGroundNode((Actor *) arg0, (Vec *) found);
                }
            } else {
                SeatActorOnCachedGround((Actor *) arg0, (Actor *) cached);
            }
        }

        if (FindGroundHeight(arg0, arg1, 0) == 0) {
            s32 sel;

            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
            sel = *(u16 *) (obj + 0x114) & 0xFF00;
            if (sel == 0x300 || sel == 0x700 || sel == 0x400) {
                s32 evt;

                /* keep half the stored velocity's component along the facing */
                ScaleVec((Vec *) (obj + 0x2C), (Vec *) (self + 0x5C), DotVec((Vec *) (self + 0x5C), (Vec *) (obj + 0xAC)) * lbl_8029CAE8);
                *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                *(f32 *) (obj + 0x74) = lbl_8029CAD4;

                evt = (sel == 0x300) ? 0x1A : ((sel == 0x700) ? 0x1D : 0x1C);
                FireActorMovementEvent(arg0, evt);
            }

            {
                s32 flags3 = *(s32 *) (obj + 0);
                if (!(flags3 & 0x10)) {
                    *(s32 *) (obj + 0) = flags3 | 0x10;
                    PlaySfxAtPositionB((*(u16 *) (obj + 0x78) == 7) ? 0x149 : 0x148, self + 0x38, 100.0f);
                }
            }
        }
    } else {
        void *hitTrack;

        *(s32 *) (obj + 0) &= 0xFFFFBFFF;
        hitTrack = fn_80012BD4((Actor *) arg0, arg1, (Vec *) (self + 0x38), &normal);

        if (hitTrack != NULL && (*(s32 *) ((u8 *) hitTrack + 0x10) & 8)) {
            *(void **) (obj + 0x1C) = hitTrack;
            NormalizeVec3(&normal);

            CrossVec(&normal, (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
            if (NormalizeVec3(self + 0x44) < lbl_8029CB08) {
                CrossVec(&normal, (Vec *) (self + 0x50), (Vec *) (self + 0x44));
                NormalizeVec3(self + 0x44);
            }
            *(Vec *) (self + 0x50) = normal;
            CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
            NormalizeVec3(self + 0x5C);
        } else {
            void *cached = *(void **) (obj + 8);
            if (cached == NULL) {
                void *found = FindNearestNodeAndCacheResult(g_scene->field0x1C, self + 0x38);
                if (found != NULL) {
                    SeatActorOnGroundNode((Actor *) arg0, (Vec *) found);
                }
            } else {
                SeatActorOnCachedGround((Actor *) arg0, (Actor *) cached);
            }
        }

        if (*(u8 *) (obj + 0x7E) > 4U) {
            FireActorMovementEvent(arg0, 0x20);
            *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
            fn_8004F678();
            return;
        }

        {
            s32 hitEvent = fn_80021620(arg0, arg1, *(u16 *) (obj + 0x114));
            u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
            s32 code;

            switch (sel) {
            case 0x100:
                code = 1;
                break;
            case 0x8000:
                code = (GetCoursePlanetIndex() == 1) ? -1 : 2;
                break;
            case 0xA00:
            case 0x800:
            case 0x200:
                PlaySfxAtPositionB(0x14E, self + 0x38, 100.0f);
                code = -1;
                break;
            case 0x700:
            case 0x900:
            case 0x300:
            case 0x500:
            case 0x400:
                code = -1;
                break;
            default:
                code = 0;
                break;
            }

            if (code == 0 && *(u8 *) ((u8 *) g_levelData + 0x85F0) == 0x11) {
                PlaySfxAtPositionB(0x102, self + 0x38, 100.0f);
            } else if (code >= 0) {
                s16 table = lbl_80169534[code * 5 + GetCoursePlanetIndex()];
                if (table >= 0) {
                    PlaySfxAtPositionB((u16) table, self + 0x38, 100.0f);
                }
            }

            if (hitEvent != 0) {
                FireActorMovementEvent(arg0, 0xA);
                if (*(u8 *) (obj + 0x44) == 1) {
                    fn_8004F7E4(arg0, lbl_8029CB90);
                }
            } else {
                u16 flags114 = *(u16 *) (obj + 0x114);
                u16 sel2 = flags114 & 0xFF00;

                if (sel2 == 0x500) {
                    ProjectToPlaneVec((Vec *) (obj + 0x2C), (Vec *) (obj + 0xAC), (Vec *) ((u8 *) g_scene->field0x1C + 0x360));
                    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    FireActorMovementEvent(arg0, 0x1B);
                } else if (sel2 == 0x300 || sel2 == 0x700 || sel2 == 0x400 || (s8) (u8) flags114 < 0) {
                    s32 evt;

                    /* keep half the stored velocity's component along the facing */
                    ScaleVec((Vec *) (obj + 0x2C), (Vec *) (self + 0x5C), DotVec((Vec *) (self + 0x5C), (Vec *) (obj + 0xAC)) * lbl_8029CAE8);
                    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    if (sel2 == 0x300) {
                        evt = 0x1A;
                    } else if (sel2 == 0x700) {
                        evt = 0x1D;
                    } else if (sel2 == 0x400) {
                        evt = 0x1C;
                    } else {
                        evt = 0x19;
                    }
                    FireActorMovementEvent(arg0, evt);
                } else {
                    AbandonGroundMovement(arg0, arg1);
                }

                if (sel2 == 0x200 || sel2 == 0x800) {
                    if (*(u8 *) (obj + 0x7A) == 0x19) {
                        fn_8004F8B4(self + 0x38, arg0, lbl_8029CB78);
                    } else {
                        fn_8004F8B4(self + 0x38, arg0, lbl_8029CAE8);
                    }
                }
            }
        }
    }
}

/**
 * @note Address: 0x8001E15C
 * @note Size: 0xDC4
 * @note Match: 92.43% (fuzzy)
 *
 * Third and largest of this cluster's ground/ledge-probe state
 * handlers. Shares the corridor-node walk with game/UpdateCorridorGroundNormalMovementState.c (same
 * `+0x110` track descriptor), but on reaching the LAST node instead
 * commits the position directly, re-derives the actor's own lean/normal
 * fields via CrossVec blended against `g_unitAxes`'s own row 1, and
 * returns a state-transition event (0xF). Otherwise ticks a marker
 * record (GetAttachPointPositions/ComputeNormalizedDelta), optionally re-orients the actor via
 * AxisAngleToMtx44/TransformAndNormalizeVectors when the delta to the
 * marker exceeds a threshold, dispatches on FindGroundHeight's own result,
 * then runs the same BuildNodeLocalToWorldMtx/RotatePoint +
 * FindNodeHitBySweep/PushSweepEndOutOfNode collision-probe dance as this cluster's other
 * members (independent copy, per the established branch-duplication
 * pattern) before falling back to a `GetIndexedElement` search
 * over nearby track nodes (via TestPointVsActor then
 * TestVerticalProbeVsActor) and finally the ground/ledge search
 * helpers (CollectLeavesInBox/FindNearestFaceInLeaves) as a last resort.
 *
 * NonMatching first pass, 76.1% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateCorridorFallbackSearchMovementState.s) via m2c plus a full manual
 * disasm read; given the function's size (the largest in this cluster)
 * this pass prioritizes verified structure over byte-tuning - see
 * game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * expected.
 *
 * 2026-09-10: fixed a real K&R-short-call bug found via the extern-
 * scanner (a caller passing fewer real args than the callee takes,
 * silently relying on register-liveness for the rest - see
 * kero_no_kr_functions memory): `AxisAngleToMtx44(mtx, sp170)` was
 * missing its real 3rd argument entirely (`angle`) - `GetReflectionAngle()`'s
 * own f32 RETURN value IS that argument, the same established pattern
 * already fixed in game/DrawItemListSetup.c's own BindDrawItemTexture. Fixed
 * to capture and forward it explicitly. Real logic correctness fix, not
 * a byte-tuning improvement (this function isn't byte-tuned yet).
 *
 * 2026-09-18: `GetReflectionAngle` itself was fixed to its real 1-arg
 * signature (game/GetReflectionAngle.c) - the "no C-visible parameters"
 * framing above was wrong; this call site's own `dot` local was already
 * computed and just needed forwarding explicitly (`GetReflectionAngle(dot)`),
 * matching the same real dot-product argument shape every other real
 * caller of `GetReflectionAngle` project-wide already uses.
 *
 * 2026-09-10 (extern-cleanup sweep): GetIndexedElement now via
 * the real game/GetIndexedElementPtr.h (u32 index, was locally s32) -
 * 76.1% -> 76.45% fuzzy (a register-allocation shift elsewhere in this
 * function, not a logic difference; game/UpdateHitReactionMovementState.c's own sibling
 * call site regressed slightly when tried the same way, so it was kept
 * on its own local extern instead - see that file's own comment).
 *
 * 2026-09-18: fixed a real dropped-args bug found via
 * tools/scan_scattered_externs.py's sibling-disagreement report: this
 * file's own `TestVerticalProbeVsActor(...)` call carried 2 extra
 * trailing float args (`sp1CVec.z, sp1CVec.x`) that the real 5-arg
 * function (game/TestVerticalProbeVsActor.c) never reads -
 * confirmed dead-weight by ground-truth disasm at this exact call site
 * (retail only ever sets up r3-r6/f1 before the `bl`, never f2/f3) and by
 * game/FindGroundHeight.c's own already-correct 5-arg call/comment. Dropped
 * the 2 extra args, removing 2 real extra instructions (lfs f3/f2) this
 * port was generating that retail never had.
 */
void UpdateCorridorFallbackSearchMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    s32 atEnd = 0;
    u8 *node;
    Vec sp64;

    *(s32 *) (obj + 0x1C) = 0;
    *(s32 *) (obj + 8) = 0;
    *(void **) (obj + 4) = NULL;

    {
        u8 *track = *(u8 **) (obj + 0x110);
        u8 *trackDesc = *(u8 **) (track + 0x78);
        u16 cursor = *(u16 *) (track + 0x7E);
        s32 count = *(s32 *) (trackDesc + 8);
        u8 *nodeArr = *(u8 **) (trackDesc + 0x14);

        if ((s32) cursor >= count) {
            atEnd = 1;
            node = nodeArr + (count - 1) * 0xC;
        } else {
            *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
            node = nodeArr + cursor * 0xC;

            if (*(s32 *) (obj + 0) & 4) {
                if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                    *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                }
            }

            {
                Vec delta;
                SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
                if (NormalizeVec3(&delta) > lbl_8029CB08) {
                    *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                    *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                    *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                }
            }
            SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / farg0);
        }
    }

    sp64 = *(Vec *) node;

    if (atEnd) {
        f32 dot;

        *(Vec *) (self + 0x38) = sp64;

        dot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
        if (dot > lbl_8029CB1C) {
            *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
            *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
            *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
        } else if (dot < lbl_8029CB20) {
            *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
        }

        *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
        *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
        *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;

        CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
        NormalizeVec3(self + 0x44);
        CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
        NormalizeVec3(self + 0x5C);

        FireActorMovementEvent(arg0, 0xF); return;
    }

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 4) {
            u8 *track = *(u8 **) (obj + 0x110);
            if (*(u16 *) (track + 0x7E) >= *(s16 *) (track + 0x7C)) {
                *(s32 *) (obj + 0) = (flags & ~4) | 1;
                *(u8 *) (obj + 0x7A) = 0xD;
            }
        }
    }

    *(Vec *) (self + 0x38) = sp64;

    {
        Vec sp170; /* GetAttachPointPositions's own out-record; reused below as the tangent-rotate's own dst and then as AxisAngleToMtx44's own axis-angle input - genuinely one persistent buffer in retail, not 3 separate locals */
        Vec basis; /* sp188 */
        Vec delta; /* sp17c */

        GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &sp170, 0);
        ComputeNormalizedDelta(&basis, &sp170, &delta);

        SubVec(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
        if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
            Mtx44 mtx;

            CrossVec(&basis, &delta, &sp170);
            NormalizeVec3(&sp170);
            {
                f32 dot = DotVec(&basis, &delta);
                f32 angle = GetReflectionAngle(dot);
                AxisAngleToMtx44(mtx, &sp170, angle);
            }
            TransformAndNormalizeVectors(mtx, self + 0x44, self + 0x44, 3);
        }
    }

    {
        s32 code = FindGroundHeight(arg0, arg1, 0);
        switch (code) {
        case 3:
            FireActorMovementEvent(arg0, 0xF); return;
        case 4:
            if (*(s32 *) (obj + 0xBC) == 0x14) {
                FireActorMovementEvent(arg0, 0x12); return;
            }
            /* fallthrough */
        case 2:
            FireActorMovementEvent(arg0, 0x11); return;
        default:
        case -1: {
            void *hitNode = NULL;

            {
                s32 flags2 = *(s32 *) (obj + 0);
                EnsureProbeOffset((Actor *) arg0, obj);
            }
            {
                Vec spCVec, sp40Vec;

                AddVec(&sp40Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec(&spCVec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                if (FindNodeHitBySweep((Actor *) arg0, (Actor **) &spCVec, &spCVec, &sp40Vec, *(f32 *) (obj + 0x80)) != 0) {
                    void *hit = *(void **) &spCVec;
                    u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = DispatchActorHit(hit, self, self + 0x38);
                        u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = hit;
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(hit, self, self + 0x38);
                        hitNode = hit;
                        break;
                    default:
                        hitNode = hit;
                        break;
                    }
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = 0;

                if (state == 8 || state == 7) {
                    skip = 1;
                }

                if (!skip) {
                    if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x104) {
                        *(void **) (obj + 4) = hitNode;

                        {
                            s32 flags2 = *(s32 *) (obj + 0);
                            EnsureProbeOffset((Actor *) arg0, obj);
                        }
                        {
                            Vec sp58Vec, sp64Vec;

                            AddVec(&sp64Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                            AddVec(&sp58Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));
                            if (PushSweepEndOutOfNode(hitNode, arg0, &sp58Vec, &sp64Vec, *(f32 *) (obj + 0x80)) != 0) {
                                SubVec((Vec *) (self + 0x38), &sp64Vec, (Vec *) (obj + 0x104));
                            }
                        }
                        FireActorMovementEvent(arg0, 0x17); return;
                    }
                    goto search_nearby;
                }
                goto search_nearby;
            }

        search_nearby : {
                u8 *track = *(u8 **) (obj + 0x110);
                u16 cursor = *(u16 *) (track + 0x7E);
                u16 count = *(u16 *) (track + 0x80);
                s32 last = cursor + 0x18;
                void *matched = NULL;

                if (last >= (s32) count) {
                    last = count - 1;
                }

                for (; (s32) cursor <= last; cursor++) {
                    void *candidate = GetIndexedElement(*(void **) (track + 0x78), cursor);

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        EnsureProbeOffset((Actor *) arg0, obj);
                    }
                    {
                        Vec sp28Vec;
                        AddVec(&sp28Vec, (Vec *) (obj + 0x104), (Vec *) candidate);

                        {
                            void *n = *(void **) ((u8 *) candidate + 0x90);
                            for (; n != NULL; n = *(void **) ((u8 *) n + 0x1C)) {
                                if ((*(s32 *) ((u8 *) n + 0x10) & 4) &&
                                    TestPointVsActor(arg0, n, &sp28Vec, *(f32 *) (obj + 0x80)) != 0) {
                                    matched = n;
                                    goto found_match;
                                }
                            }
                        }
                    }
                }
            found_match:
                hitNode = matched;
            }

            if (hitNode != NULL) {
                *(void **) (obj + 4) = hitNode;

                if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x400000) {
                    u8 *track = *(u8 **) (obj + 0x110);
                    u16 cursor = *(u16 *) (track + 0x7E);
                    u16 count = *(u16 *) (track + 0x80);
                    s32 idx = cursor + 0x18;
                    void *candidate;
                    s32 probeResult;

                    if (idx >= (s32) count) {
                        idx = count - 1;
                    }
                    candidate = GetIndexedElement(*(void **) (track + 0x78), idx);

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        EnsureProbeOffset((Actor *) arg0, obj);
                    }

                    {
                        Vec sp10Vec, sp1CVec;

                        AddVec(&sp1CVec, (Vec *) (obj + 0x104), (Vec *) candidate);
                        probeResult = TestVerticalProbeVsActor(hitNode, arg0, &sp1CVec.x, &sp10Vec.x, lbl_8029CAE4);
                    }

                    if (probeResult != 0) {
                        f32 dot2 = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                        if (dot2 > lbl_8029CB1C) {
                            *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                            *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                            *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                        } else if (dot2 < lbl_8029CB20) {
                            *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                        }
                        *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
                        *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
                        *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;
                        CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                        NormalizeVec3(self + 0x44);
                        CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                        NormalizeVec3(self + 0x5C);
                        FireActorMovementEvent(arg0, 0xE); return;
                    }

                    {
                        s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);
                        if (r != 2) {
                            return;
                        }
                        FireActorMovementEvent(arg0, 0x10); return;
                    }
                }

                if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x200004) {
                    switch (fn_8001267C(arg0, arg1, 0x18, &sp64, 0)) {
                    case 1:
                        FireActorMovementEvent(arg0, 0xE);
                        return;
                    case 2:
                        FireActorMovementEvent(arg0, 0x10);
                        return;
                    default:
                        return;
                    }
                }
                return;
            }

            switch (fn_8001267C(arg0, arg1, 0x18, &sp64, 0)) {
            case 2:
            event_10:
                FireActorMovementEvent(arg0, 0x10);
                return;
            case 3: {
                f32 best;
                void *actorNode;
                void *found = NULL;
                OctreeNode *list;

                if (GroundHeightAbove(&sp64, &best) && best < *(f32 *) (self + 0x3C)) {
                    goto event_10;
                }

                actorNode = g_scene->field0x1C;
                list = CollectLeavesInBox(actorNode, (Vec *) (self + 0x38), (Vec *) &sp64);
                if (list != NULL) {
                    found = FindNearestFaceInLeaves(actorNode, list, &sp64, NULL);
                }

                if (found != NULL) {
                    if ((*(u16 *) ((u8 *) actorNode + 0x370) & 0xFF00) == 0xB00) {
                        return;
                    }
                    if (*(f32 *) ((u8 *) found + 4) < lbl_8029CB74) {
                        s32 x = *(s32 *) found;
                        s32 z = *(s32 *) ((u8 *) found + 8);
                        *(s32 *) (obj + 0x60) = x;
                        *(f32 *) (obj + 0x64) = *(f32 *) ((u8 *) found + 4);
                        *(s32 *) (obj + 0x68) = z;
                        *(void **) (obj + 4) = NULL;
                        FireActorMovementEvent(arg0, 0x17);
                        return;
                    }
                }
                break;
            }
            case 1:
                break;
            default:
                return;
            }

            {
                f32 dot3 = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                if (dot3 > lbl_8029CB1C) {
                    *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                    *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                    *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                } else if (dot3 < lbl_8029CB20) {
                    *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                }
                *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
                *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
                *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;
                CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                NormalizeVec3(self + 0x44);
                CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                NormalizeVec3(self + 0x5C);
                FireActorMovementEvent(arg0, 0xE);
                return;
            }
        }
        }
    }
}

/**
 * @note Address: 0x8001EF20
 * @note Size: 0xB4C
 * @note Match: 91.26% (fuzzy)
 *
 * "Hit reaction" state handler for this cluster - unlike its siblings
 * (game/UpdateGroundLedgeProbeMovementState.c/UpdateCorridorGroundNormalMovementState.c/UpdateCorridorFallbackSearchMovementState.c), this one never
 * probes the ground/ledge search helpers directly; it instead dispatches
 * on the movement record's own `+0xBC` sub-state:
 * - 0: waits for `+0x10` (an accumulated timer) to reach `+0x14`, then
 *   ends the reaction (SwitchAnimChannel(0x17)), clears the corridor-follow
 *   flag bits, and spawns a fade-out trail marker from the corridor's
 *   own `+0x110` marker record (same SimulateProjectileLanding/CollectSweepHits shape as
 *   game/DrawChampionAimRibbon.c's own trail-ribbon spawn).
 * - 5 or 23: once `+0xB8` clears a threshold, advances the corridor
 *   cursor (same `+0x110` track descriptor as this cluster's other
 *   members) and either searches nearby track nodes for a hit reaction
 *   partner (`GetIndexedElement` + `TestPointVsActor`/
 *   `TestVerticalProbeVsActor`, same shape as
 *   game/UpdateCorridorFallbackSearchMovementState.c's own fallback search) or, once no partner is
 *   found, ticks a marker record (GetAttachPointPositions/ComputeNormalizedDelta) and - once
 *   `+0x3c` clears `+0xF0` - finishes the hit reaction on the cached
 *   `+4` hit node (PlaySfxAtPositionB/FinishHitReaction),
 *   bumping the current save slot's own hit-reaction counter
 *   (`+0x8E`, capped at 0x32) and firing `UnlockBottleCap(0x12)` once it
 *   saturates.
 * - default: re-derives the actor's own lean/normal fields via
 *   CrossVec, an independent copy of the same computation game/UpdateCorridorGroundNormalMovementState.c/
 *   UpdateCorridorFallbackSearchMovementState.c already have.
 *
 * At the very end, unconditionally forwards the movement record's own
 * cached `+4` hit node to fn_8004D4B8 if it's still a live "kind 12,
 * sub 3" node and the `+0x10` "already forwarded" flag isn't set yet.
 *
 * NonMatching first pass, 74.8% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateHitReactionMovementState.s) via m2c plus a full manual
 * disasm read; not byte-tuned given the function's size - see
 * game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * expected.
 *
 * 2026-09-10: fixed a real K&R-short-call bug (same as game/UpdateCorridorFallbackSearchMovementState.c,
 * see its own comment for the full account) at both of this file's own
 * `AxisAngleToMtx44` call sites - each was missing its real 3rd argument
 * (`angle`), silently relying on register-liveness for it; fixed to
 * capture `GetReflectionAngle()`'s own return value and forward it explicitly.
 *
 * 2026-09-18: `GetReflectionAngle` is a real 1-arg function
 * (game/GetReflectionAngle.c) - both of this file's 2 call sites had
 * their own already-computed `dot` local sitting right there, silenced
 * with `(void) dot;` instead of being forwarded. Fixed both.
 *
 * 2026-09-18: fixed the same dropped-args bug as
 * game/UpdateCorridorFallbackSearchMovementState.c's own 2026-09-18 fix
 * (see its comment for the full ground-truth-disasm account): this
 * file's own `TestVerticalProbeVsActor(...)` call carried 2 dead
 * extra trailing float args the real 5-arg function never reads. Dropped
 * them.
 */
void UpdateHitReactionMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *obj = (u8 *) arg1;
    void *cachedHit = *(void **) (obj + 4);
    u8 *self = (u8 *) arg0;

    *(s32 *) (obj + 0x1C) = 0;
    *(s32 *) (obj + 8) = 0;
    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x810;
        }
    }

    switch (*(s32 *) (obj + 0xBC)) {
    case 0:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        *(f32 *) (obj + 0x10) = *(f32 *) (obj + 0x10) + farg0;
        if (*(f32 *) (obj + 0x10) >= *(f32 *) (obj + 0x14)) {
            MotionSweep *marker;

            SwitchAnimChannel(arg0, 0x17);
            *(s32 *) (obj + 0) &= ~3;

            marker = *(MotionSweep **) (obj + 0x110);
            {
                *(Vec *) (obj + 0xF8) = marker->anchor;

                if (SimulateProjectileLanding(marker, &marker->landing, 0) == 0) {
                    SwitchAnimChannel(arg0, 4);
                } else {
                    CollectSweepHits(marker);
                }
            }
            marker->unk7E = 0;
            *(s32 *) (obj + 0) |= 0x40000004;
        }
        break;

    case 5:
    case 23:
        if (*(u32 *) (obj + 0xB8) >= 0xE9U) {
            s32 atEnd;
            u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);
            Vec nodePos = *(Vec *) node;
            void *hitNode = NULL;

            *(Vec *) (self + 0x38) = nodePos;

            {
                s32 flags2 = *(s32 *) (obj + 0);
                EnsureProbeOffset((Actor *) arg0, obj);
            }

            {
                Vec sp8Vec, sp48Vec;

                AddVec(&sp8Vec, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                AddVec(&sp48Vec, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

                if (FindNodeHitBySweep((Actor *) arg0, (Actor **) &sp8Vec, &sp48Vec, &sp8Vec, *(f32 *) (obj + 0x80)) != 0) {
                    void *hit = *(void **) &sp8Vec;
                    u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = DispatchActorHit(hit, self, &nodePos);
                        u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = hit;
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(hit, self, &nodePos);
                        hitNode = hit;
                        break;
                    default:
                        hitNode = hit;
                        break;
                    }
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = 0;

                if (state == 8 || state == 7) {
                    skip = 1;
                }

                if (!skip && hitNode == *(void **) (obj + 4)
                    && *(u8 *) ((u8 *) hitNode + 0x16) == 0xC
                    && *(u8 *) ((u8 *) hitNode + 0x17) == 3) {
finish_hit_reaction:
                    hitNode = *(void **) (obj + 4);
                    PlaySfxAtPositionB(0x159, (u8 *) hitNode + 0x38, 100.0f);
                    FinishHitReaction((Actor *) hitNode);
                    {
                        u16 count4 = *(u16 *) ((u8 *) g_currentSaveSlot + 0x8E);
                        if (count4 < 0x32U) {
                            *(u16 *) ((u8 *) g_currentSaveSlot + 0x8E) = (u16) (count4 + 1);
                            if (*(u16 *) ((u8 *) g_currentSaveSlot + 0x8E) >= 0x32U) {
                                UnlockBottleCap(0x12);
                            }
                        }
                    }
                    *(void **) (obj + 4) = NULL;
                    if (*(f32 *) (self + 0x3C) > *(f32 *) (obj + 0xF0)) {
                        *(s32 *) (obj + 0) |= 4;
                        *(u8 *) (obj + 0x7A) = 0xC;
                    } else {
                        *(s32 *) (obj + 0) |= 1;
                        *(u8 *) (obj + 0x7A) = 0xD;
                    }
                    *(s32 *) (obj + 0) |= 0x10;
                    *(s32 *) (obj + 0xBC) = 5;
                }
            } else {
                u8 *track2 = *(u8 **) (obj + 0x110);
                u16 cursor2 = *(u16 *) (track2 + 0x7E);
                u16 count2 = *(u16 *) (track2 + 0x80);
                s32 last = cursor2 + 0x18;
                void *matched = NULL;

                if (last >= (s32) count2) {
                    last = count2 - 1;
                }

                for (; (s32) cursor2 <= last; cursor2++) {
                    void *candidate = GetIndexedElement(*(void **) (track2 + 0x78), cursor2);

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        EnsureProbeOffset((Actor *) arg0, obj);
                    }
                    {
                        Vec sp30Vec;
                        AddVec(&sp30Vec, (Vec *) (obj + 0x104), (Vec *) candidate);
                        {
                            void *n = *(void **) ((u8 *) candidate + 0x90);
                            for (; n != NULL; n = *(void **) ((u8 *) n + 0x1C)) {
                                if ((*(s32 *) ((u8 *) n + 0x10) & 4) &&
                                    TestPointVsActor(arg0, n, &sp30Vec, *(f32 *) (obj + 0x80)) != 0) {
                                    matched = n;
                                    goto found_partner;
                                }
                            }
                        }
                    }
                }
            found_partner:
                hitNode = matched;

                if (hitNode != NULL) {
                    if (hitNode != *(void **) (obj + 4) && (*(s32 *) ((u8 *) hitNode + 0x10) & 0x100)) {
                        u8 *track3 = *(u8 **) (obj + 0x110);
                        u16 cursor3 = *(u16 *) (track3 + 0x7E);
                        u16 count3 = *(u16 *) (track3 + 0x80);
                        s32 idx = cursor3 + 0x18;
                        void *candidate2;
                        s32 probeResult;

                        if (idx >= (s32) count3) {
                            idx = count3 - 1;
                        }
                        candidate2 = GetIndexedElement(*(void **) (track3 + 0x78), idx);

                        {
                            s32 flags2 = *(s32 *) (obj + 0);
                            EnsureProbeOffset((Actor *) arg0, obj);
                        }
                        {
                            Vec sp18Vec, sp24Vec;
                            AddVec(&sp24Vec, (Vec *) (obj + 0x104), (Vec *) candidate2);
                            probeResult = TestVerticalProbeVsActor(hitNode, arg0, &sp24Vec.x, &sp18Vec.x, lbl_8029CAE4);
                        }

                        if (probeResult != 0) {
                            f32 dot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                            if (dot > lbl_8029CB1C) {
                                *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                                *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                                *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                            } else if (dot < lbl_8029CB20) {
                                *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                            }
                            *(s32 *) (self + 0x50) = *(s32 *) (&g_unitAxes[1]);
                            *(s32 *) (self + 0x54) = *(s32 *) &g_unitAxes[1].y;
                            *(s32 *) (self + 0x58) = *(s32 *) &g_unitAxes[1].z;
                            CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                            NormalizeVec3(self + 0x44);
                            CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                            NormalizeVec3(self + 0x5C);
                            FireActorMovementEvent(arg0, 0xE);
                        }
                    }
                } else {
                    Vec sp190;
                    Vec basis;
                    Vec delta;

                    GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &sp190, 0);
                    ComputeNormalizedDelta(&basis, &sp190, &delta);

                    SubVec(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                    if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
                        Mtx44 mtx4;
                        CrossVec(&basis, &delta, &sp190);
                        NormalizeVec3(&sp190);
                        {
                            f32 dot = DotVec(&basis, &delta);
                            f32 angle = GetReflectionAngle(dot);
                            AxisAngleToMtx44(mtx4, &sp190, angle);
                        }
                        TransformAndNormalizeVectors(mtx4, self + 0x44, self + 0x44, 3);
                    }

                    if (*(f32 *) (self + 0x3C) < *(f32 *) (obj + 0xF0)) {
                        hitNode = *(void **) (obj + 4);
                        if (hitNode != NULL) {
                            goto finish_hit_reaction;
                        }
                    }
                }
            }
        }
        break;

    default:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        if (*(u32 *) (obj + 0xB8) >= 0xD8U) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            u8 *node;

            *(s32 *) (obj + 0) |= 0x40000000;

            if ((s32) cursor >= count) {
                node = nodeArr + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
                node = nodeArr + cursor * 0xC;

                if (*(s32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                    }
                }
                {
                    Vec delta;
                    SubVecXZ(&delta, (Vec *) node, (Vec *) (obj + 0xEC));
                    if (NormalizeVec3(&delta) > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta.x;
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta.y;
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta.z;
                    }
                }
                SubScaleVec((Vec *) (obj + 0xAC), (Vec *) node, (Vec *) (obj + 0xEC), lbl_8029CAE4 / farg0);
            }

            *(s32 *) (self + 0x38) = *(s32 *) (node + 0);
            *(f32 *) (self + 0x3C) = *(f32 *) (node + 4);
            *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

            {
                Vec sp190b;
                Vec basis;
                Vec delta;

                GetAttachPointPositions((Actor *) arg0, 2, g_trackSegmentPoints, &sp190b, 0);
                ComputeNormalizedDelta(&basis, &sp190b, &delta);

                SubVec(&delta, (Vec *) (self + 0x38), (Vec *) (obj + 0xEC));
                if (!(NormalizeVec3(&delta) < lbl_8029CB08)) {
                    Mtx44 mtx5;
                    CrossVec(&basis, &delta, &sp190b);
                    NormalizeVec3(&sp190b);
                    {
                        f32 dot = DotVec(&basis, &delta);
                        f32 angle = GetReflectionAngle(dot);
                        AxisAngleToMtx44(mtx5, &sp190b, angle);
                    }
                    TransformAndNormalizeVectors(mtx5, self + 0x44, self + 0x44, 3);
                }
            }
        }
        break;
    }

    if (*(u8 *) (obj + 0x7A) != 0x1F && !(*(s32 *) (obj + 0) & 0x10)
        && cachedHit != NULL
        && *(u8 *) ((u8 *) cachedHit + 0x16) == 0xC
        && *(u8 *) ((u8 *) cachedHit + 0x17) == 3) {
        fn_8004D4B8(cachedHit);
    }
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x8001FA6C
 * @note Size: 0x6C8
 * @note Match: 88.09% (fuzzy)
 *
 * The corridor-follow movement state used past frame 0xD8 (obj->0xB8), the
 * sibling of UpdateCorridorFollowQuickMovementState that plays one of two entry sounds (0x14A/0x14B,
 * by the movement kind in obj->0x78). Past the threshold it re-seeks the
 * track cursor on the first frame, walks the track one step, turns the
 * heading onto the motion, hands off to event 0xC from 0xE9 on,
 * and then lets the ground classifier (FindGroundHeightWithOctree) decide: result 5 starts
 * the landing event 0x17 at the classifier's hit position, any other
 * non-negative result lifts the actor to the height it found. Before the
 * threshold it blends the position along the basis vector and creeps the
 * cursor forward while the next node is closer. Both paths end in the shared
 * probe sweep.
 */
void UpdateCorridorFollowQuickSoundMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if ((u32) *(u32 *) (obj + 0xB8) >= 0xD8U) {
        if (*(s32 *) (obj + 0) & 0x800) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            s32 idx = *(u16 *) (track + 0x7e);
            u8 *node = *(u8 **) (trackDesc + 0x14) + idx * 0xC;
            s32 bestIdx = -1;
            f32 bestDist = lbl_8029CAE0;
            f32 y = *(f32 *) (self + 0x3c);
            f32 bound;

            *(s32 *) (obj + 0) &= ~0x800;

            while ((bound = *(f32 *) (node + 4) - y) < lbl_8029CAD4) {
                if (bound >= bestDist) {
                    bestIdx = idx;
                    bestDist = bound;
                }
                idx += 4;
                node += 0x30;
                if (idx >= (s32) *(u16 *) (track + 0x80)) {
                    if (bestIdx >= 0) {
                        idx = bestIdx;
                    }
                    break;
                }
            }
            *(u16 *) (track + 0x7e) = (u16) idx;

            PlaySfxAtPositionB((*(u16 *) (obj + 0x78) == 7) + 0x14A, self + 0x38, lbl_8029CB0C);
        }

        {
            s32 atEnd;
            u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

            *(Vec *) (self + 0x38) = *(Vec *) node;
            AlignActorToMotion((Actor *) arg0, obj);
        }

        if ((u32) *(u32 *) (obj + 0xB8) >= 0xE9U) {
            FireActorMovementEvent(arg0, 0xC);
        }

        {
            f32 hit[3];
            s32 result = FindGroundHeightWithOctree(self, obj, hit, NULL);

            if (result == 5) {
                *(Vec *) (obj + 0x60) = *lbl_8029C088;
                *(s32 *) (obj + 4) = 0;
                FireActorMovementEvent(arg0, 0x17);
            } else if (result >= 0) {
                *(f32 *) (self + 0x3c) = hit[0] + *(f32 *) (obj + 0x9c);
            }
        }
    } else {
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));

        {
            u8 *track = *(u8 **) (obj + 0x110);
            u16 cursor = *(u16 *) (track + 0x7e);
            u16 count = *(u16 *) (track + 0x80);
            u8 *cand = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
            s32 idx = cursor;

            if (cursor < count) {
                f32 best = lbl_8029CB04;
                s32 remain = count - cursor;

                do {
                    f32 dx = *(f32 *) (cand + 0) - *(f32 *) (self + 0x38);
                    f32 dz = *(f32 *) (cand + 8) - *(f32 *) (self + 0x40);
                    f32 distSq = dx * dx + dz * dz;

                    if (distSq >= best) {
                        break;
                    }
                    best = distSq;
                    idx++;
                    remain--;
                } while (remain != 0);
            }

            idx--;
            if (idx > (s32) *(u16 *) (track + 0x7e)) {
                *(u16 *) (track + 0x7e) = (u16) idx;
            }
        }
    }

    ActorProbeTail((Actor *) arg0, obj);
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x80020134
 * @note Size: 0x740
 * @note Match: 93.75% (fuzzy)
 *
 * One of a cluster of near-identical per-actor "follow a corridor of
 * waypoint nodes" movement-state handlers occupying this whole
 * previously-unclaimed 0x800114F4-0x80021000 span (siblings include
 * UpdateYBlendMovementState, UpdateYWindowMovementState, UpdateSwingRotationMovementState, UpdateCorridorFollowVariantMovementState, etc - all share
 * the same FindFirstGroundHit "classify against a movement band" call, the
 * same `arg1->0x104` BuildNodeLocalToWorldMtx+RotatePoint dance, and the
 * same FindNodeHitBySweep/PushSweepEndOutOfNode collision-dispatch tail). `arg0` is the
 * actor being moved, `arg1` a per-actor movement record (flags @0x0,
 * cached position @0x38/0x3c/0x40, corridor cursor @0x7e, target anchor
 * @0xec/0xf0/0xf4, rotated offset @0x104/0x108/0x10c, spawned-marker
 * list head @0x110), `farg0` the frame delta time.
 *
 * Ticks the keyframe/anim clock (AdvanceAnimTimerAndEvaluate), then uses FindFirstGroundHit
 * twice to classify the actor's cached X position against the level's
 * current movement band; if either call rejects it (return 0, or the
 * band record's own node doesn't have flag bit 0x1000 set) or the
 * classified boundary is below the actor's cached Y, forwards entirely
 * to UpdateCorridorFallbackSearchMovementState instead. Otherwise walks `arg1`'s own corridor-node
 * array (via its `+0x78` track descriptor's count/array fields) one
 * step per call, using its own `+0x7e` cursor: at the last node, spawns
 * a fade-out "trail marker" record (SimulateProjectileLanding/CollectSweepHits, same
 * record shape as game/DrawChampionAimRibbon.c's own trail-ribbon spawn) and
 * signals a state advance; otherwise re-derives a "remaining distance"
 * unit vector (NormalizeVec3) and a `lbl_8029CAE4/dt`-scaled delta into
 * `arg1->0xac/0xb0/0xb4`, then dispatches the corresponding collision
 * probe (FindNodeHitBySweep, with a second PushSweepEndOutOfNode refinement against any
 * hit node) that rotates `arg1->0x104` into world space first.
 *
 * `FindFirstGroundHit`'s own `out` argument is a pointer into the MIDDLE of a
 * caller-owned record - confirmed because the SAME physical stack words
 * are read at both a NEGATIVE offset (relative to the first call's own
 * `out`) and a POSITIVE offset (relative to the second call's `out`) a
 * few instructions later. Modeled here as one flat `st` scratch buffer
 * addressed by literal stack offset (matching retail's own layout
 * exactly) rather than inventing separate named locals, since the real
 * struct shape isn't independently confirmed and a named split would
 * either lose or fabricate that aliasing.
 *
 * NonMatching first pass: every field offset, branch, and call argument
 * (including the register-resident float args to FindNodeHitBySweep/
 * PushSweepEndOutOfNode) cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s).
 */
void UpdateCorridorFollowMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u8 st[0x40];
    GroundProbe probe;
    GroundProbe floorProbe;
    GroundProbe landingProbe;
    s32 band;
    f32 bound;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    probe.pos = *(Vec *) (self + 0x38);
    band = FindFirstGroundHit(&probe);
    if (band == 0 || !(probe.platformNode->flags & 0x1000)) {
        goto fallback;
    }

    bound = FloorBoundAt(&floorProbe, (Vec *) (self + 0x38));

    if (bound < *(f32 *) (self + 0x3c)) {
        goto fallback;
    }

    {
        s32 atEnd;
        u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

        *(Vec *) (self + 0x38) = *(Vec *) node;

        if (atEnd) {
            /* Both sub-paths below fall through into the SAME "build and
             * spawn the trail marker" tail (real disasm: the counter>4
             * path's FireActorMovementEvent(0xE) is immediately followed by an
             * unconditional branch INTO the MTRandomFloat/marker-build
             * code, not a separate exit) - only the extra 0x14D/0xF4
             * events and the GetStickWorldDirection-vs-RotYToMtx44 reflect step are
             * skipped when the counter overflows. */
            u8 counter = *(u8 *) (obj + 0x7e) + 1;
            Mtx44 rotMtx;
            f32 angle;
            MotionSweep *marker;

            *(u8 *) (obj + 0x7e) = counter;

            if (counter > 4U) {
                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x20;
                PlaySfxAtPositionB(0x118, self + 0x38, 100.0f);
                FireActorMovementEvent(arg0, 0xE);
            } else {
                s32 vecOut[3];

                PlaySfxAtPositionB(0x14D, self + 0x38, 100.0f);
                PlaySfxAtPositionB(0xF4, self + 0x38, 100.0f);
                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                if (GetStickWorldDirection((Vec *) vecOut) != 0) {
                    *(s32 *) (obj + 0xf8) = vecOut[0];
                    *(s32 *) (obj + 0xfc) = vecOut[1];
                    *(s32 *) (obj + 0x100) = vecOut[2];
                } else {
                    RotYToMtx44(rotMtx, lbl_8029CB7C * (MTRandomFloat() - lbl_8029CAE8));
                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                }
            }

            bound = FloorBoundAt(&landingProbe, (Vec *) (self + 0x38));
            if (*(f32 *) (self + 0x3c) < bound) {
                *(f32 *) (self + 0x3c) = bound;
            }

            angle = MTRandomFloat();
            marker = *(MotionSweep **) (obj + 0x110);
            marker->angle = lbl_8029CB38;
            marker->speed = CalcProjectileSpeed(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
            marker->anchor = *(Vec *) (obj + 0xf8);
            marker->origin = *(Vec *) (self + 0x38);
            marker->sideAccel = lbl_8029CAD4;

            if (SimulateProjectileLanding(marker, &marker->landing, 0) != 0) {
                CollectSweepHits(marker);
                marker->unk7E = 0;

                FireActorMovementEvent(arg0, 0xB);
                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                    StartActorEvent(g_scene->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                }
                {
                    u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                    s8 idx = *(s8 *) (slot + 0x91);
                    if (idx >= 0) {
                        InitRumbleChannelPattern(g_padRumbleChannels, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                    }
                }
            }
        } else {
            ActorProbeTail((Actor *) arg0, obj);
        }
    }

    return;

fallback:
    UpdateCorridorFallbackSearchMovementState(arg0, arg1, farg0);
}

/**
 * @note Address: 0x80020874
 * @note Size: 0x704
 * @note Match: 86.69% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState (same "follow a corridor of waypoint nodes"
 * cluster filling this whole 0x800114F4-0x80021000 span) - shares its
 * exact collision-dispatch tail (the `arg1->0x0` bit-0x2000 gate,
 * midpoint+BuildNodeLocalToWorldMtx+RotatePoint dance, and
 * FindNodeHitBySweep/PushSweepEndOutOfNode dispatch) verbatim.
 *
 * Branches on `arg1->0xb8` (a frame/phase counter): below 0x50c, blends
 * the actor's own cached position with 2 weighted vectors
 * (`self->0x50.../0x5c...` scaled by `obj->0xa4`/`obj->0xa8`) via
 * RefineActorGroundY, then re-scans forward from the corridor cursor for the
 * closest node (bounded by a `bdnz` bounded search) and advances the
 * cursor if it improved. At/above 0x50c: if flag bit 0x800 is set,
 * scans forward from the cursor for the last node whose Y is still
 * within `lbl_8029CAD4` of self's own Y (tracking the closest
 * non-qualifying one as a fallback), storing the result back as the
 * new cursor; then does the SAME "advance to the next corridor node,
 * normalize the remaining delta, scale by `lbl_8029CAE4/dt`" step as
 * UpdateCorridorFollowMovementState's own corridor-advance block. Also computes (via
 * GetAttachPointPositions/ComputeNormalizedDelta, both out of this pass's scope) a
 * rotation axis as the cross product of 2 opaque outputs, and if
 * its dot with the corridor delta clears `lbl_8029CB08`, builds a
 * rotation matrix from that axis (AxisAngleToMtx44) and applies it to
 * `self->0x44` (TransformAndNormalizeVectors) - real purpose of this
 * cross-product/rotation step not independently confirmed.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80020874_text.s).
 *
 * Was missing a whole branch (found via disasm re-check): once
 * `obj->0xb8 >= 0x580` (a THIRD threshold above the `>= 0x50c` one
 * already handled), calls `FireActorMovementEvent(self, 0xc)` then
 * `FindGroundHeightWithOctree(self, obj, &localVec, 0)` - if it returns 5, copies
 * the hit position `*lbl_8029C088` into `obj->0x60`, clears
 * `obj->0x4`, and dispatches event 0x17; if it returns >=0 (but not
 * 5), sets `self->0x3c = localVec[0] + obj->0x9c`. Retail falls
 * through from this block straight into the SAME blend code the
 * `< 0x50c` case uses (not a separate branch) - restructured the
 * `if/else` into 2 independent `if`s (`>= 0x50c` for the existing
 * content, `< 0x580` for the blend) to reproduce that fallthrough.
 * 65.04%->71.47% fuzzy.
 */
void UpdateCorridorFollowVariantMovementState(void *arg0, void *arg1, f32 farg0) {
    /* RefineActorGroundY's real confirmed canonical signature (game/RefineActorGroundY.h)
     * is 4-arg - this call site's own posZ/posX extras were a stale,
     * never-disasm-verified over-guess (this project's established
     * m2c live-register over-guessing bug class), dropped here. */
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if ((u32) *(u32 *) (obj + 0xB8) >= 0x50CU) {
        if (*(s32 *) (obj + 0) & 0x800) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            s32 idx = *(u16 *) (track + 0x7e);
            u8 *node = *(u8 **) (trackDesc + 0x14) + idx * 0xC;
            s32 bestIdx = -1;
            f32 bestDist = lbl_8029CAE0;
            f32 y = *(f32 *) (self + 0x3c);
            f32 bound;

            *(s32 *) (obj + 0) &= ~0x800;

            while ((bound = *(f32 *) (node + 4) - y) < lbl_8029CAD4) {
                if (bound >= bestDist) {
                    bestIdx = idx;
                    bestDist = bound;
                }
                idx += 4;
                node += 0x30;
                if (idx >= (s32) *(u16 *) (track + 0x80)) {
                    if (bestIdx >= 0) {
                        idx = bestIdx;
                    }
                    break;
                }
            }
            *(u16 *) (track + 0x7e) = (u16) idx;
        }

        {
            s32 atEnd;
            u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

            *(Vec *) (self + 0x38) = *(Vec *) node;

            AlignActorToTrackSegment((Actor *) arg0, obj);
        }

        if (*(u32 *) (obj + 0xB8) >= 0x580U) {
            f32 hit[3];
            s32 result;

            FireActorMovementEvent((Actor *) self, 0xc);
            result = FindGroundHeightWithOctree(self, obj, hit, NULL);

            if (result == 5) {
                *(Vec *) (obj + 0x60) = *lbl_8029C088;
                *(s32 *) (obj + 4) = 0;
                FireActorMovementEvent((Actor *) self, 0x17);
            } else if (result >= 0) {
                *(f32 *) (self + 0x3c) = hit[0] + *(f32 *) (obj + 0x9c);
            }
        }
    }
    if (*(u32 *) (obj + 0xB8) < 0x580U) {
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x50), *(f32 *) (obj + 0xa8), (Vec *) (self + 0x38));
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));
    }

    /* Shared by both branches above (retail falls straight through from
     * the arg1->0xb8<0x50c path into this same code, not a duplicate):
     * a `bdnz`-bounded search comparing SELF's own XZ position against
     * `arrBase[0]` (the corridor array's FIRST entry) REPEATEDLY -
     * confirmed via disasm the candidate pointer is never advanced
     * per-iteration, only the counted index is, so this can only ever
     * improve on its first iteration (once distSq stops improving
     * against that same fixed entry, the loop exits immediately). */
    {
        u8 *track = *(u8 **) (obj + 0x110);
        u16 cursor = *(u16 *) (track + 0x7e);
        u16 count = *(u16 *) (track + 0x80);
        u8 *cand = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
        s32 idx = cursor;

        if (cursor < count) {
            f32 best = lbl_8029CB04;
            s32 remain = count - cursor;

            do {
                f32 dx = *(f32 *) (cand + 0) - *(f32 *) (self + 0x38);
                f32 dz = *(f32 *) (cand + 8) - *(f32 *) (self + 0x40);
                f32 distSq = dx * dx + dz * dz;

                if (distSq >= best) {
                    break;
                }
                best = distSq;
                idx++;
                remain--;
            } while (remain != 0);
        }

        idx--;
        if (idx > (s32) *(u16 *) (track + 0x7e)) {
            *(u16 *) (track + 0x7e) = (u16) idx;
        }
    }

    EnsureProbeOffset((Actor *) arg0, obj);

    {
        u8 *hitNode = NULL;
        f32 vecB[3];
        u8 st[0x30];

        AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
        AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
        vecB[0] = *(f32 *) (st + 0x1c);
        vecB[1] = *(f32 *) (st + 0x20);
        vecB[2] = *(f32 *) (st + 0x24);

        if (FindNodeHitBySweep((Actor *) arg0, (Actor **) (st + 0x8), (Vec *) (st + 0x1c), (Vec *) (st + 0x10), *(f32 *) (obj + 0x80)) != 0) {
            u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

            switch (kind) {
            case 12: {
                s32 r = DispatchActorHit(*(void **) (st + 0x8), self, self + 0x38);
                u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                if (!((sub == 2 || sub == 0x13) && r == 2)) {
                    hitNode = *(u8 **) (st + 0x8);
                }
                break;
            }
            case 4:
                fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                hitNode = *(u8 **) (st + 0x8);
                break;
            default:
                hitNode = *(u8 **) (st + 0x8);
                break;
            }
        }

        if (hitNode != NULL) {
            u8 state = *(u8 *) (obj + 0x7a);
            s32 skip = 0;

            if (state == 8 || state == 7) {
                skip = 1;
            }

            if (!skip && ((*(u32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                *(void **) (obj + 4) = hitNode;

                EnsureProbeOffset((Actor *) arg0, obj);

                AddVec((Vec *) (st + 0x28), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                {
                    Vec vecC;

                    AddVec(&vecC, (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                    if (PushSweepEndOutOfNode((Actor *) hitNode, arg0, &vecC, (Vec *) (st + 0x28), *(f32 *) (obj + 0x80)) != 0) {
                        SubVec((Vec *) (self + 0x38), (Vec *) (st + 0x28), (Vec *) (obj + 0x104));
                    }
                }

                FireActorMovementEvent(arg0, 0x17);
            }
        }
    }
}

#pragma inline_max_size(10000)

#pragma inline_max_total_size(100000)

/**
 * @note Address: 0x80020F78
 * @note Size: 0x6A8
 * @note Match: 88.48% (fuzzy)
 *
 * The corridor-follow movement state used past frame 0xD8 (obj->0xB8), the
 * sibling of UpdateCorridorFollowDelayedMovementState without the entry sound. Past the threshold it
 * re-seeks the track cursor on the first frame, walks the track one step,
 * turns the heading onto the motion, hands off to event 0xC from 0x14D on,
 * and then lets the ground classifier (FindGroundHeightWithOctree) decide: result 5 starts
 * the landing event 0x17 at the classifier's hit position, any other
 * non-negative result lifts the actor to the height it found. Before the
 * threshold it blends the position along the basis vector and creeps the
 * cursor forward while the next node is closer. Both paths end in the shared
 * probe sweep.
 */
void UpdateCorridorFollowQuickMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if ((u32) *(u32 *) (obj + 0xB8) >= 0xD8U) {
        if (*(s32 *) (obj + 0) & 0x800) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            s32 idx = *(u16 *) (track + 0x7e);
            u8 *node = *(u8 **) (trackDesc + 0x14) + idx * 0xC;
            s32 bestIdx = -1;
            f32 bestDist = lbl_8029CAE0;
            f32 y = *(f32 *) (self + 0x3c);
            f32 bound;

            *(s32 *) (obj + 0) &= ~0x800;

            while ((bound = *(f32 *) (node + 4) - y) < lbl_8029CAD4) {
                if (bound >= bestDist) {
                    bestIdx = idx;
                    bestDist = bound;
                }
                idx += 4;
                node += 0x30;
                if (idx >= (s32) *(u16 *) (track + 0x80)) {
                    if (bestIdx >= 0) {
                        idx = bestIdx;
                    }
                    break;
                }
            }
            *(u16 *) (track + 0x7e) = (u16) idx;
        }

        {
            s32 atEnd;
            u8 *node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);

            *(Vec *) (self + 0x38) = *(Vec *) node;
            AlignActorToMotion((Actor *) arg0, obj);
        }

        if ((u32) *(u32 *) (obj + 0xB8) >= 0x14DU) {
            FireActorMovementEvent(arg0, 0xC);
        }

        {
            f32 hit[3];
            s32 result = FindGroundHeightWithOctree(self, obj, hit, NULL);

            if (result == 5) {
                *(Vec *) (obj + 0x60) = *lbl_8029C088;
                *(s32 *) (obj + 4) = 0;
                FireActorMovementEvent(arg0, 0x17);
            } else if (result >= 0) {
                *(f32 *) (self + 0x3c) = hit[0] + *(f32 *) (obj + 0x9c);
            }
        }
    } else {
        ScaleAddVec((Vec *) (self + 0x38), (Vec *) (self + 0x5c), *(f32 *) (obj + 0xa4), (Vec *) (self + 0x38));
        RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9c));

        {
            u8 *track = *(u8 **) (obj + 0x110);
            u16 cursor = *(u16 *) (track + 0x7e);
            u16 count = *(u16 *) (track + 0x80);
            u8 *cand = *(u8 **) (*(u8 **) (track + 0x78) + 0x14);
            s32 idx = cursor;

            if (cursor < count) {
                f32 best = lbl_8029CB04;
                s32 remain = count - cursor;

                do {
                    f32 dx = *(f32 *) (cand + 0) - *(f32 *) (self + 0x38);
                    f32 dz = *(f32 *) (cand + 8) - *(f32 *) (self + 0x40);
                    f32 distSq = dx * dx + dz * dz;

                    if (distSq >= best) {
                        break;
                    }
                    best = distSq;
                    idx++;
                    remain--;
                } while (remain != 0);
            }

            idx--;
            if (idx > (s32) *(u16 *) (track + 0x7e)) {
                *(u16 *) (track + 0x7e) = (u16) idx;
            }
        }
    }

    ActorProbeTail((Actor *) arg0, obj);
}

/* Real 3-arg signature (project-wide, see kero_ai_callback_misidentification /
 * this file's own commit history) - a genuine hidden 3rd float argument
 * some earlier callers still miss. */

/**
 * @note Address: 0x80021620
 * @note Size: 0x3F8
 * @note Match: 68.07% (fuzzy)
 *
 * Called from game/UpdateCorridorGroundNormalMovementState.c as
 * `fn_80021620(arg0, arg1, *(u16 *) (obj + 0x114))`. `obj->0x110` owns the
 * same `track` descriptor documented across this cluster's siblings.
 *
 * On entry, lazily marks the level's own per-message-channel record
 * (`g_levelData + g_levelData->0xe * 0xa0 + 0x14`) dirty once (`+0x70 != 3`
 * guard), and if `obj->0x118` names a valid, "ready" (`+0x1e != 0`)
 * message-texture-cache slot, folds `obj->0x118->0x27` into that slot's
 * own `+0x20` sub-record.
 *
 * Then gates on `g_levelData`'s own course-state flags (bit `0x00100000`
 * of `+4` is a hard "not yet" bail, `+4`'s bit `0x08000000` or `+0x29C`'s
 * "course state" `== 0xe` is another) before advancing `obj->0x44`'s own
 * retry counter and bailing once it reaches `obj->0x45`.
 *
 * Dispatches on `(state114 & 0xFF00)` (i.e. `state114`'s own upper byte):
 * most values are either a hard "not yet" (return 0) or gate on
 * `g_levelData`'s course-state again (course `0x10` for `0x700`/`0x300`,
 * `obj->0x44 == 1` for `0xa00`/`0x800`, a *2nd* `obj->0x44` retry-counter
 * advance for `0x100`) before falling into the shared body below; `0x8000`
 * instead just sets `g_levelData->4`'s bit `0x20` and bails; anything else
 * falls straight into the shared body (the real "default" case).
 *
 * Shared body: copies `actor`'s own position into `track->0x18/0x1c/0x20`,
 * scales `track->0` (a float) by 0.9/0.8/0.5 depending on `g_levelData`'s
 * own flags/course-state, resets `track->0x7e`/`0x8c`, copies `obj->0xf8/
 * 0xfc/0x100` into `track->0x24/0x28/0x2c`, then calls the still-unclaimed
 * `SimulateProjectileLanding(track, track+0x54, 0)`; on success (nonzero), runs an
 * XZ-distance check against `lbl_80168EE0[obj->0x78]`'s own threshold
 * field using `track->0x78`'s indexed array (bails if the distance from
 * the array's first to last element is too big), then `CollectSweepHits(track)`,
 * then walks `track->0x94` fixed-stride (0x14-byte) elements starting at
 * `track` itself looking for one with flag `0x800` set on its own `+0xa8`
 * ->`+0x10` word, re-checking the same distance threshold against that
 * element's own indexed array entry (bails on the first one exceeding it).
 * Either way (skipped or completed the walk), finally fires
 * `PlaySfxAtPositionB` (event 0x14b if `obj->0x78 == 7`, else
 * 0x14a) at `actor`'s own position and returns 1.
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/fn_80021620.s / the retail DOL directly).
 */
s32 fn_80021620(void *actor, void *obj, u16 state114) {
    MotionSweep *track = *(MotionSweep **) ((u8 *) obj + 0x110);

    {
        u8 *lvl = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xe)) * 0xa0 + 0x14;

        if (*(u8 *) (lvl + 0x70) != 3) {
            *(u8 *) (lvl + 0x67) = 3;

            if (*(void **) ((u8 *) obj + 0x118) != NULL) {
                void *ctx = *(void **) ((u8 *) obj + 0xd0);
                void *chain = *(void **) ((u8 *) ctx + 4);
                void *entry = *(void **) ((u8 *) chain + 8);
                u16 texId = *(u16 *) ((u8 *) entry + 0x2e);
                void *slot = GetTextureCacheSlot(g_renderState.texBindingCache, texId);

                if (slot != NULL && *(u8 *) ((u8 *) slot + 0x1e) != 0) {
                    void *field = *(void **) ((u8 *) obj + 0x118);
                    u16 sum = *(u8 *) ((u8 *) field + 0x27) + *(u16 *) ((u8 *) obj + 0xe0);
                    void *dst = *(void **) ((u8 *) slot + 0x20);
                    *(u16 *) ((u8 *) dst + 8) = sum;
                }
            }
        }
    }

    if (g_levelData->flags & 0x00100000) {
        return 0;
    }

    {
        s32 courseState = (g_levelData->flags & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29c);
        if (courseState == 0xe) {
            return 0;
        }
    }

    (*(u8 *) ((u8 *) obj + 0x44))++;
    if (*(u8 *) ((u8 *) obj + 0x44) >= *(u8 *) ((u8 *) obj + 0x45)) {
        return 0;
    }

    switch (state114 & 0xff00) {
    case 0x700:
    case 0x300: {
        s32 courseState = (g_levelData->flags & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29c);
        if (courseState != 0x10) {
            return 0;
        }
        break;
    }
    case 0x200:
        return 0;
    case 0x100:
        (*(u8 *) ((u8 *) obj + 0x44))++;
        if (*(u8 *) ((u8 *) obj + 0x44) >= *(u8 *) ((u8 *) obj + 0x45)) {
            return 0;
        }
        break;
    case 0x500:
    case 0x400:
    case 0x900:
        return 0;
    case 0xa00:
    case 0x800:
        if (*(u8 *) ((u8 *) obj + 0x44) != 1) {
            return 0;
        }
        break;
    case 0x8000:
        g_levelData->flags |= 0x20;
        return 0;
    default:
        break;
    }

    track->origin = *(Vec *) ((u8 *) actor + 0x38);

    if (g_levelData->flags & 1) {
        track->speed = track->speed * lbl_8029CB1C;
    } else {
        s32 courseState = (g_levelData->flags & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29c);
        if (courseState == 9) {
            track->speed = track->speed * lbl_8029CADC;
        } else {
            track->speed = track->speed * lbl_8029CAE8;
        }
    }

    track->unk7E = 0;
    track->sideAccel = lbl_8029CAD4;
    track->anchor = *(Vec *) ((u8 *) obj + 0xf8);

    if (SimulateProjectileLanding(track, &track->landing, 0) != 0) {
        u16 count = track->pathCount;
        void *arrBase;
        f32 *first;
        f32 *last;
        f32 delta[3];
        f32 dist;
        MovementKindParams *seg;

        arrBase = track->path->data;
        first = (f32 *) arrBase;
        last = (f32 *) ((u8 *) arrBase + (count - 1) * 0xc);
        delta[0] = last[0] - first[0];
        delta[2] = last[2] - first[2];
        dist = ComputeXZDistance(delta);

        seg = &lbl_80168EE0[*(u16 *) ((u8 *) obj + 0x78)];
        if (dist > seg->unk08) {
            return 0;
        }

        CollectSweepHits(track);

        {
            s32 i;

            for (i = 0; i < track->contactCount; i++) {
                SweepContact *contact = &track->contacts[i];
                void *ptr = contact->node;

                if (*(u32 *) ((u8 *) ptr + 0x10) & 0x800) {
                    s32 idx = contact->key;
                    f32 *elemPos = (f32 *) ((u8 *) arrBase + (idx - 1) * 0xc);

                    delta[0] = elemPos[0] - first[0];
                    delta[2] = elemPos[2] - first[2];
                    dist = ComputeXZDistance(delta);

                    seg = &lbl_80168EE0[*(u16 *) ((u8 *) obj + 0x78)];
                    if (dist > seg->unk08) {
                        return 0;
                    }
                }
            }
        }
    }

    {
        s32 code = (*(u16 *) ((u8 *) obj + 0x78) == 7) ? 0x14b : 0x14a;
        PlaySfxAtPositionB(code, (u8 *) actor + 0x38, lbl_8029CB0C);
    }

    return 1;
}

/**
 * @note Address: 0x80021A18
 * @note Size: 0x118
 * @note Match: 97.29% (fuzzy)
 *
 * Sets up the walker sweep record at extraData+0x110 for a launch along
 * `dir`: clears its angle and +0x8C, stores the normalised direction in
 * `anchor` (and at extraData+0xF8), the actor's position in `origin` (and at
 * extraData+0xEC) and `speed`, clears extraData+0x44 and sets +0x45 to the
 * byte at +0x25 of the record at +0x118 plus a random bit less one. When
 * SimulateProjectileLanding accepts the sweep it collects the contacts, clears +0x7E,
 * fires event 13 on the actor and returns 1; otherwise returns 0. Real
 * struct names past the offsets used here are unconfirmed - kept as raw
 * offset casts like game/ResetWalkerForLaunch.c.
 *
 * NonMatching: register numbering only (retail keeps the sweep in r31, the
 * actor in r30 and the extra data in r29; here they come out in the reverse
 * order).
 */
s32 StartWalkerLaunch(Actor *actor, Vec *dir, f32 speed, f32 angle) {
    u8 *extra = (u8 *) actor->extraData;
    s32 bias;
    MotionSweep *sweep = *(MotionSweep **) (extra + 0x110);


    sweep->angle = lbl_8029CAD4;
    sweep->sideAccel = lbl_8029CAD4;
    NormalizeVec3Into(&sweep->anchor, dir);
    sweep->origin = actor->pos;
    sweep->speed = speed;
    *(Vec *) (extra + 0xF8) = sweep->anchor;
    extra[0x44] = 0;
    bias = (MTRandomSmall() & 1) - 1;
    extra[0x45] = (u8) (*(u8 *) (*(u8 **) (extra + 0x118) + 0x25) + bias);
    *(Vec *) (extra + 0xEC) = actor->pos;
    if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
        CollectSweepHits(sweep);
        sweep->unk7E = 0;
        FireActorMovementEvent(actor, 13);
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x80021B30
 * @note Size: 0x4B8
 *
 * Starts an actor on a jump toward `target`. The actor's basis is re-seated
 * on the ground it stands on (the cached ground record, or the nearest node
 * when there is none) and written back only if there is ground at all. The
 * launch angle and speed then follow from the rise over the flat distance,
 * the way a ballistic arc reaches that point: when the flat distance is
 * negligible the angle is the straight-up constant, and a speed below the
 * floor is raised to it. Event 0x1F is fired last.
 *
 * NonMatching: retail lays the no-ground block (seated = 0) after the cached-ground block, ours puts it right after the nearest-node block, and the FPR numbering of the third cross-product temps (f30/f31 against f28/f29) follows from that.
 */
void StartJumpToward(Actor *actor, Actor *target) {
    CarriedExtraData0x110 *extra = actor->extraData;
    CarriedPart *part;
    Vec diff;
    Vec frame[3];
    s32 seated;

    extra->target = target;
    SubVecXZ(&diff, &target->pos, &actor->pos);
    part = extra->part;
    part->startPos = actor->pos;
    frame[2] = diff;

    if (extra->ground == NULL) {
        Vec *node = FindNearestNodeAndCacheResult(g_scene->field0x1C, &actor->pos);

        if (node == NULL) {
            seated = 0;
        } else {
            CrossVec(node, &actor->rot[2], &frame[0]);
            if (NormalizeVec3(&frame[0]) < lbl_8029CB08) {
                CrossVec(node, &actor->rot[1], &frame[0]);
                NormalizeVec3(&frame[0]);
            }
            CrossVec(&frame[0], node, &frame[2]);
            NormalizeVec3(&frame[2]);
            frame[1] = *node;
            seated = 1;
        }
    } else {
        frame[1] = extra->ground->rot[1];
        CrossVec(&frame[1], &actor->rot[2], &frame[0]);
        if (NormalizeVec3(&frame[0]) < lbl_8029CB08) {
            CrossVec(&frame[1], &actor->rot[1], &frame[0]);
            NormalizeVec3(&frame[0]);
        }
        CrossVec(&frame[0], &frame[1], &frame[2]);
        NormalizeVec3(&frame[2]);
        seated = 2;
    }
    if (seated != 0) {
        actor->rot[0] = frame[0];
        actor->rot[1] = frame[1];
        actor->rot[2] = frame[2];
    }

    {
        f32 rise = lbl_8029CB40 + target->pos.y - actor->pos.y;
        f32 flat = lbl_8029CB9C * part->unk10;
        f32 vy;

        if (rise < lbl_8029CAE8) {
            rise = lbl_8029CAE8;
        }
        vy = FastSqrt(lbl_8029CAD0 * rise * flat);
        flat = NormalizeVec3Into(&part->dropPoint, &diff) / (lbl_8029CAD0 * vy / flat);
        if (flat > lbl_8029CB08) {
            part->angle = -Atan2Poly(vy, flat);
        } else {
            flat = lbl_8029CBA4 * vy;
            part->angle = lbl_8029CBA0;
        }
        part->speed = FastSqrt(vy * vy + flat * flat);
        if (part->speed < lbl_8029CB08) {
            part->speed = lbl_8029CB4C;
        }
    }
    part->unk8C = lbl_8029CAD4;
    extra->unk10 = lbl_8029CAD4;
    extra->unk14 = lbl_8029CBA8;
    extra->unk44 = 0;
    extra->unk45 = 0;
    FireActorMovementEvent(actor, 0x1F);
}

/**
 * @note Address: 0x80021FE8
 * @note Size: 0x120
 * @note Match: 100% (fuzzy)
 *
 * Starts a random lob for `actor`: `sweep` becomes the record at
 * extraData+0x110, extraData+0x44/+0x45 are cleared and the actor's position
 * is kept at +0xEC. The sweep's direction (`anchor`) is turned about the Y
 * axis by up to 22.5 degrees either way into extraData+0xF8, its angle is
 * set to a random one between 70 and 80 degrees down and its speed follows
 * from a random range of 1.5 to 2.5 through CalcProjectileSpeed (divisor
 * extraData+0x18). Then, as in ResetWalkerForLaunch, the path array is created on
 * first use, SimulateProjectileLanding and CollectSweepHits collect the contacts and +0x7E is
 * cleared. Real struct names past the offsets used here are unconfirmed -
 * kept as raw offset casts like game/ResetWalkerForLaunch.c.
 */
void StartRandomLob(Actor *actor, MotionSweep *sweep) {
    u8 *extra = (u8 *) actor->extraData;
    AlignedMtx44 rot;
    f32 turn;

    extra[0x44] = 0;
    extra[0x45] = 0;
    *(MotionSweep **) (extra + 0x110) = sweep;
    *(Vec *) (extra + 0xEC) = actor->pos;
    turn = lbl_8029CBB0 * (MTRandomFloat() - lbl_8029CAE8);
    RotYToMtx44(rot.m, lbl_8029CBAC * turn / lbl_8029CBB4);
    RotatePoint(extra + 0xF8, &sweep->anchor, rot.m);
    sweep->angle = -(lbl_8029CBBC * MTRandomFloat() + lbl_8029CBB8);
    sweep->speed = CalcProjectileSpeed(kProbeForwardScale + MTRandomFloat(), sweep->angle, *(f32 *) (extra + 0x18));
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->unk7E = 0;
}

/**
 * @note Address: 0x80022108
 * @note Size: 0x164
 * @note Match: 100% (fuzzy)
 *
 * Resets the walker state at `actor->extraData` for a new launch: clears
 * +0x44, sets +0x45 to the byte at +0x25 of the record at +0x118 plus a
 * random bit, keeps the actor's position at +0xEC and the sub-record's
 * position (+0x24) at +0xF8, then puts the actor's position in the
 * sub-record at +0x110 (+0x18), stores `arg2`/`arg3` in its +0x0/+0xC,
 * clears +0x8C, creates its element array (+0x78) on first use, has it
 * reset by SimulateProjectileLanding (and CollectSweepHits when that succeeds), clears +0x7E,
 * fires event 10 (9 when `flag` is set) on the actor, cancels pending level
 * event 9 and clears bit 0 of g_levelData's flags word (+0x4). Every caller
 * passes 0 for `flag`. Real struct names past the offsets used here are
 * unconfirmed - kept as raw offset casts like game/FireActorMovementEvent.c.
 */
void ResetWalkerForLaunch(Actor *actor, s32 flag, f32 arg2, f32 arg3) {
    u8 *extra = (u8 *) actor->extraData;
    MotionSweep *sweep = *(MotionSweep **) (extra + 0x110);

    extra[0x44] = 0;
    extra[0x45] = (u8) (*(u8 *) (*(u8 **) (extra + 0x118) + 0x25) + (MTRandomSmall() & 1));
    *(Vec *) (extra + 0xEC) = actor->pos;
    *(Vec *) (extra + 0xF8) = sweep->anchor;
    sweep->origin = actor->pos;
    sweep->speed = arg2;
    sweep->angle = arg3;
    sweep->sideAccel = lbl_8029CAD4;
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->unk7E = 0;
    FireActorMovementEvent(actor, ((-flag | flag) >> 31) + 10);
    CancelPendingLevelEventId(9);
    g_levelData->flags &= ~1;
}

/**
 * @note Address: 0x8002226C
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * Starts a sweep for `actor` with the record `sweep` (kept at
 * extraData+0x110): clears extraData+0x44, sets +0x45 to a random bit, keeps
 * the actor's position at +0xEC and the sweep's direction (`anchor`) at
 * +0xF8, scales the sweep's speed by the float at +8 of `power`, creates the
 * path array on first use, has SimulateProjectileLanding and CollectSweepHits collect the
 * contacts, clears +0x7E, and finally scales the speed by 0.1. Real struct
 * names past the offsets used here are unconfirmed - kept as raw offset
 * casts like game/ResetWalkerForLaunch.c.
 */
void StartWalkerSweep(Actor *actor, MotionSweep *sweep, void *power) {
    u8 *extra = (u8 *) actor->extraData;

    extra[0x44] = 0;
    extra[0x45] = (u8) (MTRandomSmall() & 1);
    *(MotionSweep **) (extra + 0x110) = sweep;
    *(Vec *) (extra + 0xEC) = actor->pos;
    *(Vec *) (extra + 0xF8) = sweep->anchor;
    sweep->speed = sweep->speed * *(f32 *) ((u8 *) power + 8);
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->unk7E = 0;
    sweep->speed = sweep->speed * lbl_8029CB40;
}

/**
 * @note Address: 0x80022368
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * StartWalkerSweep without the final speed scaling, and with +0x45 set to the
 * byte at +0x25 of the record at extraData+0x118 plus a random bit.
 */
void StartWalkerSweepUnscaled(Actor *actor, MotionSweep *sweep, void *power) {
    u8 *extra = (u8 *) actor->extraData;

    extra[0x44] = 0;
    extra[0x45] = (u8) (*(u8 *) (*(u8 **) (extra + 0x118) + 0x25) + (MTRandomSmall() & 1));
    *(MotionSweep **) (extra + 0x110) = sweep;
    *(Vec *) (extra + 0xEC) = actor->pos;
    *(Vec *) (extra + 0xF8) = sweep->anchor;
    sweep->speed = sweep->speed * *(f32 *) ((u8 *) power + 8);
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, 1) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->unk7E = 0;
}

/**
 * @note Address: 0x80022460
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * `obj = a->0x74`. Sets obj->0x7A to 7, obj->0xC4 to lbl_8029CAE4, and
 * updates obj's own flags word (obj+0): clears bits 0x60002227, sets
 * bit 0x10000000 always, bit 0x40000000 only if `arg5` is 0, and bit
 * 0x800 always. If `arg4` isn't -1, calls SwitchAnimChannel(a, arg4)
 * and sets obj->0xA0/0xA4/0xA8 all to lbl_8029CAD4. Real struct/field
 * names beyond the confirmed offsets are unconfirmed.
 */
void SetActorStateAndForward(Actor *a, s32 arg4, s32 arg5) {
    u8 *obj = a->extraData;
    u32 flags;

    *(u8 *) (obj + 0x7A) = 7;
    *(f32 *) (obj + 0xC4) = lbl_8029CAE4;

    flags = *(u32 *) (obj + 0) & 0x9FFFDDD8;
    flags |= 0x10000000;
    if (arg5 == 0) {
        flags |= 0x40000000;
    }
    flags |= 0x800;
    *(u32 *) (obj + 0) = flags;

    if (arg4 != -1) {
        f32 v;

        SwitchAnimChannel(a, arg4);
        v = lbl_8029CAD4;
        *(f32 *) (obj + 0xA0) = v;
        *(f32 *) (obj + 0xA4) = v;
        *(f32 *) (obj + 0xA8) = v;
    }
}

/**
 * @note Address: 0x800224DC
 * @note Size: 0x23C
 * @note Match: 87.91% (fuzzy)
 *
 * The movement-state cluster's shared "fire event `b` on `actor`"
 * dispatcher - reached from 70+ call sites project-wide. Shifts
 * `actor->extraData`'s own +0x7A "current event" byte into +0x7B
 * ("previous event"), stores `b` into +0x7A, resets +0xC4 to
 * `lbl_8029CAE4`, then recomputes +0x0's own 32-bit flags word
 * (masking off bits 0x60002007 and setting bit 0x10000000) before the
 * `switch`. Each case ORs in its own additional flag bits and/or picks
 * a `newPhase` value (default -1, "leave `SwitchAnimChannel`
 * unchanged"); at the end, +0x0 is always rewritten with the
 * accumulated flags word (| 0x800), and if any case set `newPhase`,
 * calls `SwitchAnimChannel(actor, newPhase)` and zeroes
 * +0xA0/+0xA4/+0xA8.
 *
 * Two cases forward to sibling helpers: case 8/30 re-reads
 * `extraData->0x4` (a secondary node pointer) and forwards it to
 * `fn_8004D4B8` when it's a live "kind 0xC, sub 3" node; cases 9/10
 * call `PlaySfxAtPositionB(0x14A, &actor->pos.x, lbl_8029CB0C)`.
 * `extraData`'s own struct beyond the offsets read/written here is not
 * independently confirmed - kept as raw offset casts on a `u8 *sub`,
 * same convention as game/fn_8004D4B8.c.
 *
 * NonMatching: remaining gap is confined to a real r30/r31
 * register-role tie in the tail - not chased further this pass, a
 * real future register-tiebreak/permuter target.
 */
void FireActorMovementEvent(Actor *actor, s32 b) {
    u8 *sub = (u8 *) actor->extraData;
    u32 flags = (*(u32 *) sub & 0x9FFFDFF8) | 0x10000000;
    s32 newPhase = -1;

    sub[0x7B] = sub[0x7A];
    sub[0x7A] = (u8) b;
    *(f32 *) (sub + 0xC4) = lbl_8029CAE4;

    switch (b) {
    case 6:
    case 0x20:
        *(f32 *) (sub + 0x10) = lbl_8029CAD4;
        /* fallthrough */
    case 0:
    case 4:
    case 0x18:
    case 0x1F:
        newPhase = 0;
        break;
    case 9:
        PlaySfxAtPositionB(0x14A, &actor->pos.x, lbl_8029CB0C);
        newPhase = 4;
        flags |= 0x40000004;
        break;
    case 0xC:
        flags |= 4;
        break;
    case 0xD:
        flags |= 1;
        break;
    case 8:
    case 0x1E: {
        void *node = *(void **) (sub + 4);
        if (node != NULL && *(u8 *) ((u8 *) node + 0x16) == 0xC &&
            *(u8 *) ((u8 *) node + 0x17) == 3) {
            fn_8004D4B8(node);
        }
        break;
    }
    case 0xF:
        SeekAnimChannel(actor, 4, 0x443);
        flags |= 0x40000002;
        break;
    case 0xE:
        SeekAnimChannel(actor, 4, 0x400);
        flags |= 0x40000002;
        break;
    case 0xB:
        flags |= 4;
        if (*(s32 *) (sub + 0xBC) != 0x14) {
            newPhase = 0x14;
        }
        break;
    case 0xA:
        SeekAnimChannel(actor, 4, 0x50C);
        flags |= 0x40000004;
        PlaySfxAtPositionB(0x14A, &actor->pos.x, lbl_8029CB0C);
        break;
    case 0x19:
        *(f32 *) (sub + 0x11C) = lbl_8029CAD4;
        /* fallthrough */
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
        newPhase = 0xC;
        break;
    case 0x10:
        flags |= 0x40000001;
        break;
    case 0x11:
        flags |= 0x40000000;
        newPhase = 0xD;
        *(f32 *) (sub + 0x11C) = lbl_8029CAD4;
        break;
    case 0x12:
        flags |= 1;
        break;
    case 0x13:
        flags |= 0x40000000;
        newPhase = 0xE;
        break;
    case 0x14:
        newPhase = 0xF;
        flags |= 0x40000004;
        break;
    case 0x15:
        flags |= 0x40000004;
        SeekAnimChannel(actor, 0xF, 0x1F4);
        break;
    case 0x16:
        flags |= 0x40000000;
        break;
    case 0x17:
        flags |= 0x40000000;
        newPhase = 9;
        break;
    case 3:
        flags |= 0x4000;
        newPhase = 6;
        break;
    case 2:
        flags |= 0x4000;
        /* fallthrough */
    case 1:
        flags |= 0x40000000;
        newPhase = 3;
        break;
    }

    *(u32 *) sub = flags | 0x800;

    if (newPhase != -1) {
        f32 zero;
        SwitchAnimChannel(actor, newPhase);
        zero = lbl_8029CAD4;
        *(f32 *) (sub + 0xA0) = zero;
        *(f32 *) (sub + 0xA4) = zero;
        *(f32 *) (sub + 0xA8) = zero;
    }
}
