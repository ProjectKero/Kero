#include <dolphin/types.h>
#include "game/Scene.h"
#include <dolphin/gx.h>
#include "game/Vec3NormalizeH.h"
#include "game/SetChannelMtx.h"
#include "game/Mtx44Identity.h"
#include "game/DrawEngineFlush.h"
#include "game/OctreeCollision.h"


#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/PsVec.h"
#include "game/ActorMarkerQueue.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/IndexedElementArray.h"
#include "game/DrawActorMarkerGeometry.h"
#include "game/ResourceSlotTable.h"
#include "game/macros.h"




extern const f32 lbl_8029ED18;


extern const f32 lbl_8029ED1C;


extern const f32 lbl_8029ED20;

/* Real signature unconfirmed beyond arg count/types (derived from this
 * function's own call site: 4 live registers - r3/r4/r5/r6 - none
 * reloaded between setup and the `bl`). SetGqr6AndCullOctree itself is a tiny,
 * already-independently-decompiled-elsewhere GQR6-setup-then-forward
 * wrapper that touches only r3/LR (see this file's own top comment) -
 * it transparently forwards every argument to still-undecompiled
 * CullOctreeMeshFaces, so the REAL argument count/types belong to that
 * function, not this one. Presumed to tessellate the 5 corner
 * records into `vertexBuf`'s own vertex-record list (it's the only
 * thing that could plausibly explain `vertexBuf->unk8`/`unk14` being
 * populated immediately after this call with no other write in
 * between). */

/**
 * @note Address: 0x800ADB64
 * @note Size: 0x460
 * @note Match: 100% (fuzzy)
 *
 * No-ops if g_scene->0x1c is NULL. Otherwise:
 *
 * 1. Picks 2 unit-length 3D direction vectors A/B (both sharing a common
 *    Y component, `lbl_8029ED18`) from `node`'s own float fields:
 *      A = normalize(|node->0x54| >= |node->0x60|
 *                     ? (node->0x5c, ED18, node->0x64)
 *                     : (node->0x50, ED18, node->0x58))
 *      B = normalize(node->0x44, ED18, node->0x4c)
 * 2. Builds a local list of 5 four-float "corner" records from A/B and
 *    `node`'s own +0x38 (right.x/right.y) / +0x40 (up) fields, using
 *    `scale` (this function's own 3rd argument) as a radius.
 * 3. Resets `vertexBuf`'s own +8 (count) to 0, then hands the 5 corner
 *    records to SetGqr6AndCullOctree (see that extern's own comment - real
 *    argument count/types belong to still-undecompiled CullOctreeMeshFaces,
 *    which this transparently forwards to) along with `g_scene
 *    ->0x1c` and `vertexBuf` itself; tessellates the corners into
 *    concrete draw commands appended to `vertexBuf`'s own +0x14 list and
 *    `vertexBuf`'s own +8 count (in WORDS, not shape count).
 * 4. If that produced any words, sets up a default channel matrix/TEV
 *    state (Mtx44Identity + SetChannelMtx(0, ...), then 3 TEV stage-7
 *    params + FlushChannelState) and drains `vertexBuf`'s own +0x14
 *    list: each entry is a kind word (3=triangle, 4=quad) followed by
 *    that many 0x14-byte vertex records (3 f32 position + 3 raw s16
 *    attributes), streamed straight to the GX FIFO via
 *    GXBegin(GX_TRIANGLES/GX_QUADS, GX_VTXFMT7, ...). Per vertex, 2 more
 *    f32 values are computed and appended after the position/attribute
 *    writes - a radial fade/gradient value along each of the 2 basis
 *    directions:
 *      rel = (record.x - right.x, record.y - right.y, record.z - up)
 *      out_A = lbl_8029ED20 - step * DOT(rel, A)
 *      out_B = lbl_8029ED20 - step * DOT(rel, B)
 *    where `step = lbl_8029ED20 / scale`, computed once before the
 *    drain loop.
 */
ASM void DrawActorMarkerGeometry(void *vertexBuf, void *node, f32 scale)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    clrlwi   r11, r1, 28
    mr       r12, r1
    subfic   r11, r11, -0x120
    stwux    r1, r1, r11
    mflr     r0
    stw      r0, 0x4(r12)
    stfd     f31, -0x10(r12)
    psq_st   f31, -0x8(r12), 0, 0
    stfd     f30, -0x20(r12)
    psq_st   f30, -0x18(r12), 0, 0
    stmw     r27, -0x34(r12)
    lwz      r5, g_scene(r0)
    fmr      f31, f1
    mr       r27, r3
    mr       r30, r4
    lwz      r0, 0x1c(r5)
    cmplwi   r0, 0x0
    beq      done

    lfs      f0, 0x54(r30)
    lfs      f1, 0x60(r30)
    ps_abs   f0, f0
    ps_abs   f1, f1
    fcmpo    cr0, f0, f1
    cror     2, 1, 2
    bne      pick_b_branch

    lfs      f0, 0x5c(r30)
    lfs      f1, lbl_8029ED18(r0)
    stfs     f0, 0x34(r1)
    stfs     f1, 0x38(r1)
    lfs      f0, 0x64(r30)
    stfs     f0, 0x3c(r1)
    lfs      f0, 0x44(r30)
    stfs     f0, 0x28(r1)
    stfs     f1, 0x2c(r1)
    lfs      f0, 0x4c(r30)
    stfs     f0, 0x30(r1)
    b        after_ab

