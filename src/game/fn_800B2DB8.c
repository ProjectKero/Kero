#include <dolphin/types.h>

extern u8 lbl_80268D40[];

extern void fn_8012A03C(void *outMtx, void *a);
extern void TransformPoints(void *mtx, void *dst, void *src, s32 count);
/* see game/fn_800B2928.c's own comment - same unclear-signature extern. */
extern void fn_8012B604(void *self, f32 *outBounds, void *table);
/* real signature/purpose unconfirmed - not independently landed. */
extern void fn_8012BDC0(void *b, s32 unused);
extern s32 fn_800B2AEC(void *a, void *cur, void *arrBase);

/**
 * @note Address: 0x800B2DB8
 * @note Size: 0x1BC
 *
 * Part of the same previously-unclaimed 33-function cluster. Exact
 * structural twin of game/fn_800B2928.c - same `a`/`b`/`entry` signature,
 * same entry array-of-record-pointers iteration, same fn_8012B604-or-
 * direct `arrBase`/bounds resolution - but here the 6-float bounds buffer
 * is used for a plain, clean per-axis AABB overlap test (6 independent
 * reject checks: `x+m < b0`, `x-m > b3`, `y+m < b1`, `y-m > b4`,
 * `z+m < b2`, `z-m > b5`) rather than fn_800B2928.c's unusual corner-
 * clipped short-circuit test. Confirms that odd shape in fn_800B2928.c is
 * real (not a disasm misread) since this sibling, sharing every other
 * byte-for-byte structural detail, uses the straightforward version.
 *
 * NonMatching (raw_bytes_match: retail 444 bytes vs our 440, 67/118
 * instructions differ): fn_800B2AEC and fn_8012B604/fn_8012BDC0 are not
 * independently landed, so no byte-match attempted. Real logic and
 * control flow confirmed correct via full instruction cross-check against
 * ground-truth disasm. Same 2 residuals as game/fn_800B2928.c: retail
 * hoists a raw walking pointer for `entry`'s record array once before the
 * loop instead of re-deriving it from an index each iteration, and
 * `a`/`b`/`entry` land in different non-volatile registers (r26/r24/r27
 * there vs r26/r25/r24 here) - both register/loop-shape tie-breaks, not
 * logic gaps. Also same residual as game/fn_800B2928.c: the 6-float
 * bounds buffer is never written on the `self->8 == 0` path - reproduced
 * as a plain uninitialized local to match retail's real behavior.
 */
s32 fn_800B2DB8(void *a, void *b, void *entry) {
    u8 *a1 = (u8 *) a;
    u8 *e = (u8 *) entry;
    f32 mtx[16] __attribute__((aligned(16)));
    f32 bounds[6];
    void **rec;
    u16 count;
    s32 i;

    fn_8012A03C(mtx, b);
    TransformPoints(mtx, a1 + 0xb8, a1 + 0x28, 2);
    fn_8012BDC0(b, 0);

    count = *(u16 *) (e + 2);
    rec = (void **) (e + 4);

    for (i = 0; i < count; i++, rec++) {
        u8 *record = (u8 *) *rec;

        if (*(u8 *) (record + 0xc) & 1) {
            u8 *self = record + 0x20;
            void *arrBase;
            u16 *cur;
            s32 j;

            if (*(u16 *) (self + 8) != 0) {
                arrBase = lbl_80268D40;
                fn_8012B604(self, bounds, lbl_80268D40);
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 8) + 0x10);
            } else {
                arrBase = self + 0x10;
                cur = (u16 *) (self + *(u16 *) self * 0xc + *(u16 *) (self + 2) * 0xc + 0x10);
            }

            {
                f32 x = *(f32 *) (a1 + 0xb8);
                f32 y = *(f32 *) (a1 + 0xbc);
                f32 z = *(f32 *) (a1 + 0xc0);
                f32 m = *(f32 *) (a1 + 4);

                if (!((x + m) < bounds[0]) && !((x - m) > bounds[3]) &&
                    !((y + m) < bounds[1]) && !((y - m) > bounds[4]) &&
                    !((z + m) < bounds[2]) && !((z - m) > bounds[5])) {
                    for (j = 0; j < *(u16 *) (self + 4); j++) {
                        if (fn_800B2AEC(a, cur, arrBase) != 0) {
                            return 1;
                        }
                        cur = &cur[cur[0] + 1];
                    }
                }
            }
        }
    }

    return 0;
}
