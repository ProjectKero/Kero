#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include <dolphin/gx.h>
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/SinCosPoly.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/fn_800ABD74.h"


/* Not yet decompiled elsewhere (real address 0x800ABD74, size 0x60). Real
 * 3-argument shape confirmed via this function's own call site (r3=state,
 * r4=node, r5=&outMtx, none reloaded between setup and the `bl`): writes a
 * Mtx44 into its own 3rd argument that this function later re-reads
 * (unmodified apart from its own translation row) as the base transform for
 * `TransformPoints` - looks like a "get this node/state's world matrix"
 * accessor. */

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "game/fn_80033378.h"
#include "m2c_macros.h"
#include "game/fn_80033380.h"
#include "game/fn_800343F0.h"
#include "game/fn_800343F8.h"
#include "game/Actor.h"
#include "game/MathConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/AppendActorHistoryEntry.h"
#include "game/ReleaseActorPoolNode.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/fn_80035498.h"
#include "game/fn_80036DFC.h"
#include "game/fn_80035574.h"
#include "game/fn_80036E50.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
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


#include "game/ReleaseActorPoolNode.h" /* real 1-arg signature, game/ReleaseActorPoolNode.c (True 100%) - this
                                         file's own m2c guess kept a spurious 2nd arg from a field still
                                         register-resident right before both call sites, same bug class as
                                         this file's own already-fixed ResetWalkerForLaunch/PlaySfxAtPositionB
                                         calls. */
#include "game/OctreeCollision.h"
#include "game/BindActorEventRecord.h"
#include "game/TickActorCode06.h"
#include "game/ActorTick.h"
#include "game/ActorCode.h"
#include "game/AllocActor.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/RenderSlotFlags.h"
#include "game/InitActorCode06.h"

extern const f32 lbl_8029D088;
extern const f32 lbl_8029D0A4;
extern const f32 lbl_8029D0A8;



/* This TU's own literal-pool copies of shared constant VALUES (see
 * game/DrawChampionAimRibbon.c's own top comment for why retail keeps a
 * SEPARATE per-translation-unit .sdata2 slot per real MWCC literal-pooling
 * behavior even for an identically-valued constant declared elsewhere). */
extern const f32 lbl_8029D08C; /* 1.0f */


extern const f32 lbl_8029D09C;


extern const f32 lbl_8029D128;


extern const f32 lbl_8029D12C;


extern const f32 lbl_8029D130;


extern const f32 lbl_8029D134;


extern const f32 lbl_8029D138;


extern const f32 lbl_8029D13C;


extern const f32 lbl_8029D088;


extern const f32 lbl_8029D0B0;


extern const f32 lbl_8029D110;


extern const f32 lbl_8029D140;

/**
 * @note Address: 0x80032EF8
 * @note Size: 0x480
 * @note Match: 100.00% (fuzzy)
 *
 * Not called via any `bl`/`b` in the retail .text (confirmed via a full
 * scan) - its only reference in the whole retail DOL is a raw `.long`
 * entry in a 20-slot function-pointer table (`lbl_8024FC50`, index 14,
 * .data), i.e. this is a per-"kind" callback invoked through an indirect
 * call whose owning dispatch site isn't yet located. Unlike its
 * geographic siblings game/fn_80032AC0.c/StepTextureKeyframeMotion.c/fn_80032DE4.c
 * (all `void fn(void *actor, void *sharedContext, f32 operand)` case
 * handlers of the still-unclaimed UpdateMotionNode opcode dispatcher), this
 * function takes 3 POINTER arguments and its own first argument (`r3`)
 * is entirely dead - never read anywhere in the body (confirmed via
 * disasm: every `bl` site sets `r3` itself beforehand). Real signature:
 * `void fn_80032EF8(void *unused, void *node, void *state)`.
 *
 * `state` (3rd arg) owns a small entries table, read the same way the
 * sibling cluster's own `EntryWalkTimer`/`fn_80032D40_Sub` do: an s16
 * entry count at `state+0xe`, a flags halfword at `state+0x18`, and the
 * entries array itself at `state+0x110` (stride 0x70). No-ops immediately
 * if `state->+0x38` (a real s32 gate, distinct from the entry count) is
 * `<= 0`.
 *
 * Otherwise: calls the still-undecompiled `fn_800ABD74(state, node,
 * &mtx)` to fetch a base Mtx44 into a stack scratch slot (read again much
 * later, unmodified apart from its own translation row - see below), then
 * `GetRenderOption(0x1c, &tmp)` (already known, game/GetRenderOption.h) and
 * conditionally `SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0)` if
 * that returned 0, then unconditionally
 * `SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0)` - the same
 * `GetRenderOption`/`SetRenderOption(0x89, ...)` blend-state-setup idiom
 * already named in game/SetActorTexturedBlendState.c/
 * game/SetMessageBlendState.c. `r30` (used again at the very end to decide
 * whether to restore `RENDER_OPTION_FOG_ENABLE_ALIAS`) is
 * `*(*(node+0)+0)+0x74` - a 3-level pointer walk off `node` landing on the
 * SAME "sub" object the sibling cluster's own `arg0->+0x74` idiom reaches
 * (see game/fn_80032DE4.c's own comment), just reached through one extra
 * level of indirection here. `BindTextTexture(sub->+0xa4)` follows.
 *
 * Then a standard alpha-blend/no-z-write/alpha-test render-state setup
 * (`SetChannelParams` x2, `DisableTexCoordGen`, `SetTevOrder`,
 * `SetTexCoordGenCount(1)`, a run of `SetRenderOption` calls for
 * BLEND_ENABLE/BLEND_SRC_FACTOR/BLEND_DST_FACTOR/Z_UPDATE_ENABLE (always
 * 0 - the source bit this reads out of `state->+0x18` falls entirely in
 * the always-zero upper half of a zero-extended `lhz` halfword, a real
 * retail quirk reproduced byte-exact here, not fixed)/
 * ALPHA_COMPARE_ENABLE/ALPHA_COMPARE_COMP0/ALPHA_COMPARE_REF0), then
 * conditionally `BuildNodeLocalToWorldMtx(&mtx2, node)` if `state->+0x18`
 * bit 0x20 is set, then a 3-stage TEV setup (`ClearVtxDesc(0)` +
 * 3x `SetVtxAttr`) and `FlushChannelState()`.
 *
 * Main loop, once per entry in `state->+0x110[0..entryCount)` (each entry
 * 0x70 bytes: `+0x0` a gate float - entry skipped unless `>= 0.0`; `+0x8`
 * a radius; `+0x1c` a local-space Vec3 position; `+0x40..+0x4c` a 4-float
 * RGBA color; `+0x68` a rotation angle):
 *   - Quantizes the entry's RGBA color to bytes via the same
 *     `g_colorQuantizeScale255`+GQR2 idiom as
 *     game/ActorEventHandlerCluster_8002866C.c's own
 *     `OpStoreQuantizedColorByFlag`/game/DrawChampionAimRibbon.c.
 *   - If the entry's angle is nonzero: `SinCosPoly` it, then builds 4
 *     rotated quad-corner offsets (radius scaled by +-sin/+-cos) into a
 *     stack scratch array. If zero: builds 4 default axis-aligned
 *     corners from the radius alone (a simple diamond/billboard quad).
 *   - Computes the corner-quad's world-space center: either
 *     `TransformPoint` of the entry's own local position through the
 *     conditionally-built node-local-to-world matrix (`state->+0x18` bit
 *     0x2000 set), or the entry's local position copied through
 *     unchanged - written into the SAME stack Mtx44 `fn_800ABD74` filled
 *     earlier, overwriting only its translation row (columns 0-2 of row
 *     3) so the matrix's orientation/scale rows survive untouched.
 *   - `TransformPoints` the 4 local corner offsets through that matrix,
 *     then `GXBegin(GX_QUADS, GX_VTXFMT0, 4)` and streams all 4 vertices
 *     (position + quantized RGBA, the SAME color for all 4) directly to
 *     the GX FIFO via raw `stfs`/`stb` writes to the write-gather-pipe
 *     address (0xCC008000) - the same direct-WGPIPE-poke idiom as
 *     game/DrawActorMarkerGeometry.c, not the `GXPosition3f32`/
 *     `GXColor4u8` helper calls game/DrawChampionAimRibbon.c uses.
 *
 * After the loop: conditionally restores
 * `SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1)` if `sub` (`r30`,
 * see above) is non-NULL, then unconditionally restores
 * Z_UPDATE_ENABLE=1/BLEND_ENABLE=0/LIGHTING_ENABLED=1.
 *
 * Whole-function naked ASM, hand-transcribed directly from ground-truth
 * disasm - same class of function as game/DrawActorMarkerGeometry.c
 * (Gekko paired-single corner-offset math + raw WGPIPE vertex writes),
 * not translatable to plain C.
 */