pick_b_branch:
    lfs      f0, 0x50(r30)
    lfs      f1, lbl_8029ED18(r0)
    stfs     f0, 0x34(r1)
    stfs     f1, 0x38(r1)
    lfs      f0, 0x58(r30)
    stfs     f0, 0x3c(r1)
    lfs      f0, 0x44(r30)
    stfs     f0, 0x28(r1)
    stfs     f1, 0x2c(r1)
    lfs      f0, 0x4c(r30)
    stfs     f0, 0x30(r1)

after_ab:
    addi     r3, r1, 0x34
    bl       NormalizeVec3
    addi     r3, r1, 0x28
    bl       NormalizeVec3

    lfs      f11, 0x34(r1)
    addi     r5, r1, 0x80
    lfs      f12, 0x38(r1)
    li       r0, 0x0
    lfs      f8, 0x3c(r1)
    fneg     f7, f11
    lfs      f13, 0x28(r1)
    fneg     f6, f12
    lfs      f30, 0x2c(r1)
    fneg     f5, f8
    lfs      f10, 0x30(r1)
    lfs      f1, lbl_8029ED18(r0)
    fneg     f4, f13
    fneg     f3, f30
    lfs      f0, lbl_8029ED1C(r0)
    fneg     f2, f10
    stfs     f5, 0x88(r1)
    mr       r6, r27
    stfs     f8, 0xa8(r1)
    psq_l    f5, 0x8(r5), 1, 0
    li       r4, 0x5
    stfs     f2, 0x98(r1)
    psq_l    f9, 0xa8(r1), 1, 0
    stfs     f10, 0xb8(r1)
    psq_l    f8, 0x98(r1), 1, 0
    stfs     f1, 0xc8(r1)
    psq_l    f10, 0xb8(r1), 1, 0
    stfs     f7, 0x80(r1)
    psq_l    f7, 0xc8(r1), 1, 0
    stfs     f6, 0x84(r1)
    stfs     f4, 0x90(r1)
    psq_l    f2, 0x0(r5), 0, 0
    stfs     f3, 0x94(r1)
    stfs     f11, 0xa0(r1)
    psq_l    f3, 0x90(r1), 0, 0
    stfs     f12, 0xa4(r1)
    stfs     f13, 0xb0(r1)
    psq_l    f4, 0xa0(r1), 0, 0
    stfs     f30, 0xb4(r1)
    stfs     f1, 0xc0(r1)
    psq_l    f6, 0xb0(r1), 0, 0
    stfs     f0, 0xc4(r1)
    psq_l    f1, 0x38(r30), 0, 0
    psq_l    f11, 0xc0(r1), 0, 0
    ps_mul   f2, f2, f1
    psq_l    f0, 0x40(r30), 1, 0
    ps_mul   f3, f3, f1
    ps_mul   f4, f4, f1
    ps_mul   f6, f6, f1
    ps_mul   f11, f11, f1
    ps_madd  f5, f5, f0, f2
    ps_madd  f8, f8, f0, f3
    ps_madd  f9, f9, f0, f4
    ps_madd  f10, f10, f0, f6
    ps_madd  f7, f7, f0, f11
    ps_sum0  f2, f5, f2, f2
    ps_sum0  f3, f8, f3, f3
    ps_sum0  f6, f10, f6, f6
    fsubs    f0, f31, f2
    ps_sum0  f4, f9, f4, f4
    fsubs    f3, f31, f3
    fsubs    f1, f31, f6
    stfs     f0, 0x8c(r1)
    ps_sum0  f11, f7, f11, f11
    fsubs    f2, f31, f4
    stfs     f3, 0x9c(r1)
    fsubs    f0, f31, f11
    stfs     f1, 0xbc(r1)
    stfs     f2, 0xac(r1)
    stfs     f0, 0xcc(r1)
    stw      r0, 0x8(r27)
    lwz      r3, g_scene(r0)
    lwz      r3, 0x1c(r3)
    bl       SetGqr6AndCullOctree
    lwz      r28, 0x8(r27)
    cmpwi    r28, 0x0
    ble      done

    lwz      r29, 0x14(r27)
    addi     r3, r1, 0x40
    bl       Mtx44Identity
    addi     r4, r1, 0x40
    li       r3, 0x0
    bl       SetChannelMtx
    li       r3, 0x7
    bl       ClearVtxDesc
    li       r3, 0x7
    li       r4, 0x9
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x4
    li       r8, 0x0
    bl       SetVtxAttr
    li       r3, 0x7
    li       r4, 0xa
    li       r5, 0x1
    li       r6, 0x0
    li       r7, 0x3
    li       r8, 0x0
    bl       SetVtxAttr
    li       r3, 0x7
    li       r4, 0xd
    li       r5, 0x1
    li       r6, 0x1
    li       r7, 0x4
    li       r8, 0x0
    bl       SetVtxAttr
    bl       FlushChannelState
    lfs      f0, lbl_8029ED20(r0)
    li       r31, 0x0
    fdivs    f31, f0, f31
    b        loop_check

