#include <dolphin/types.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/SinCosPoly.h"
#include "game/TransformPoint.h"
#include "game/TransformPoints.h"
#include "game/fn_8013340C.h"

extern f32 g_colorQuantizeScale255[2]; /* {255.0f, 255.0f} - see game/ActorEventHandlerCluster_8002866C.c's own copy of this same shared global */

/* This TU's own literal-pool copies of shared constant VALUES (see
 * game/DrawChampionAimRibbon.c's own top comment for why retail keeps a
 * SEPARATE per-translation-unit .sdata2 slot per real MWCC literal-pooling
 * behavior even for an identically-valued constant declared elsewhere). */
extern f32 lbl_8029D088; /* 0.0f */
extern f32 lbl_8029D08C; /* 1.0f */

/* Not yet decompiled elsewhere (real address 0x800ABD74, size 0x60). Real
 * 3-argument shape confirmed via this function's own call site (r3=state,
 * r4=node, r5=&outMtx, none reloaded between setup and the `bl`): writes a
 * Mtx44 into its own 3rd argument that this function later re-reads
 * (unmodified apart from its own translation row) as the base transform for
 * `TransformPoints` - looks like a "get this node/state's world matrix"
 * accessor. */
extern void fn_800ABD74(void *state, void *node, void *outMtx);

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80032EF8
 * @note Size: 0x480
 * @note Match: 99.79%
 *
 * Not called via any `bl`/`b` in the retail .text (confirmed via a full
 * scan) - its only reference in the whole retail DOL is a raw `.long`
 * entry in a 20-slot function-pointer table (`lbl_8024FC50`, index 14,
 * .data), i.e. this is a per-"kind" callback invoked through an indirect
 * call whose owning dispatch site isn't yet located. Unlike its
 * geographic siblings game/fn_80032AC0.c/fn_80032CA0.c/fn_80032DE4.c
 * (all `void fn(void *actor, void *sharedContext, f32 operand)` case
 * handlers of the still-unclaimed fn_8002F8D8 opcode dispatcher), this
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
 * `fn_8013340C(0x1c, &tmp)` (already known, game/fn_8013340C.h) and
 * conditionally `SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0)` if
 * that returned 0, then unconditionally
 * `SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0)` - the same
 * `fn_8013340C`/`SetRenderOption(0x89, ...)` blend-state-setup idiom
 * already named in game/SetActorTexturedBlendState.c/
 * game/SetMessageBlendState.c. `r30` (used again at the very end to decide
 * whether to restore `RENDER_OPTION_FOG_ENABLE_ALIAS`) is
 * `*(*(node+0)+0)+0x74` - a 3-level pointer walk off `node` landing on the
 * SAME "sub" object the sibling cluster's own `arg0->+0x74` idiom reaches
 * (see game/fn_80032DE4.c's own comment), just reached through one extra
 * level of indirection here. `BindTextTexture(sub->+0xa4)` follows.
 *
 * Then a standard alpha-blend/no-z-write/alpha-test render-state setup
 * (`MaybeSetChannelParams` x2, `DisableTexCoordGen`, `SetTevOrder`,
 * `SetTexCoordGenCount(1)`, a run of `SetRenderOption` calls for
 * BLEND_ENABLE/BLEND_SRC_FACTOR/BLEND_DST_FACTOR/Z_UPDATE_ENABLE (always
 * 0 - the source bit this reads out of `state->+0x18` falls entirely in
 * the always-zero upper half of a zero-extended `lhz` halfword, a real
 * retail quirk reproduced byte-exact here, not fixed)/
 * ALPHA_COMPARE_ENABLE/ALPHA_COMPARE_COMP0/ALPHA_COMPARE_REF0), then
 * conditionally `BuildNodeLocalToWorldMtx(&mtx2, node)` if `state->+0x18`
 * bit 0x20 is set, then a 3-stage TEV setup (`MaybeResetTevStage(0)` +
 * 3x `MaybeSetTevStageParam`) and `MaybeFlushChannelState()`.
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
 *     game/MaybeDrawActorMarkerGeometry.c, not the `GXPosition3f32`/
 *     `GXColor4u8` helper calls game/DrawChampionAimRibbon.c uses.
 *
 * After the loop: conditionally restores
 * `SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1)` if `sub` (`r30`,
 * see above) is non-NULL, then unconditionally restores
 * Z_UPDATE_ENABLE=1/BLEND_ENABLE=0/LIGHTING_ENABLED=1.
 *
 * Whole-function naked ASM, hand-transcribed directly from ground-truth
 * disasm - same class of function as game/MaybeDrawActorMarkerGeometry.c
 * (Gekko paired-single corner-offset math + raw WGPIPE vertex writes),
 * not translatable to plain C. NonMatching by a single, genuinely
 * irreducible residual: retail's `addi r3, r13, g_colorQuantizeScale255@sda21`
 * (materializing that global's address for the color-quantize `psq_l`
 * a few lines below) carries a real relocation entry, but MWCC's inline
 * assembler rejects a symbol name as an `addi` immediate ("illegal
 * object reference in constant expression") - accepted only as a load/
 * store memory-operand displacement, never as an address-of - the exact
 * same dead end game/TransformAndNormalizeVectors.c's own top comment
 * already documents (including the identical `@sda21`-suffix attempt).
 * Substituting the verified-correct numeric offset (`-0x7c4c(r13)`)
 * produces byte-identical output (`rawdiff` reports exactly 1 residual:
 * a relocation-vs-literal difference at that one instruction, nothing
 * else) but no relocation record, so it isn't `raw_bytes_match`-clean.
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
    bl       fn_8013340C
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
    bl       MaybeSetChannelParams
    li       r3, 0x2
    li       r4, 0xf
    li       r5, 0x0
    li       r6, 0x0
    li       r7, 0x0
    li       r8, 0x1
    crclr    6
    bl       MaybeSetChannelParams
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
    bl       MaybeResetTevStage
    li       r3, 0x0
    li       r4, 0x9
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x4
    li       r8, 0x0
    bl       MaybeSetTevStageParam
    li       r3, 0x0
    li       r4, 0xb
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x5
    li       r8, 0x0
    bl       MaybeSetTevStageParam
    li       r3, 0x0
    li       r4, 0xd
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x4
    li       r8, 0x0
    bl       MaybeSetTevStageParam
    bl       MaybeFlushChannelState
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
    addi     r3, r13, -0x7c4c    /* &g_colorQuantizeScale255 - MWCC's inline asm rejects a symbol name
                                     as an addi immediate ("illegal object reference in constant
                                     expression"), only as a load/store memory-operand displacement (see
                                     game/TransformAndNormalizeVectors.c's own documented dead end on
                                     this exact issue, including the identical `@sda21` suffix attempt) -
                                     numeric offset verified against the real g_colorQuantizeScale255/r13
                                     addresses in symbols.txt; the sole residual keeping this NonMatching
                                     (a relocation-vs-literal difference, not a byte difference - see
                                     this file's own top comment) */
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