ASM void fn_80032EF8(void *unused, void *node, void *state)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    clrlwi   r11, r1, 0x1c
    mr       r12, r1
    subfic   r11, r11, -0x140
    stwux    r1, r1, r11
    mflr     r0
    stw      r0, 0x4(r12)
    stfd     f31, -0x10(r12)
    psq_st   f31, -0x8(r12), 0, 0
    stmw     r27, -0x24(r12)
    mr       r31, r5
    mr       r27, r4
    lwz      r0, 0x38(r5)
    cmpwi    r0, 0x0
    ble      done

    mr       r3, r31
    addi     r5, r1, 0xd0
    bl       fn_800ABD74
    lwz      r5, 0x0(r27)
    addi     r4, r1, 0x14
    li       r3, 0x1c
    lwz      r5, 0x0(r5)
    lwz      r30, 0x74(r5)
    bl       GetRenderOption
    lwz      r0, 0x14(r1)
    cmpwi    r0, 0x0
    beq      after_default_reset
    li       r3, 0x1c
    li       r4, 0x0
    bl       SetRenderOption

after_default_reset:
    li       r3, 0x89
    li       r4, 0x0
    bl       SetRenderOption
    lhz      r3, 0xa4(r30)
    bl       BindTextTexture
    li       r3, 0x0
    li       r4, 0xf
    li       r5, 0x0
    li       r6, 0x0
    li       r7, 0x0
    li       r8, 0x1
    crclr    6
    bl       SetChannelParams
    li       r3, 0x2
    li       r4, 0xf
    li       r5, 0x0
    li       r6, 0x0
    li       r7, 0x0
    li       r8, 0x1
    crclr    6
    bl       SetChannelParams
    li       r3, 0x0
    li       r4, 0x0
    li       r5, 0x4
    li       r6, 0x3c
    bl       DisableTexCoordGen
    li       r3, 0x0
    li       r4, 0x0
    li       r5, 0x0
    li       r6, 0x4
    bl       SetTevOrder
    li       r3, 0x1
    bl       SetTexCoordGenCount
    li       r3, 0x1b
    li       r4, 0x1
    bl       SetRenderOption
    li       r3, 0x13
    li       r4, 0x4
    bl       SetRenderOption
    li       r3, 0x14
    li       r4, 0x5
    bl       SetRenderOption
    lhz      r0, 0x18(r31)
    li       r3, 0xe
    rlwinm   r4, r0, 0x13, 0x1f, 0x1f
    bl       SetRenderOption
    li       r3, 0xf
    li       r4, 0x1
    bl       SetRenderOption
    li       r3, 0x19
    li       r4, 0x4
    bl       SetRenderOption
    li       r3, 0x18
    li       r4, 0x1
    bl       SetRenderOption
    lhz      r0, 0x18(r31)
    lwz      r30, 0x14(r1)
    rlwinm.  r0, r0, 0x0, 0x1a, 0x1a
    beq      after_matrix_setup
    mr       r4, r27
    addi     r3, r1, 0x90
    bl       BuildNodeLocalToWorldMtx

after_matrix_setup:
    li       r3, 0x0
    bl       ClearVtxDesc
    li       r3, 0x0
    li       r4, 0x9
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x4
    li       r8, 0x0
    bl       SetVtxAttr
    li       r3, 0x0
    li       r4, 0xb
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x5
    li       r8, 0x0
    bl       SetVtxAttr
    li       r3, 0x0
    li       r4, 0xd
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x4
    li       r8, 0x0
    bl       SetVtxAttr
    bl       FlushChannelState
    lfs      f31, lbl_8029D088(r0)
    addi     r27, r31, 0x110
    addi     r29, r1, 0x100
    li       r28, 0x0
    b        loop_check

loop_top:
    lfs      f0, 0x0(r27)
    fcmpo    cr0, f0, f31
    cror     2, 1, 2
    bne      loop_advance
    la       r3, g_colorQuantizeScale255(r0)
    psq_l    f2, 0x40(r27), 0, 0
    psq_l    f0, 0x0(r3), 0, 0
    psq_l    f1, 0x48(r27), 0, 0
    ps_mul   f2, f2, f0
    ps_mul   f1, f1, f0
    psq_st   f2, 0x10(r1), 0, 2
    psq_st   f1, 0x12(r1), 0, 2
    lfs      f1, 0x68(r27)
    lwz      r0, 0x10(r1)
    fcmpu    cr0, f1, f31
    stw      r0, 0x20(r1)
    beq      default_corners
    addi     r3, r1, 0x1c
    addi     r4, r1, 0x18
    bl       SinCosPoly
    lfs      f3, 0x18(r1)
    lfs      f1, 0x1c(r1)
    lfs      f4, 0x8(r27)
    fadds    f2, f3, f1
    lfs      f0, lbl_8029D088(r0)
    fsubs    f1, f3, f1
    stfs     f0, 0x5c(r1)
    fmuls    f3, f4, f2
    fmuls    f4, f4, f1
    stfs     f0, 0x68(r1)
    fneg     f2, f3
    stfs     f3, 0x64(r1)
    fneg     f1, f4
    stfs     f4, 0x58(r1)
    stfs     f2, 0x54(r1)
    stfs     f4, 0x60(r1)
    stfs     f3, 0x6c(r1)
    stfs     f1, 0x70(r1)
    stfs     f0, 0x74(r1)
    stfs     f1, 0x78(r1)
    stfs     f2, 0x7c(r1)
    stfs     f0, 0x80(r1)
    b        after_corners