loop_top:
    lwz      r27, 0x0(r29)
    addi     r29, r29, 0x4
    cmpwi    r27, 0x4
    beq      quad_case
    bge      loop_advance
    cmpwi    r27, 0x3
    bge      tri_case
    b        loop_advance

tri_case:
    li       r3, 0x90
    li       r4, 0x7
    li       r5, 0x3
    bl       GXBegin
    li       r0, 0x3
    lfs      f2, lbl_8029ED20(r0)
    lis      r5, 0xcc01
    mtctr    r0

tri_loop:
    lfs      f3, 0x8(r29)
    lfs      f1, 0x4(r29)
    lfs      f0, 0x0(r29)
    stfs     f0, -0x8000(r5)
    stfs     f1, -0x8000(r5)
    stfs     f3, -0x8000(r5)
    lha      r4, 0x10(r29)
    lha      r3, 0xe(r29)
    lha      r0, 0xc(r29)
    sth      r0, -0x8000(r5)
    sth      r3, -0x8000(r5)
    sth      r4, -0x8000(r5)
    psq_l    f3, 0x0(r29), 0, 0
    psq_l    f0, 0x38(r30), 0, 0
    psq_l    f1, 0x8(r29), 1, 0
    addi     r29, r29, 0x14
    ps_sub   f3, f3, f0
    psq_l    f0, 0x40(r30), 1, 0
    psq_l    f4, 0x34(r1), 0, 0
    ps_sub   f1, f1, f0
    psq_l    f0, 0x28(r1), 0, 0
    ps_mul   f6, f3, f4
    psq_l    f5, 0x3c(r1), 1, 0
    ps_mul   f4, f3, f0
    psq_l    f0, 0x30(r1), 1, 0
    ps_madd  f5, f1, f5, f6
    psq_st   f1, 0x24(r1), 1, 0
    ps_madd  f0, f1, f0, f4
    psq_st   f3, 0x1c(r1), 0, 0
    ps_sum0  f6, f5, f6, f6
    ps_sum0  f4, f0, f4, f4
    fneg     f1, f6
    fneg     f0, f4
    fmadds   f1, f31, f1, f2
    fmadds   f0, f31, f0, f2
    stfs     f1, -0x8000(r5)
    stfs     f0, -0x8000(r5)
    bdnz     tri_loop
    b        loop_advance

quad_case:
    li       r3, 0x80
    li       r4, 0x7
    li       r5, 0x4
    bl       GXBegin
    li       r0, 0x4
    lfs      f2, lbl_8029ED20(r0)
    lis      r5, 0xcc01
    mtctr    r0

quad_loop:
    lfs      f3, 0x8(r29)
    lfs      f1, 0x4(r29)
    lfs      f0, 0x0(r29)
    stfs     f0, -0x8000(r5)
    stfs     f1, -0x8000(r5)
    stfs     f3, -0x8000(r5)
    lha      r4, 0x10(r29)
    lha      r3, 0xe(r29)
    lha      r0, 0xc(r29)
    sth      r0, -0x8000(r5)
    sth      r3, -0x8000(r5)
    sth      r4, -0x8000(r5)
    psq_l    f3, 0x0(r29), 0, 0
    psq_l    f0, 0x38(r30), 0, 0
    psq_l    f1, 0x8(r29), 1, 0
    addi     r29, r29, 0x14
    ps_sub   f3, f3, f0
    psq_l    f0, 0x40(r30), 1, 0
    psq_l    f4, 0x34(r1), 0, 0
    ps_sub   f1, f1, f0
    psq_l    f0, 0x28(r1), 0, 0
    ps_mul   f6, f3, f4
    psq_l    f5, 0x3c(r1), 1, 0
    ps_mul   f4, f3, f0
    psq_l    f0, 0x30(r1), 1, 0
    ps_madd  f5, f1, f5, f6
    psq_st   f1, 0x18(r1), 1, 0
    ps_madd  f0, f1, f0, f4
    psq_st   f3, 0x10(r1), 0, 0
    ps_sum0  f6, f5, f6, f6
    ps_sum0  f4, f0, f4, f4
    fneg     f1, f6
    fneg     f0, f4
    fmadds   f1, f31, f1, f2
    fmadds   f0, f31, f0, f2
    stfs     f1, -0x8000(r5)
    stfs     f0, -0x8000(r5)
    bdnz     quad_loop

