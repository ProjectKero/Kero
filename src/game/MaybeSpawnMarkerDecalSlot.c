#include <dolphin/types.h>
#include "game/fn_8012F588.h"
#include "game/FreeIndexedElementArray.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void fn_800C98C0(void *ctx, s32 count, f32 *corners, void *vertexBuf); /* real signature
    confirmed via game/DrawChampionTrailMarkerDecal.c/game/MaybeDrawActorMarkerGeometry.c's own already-landed calls */
extern void fn_8012F170(s32 flag); /* still undecompiled */
extern f32 lbl_802510C0[20]; /* 5 corner groups x 4 floats {x,y,z/pad,delta} - shared scratch
                               * "corners" buffer for fn_800C98C0, same convention as the local
                               * stack arrays MaybeDrawActorMarkerGeometry.c/DrawChampionTrailMarkerDecal.c build */

/**
 * @note Address: 0x800C6F68
 * @note Size: 0x1B4
 * @note Match: 82.41%
 *
 * Appends a new "marker decal" slot to `arg0`'s own fixed-capacity
 * (0x40) array at +0x3a0 (stride 0x1c, count at +0x39c) - a NO-OP if
 * already full. Looks up `arg1->0x14` (an index, u16) into `arg0`'s
 * own +0x2d8 table (stride >= 0x10, only the +8 field is read here) to
 * find `entry`, whose own +0x2e (u16) seeds the new slot's +0x14. Lazily
 * allocates an IndexedElementArray via fn_8012F588(4, 0x200, 0x100) -
 * same allocator/args as game/MaybeFlushActorMarkerQueue.c's own
 * `trail` local - into the slot's +0x18.
 *
 * If that allocation succeeds, computes 5 "corner delta" values into
 * the shared `lbl_802510C0` scratch buffer: for each of 5 fixed
 * template corners (real content not confirmed - likely a symmetric
 * footprint/basis, same role as MaybeDrawActorMarkerGeometry.c's own
 * local `corners[10]`), dots the template's xyz against
 * {arg1->0x38, arg1->0x3c, arg1->0x40} (the query actor's own forward-ish
 * basis vector) and stores `farg0 - dot` back into each group's 4th
 * float. Hands that buffer to fn_800C98C0 (real 4-arg signature already
 * confirmed elsewhere in this project - m2c guessed a bogus 14-argument
 * call here from live-but-unused registers at this specific call site,
 * a real instance of the over-guessing bug class this project's own
 * playbook warns about) along with the slot's own vertex-record list
 * (`+0x18`, freshly (re)allocated above).
 *
 * If that produced any vertex-record words (`list->0x8 > 0`), commits
 * the new slot: caches `arg1`'s own position (+0x38/+0x3c/+0x40) and a
 * back-pointer to `arg1` plus `farg0` itself into the slot, marks
 * `arg1`'s own +0x10 flags bit 0x40 (a "marker already spawned" latch,
 * plausibly), increments the slot count, and returns 1. Otherwise frees
 * the just-allocated (but empty) list via MaybeFreeIndexedElementArray
 * and returns 0 (also the return value whenever the slot array is
 * already full).
 *
 * Part of the same previously fully-unclaimed 0x800C6F68-0x800C97C8 gap
 * as game/ClipPolygonAgainstPlane.c/game/MaybeAppendVisibleMeshFaces.c/
 * game/MaybeQueryOctreeNodeForRayHits.c - unlike those 3 (a box/mesh
 * clip+ray-query subsystem), this one is its own thing, sharing only
 * fn_800C98C0/the "kind + 0x14-byte vertex records" convention with the
 * project's separate Champion-mode actor-marker-decal cluster
 * (game/MaybeDrawActorMarkerGeometry.c and neighbors) - reinforcing
 * that this whole gap is NOT related to the neighboring sound-test menu
 * cluster it happens to sit next to in address space (see
 * game/ClipPolygonAgainstPlane.c's own doc comment for that finding).
 *
 * `arg0`/`arg1`'s real struct names beyond the confirmed offsets are
 * unconfirmed - kept as raw offsets, same convention as every other
 * first-time decompile in this project. m2c can't decode the
 * paired-single dot-product math (ps_mul/ps_madd/ps_sum0); the
 * straight-line, branch-free block is hand-transcribed as a real asm
 * island instead (matching this project's established ps_math_asm_blocks
 * convention), rather than hand-derived as scalar C, since a wrong
 * transcription there is far more likely to silently miscompute than a
 * literal copy of the real instructions. NonMatching - control
 * flow/fields/callees confirmed correct via disasm.
 */