default_corners:
    lfs      f1, 0x8(r27)
    fneg     f0, f1
    stfs     f1, 0x58(r1)
    stfs     f31, 0x5c(r1)
    stfs     f0, 0x54(r1)
    stfs     f1, 0x60(r1)
    stfs     f1, 0x64(r1)
    stfs     f31, 0x68(r1)
    stfs     f1, 0x6c(r1)
    stfs     f0, 0x70(r1)
    stfs     f31, 0x74(r1)
    stfs     f0, 0x78(r1)
    stfs     f0, 0x7c(r1)
    stfs     f31, 0x80(r1)

after_corners:
    lhz      r0, 0x18(r31)
    rlwinm.  r0, r0, 0x0, 0x1a, 0x1a
    beq      direct_copy_position
    mr       r3, r29
    addi     r4, r27, 0x1c
    addi     r5, r1, 0x90
    bl       TransformPoint
    b        after_position

direct_copy_position:
    lfs      f0, 0x1c(r27)
    stfs     f0, 0x100(r1)
    lfs      f0, 0x20(r27)
    stfs     f0, 0x104(r1)
    lfs      f0, 0x24(r27)
    stfs     f0, 0x108(r1)

after_position:
    addi     r3, r1, 0xd0
    addi     r4, r1, 0x24
    addi     r5, r1, 0x54
    li       r6, 0x4
    bl       TransformPoints
    li       r3, 0x80
    li       r4, 0x0
    li       r5, 0x4
    bl       GXBegin
    lfs      f0, 0x24(r1)
    lis      r6, 0xcc01
    lbz      r5, 0x20(r1)
    stfs     f0, -0x8000(r6)
    lbz      r4, 0x21(r1)
    lfs      f0, 0x28(r1)
    lbz      r3, 0x22(r1)
    stfs     f0, -0x8000(r6)
    lbz      r0, 0x23(r1)
    lfs      f0, 0x2c(r1)
    stfs     f0, -0x8000(r6)
    stb      r5, -0x8000(r6)
    stb      r4, -0x8000(r6)
    stb      r3, -0x8000(r6)
    stb      r0, -0x8000(r6)
    lfs      f0, lbl_8029D088(r0)
    stfs     f0, -0x8000(r6)
    lfs      f0, lbl_8029D088(r0)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x30(r1)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x34(r1)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x38(r1)
    stfs     f0, -0x8000(r6)
    stb      r5, -0x8000(r6)
    stb      r4, -0x8000(r6)
    stb      r3, -0x8000(r6)
    stb      r0, -0x8000(r6)
    lfs      f0, lbl_8029D08C(r0)
    stfs     f0, -0x8000(r6)
    lfs      f0, lbl_8029D088(r0)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x3c(r1)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x40(r1)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x44(r1)
    stfs     f0, -0x8000(r6)
    stb      r5, -0x8000(r6)
    stb      r4, -0x8000(r6)
    stb      r3, -0x8000(r6)
    stb      r0, -0x8000(r6)
    lfs      f0, lbl_8029D08C(r0)
    stfs     f0, -0x8000(r6)
    lfs      f0, lbl_8029D08C(r0)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x48(r1)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x4c(r1)
    stfs     f0, -0x8000(r6)
    lfs      f0, 0x50(r1)
    stfs     f0, -0x8000(r6)
    stb      r5, -0x8000(r6)
    stb      r4, -0x8000(r6)
    stb      r3, -0x8000(r6)
    stb      r0, -0x8000(r6)
    lfs      f0, lbl_8029D088(r0)
    stfs     f0, -0x8000(r6)
    lfs      f0, lbl_8029D08C(r0)
    stfs     f0, -0x8000(r6)

loop_advance:
    addi     r28, r28, 0x1
    addi     r27, r27, 0x70

loop_check:
    lha      r0, 0xe(r31)
    cmpw     r28, r0
    blt      loop_top
    cmpwi    r30, 0x0
    beq      skip_fog_alias
    li       r3, 0x1c
    li       r4, 0x1
    bl       SetRenderOption

skip_fog_alias:
    li       r3, 0xe
    li       r4, 0x1
    bl       SetRenderOption
    li       r3, 0x1b
    li       r4, 0x0
    bl       SetRenderOption
    li       r3, 0x89
    li       r4, 0x1
    bl       SetRenderOption

done:
    lwz      r10, 0x0(r1)
    psq_l    f31, -0x8(r10), 0, 0
    lfd      f31, -0x10(r10)
    lmw      r27, -0x24(r10)
    lwz      r0, 0x4(r10)
    mtlr     r0
    mr       r1, r10
    blr
#endif // clang-format on
}

s32 fn_80033378(Actor *node, void *item) {

    return 0;

}

/**
 * @note Address: 0x80033380
 * @note Size: 0x1070
 * @note Match: 87.38% (fuzzy)
 *
 * Binds a text atlas texture and TEV state from `actor`'s extra-data block
 * (offsets 0x48/0x4C/0x58/0x60 - 4 blend-range floats), then draws one of
 * two GX_TRIANGLES meshes read out of `widget` (chosen by widget+0xC's low
 * bit and 0x80 bit), writing vertex position/height/index words straight to
 * the GX FIFO (0xCC008000) rather than through the normal GX vertex API.
 * Each source record's height field (+0x4 of a 0x14- or 0x18-byte stride
 * array starting at widget+0x30) is run through a repeated clamp/lerp: a
 * height <= 0 maps to a blend factor of 0, a height <= the per-actor "lo"
 * bound (extraData+0x58) is divided by that bound, a height within [lo, 15)
 * is inverse-lerped to it, and anything else is 0 - the result scales the
 * per-actor X/Z slope coefficients (extraData+0x48/0x4C) added onto each
 * record's own base X/Z, while the height itself becomes the Y coordinate.
 * Real widget/record field names and the exact visual purpose (a UI meter
 * or terrain-style displacement mesh, going by the shape of the math) are
 * unconfirmed - m2c-derived control flow and field offsets are verified
 * against the real disassembly, but local names are still raw placeholders.
 */