loop_advance:
    mulli    r0, r27, 0x14
    srwi     r0, r0, 2
    add      r31, r0, r31
    addi     r31, r31, 0x1

loop_check:
    cmpw     r31, r28
    blt      loop_top

done:
    lwz      r10, 0x0(r1)
    psq_l    f31, -0x8(r10), 0, 0
    lfd      f31, -0x10(r10)
    psq_l    f30, -0x18(r10), 0, 0
    lfd      f30, -0x20(r10)
    lmw      r27, -0x34(r10)
    lwz      r0, 0x4(r10)
    mtlr     r0
    mr       r1, r10
    blr
#endif // clang-format on
}

/**
 * @note Address: 0x800ADFC4
 * @note Size: 0x1C0
 *
 * Takes `queue` = g_scene->0x64 (the AllocActorMarkerQueue-allocated
 * descriptor block). Both `bl` callers load `r3 = *(mgr + 0x64)` right
 * before the call, and `record.unk8`'s -1 sentinel and `count` are the
 * fields ResetActorMarkerQueue resets.
 *
 * If the queue holds nodes:
 * 1. Lazily allocates the IndexedElementArray at `vertexArray`
 *    (`CreateIndexedElementArray(4, 0x200, 0x100)`; freed by
 *    ResetActorMarkerQueue).
 * 2. Ensures message-texture resource slot 7 is loaded
 *    (`IsResourceSlotLoaded(7)` / `LoadResourceSlot(7)`).
 * 3. While `record.unk8` still holds the -1 sentinel, caches the
 *    texture-cache slot's item index into it via
 *    `GetTextureCacheSlot(texBindingCache, GetResourceSlotBinding(7))`.
 * 4. Resets the embedded render list via `SetDrawItemList`.
 * 5. Walks the queued node pointers at +0x58, picking a per-node
 *    `scale`:
 *    - kind 3 or 12 with `node->unk10 & 3` of 2 or 3: the node's
 *      sphere or capsule shape's radius.
 *    - kind 3 or 12 otherwise: the largest component of the node's
 *      +0x2C minus +0x20 extent, times lbl_8029ED20.
 *    - kind 4: `node->unk74->unk80`.
 *    - any other kind: `scale` keeps its previous value (retail reads it
 *      uninitialized for a leading entry of that kind too).
 *    then draws the node via DrawActorMarkerGeometry(vertexArray, node,
 *    scale).
 */
void FlushActorMarkerQueue(ActorMarkerQueue *queue) {
    f32 scale;

    if (queue->count != 0) {
        void *base;
        u8 *walk;
        s32 i;

        if (queue->vertexArray == NULL) {
            queue->vertexArray = CreateIndexedElementArray(4, 0x200, 0x100);
        }

        if (IsResourceSlotLoaded(7) == 0) {
            LoadResourceSlot(7);
        }

        if (queue->record.unk8 < 0) {
            DrawItemList *list;

            base = g_renderState.texBindingCache;
            list = GetTextureCacheSlot(base, GetResourceSlotBinding(7));

            queue->record.unk8 = list->items->unk8;
        }

        SetDrawItemList(&queue->list);

        walk = (u8 *) queue;
        for (i = 0; i < queue->count; i++) {
            u8 *node = *(u8 **) (walk + 0x58);
            u8 kind = node[0x16];

            switch (kind) {
            case 3:
            case 0xC: {
                switch (*(s32 *) (node + 0x10) & 3) {
                case 2:
                case 3: {
                    u16 shapeIndex = *(u16 *) (node + 0x14);
                    ShapeRecord *shape = g_scene->shapeTable->entries[shapeIndex].shape;

                    scale = shape->radius;
                    break;
                }
                default: {
                    Vec size;

                    SubVec(&size, (Vec *) (node + 0x2C), (Vec *) (node + 0x20));
                    scale = MAX(size.x, size.y);
                    if (scale < size.z) {
                        scale = size.z;
                    }
                    scale *= lbl_8029ED20;
                    break;
                }
                }
                break;
            }
            case 4:
                scale = *(f32 *) (*(u8 **) (node + 0x74) + 0x80);
                break;
            }

            DrawActorMarkerGeometry(queue->vertexArray, node, scale);
            walk += 4;
        }
    }
}
