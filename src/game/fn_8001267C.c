#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_8001267C.h"
#include "game/GetIndexedElementPtr.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/RotatePoint.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 kHalf; /* 0.5f - same .sdata literal-pool global already used for this
                    * exact "average 4 corners" idiom in game/DispatchActorMovementState.c's
                    * own case 33 (identical asm shape, see this file's own doc comment). */
extern f32 lbl_8029CAE8; /* 0.5f */
extern f32 lbl_8029CAF8; /* 0.75f */

/* Not independently landed - real signature inferred purely from this
 * function's own real disasm at its only call site: a single opaque
 * in/out scratch buffer (input words at +0/+4/+8/+0xc, output floats read
 * back at +0x1c and +0x24 - real total size unconfirmed beyond that,
 * kept as a raw byte buffer). Returns a small classification code
 * (this function only ever tests values 1/3). */
extern s32 fn_800AFC50(void *buf);

/**
 * @note Address: 0x8001267C
 * @note Size: 0x27C
 * @note Match: 88.75%
 *
 * Ground/ledge-probe search helper - see include/game/fn_8001267C.h's own
 * comment for the real signature derivation. `obj->0x110` owns the same
 * `track` descriptor documented across this cluster's siblings (`track->
 * 0x78` an indexed Vec3 array context passed to `MaybeGetIndexedElementPtr`,
 * `track->0x7e` the current cursor, `track->0x80` its count, `track->0x94`
 * a 2nd, distinct loop-iteration count).
 *
 * 2 early-out paths, both ending in the same "fetch a track Vec3 and copy
 * it into `*pos` (raw word copy, not a float conversion - matches every
 * call site's own `s32 pos[3]` local), return 3" shape: one when the next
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
 * itself, calling the still-unclaimed `fn_800AFC50` per element with a
 * 0x10-byte packed struct (the element's own `+0xa8` word plus the local
 * Vec3's 3 words) and dispatching on its return: 1 or 2 each overwrite
 * `*pos` from 2 of `fn_800AFC50`'s own scratch-buffer output fields (bias
 * by `obj->0x80`, a float distinct from `track->0x80`'s u16 count) and
 * return a small classification derived from the winning element's own
 * `+0x10` flags word; any other outcome continues the loop; falling off
 * the end returns 0.
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/fn_8001267C.s / the retail DOL directly).
 */
s32 fn_8001267C(void *actor, void *obj, s32 kind, s32 *pos, void **hitOut) {
    u8 *track = *(u8 **) ((u8 *) obj + 0x110);
    u16 cursor = *(u16 *) (track + 0x7e);
    u16 count = *(u16 *) (track + 0x80);
    s32 nextIdx = (s32) cursor + kind;

    if (nextIdx >= (s32) count) {
        void *ctx = *(void **) (track + 0x78);
        s32 *elem = (s32 *) MaybeGetIndexedElementPtr(ctx, (u32) (count - 1));
        pos[0] = elem[0];
        pos[1] = elem[1];
        pos[2] = elem[2];
        return 3;
    }

    if (*(s32 *) (track + 0x94) <= 0) {
        return 0;
    }

    {
        void *ctx = *(void **) (track + 0x78);
        s32 *elem = (s32 *) MaybeGetIndexedElementPtr(ctx, (u32) nextIdx);
        pos[0] = elem[0];
        pos[1] = elem[1];
        pos[2] = elem[2];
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
        f32 vec[3];
        s32 vecWords[3];
        u8 *elem;
        s32 i;
        u8 buf[0x28];

        {
            register void *a = (u8 *) obj + 0x104;
            register void *b = pos;
            register void *out = vec;
            ASM { psq_l f3, 0x0(a), 0, 0 ; psq_l f1, 0x0(b), 0, 0 ; psq_l f2, 0x8(a), 1, 0 ; \
                  psq_l f0, 0x8(b), 1, 0 ; ps_add f3, f3, f1 ; ps_add f2, f2, f0 ; \
                  psq_st f3, 0x0(out), 0, 0 ; psq_st f2, 0x8(out), 1, 0 }
        }

        vecWords[0] = *(s32 *) &vec[0];
        vecWords[1] = *(s32 *) &vec[1];
        vecWords[2] = *(s32 *) &vec[2];

        elem = track;
        for (i = 0; i < *(s32 *) (track + 0x94); i++, elem += 0x14) {
            *(s32 *) (buf + 0x0) = *(s32 *) (elem + 0xa8);
            *(s32 *) (buf + 0x4) = vecWords[0];
            *(s32 *) (buf + 0x8) = vecWords[1];
            *(s32 *) (buf + 0xc) = vecWords[2];

            switch (fn_800AFC50(buf)) {
            case 1: {
                void *ptr;

                if (hitOut != NULL) {
                    *hitOut = *(void **) (buf + 0x0);
                }

                *(f32 *) &pos[0] = *(f32 *) (buf + 0x4);
                *(f32 *) &pos[1] = *(f32 *) (buf + 0x24) - *(f32 *) ((u8 *) obj + 0x80);
                *(f32 *) &pos[2] = *(f32 *) (buf + 0xc);

                if (!(vec[1] - *(f32 *) (buf + 0x24) <= *(f32 *) ((u8 *) obj + 0x80))) {
                    continue;
                }

                ptr = *(void **) (buf + 0x0);
                return ((*(u32 *) ((u8 *) ptr + 0x10) & 0x00200000) != 0) + 1;
            }
            case 2: {
                void *ptr;

                if (hitOut != NULL) {
                    *hitOut = *(void **) (buf + 0x0);
                }

                *(f32 *) &pos[0] = *(f32 *) (buf + 0x4);
                *(f32 *) &pos[1] = *(f32 *) (buf + 0x1c) - *(f32 *) ((u8 *) obj + 0x80);
                *(f32 *) &pos[2] = *(f32 *) (buf + 0xc);

                ptr = *(void **) (buf + 0x0);
                if (*(u32 *) ((u8 *) ptr + 0x10) & 0x800) {
                    if (*(f32 *) (buf + 0x1c) - vec[1] <= lbl_8029CAF8) {
                        return 2;
                    }
                } else {
                    if (*(f32 *) (buf + 0x1c) - vec[1] <= lbl_8029CAE8) {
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