s32 fn_80033380(Actor *node, void *item) {
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f0;
    f32 var_f2;
    f32 var_f4;
    f32 var_f6;
    s32 var_r0;
    u16 temp_r0;
    u16 temp_r29_2;
    u16 temp_r29_3;
    u16 temp_r30_2;
    u16 temp_r31;
    u16 temp_r3;
    s32 var_ctr;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r30_3;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *var_r29;
    u8 *var_r30;

    temp_r5 = M2C_FIELD(node, void **, 0x74);
    temp_f31 = M2C_FIELD(temp_r5, f32 *, 0x60);
    temp_f30 = M2C_FIELD(temp_r5, f32 *, 0x48);
    temp_f29 = M2C_FIELD(temp_r5, f32 *, 0x4C);
    temp_f28 = M2C_FIELD(temp_r5, f32 *, 0x58);
    BindTextTexture((s32) M2C_FIELD(item, u16 *, 0xE));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    temp_r3 = M2C_FIELD(item, u16 *, 0xC);
    if (!(temp_r3 & 1) || (temp_r3 & 0x80)) {
        temp_r28 = (u8 *) item + 0x30;
        temp_r30 = temp_r28 + (M2C_FIELD(item, u16 *, 0x1C) * 0x14);
        FlushChannelState();
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        if (M2C_FIELD(item, u16 *, 0xC) & 1) {
            temp_r29 = temp_r30 + (M2C_FIELD(item, u16 *, 0x28) * 4);
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA4, 0xAU);
            GXSetArray(GX_VA_TEX0, temp_r30, 4U);
            temp_r30_2 = M2C_FIELD(temp_r29, u16 *, 0);
            temp_r31 = M2C_FIELD(temp_r29, u16 *, 2);
            var_r29 = temp_r29 + 4;
            if ((s32) temp_r30_2 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r30_2 * 3);
                temp_f5 = 15.0f - temp_f28;
                for (var_ctr = 0; var_ctr < (s32) temp_r30_2; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 8);
                    temp_r0 = M2C_FIELD(var_r29, u16 *, 0xA);
                    var_r29 += 0xC;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
            if ((s32) temp_r31 > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, temp_r31 * 4);
                temp_f1 = 15.0f - temp_f28;
                for (var_ctr = 0; var_ctr < (s32) temp_r31; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 8);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0xA);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0xC) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0xC);
                    temp_r0 = M2C_FIELD(var_r29, u16 *, 0xE);
                    var_r29 += 0x10;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
        } else {
            temp_r31 = M2C_FIELD(temp_r30, u16 *, 0);
            temp_r29_2 = M2C_FIELD(temp_r30, u16 *, 2);
            var_r30 = temp_r30 + 4;
            if ((s32) temp_r31 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r31 * 3);
                temp_f5 = 15.0f - temp_f28;
                for (var_ctr = 0; var_ctr < (s32) temp_r31; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f6 <= 0.0f) {
                        var_f4 = 0.0f;
                    } else {
                        if (temp_f6 <= temp_f28) {
                            var_f0 = temp_f6 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f0 = (15.0f - temp_f6) / temp_f5;
                            } else {
                                var_f0 = 0.0f;
                            }
                        }
                        var_f4 = temp_f31 * var_f0;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8));
                    temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                    var_r30 += 6;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
            if ((s32) temp_r29_2 > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, temp_r29_2 * 4);
                temp_f1 = 15.0f - temp_f28;
                for (var_ctr = 0; var_ctr < (s32) temp_r29_2; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x14);
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                    if (temp_f7 <= 0.0f) {
                        var_f6 = 0.0f;
                    } else {
                        if (temp_f7 <= temp_f28) {
                            var_f2 = temp_f7 / temp_f28;
                        } else {
                            var_r0 = 0;
                            if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                                var_r0 = 1;
                            }
                            if (var_r0 != 0) {
                                var_f2 = (15.0f - temp_f7) / temp_f1;
                            } else {
                                var_f2 = 0.0f;
                            }
                        }
                        var_f6 = temp_f31 * var_f2;
                    }
                    *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                    *(f32 *)0xCC008000 = temp_f7;
                    *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                    temp_r0 = M2C_FIELD(var_r30, u16 *, 6);
                    var_r30 += 8;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
        }
    } else {
        temp_r28 = (u8 *) item + 0x30;
        temp_r30_3 = temp_r28 + (M2C_FIELD(item, u16 *, 0x1C) * 0x18);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        FlushChannelState();
        GXSetArray(GX_VA_POS, temp_r28, 0x14U);
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        GXSetArray(GX_VA_TEX0, temp_r28 + 0x14, 0x14U);
        temp_r29_3 = M2C_FIELD(temp_r30_3, u16 *, 0);
        temp_r31 = M2C_FIELD(temp_r30_3, u16 *, 2);
        var_r30 = temp_r30_3 + 4;
        if ((s32) temp_r29_3 > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r29_3 * 3);
            temp_f5 = 15.0f - temp_f28;
            for (var_ctr = 0; var_ctr < (s32) temp_r29_3; var_ctr++) {
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                if (temp_f6 <= 0.0f) {
                    var_f4 = 0.0f;
                } else {
                    if (temp_f6 <= temp_f28) {
                        var_f0 = temp_f6 / temp_f28;
                    } else {
                        var_r0 = 0;
                        if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = (15.0f - temp_f6) / temp_f5;
                        } else {
                            var_f0 = 0.0f;
                        }
                    }
                    var_f4 = temp_f31 * var_f0;
                }
                *(f32 *)0xCC008000 = (temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0);
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = (temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                if (temp_f6 <= 0.0f) {
                    var_f4 = 0.0f;
                } else {
                    if (temp_f6 <= temp_f28) {
                        var_f0 = temp_f6 / temp_f28;
                    } else {
                        var_r0 = 0;
                        if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = (15.0f - temp_f6) / temp_f5;
                        } else {
                            var_f0 = 0.0f;
                        }
                    }
                    var_f4 = temp_f31 * var_f0;
                }
                *(f32 *)0xCC008000 = (temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0);
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = (temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 4);
                if (temp_f6 <= 0.0f) {
                    var_f4 = 0.0f;
                } else {
                    if (temp_f6 <= temp_f28) {
                        var_f0 = temp_f6 / temp_f28;
                    } else {
                        var_r0 = 0;
                        if ((temp_f6 < 15.0f) && (temp_f28 < 15.0f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f0 = (15.0f - temp_f6) / temp_f5;
                        } else {
                            var_f0 = 0.0f;
                        }
                    }
                    var_f4 = temp_f31 * var_f0;
                }
                *(f32 *)0xCC008000 = (temp_f30 * var_f4) + M2C_FIELD(temp_r4, f32 *, 0);
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = (temp_f29 * var_f4) + M2C_FIELD(temp_r4, f32 *, 8);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                var_r30 += 6;
                *(f32 *)0xCC008000 = temp_r0;
            }
            GXEnd();
        }
        if ((s32) temp_r31 > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, temp_r31 * 4);
            temp_f1 = 15.0f - temp_f28;
            for (var_ctr = 0; var_ctr < (s32) temp_r31; var_ctr++) {
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                if (temp_f7 <= 0.0f) {
                    var_f6 = 0.0f;
                } else {
                    if (temp_f7 <= temp_f28) {
                        var_f2 = temp_f7 / temp_f28;
                    } else {
                        var_r0 = 0;
                        if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f2 = (15.0f - temp_f7) / temp_f1;
                        } else {
                            var_f2 = 0.0f;
                        }
                    }
                    var_f6 = temp_f31 * var_f2;
                }
                *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                *(f32 *)0xCC008000 = temp_f7;
                *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                if (temp_f7 <= 0.0f) {
                    var_f6 = 0.0f;
                } else {
                    if (temp_f7 <= temp_f28) {
                        var_f2 = temp_f7 / temp_f28;
                    } else {
                        var_r0 = 0;
                        if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f2 = (15.0f - temp_f7) / temp_f1;
                        } else {
                            var_f2 = 0.0f;
                        }
                    }
                    var_f6 = temp_f31 * var_f2;
                }
                *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                *(f32 *)0xCC008000 = temp_f7;
                *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                if (temp_f7 <= 0.0f) {
                    var_f6 = 0.0f;
                } else {
                    if (temp_f7 <= temp_f28) {
                        var_f2 = temp_f7 / temp_f28;
                    } else {
                        var_r0 = 0;
                        if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f2 = (15.0f - temp_f7) / temp_f1;
                        } else {
                            var_f2 = 0.0f;
                        }
                    }
                    var_f6 = temp_f31 * var_f2;
                }
                *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                *(f32 *)0xCC008000 = temp_f7;
                *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x18);
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 4);
                if (temp_f7 <= 0.0f) {
                    var_f6 = 0.0f;
                } else {
                    if (temp_f7 <= temp_f28) {
                        var_f2 = temp_f7 / temp_f28;
                    } else {
                        var_r0 = 0;
                        if ((temp_f7 < 15.0f) && (temp_f28 < 15.0f)) {
                            var_r0 = 1;
                        }
                        if (var_r0 != 0) {
                            var_f2 = (15.0f - temp_f7) / temp_f1;
                        } else {
                            var_f2 = 0.0f;
                        }
                    }
                    var_f6 = temp_f31 * var_f2;
                }
                *(f32 *)0xCC008000 = (f32) ((temp_f30 * var_f6) + M2C_FIELD(temp_r4, f32 *, 0));
                *(f32 *)0xCC008000 = temp_f7;
                *(f32 *)0xCC008000 = (f32) ((temp_f29 * var_f6) + M2C_FIELD(temp_r4, f32 *, 8));
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 6);
                temp_r0 = M2C_FIELD(var_r30, u16 *, 6);
                var_r30 += 8;
                *(u16 *)0xCC008000 = temp_r0;
            }
            GXEnd();
        }
    }
    return 0;
}