s32 MaybeSpawnMarkerDecalSlot(void *arg0, void *arg1, f32 farg0) {
    u8 *a0 = (u8 *) arg0;
    u8 *a1 = (u8 *) arg1;
    s32 count = *(s32 *) (a0 + 0x39c);

    if (count < 0x40) {
        u8 *table = *(u8 **) (a0 + 0x2d8);
        u16 idx = *(u16 *) (a1 + 0x14);
        u8 *entry = *(u8 **) (table + idx * 8 + 8);
        u8 *ctx = a0 + count * 0x1c + 0x3a0;
        void *list;

        *(u16 *) (ctx + 0x14) = *(u16 *) (entry + 0x2e);
        *(void **) (ctx + 0x18) = fn_8012F588(4, 0x200, 0x100);
        list = *(void **) (ctx + 0x18);

        if (list != NULL) {
            f32 dot0, dot1, dot2, dot3, dot4;

            {
                register f32 *corners = lbl_802510C0;
                register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11;
                register f32 *pQuery = (f32 *) a1;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l   ps_1, 0x38(pQuery), 0, 0
                    psq_l   ps_0, 0x40(pQuery), 1, 0
                    psq_l   ps_3, 0x0(corners), 0, 0
                    psq_l   ps_5, 0x10(corners), 0, 0
                    ps_mul  ps_3, ps_3, ps_1
                    psq_l   ps_7, 0x20(corners), 0, 0
                    psq_l   ps_9, 0x30(corners), 0, 0
                    ps_mul  ps_5, ps_5, ps_1
                    psq_l   ps_11, 0x40(corners), 0, 0
                    ps_mul  ps_7, ps_7, ps_1
                    psq_l   ps_2, 0x8(corners), 1, 0
                    ps_mul  ps_9, ps_9, ps_1
                    psq_l   ps_4, 0x18(corners), 1, 0
                    ps_mul  ps_11, ps_11, ps_1
                    ps_madd ps_2, ps_2, ps_0, ps_3
                    psq_l   ps_6, 0x28(corners), 1, 0
                    psq_l   ps_8, 0x38(corners), 1, 0
                    psq_l   ps_10, 0x48(corners), 1, 0
                    ps_madd ps_4, ps_4, ps_0, ps_5
                    ps_madd ps_6, ps_6, ps_0, ps_7
                    ps_madd ps_8, ps_8, ps_0, ps_9
                    ps_madd ps_10, ps_10, ps_0, ps_11
                    ps_sum0 ps_3, ps_2, ps_3, ps_3
                    ps_sum0 ps_7, ps_6, ps_7, ps_7
                    ps_sum0 ps_9, ps_8, ps_9, ps_9
                    ps_sum0 ps_5, ps_4, ps_5, ps_5
                    ps_sum0 ps_11, ps_10, ps_11, ps_11
                }
#endif // clang-format on
                dot0 = ps_3;
                dot1 = ps_5;
                dot2 = ps_7;
                dot3 = ps_9;
                dot4 = ps_11;
            }

            lbl_802510C0[3] = farg0 - dot0;
            lbl_802510C0[7] = farg0 - dot1;
            lbl_802510C0[11] = farg0 - dot2;
            lbl_802510C0[15] = farg0 - dot3;
            lbl_802510C0[19] = farg0 - dot4;

            fn_800C98C0(arg0, 5, lbl_802510C0, list);

            if (*(s32 *) ((u8 *) list + 8) > 0) {
                fn_8012F170(1);
                *(f32 *) (ctx + 0x0) = *(f32 *) (a1 + 0x38);
                *(f32 *) (ctx + 0x4) = *(f32 *) (a1 + 0x3c);
                *(f32 *) (ctx + 0x8) = *(f32 *) (a1 + 0x40);
                *(void **) (ctx + 0x10) = arg1;
                *(f32 *) (ctx + 0xc) = farg0;
                *(s32 *) (a1 + 0x10) |= 0x40;
                *(s32 *) (a0 + 0x39c) = count + 1;
                return 1;
            }

            MaybeFreeIndexedElementArray(list);
            *(void **) (ctx + 0x18) = NULL;
        }
    }

    return 0;
}
