#include <dolphin/types.h>
#include "game/fn_80021620.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/fn_80040FEC.h"
#include "game/fn_8003ED64.h"

extern void *g_levelData;
extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - shared message/UI GX-state blob */
extern u8 lbl_80168EE0[]; /* per-course-segment metadata table, stride 0x14 - see
                            * game/UpdateSwingRotationMovementState.c's own extern comment */

extern f32 lbl_8029CAD4; /* 0.0f */
extern f32 lbl_8029CADC; /* 0.8f */
extern f32 lbl_8029CAE8; /* 0.5f */
extern f32 lbl_8029CB0C; /* 100.0f */
extern f32 lbl_8029CB1C; /* 0.9f */

/* Real 3-arg signature (project-wide, see kero_ai_callback_misidentification /
 * this file's own commit history) - a genuine hidden 3rd float argument
 * some earlier callers still miss. */
extern void MaybeInvokeMarkerCallbackB(s32 code, void *pos, f32 arg2);

/**
 * @note Address: 0x80021620
 * @note Size: 0x3F8
 * @note Match: 66.37%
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
 * `fn_80040FEC(track, track+0x54, 0)`; on success (nonzero), runs an
 * XZ-distance check against `lbl_80168EE0[obj->0x78]`'s own threshold
 * field using `track->0x78`'s indexed array (bails if the distance from
 * the array's first to last element is too big), then `fn_8003ED64(track)`,
 * then walks `track->0x94` fixed-stride (0x14-byte) elements starting at
 * `track` itself looking for one with flag `0x800` set on its own `+0xa8`
 * ->`+0x10` word, re-checking the same distance threshold against that
 * element's own indexed array entry (bails on the first one exceeding it).
 * Either way (skipped or completed the walk), finally fires
 * `MaybeInvokeMarkerCallbackB` (event 0x14b if `obj->0x78 == 7`, else
 * 0x14a) at `actor`'s own position and returns 1.
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/fn_80021620.s / the retail DOL directly).
 */
s32 fn_80021620(void *actor, void *obj, u16 state114) {
    u8 *track = *(u8 **) ((u8 *) obj + 0x110);

    {
        u8 *lvl = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xe)) * 0xa0 + 0x14;

        if (*(u8 *) (lvl + 0x70) != 3) {
            *(u8 *) (lvl + 0x67) = 3;

            if (*(void **) ((u8 *) obj + 0x118) != NULL) {
                void *ctx = *(void **) ((u8 *) obj + 0xd0);
                void *chain = *(void **) ((u8 *) ctx + 4);
                void *entry = *(void **) ((u8 *) chain + 8);
                u16 texId = *(u16 *) ((u8 *) entry + 0x2e);
                void *slot = GetMessageTexCacheSlot(((RenderState *) lbl_8029A810)->messageTexCacheBase, texId);

                if (slot != NULL && *(u8 *) ((u8 *) slot + 0x1e) != 0) {
                    void *field = *(void **) ((u8 *) obj + 0x118);
                    u16 sum = *(u8 *) ((u8 *) field + 0x27) + *(u16 *) ((u8 *) obj + 0xe0);
                    void *dst = *(void **) ((u8 *) slot + 0x20);
                    *(u16 *) ((u8 *) dst + 8) = sum;
                }
            }
        }
    }

    if (*(u32 *) ((u8 *) g_levelData + 4) & 0x00100000) {
        return 0;
    }

    {
        s32 courseState = (*(u32 *) ((u8 *) g_levelData + 4) & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29c);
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
        s32 courseState = (*(u32 *) ((u8 *) g_levelData + 4) & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29c);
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
        *(u32 *) ((u8 *) g_levelData + 4) |= 0x20;
        return 0;
    default:
        break;
    }

    *(s32 *) (track + 0x18) = *(s32 *) ((u8 *) actor + 0x38);
    *(s32 *) (track + 0x1c) = *(s32 *) ((u8 *) actor + 0x3c);
    *(s32 *) (track + 0x20) = *(s32 *) ((u8 *) actor + 0x40);

    if (*(u32 *) ((u8 *) g_levelData + 4) & 1) {
        *(f32 *) track = *(f32 *) track * lbl_8029CB1C;
    } else {
        s32 courseState = (*(u32 *) ((u8 *) g_levelData + 4) & 0x08000000) ? -1 : *(s32 *) ((u8 *) g_levelData + 0x29c);
        if (courseState == 9) {
            *(f32 *) track = *(f32 *) track * lbl_8029CADC;
        } else {
            *(f32 *) track = *(f32 *) track * lbl_8029CAE8;
        }
    }

    *(u16 *) (track + 0x7e) = 0;
    *(f32 *) (track + 0x8c) = lbl_8029CAD4;
    *(s32 *) (track + 0x24) = *(s32 *) ((u8 *) obj + 0xf8);
    *(s32 *) (track + 0x28) = *(s32 *) ((u8 *) obj + 0xfc);
    *(s32 *) (track + 0x2c) = *(s32 *) ((u8 *) obj + 0x100);

    if (fn_80040FEC(track, track + 0x54, 0) != 0) {
        u16 count = *(u16 *) (track + 0x80);
        void *arrBase;
        f32 *first;
        f32 *last;
        f32 delta[3];
        f32 dist;
        u8 *seg;

        arrBase = *(void **) ((u8 *) *(void **) (track + 0x78) + 0x14);
        first = (f32 *) arrBase;
        last = (f32 *) ((u8 *) arrBase + (count - 1) * 0xc);
        delta[0] = last[0] - first[0];
        delta[2] = last[2] - first[2];
        dist = ComputeXZDistance(delta);

        seg = lbl_80168EE0 + *(u16 *) ((u8 *) obj + 0x78) * 0x14;
        if (dist > *(f32 *) (seg + 8)) {
            return 0;
        }

        fn_8003ED64(track);

        {
            u8 *elem = track;
            s32 i;

            for (i = 0; i < *(s32 *) (track + 0x94); i++, elem += 0x14) {
                void *ptr = *(void **) (elem + 0xa8);

                if (*(u32 *) ((u8 *) ptr + 0x10) & 0x800) {
                    s32 idx = *(s32 *) (elem + 0x98);
                    f32 *elemPos = (f32 *) ((u8 *) arrBase + (idx - 1) * 0xc);

                    delta[0] = elemPos[0] - first[0];
                    delta[2] = elemPos[2] - first[2];
                    dist = ComputeXZDistance(delta);

                    seg = lbl_80168EE0 + *(u16 *) ((u8 *) obj + 0x78) * 0x14;
                    if (dist > *(f32 *) (seg + 8)) {
                        return 0;
                    }
                }
            }
        }
    }

    {
        s32 code = (*(u16 *) ((u8 *) obj + 0x78) == 7) ? 0x14b : 0x14a;
        MaybeInvokeMarkerCallbackB(code, (u8 *) actor + 0x38, lbl_8029CB0C);
    }

    return 1;
}