s32 fn_800343F0(Actor *node, void *item) {

    return 0;

}

/**
 * @note Address: 0x800343F8
 * @note Size: 0xFD4
 * @note Match: 80.81% (fuzzy)
 *
 * Binds a text atlas texture and TEV state from `actor`'s extra-data block,
 * then draws one of two GX_TRIANGLES meshes read out of `widget` (same
 * flag-bit selection and array layout as fn_80033380, its immediately
 * preceding sibling). Each source record's (x, z) position (offsets 0x0/
 * 0x8 of the same 0x14- or 0x18-byte stride array) is compared against a
 * fixed center point (extraData+0x48/0x4C) to compute a radial "dimple"
 * falloff: dx = |x - centerX| * 3.3333333, dz = |z - centerZ| * 3.3333333;
 * outside the square dx > 2.3 || dz > 2.3 the displacement is 0, otherwise
 * it is extraData+0x60 * (2.3 - dx) * (2.3 - dz), subtracted from the
 * record's own base Y before the vertex is written straight to the GX FIFO
 * (0xCC008000). Real widget/record field names and the exact visual
 * purpose (going by the shape of the math, a localized dent/impact-crater
 * deformation of an otherwise flat mesh) are unconfirmed - m2c-derived
 * control flow and field offsets are verified against the real
 * disassembly, but local names are still raw placeholders.
 */
s32 fn_800343F8(Actor *node, void *item) {
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f3;
    s32 var_r0;
    u16 temp_r0;
    u16 temp_r29_2;
    u16 temp_r29_3;
    u16 temp_r30_2;
    u16 temp_r31;
    u16 temp_r31_2;
    u16 temp_r31_3;
    u16 temp_r3;
    s32 var_ctr;
    u8 *temp_r28;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *var_r29;
    u8 *var_r30;

    temp_r5 = M2C_FIELD(node, void **, 0x74);
    temp_f29 = M2C_FIELD(temp_r5, f32 *, 0x60);
    temp_f30 = M2C_FIELD(temp_r5, f32 *, 0x48);
    temp_f31 = M2C_FIELD(temp_r5, f32 *, 0x4C);
    BindTextTexture((s32) M2C_FIELD(item, u16 *, 0xE));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    temp_r3 = M2C_FIELD(item, u16 *, 0xC);
    if (!(temp_r3 & 1) || (temp_r3 & 0x80)) {
        temp_r28 = (u8 *) item + 0x30;
        temp_r30 = temp_r28 + (M2C_FIELD(item, u16 *, 0x1C) * 0x14);
        FlushChannelState();
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        if (M2C_FIELD(item, u16 *, 0xC) & 1) {
            temp_r29 = temp_r30 + (M2C_FIELD(item, u16 *, 0x28) * 4);
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_RGBA4, 0xAU);
            GXSetArray(GX_VA_TEX0, temp_r30, 4U);
            temp_r30_2 = M2C_FIELD(temp_r29, u16 *, 0);
            temp_r31 = M2C_FIELD(temp_r29, u16 *, 2);
            var_r29 = temp_r29 + 4;
            if ((s32) temp_r30_2 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r30_2 * 3);
                for (var_ctr = 0; var_ctr < (s32) temp_r30_2; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 8);
                    temp_r0 = M2C_FIELD(var_r29, u16 *, 0xA);
                    var_r29 += 0xC;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
            if ((s32) temp_r31 > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, temp_r31 * 4);
                for (var_ctr = 0; var_ctr < (s32) temp_r31; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 4);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 6);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 8) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 8);
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0xA);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r29, u16 *, 0xC) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r29, u16 *, 0xC);
                    temp_r0 = M2C_FIELD(var_r29, u16 *, 0xE);
                    var_r29 += 0x10;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
        } else {
            temp_r31_2 = M2C_FIELD(temp_r30, u16 *, 0);
            temp_r29_2 = M2C_FIELD(temp_r30, u16 *, 2);
            var_r30 = temp_r30 + 4;
            if ((s32) temp_r31_2 > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r31_2 * 3);
                for (var_ctr = 0; var_ctr < (s32) temp_r31_2; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f0 = temp_f6 - temp_f30;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f1 = (10.0f / 3.0f) * var_f0;
                    var_f0 = temp_f7 - temp_f31;
                    if (var_f0 < 0.0f) {
                        var_f0 = -var_f0;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f0;
                    var_r0 = 0;
                    if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f0 = 0.0f;
                    } else {
                        var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f0);
                    *(f32 *)0xCC008000 = temp_f7;
                    temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                    var_r30 += 6;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
            if ((s32) temp_r29_2 > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, temp_r29_2 * 4);
                for (var_ctr = 0; var_ctr < (s32) temp_r29_2; var_ctr++) {
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                    temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x14);
                    temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                    var_f3 = temp_f6 - temp_f30;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                    temp_f4 = (10.0f / 3.0f) * var_f3;
                    var_f3 = temp_f7 - temp_f31;
                    if (var_f3 < 0.0f) {
                        var_f3 = -var_f3;
                    }
                    temp_f8 = (10.0f / 3.0f) * var_f3;
                    var_r0 = 0;
                    if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        var_f3 = 0.0f;
                    } else {
                        var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                    }
                    *(f32 *)0xCC008000 = temp_f6;
                    *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                    *(f32 *)0xCC008000 = temp_f7;
                    temp_r0 = M2C_FIELD(var_r30, u16 *, 6);
                    var_r30 += 8;
                    *(u16 *)0xCC008000 = temp_r0;
                }
                GXEnd();
            }
        }
    } else {
        temp_r28 = (u8 *) item + 0x30;
        temp_r30 = temp_r28 + (M2C_FIELD(item, u16 *, 0x1C) * 0x18);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        FlushChannelState();
        GXSetArray(GX_VA_NRM, temp_r28 + 0xC, 0x14U);
        GXSetArray(GX_VA_TEX0, temp_r28 + 0x14, 0x14U);
        temp_r29_3 = M2C_FIELD(temp_r30, u16 *, 0);
        temp_r31_3 = M2C_FIELD(temp_r30, u16 *, 2);
        var_r30 = temp_r30 + 4;
        if ((s32) temp_r29_3 > 0) {
            GXBegin(GX_TRIANGLES, GX_VTXFMT0, temp_r29_3 * 3);
            for (var_ctr = 0; var_ctr < (s32) temp_r29_3; var_ctr++) {
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                var_f0 = temp_f6 - temp_f30;
                if (var_f0 < 0.0f) {
                    var_f0 = -var_f0;
                }
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                temp_f1 = (10.0f / 3.0f) * var_f0;
                var_f0 = temp_f7 - temp_f31;
                if (var_f0 < 0.0f) {
                    var_f0 = -var_f0;
                }
                temp_f8 = (10.0f / 3.0f) * var_f0;
                var_r0 = 0;
                if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_f0 = 0.0f;
                } else {
                    var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                }
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = M2C_FIELD(temp_r4, f32 *, 4) - var_f0;
                *(f32 *)0xCC008000 = temp_f7;
                *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                var_f0 = temp_f6 - temp_f30;
                if (var_f0 < 0.0f) {
                    var_f0 = -var_f0;
                }
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                temp_f1 = (10.0f / 3.0f) * var_f0;
                var_f0 = temp_f7 - temp_f31;
                if (var_f0 < 0.0f) {
                    var_f0 = -var_f0;
                }
                temp_f8 = (10.0f / 3.0f) * var_f0;
                var_r0 = 0;
                if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_f0 = 0.0f;
                } else {
                    var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                }
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = M2C_FIELD(temp_r4, f32 *, 4) - var_f0;
                *(f32 *)0xCC008000 = temp_f7;
                *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                var_f0 = temp_f6 - temp_f30;
                if (var_f0 < 0.0f) {
                    var_f0 = -var_f0;
                }
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                temp_f1 = (10.0f / 3.0f) * var_f0;
                var_f0 = temp_f7 - temp_f31;
                if (var_f0 < 0.0f) {
                    var_f0 = -var_f0;
                }
                temp_f8 = (10.0f / 3.0f) * var_f0;
                var_r0 = 0;
                if ((temp_f1 > 2.3f) || (temp_f8 > 2.3f)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_f0 = 0.0f;
                } else {
                    var_f0 = temp_f29 * ((2.3f - temp_f1) * (2.3f - temp_f8));
                }
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = M2C_FIELD(temp_r4, f32 *, 4) - var_f0;
                *(f32 *)0xCC008000 = temp_f7;
                *(f32 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                temp_r0 = M2C_FIELD(var_r30, u16 *, 4);
                var_r30 += 6;
                *(f32 *)0xCC008000 = temp_r0;
            }
            GXEnd();
        }
        if ((s32) temp_r31_3 > 0) {
            GXBegin(GX_QUADS, GX_VTXFMT0, temp_r31_3 * 4);
            for (var_ctr = 0; var_ctr < (s32) temp_r31_3; var_ctr++) {
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 0) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                var_f3 = temp_f6 - temp_f30;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                temp_f4 = (10.0f / 3.0f) * var_f3;
                var_f3 = temp_f7 - temp_f31;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f8 = (10.0f / 3.0f) * var_f3;
                var_r0 = 0;
                if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_f3 = 0.0f;
                } else {
                    var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                }
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                *(f32 *)0xCC008000 = temp_f7;
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 0);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 2) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                var_f3 = temp_f6 - temp_f30;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                temp_f4 = (10.0f / 3.0f) * var_f3;
                var_f3 = temp_f7 - temp_f31;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f8 = (10.0f / 3.0f) * var_f3;
                var_r0 = 0;
                if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_f3 = 0.0f;
                } else {
                    var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                }
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                *(f32 *)0xCC008000 = temp_f7;
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 2);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 4) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                var_f3 = temp_f6 - temp_f30;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                temp_f4 = (10.0f / 3.0f) * var_f3;
                var_f3 = temp_f7 - temp_f31;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f8 = (10.0f / 3.0f) * var_f3;
                var_r0 = 0;
                if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_f3 = 0.0f;
                } else {
                    var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                }
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                *(f32 *)0xCC008000 = temp_f7;
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 4);
                temp_r4 = temp_r28 + (M2C_FIELD(var_r30, u16 *, 6) * 0x18);
                temp_f6 = M2C_FIELD(temp_r4, f32 *, 0);
                var_f3 = temp_f6 - temp_f30;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f7 = M2C_FIELD(temp_r4, f32 *, 8);
                temp_f4 = (10.0f / 3.0f) * var_f3;
                var_f3 = temp_f7 - temp_f31;
                if (var_f3 < 0.0f) {
                    var_f3 = -var_f3;
                }
                temp_f8 = (10.0f / 3.0f) * var_f3;
                var_r0 = 0;
                if ((temp_f4 > 2.3f) || (temp_f8 > 2.3f)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_f3 = 0.0f;
                } else {
                    var_f3 = temp_f29 * ((2.3f - temp_f4) * (2.3f - temp_f8));
                }
                *(f32 *)0xCC008000 = temp_f6;
                *(f32 *)0xCC008000 = (f32) (M2C_FIELD(temp_r4, f32 *, 4) - var_f3);
                *(f32 *)0xCC008000 = temp_f7;
                *(u16 *)0xCC008000 = (u16) M2C_FIELD(var_r30, u16 *, 6);
                temp_r0 = M2C_FIELD(var_r30, u16 *, 6);
                var_r30 += 8;
                *(u16 *)0xCC008000 = temp_r0;
            }
            GXEnd();
        }
    }
    return 0;
}

/**
 * @note Address: 0x800353CC
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Stores a f32 into the actor's own extra-data buffer at +0x78. Same
 * single-field-setter shape as the many confirmed
 * game/SetActorExtraData*Field*.c siblings.
 */
void SetActorExtraDataFloatField0x78(Actor *actor, f32 value) {
    void *extraData = actor->extraData;
    *(f32 *) ((u8 *) extraData + 0x78) = value;
}

/* Confirmed empirically (not just by convention): compiling an
 * equivalent plain-C Newton-Raphson refinement, and separately 2
 * independent scalar fmuls, with this project's real cflags
 * (-proc gekko -O4,p -fp_contract on) produces ordinary scalar
 * instructions in both cases - MWCC does NOT auto-synthesize
 * ps_rsqrte/ps_muls1/psq_l from scalar C here. Only this refinement
 * needs a real hand-transcribed asm block; see fn_800353D8's own doc
 * comment below for why the rest of the file doesn't. */
static inline f32 RsqrtNR3(register f32 x) {
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register f32 nr, est, scratch, result;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      nr, 0(pNRCoef), 0, 0
        ps_rsqrte  est, x
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      est, scratch, est
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      est, scratch, est
        fmuls      scratch, est, est
        ps_muls1   est, est, nr
        fnmsubs    scratch, scratch, x, nr
        fmuls      result, scratch, est
    }
#endif // clang-format on
    return result;
}

/**
 * @note Address: 0x800353D8
 * @note Size: 0x9C
 * @note Match: 95.13% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. A sibling
 * of the already-landed game/SetActorSubStateDirAndAngleAt0x48.c: computes a 2D delta
 * `(dx,dy) = (farg0-outer->0x38, farg1-outer->0x40)`, normalizes it
 * via the same `kRsqrtNRCoeffs` 3x Newton-Raphson rsqrt refinement,
 * and stores the normalized `(dx,dy)` into `outer->0x74`'s own sub-
 * object's own +0x20/+0x24 fields. Also stores `farg2` unchanged into
 * +0x28, `0.017453292f * -farg3` into +0x2C, `0.017453292f * farg4`
 * into +0x30, `farg5` unchanged into +0x34, `0.017453292f * farg6`
 * into +0x38, and sets a byte flag at +0x1F. `outer`'s real type is a
 * pointer despite `s32`-typed callers (see game/ForwardSpawnParams.c's
 * own real caller/header) - matches this project's common
 * raw-offset-cast convention. No struct/field/function names
 * confirmed beyond this shape.
 *
 * Only `RsqrtNR3`'s own body needs real Gekko paired-single SIMD
 * (m2c can't decode it, and plain C has no way to express
 * ps_rsqrte/ps_muls1/a paired-single psq_l load) - the rest of this
 * function (the delta computation, the 3 scale-multiply outputs, and
 * every store) is ordinary scalar C, not asm, since none of it
 * actually needs SIMD.
 *
 * NonMatching, 25/39 raw_bytes_match word-diffs, same length as
 * retail (0x9C/0x9C) - every diff is a same-opcode register-number
 * swap (confirmed instruction-by-instruction, not just by size): the
 * final 8 stores (0x78-0x98) are already byte-IDENTICAL, and the
 * diffs are confined to the delta/setup computation and RsqrtNR3's
 * own inlined body. Tried reordering RsqrtNR3's `nr`/`est`/`scratch`/
 * `result` locals and adding explicit `register` to fn_800353D8's own
 * locals - no effect on either. Not chased further.
 */
void fn_800353D8(s32 outer, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 dy = farg1 - *(f32 *) ((u8 *) outer + 0x40);
    f32 dx = farg0 - *(f32 *) ((u8 *) outer + 0x38);
    void *sub = *(void **) ((u8 *) outer + 0x74);
    f32 scale = DEG_TO_RAD(1.0f);
    f32 rsqrt = RsqrtNR3(dx * dx + dy * dy);

    *(f32 *) ((u8 *) sub + 0x20) = dx * rsqrt;
    *(f32 *) ((u8 *) sub + 0x24) = dy * rsqrt;
    *(f32 *) ((u8 *) sub + 0x28) = farg2;
    *(f32 *) ((u8 *) sub + 0x2C) = scale * -farg3;
    *(f32 *) ((u8 *) sub + 0x34) = farg5;
    *(f32 *) ((u8 *) sub + 0x30) = scale * farg4;
    *(f32 *) ((u8 *) sub + 0x38) = scale * farg6;
    *(u8 *) ((u8 *) sub + 0x1F) = 1;
}

/**
 * @note Address: 0x80035474
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Reads the actor's own extra-data +0x1C byte and returns 1 if it is
 * >= 7, else 0. Real field meaning unconfirmed.
 */
s32 fn_80035474(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 state = *((u8 *) extraData + 0x1C);
    return state >= 7;
}

/**
 * @note Address: 0x80035498
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * When the actor's state byte (extraData+0x1C) is not 0: sets it to 0x15,
 * drops the 0x40 flag of the actor at +0x80 and sets it on this one,
 * releases the actor at +0x84, gives that actor three history entries (ids
 * from +0x8C, +0x8A and +0x88 with kind 3 and times 1/6, 1/3 and 0),
 * installs fn_80036DFC as its callback with this actor as its owner
 * (extraData+0xC8/+0xCC) and sets its short field 0x28 to 1. Real struct
 * names past the offsets used here are unconfirmed - kept as raw offset
 * casts.
 */
void fn_80035498(Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;

    if (extra[0x1C] != 0) {
        u8 *otherExtra;
        Actor *other = *(Actor **) (extra + 0x84);
        Actor *first = *(Actor **) (extra + 0x80);

        otherExtra = (u8 *) other->extraData;

        extra[0x1C] = 0x15;
        first->flags &= ~0x40;
        actor->flags |= 0x40;
        fn_8002F588(other);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8C), 3, lbl_8029D0A4);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8A), 3, lbl_8029D0A8);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x88), 3, lbl_8029D088);
        *(void **) (otherExtra + 0xC8) = fn_80036DFC;
        *(Actor **) (otherExtra + 0xCC) = actor;
        SetActorExtraDataShortField0x28(other, 1);
    }
}

/**
 * @note Address: 0x80035574
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * fn_80035498's twin for the other state (byte extraData+0x1C not 7): the
 * same hand-over with the history entries in the opposite order (ids from
 * +0x88, +0x8A and +0x8C with times 1/3, 1/6 and 0) and fn_80036E50 as the
 * callback.
 */
void fn_80035574(Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;

    if (extra[0x1C] != 7) {
        u8 *otherExtra;
        Actor *other = *(Actor **) (extra + 0x84);
        Actor *first = *(Actor **) (extra + 0x80);

        otherExtra = (u8 *) other->extraData;

        extra[0x1C] = 0x15;
        first->flags &= ~0x40;
        actor->flags |= 0x40;
        fn_8002F588(other);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x88), 3, lbl_8029D0A8);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8A), 3, lbl_8029D0A4);
        AppendActorHistoryEntry(other, *(u16 *) (extra + 0x8C), 3, lbl_8029D088);
        *(void **) (otherExtra + 0xC8) = fn_80036E50;
        *(Actor **) (otherExtra + 0xCC) = actor;
        SetActorExtraDataShortField0x28(other, 1);
    }
}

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

/**
 * @note Address: 0x80036C98
 * @note Size: 0x164
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_80036E50, a state entry of the actor whose extraData holds
 * a pair of linked actors (+0x80, +0x84): raises the level's player by a
 * fixed amount above `actor`, starts the actor's event 0xD from the index
 * in extraData+0xA8, moves the 0x40 flag from the first linked actor to
 * `actor`, releases the second and queues eight history entries on it (the
 * time values are constants, the ids come from extraData+0x8C..0xA2),
 * zeroes its +0xC8 word and sets its short field 0x28 to 1. Real struct
 * names are unconfirmed - kept as raw offsets, like the neighbouring
 * functions. The leading parameter is dead (as in fn_80036E50).
 */
void fn_80036C98(s32 unused, Actor *actor) {
    u8 *extra = (u8 *) actor->extraData;
    Actor *player;
    Actor *first;
    u8 *secondExtra;
    Actor *second;

    player = g_levelData->player;
    player->pos.y = lbl_8029D128 + actor->pos.y;
    extra[0x1C] = 0x10;
    *(f32 *) (extra + 0x3C) = lbl_8029D12C;
    BindActorEventRecord(g_scene->eventRecords, *(s32 *) (extra + 0xA8), actor, (void *) 0xD);
    first = *(Actor **) (extra + 0x80);
    second = *(Actor **) (extra + 0x84);
    secondExtra = (u8 *) second->extraData;
    first->flags &= ~0x40;
    actor->flags |= 0x40;
    fn_8002F588(second);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x8C), 3, lbl_8029D130);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x9E), 3, lbl_8029D0A4);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x9E), 3, lbl_8029D134);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA0), 3, lbl_8029D0A4);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA2), 3, lbl_8029D138);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA0), 3, lbl_8029D13C);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0xA0), 3, lbl_8029D09C);
    AppendActorHistoryEntry(second, *(u16 *) (extra + 0x8C), 3, lbl_8029D088);
    *(s32 *) (secondExtra + 0xC8) = 0;
    SetActorExtraDataShortField0x28(second, 1);
}

/**
 * @note Address: 0x80036DFC
 * @note Size: 0x54
 * @note Match: 83.57% (fuzzy)
 *
 * NonMatching: register-allocation tiebreak plus a rlwimi-vs-2-
 * instruction bit-merge codegen choice for the +0x1b field (tried an
 * alternate C form, produced a different but still 2-instruction
 * sequence) - 18/22-instruction residual (matching total instruction
 * COUNT), accepted as an honest tiebreak.
 *
 * Sibling of this file's own fn_80036E50, given `a`'s own +0x74
 * substruct (`sub`): zeros `sub->0x84->0x74`'s own +0xc8/+0xcc fields,
 * clears bit 0x40 on `a`'s own +0x10 flags word, sets bit 0x40 on
 * `sub->0x80`'s own +0x10 flags word, sets `sub`'s own +0x1c byte to
 * 0 (not 7 like fn_80036E50), replaces the low 6 bits of `a`'s own
 * +0x1b byte with 2 (keeping its own top 2 bits), and copies `sub`'s
 * own +0x88 halfword into `a`'s own +0x14 field. Was previously
 * unclaimed; no real caller found via static analysis - may be reached
 * via a still-unidentified indirect call. Real signature has a dead
 * leading s32 param, matching fn_80036E50's own shape (confirmed via
 * disasm - the body only ever reads r4, never r3). Real struct/field
 * names unconfirmed - kept as raw offsets.
 */
void fn_80036DFC(s32 unused, void *a) {
    u8 *aB = (u8 *) a;
    u8 *sub = *(void **) (aB + 0x74);
    u8 *inner = *(void **) (sub + 0x84);
    u8 *other = *(void **) (sub + 0x80);

    inner = *(void **) (inner + 0x74);
    *(s32 *) (inner + 0xc8) = 0;
    *(s32 *) (inner + 0xcc) = 0;

    *(s32 *) (aB + 0x10) &= ~0x40;
    *(s32 *) (other + 0x10) |= 0x40;

    sub[0x1c] = 0;
    aB[0x1b] = (u8) ((aB[0x1b] & 0xC0) | 2);
    *(u16 *) (aB + 0x14) = *(u16 *) (sub + 0x88);
}

/**
 * @note Address: 0x80036E50
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Given `a`'s own +0x74 substruct (`sub`): zeros `sub->0x84->0x74`'s
 * own +0xc8/+0xcc fields, clears bit 0x40 on `a`'s own +0x10 flags
 * word, sets bit 0x40 on `sub->0x80`'s own +0x10 flags word, sets
 * `sub`'s own +0x1c byte to 7, and copies `sub`'s own +0x8c halfword
 * into `a`'s own +0x14 field. Was previously unclaimed; no real caller
 * (direct `bl` or function-pointer table) found via static analysis -
 * may be reached via a still-unidentified indirect call. Real
 * signature has a dead leading s32 param (confirmed via disasm - the
 * body only ever reads r4, never r3). Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_80036E50(s32 unused, void *a) {
    u8 *aB = (u8 *) a;
    u8 *sub = *(void **) (aB + 0x74);
    u8 *inner = *(void **) (sub + 0x84);
    u8 *other = *(void **) (sub + 0x80);

    inner = *(void **) (inner + 0x74);
    *(s32 *) (inner + 0xc8) = 0;
    *(s32 *) (inner + 0xcc) = 0;

    *(s32 *) (aB + 0x10) &= ~0x40;
    *(s32 *) (other + 0x10) |= 0x40;

    sub[0x1c] = 7;
    *(u16 *) (aB + 0x14) = *(u16 *) (sub + 0x8c);
}

/**
 * @note Address: 0x80036E98
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte counter at actor's own extra-data buffer
 * (`actor->extraData`, same buffer game/AllocExtraBuffer.c manages)
 * +0x1D by 1. Reached only through g_actorEventOpcodeTable via
 * game/ActorEventHandlerCluster_8002BE8C.c (0x80166C58, 508 entries) - that
 * caller's own `s32 value` extern is ABI-equivalent to this function's
 * real `Actor *actor` parameter (both single-register). Real meaning of
 * the counter is unconfirmed; sibling of
 * IncrementActorCounterByte0x1D_1 below (same file, immediately
 * following it in retail).
 */
void DecrementActorCounterByte0x1D_1(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] -= 1;
}

/**
 * @note Address: 0x80036EAC
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sibling of DecrementActorCounterByte0x1D_1 above
 * (retail-contiguous, immediately following it): increments the same
 * actor extra-data +0x1D byte counter by 1 instead. Reached only through
 * g_actorEventOpcodeTable via game/ActorEventHandlerCluster_8002BE8C.c.
 */
void IncrementActorCounterByte0x1D_1(Actor *actor) {
    u8 *extraData = actor->extraData;
    extraData[0x1D] += 1;
}

/**
 * @note Address: 0x80036EC0
 * @note Size: 0x278
 * @note Match: 100% (TRUE)
 *
 * Makes `owner` a code 6 actor. It gets a copy of itself (flagged 0x40, the
 * 0x60000000 flags cleared) and a child with a shape record buffer, and `slots` (two
 * rows of seven g_actorTable indices, then the texture's) is turned into the
 * shape indices and texture id the actor cycles through. `param` is kept.
 */
Actor *InitActorCode06(Actor *owner, ActorCode6Slots *slots, s32 param) {
    Actor *copy = AllocActor(3, (u32) owner, -1);
    Actor *child;
    ActorCode6ExtraData *extra;
    ActorCode6Body *body;
    s32 i;
    s32 j;

    copy->vecA = owner->vecA;
    copy->vecB = owner->vecB;
    copy->pos = owner->pos;
    copy->rot[0] = owner->rot[0];
    copy->rot[1] = owner->rot[1];
    copy->rot[2] = owner->rot[2];
    copy->scale = owner->scale;
    copy->flags |= 0x40;
    copy->flags &= 0x9FFFFFFF;
    copy->param2 = owner->param2;
    child = AllocChildActorWithShapeRecordBuffer(copy);
    InitCtxSubtypeAndAllocExtraData(owner, ACTOR_CODE_06);
    extra = (ActorCode6ExtraData *) owner->extraData;
    body = &extra->body;
    body->copy = copy;
    body->child = child;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 7; j++) {
            body->frames[i][j] = g_actorTable[slots->frames[i][j] - 1]->param2;
        }
    }
    body->texture = GetSceneTextureId(g_actorTable[slots->texture - 1]->param2);
    body->state = 0;
    body->param = param;
    owner->unk1B_lo = 2;
    owner->param2 = body->frames[0][0];
    body->unk44 = lbl_8029D088;
    body->unk03 = 0;
    body->unk0C = lbl_8029D110;
    body->unk10 = lbl_8029D0B0;
    body->unk18 = lbl_8029D088;
    body->unk14 = lbl_8029D088;
    body->unk1C = lbl_8029D088;
    body->unk5C = lbl_8029D140;
    return owner;
}
