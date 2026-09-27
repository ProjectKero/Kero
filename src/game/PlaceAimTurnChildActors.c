#include <dolphin/types.h>
#include <math.h>
#include "game/PlaceAimTurnChildActors.h"
#include "game/fn_80010C58.h"
#include "game/fabsf.h"

/* Real .sdata2 float constants - referenced by name instead of as C float
 * literals so MWCC emits the SAME existing @sda2-relative loads retail
 * uses. Values confirmed via direct retail DOL float read. */
extern const f32 lbl_8029C984; /* 0.334f - childB "near" blend distance along child's own rot row 2 */
extern const f32 lbl_8029C988; /* 0.636f - "far-from-childB" blend distance along child's own rot row 2 */
extern const f32 lbl_8029C98C; /* -0.6f  - "near" candidate blend distance along child's own rot row 0 */
extern const f32 lbl_8029C998; /* 0.6f   - "far" candidate blend distance along child's own rot row 0 */
extern const f32 lbl_8029C8C0; /* 0.2f   - kind 7/8 extra adjustment blend along child's own rot row 2 */
extern const f64 lbl_8029C990; /* 0.25  - ground-height-match acceptance threshold; a real retail DOUBLE constant (loaded via lfd, not lfs) */

/**
 * @note Address: 0x8000B680
 * @note Size: 0x47C
 * @note Match: 38.61% (fuzzy)
 *
 * Champion aim/turn-state child-actor placement helper - ~29 real call
 * sites project-wide, always as `PlaceAimTurnChildActors(rec, childA, childB)` where
 * `rec` is a small per-turn record whose own +0x4/+0x8/+0xC hold up to 3
 * `Actor*` slots (all already confirmed elsewhere in this cluster via
 * `SetActorReactionKindAndSwitchAnim(rec[N], 1)` calls) and +3 a real
 * "kind" byte; `childA` (this function's own `child` param) and
 * `childB` (`arg2`, sometimes NULL) come from `rec`'s own +0x10/+0x14.
 *
 * Mirrors `child`'s own 3x3 rotation matrix into `rec[4]` (the "primary"
 * actor) and, if `childB` is non-NULL, into `childB` too. If `childB` is
 * given, computes 2 candidate world points by offsetting `child`'s own
 * position along `child`'s own rotation row 2 (its local "up"/"forward"
 * axis) by 2 fixed distances (0.334/0.636): the nearer one is written
 * directly into `childB`'s own position, the farther becomes the
 * function's own working "candidate" point. If `childB` is NULL, the
 * candidate is simply `child`'s own position unchanged.
 *
 * From that candidate, offsets AGAIN along `child`'s rotation ROW 0 by
 * -0.6 to get a "near" point (and, only for `rec[3]` kind 7/8, nudges it
 * further along row 2 by +0.2), then calls the still-undecompiled
 * `fn_80010C58(primary, &near)` (a ground-height/steppable-node snap
 * utility - see game/FindNearestSteppableNodeY.c's own top comment,
 * which documents that function's real internal helper) to snap `near`
 * in place. If the snapped `near.y` ends up within 0.25 of `child`'s own
 * Y, `near` is used as `primary`'s final position outright. Otherwise, a
 * SECOND candidate ("far") is built the same way using +0.6 instead of
 * -0.6, also snapped via `fn_80010C58`; whichever of `near`/`far` ends up
 * with a Y closer to `child`'s own Y wins - if `far` wins, an extra
 * "adjusted position" flag (bit 0x01000000) is OR'd into the +0x74
 * extra-data flags word of `rec[4]`, `rec[8]` (if set), and `rec[0xc]`
 * (if set); if `near` wins (either on the first try or after losing the
 * comparison to `near` again), that flag is left untouched - a real,
 * confirmed asymmetry in retail's own control flow, not a guess.
 *
 * Finally, re-fetches `rec[4]` and snaps its own (now-final) position
 * in place via one more `fn_80010C58(primary, &primary->pos)` call
 * (the same generic "snap my own position" idiom used standalone
 * elsewhere in this project, e.g. game/SetupAimTurnState.c's own
 * `fn_80010C58(slotBuf, (u8*)slotBuf + 0x38)`), then propagates
 * `primary`'s complete position+rotation (12 words, +0x38..+0x68) to
 * `rec[8]` and `rec[0xc]` if they're set.
 *
 * NonMatching, first pass - real logic/every field offset/constant/
 * branch condition cross-checked directly against ground-truth disasm
 * (including a genuinely confirmed asymmetry: the "adjusted position"
 * flag is cleared unconditionally early but only re-set when the
 * `far` candidate wins, never on the two `near`-wins paths). Written
 * as plain scalar C rather than the real Gekko paired-single asm this
 * function's own disasm shows (matching the size/effort tradeoff this
 * project applies to other large paired-single-heavy functions, e.g.
 * game/DrawChampionAimRibbon.c) - the u32-cast word-copies for the
 * rotation-matrix/position propagation blocks are a real, confirmed
 * fix (retail copies these f32 fields as raw lwz/stw words, not lfs/
 * stfs), closing roughly a third of the gap; the remaining residual is
 * dominated by a whole-function r29/r30/r31 register-color difference
 * (retail: child/rec/primary; this compile: rec/child/primary) that 2
 * quick declaration-order experiments didn't move - not chased further
 * given the function's size. `rec`'s own struct shape (only
 * +0x3/+0x4/+0x8/+0xC/+0x10/+0x14 confirmed so far) is kept as raw
 * offset casts, matching this cluster's other files.
 */
void PlaceAimTurnChildActors(void *ctx, Actor *child, void *arg2) {
    u8 *rec = (u8 *) ctx;
    Actor *primary = *(Actor **) (rec + 4);
    Actor *childB = (Actor *) arg2;
    f32 candX, candY, candZ;
    f32 nearX, nearY, nearZ;

    *(u32 *) &primary->rot[0][0] = *(u32 *) &child->rot[0][0];
    *(u32 *) &primary->rot[0][1] = *(u32 *) &child->rot[0][1];
    *(u32 *) &primary->rot[0][2] = *(u32 *) &child->rot[0][2];
    *(u32 *) &primary->rot[1][0] = *(u32 *) &child->rot[1][0];
    *(u32 *) &primary->rot[1][1] = *(u32 *) &child->rot[1][1];
    *(u32 *) &primary->rot[1][2] = *(u32 *) &child->rot[1][2];
    *(u32 *) &primary->rot[2][0] = *(u32 *) &child->rot[2][0];
    *(u32 *) &primary->rot[2][1] = *(u32 *) &child->rot[2][1];
    *(u32 *) &primary->rot[2][2] = *(u32 *) &child->rot[2][2];

    if (childB != NULL) {
        *(u32 *) &childB->rot[0][0] = *(u32 *) &child->rot[0][0];
        *(u32 *) &childB->rot[0][1] = *(u32 *) &child->rot[0][1];
        *(u32 *) &childB->rot[0][2] = *(u32 *) &child->rot[0][2];
        *(u32 *) &childB->rot[1][0] = *(u32 *) &child->rot[1][0];
        *(u32 *) &childB->rot[1][1] = *(u32 *) &child->rot[1][1];
        *(u32 *) &childB->rot[1][2] = *(u32 *) &child->rot[1][2];
        *(u32 *) &childB->rot[2][0] = *(u32 *) &child->rot[2][0];
        *(u32 *) &childB->rot[2][1] = *(u32 *) &child->rot[2][1];
        *(u32 *) &childB->rot[2][2] = *(u32 *) &child->rot[2][2];

        childB->pos.x = child->pos.x + lbl_8029C984 * child->rot[2][0];
        childB->pos.y = child->pos.y + lbl_8029C984 * child->rot[2][1];
        childB->pos.z = child->pos.z + lbl_8029C984 * child->rot[2][2];

        candX = child->pos.x + lbl_8029C988 * child->rot[2][0];
        candY = child->pos.y + lbl_8029C988 * child->rot[2][1];
        candZ = child->pos.z + lbl_8029C988 * child->rot[2][2];
    } else {
        candX = child->pos.x;
        candY = child->pos.y;
        candZ = child->pos.z;
    }

    /* Real retail clears this "adjusted position pending" flag on all 3
     * possible actor slots HERE (right after the childB/candidate setup
     * above), well before the near/far height comparison below decides
     * whether to set it again. */
    *(u32 *) ((u8 *) primary->extraData) &= ~0x01000000;
    {
        Actor *rec8 = *(Actor **) (rec + 8);
        Actor *rec0xc = *(Actor **) (rec + 0xC);

        if (rec8 != NULL) {
            *(u32 *) ((u8 *) rec8->extraData) &= ~0x01000000;
        }
        if (rec0xc != NULL) {
            *(u32 *) ((u8 *) rec0xc->extraData) &= ~0x01000000;
        }
    }

    nearX = candX + lbl_8029C98C * child->rot[0][0];
    nearY = candY + lbl_8029C98C * child->rot[0][1];
    nearZ = candZ + lbl_8029C98C * child->rot[0][2];

    if (rec[3] == 7 || rec[3] == 8) {
        nearX += lbl_8029C8C0 * child->rot[2][0];
        nearY += lbl_8029C8C0 * child->rot[2][1];
        nearZ += lbl_8029C8C0 * child->rot[2][2];
    }

    {
        f32 nearBuf[3];
        nearBuf[0] = nearX;
        nearBuf[1] = nearY;
        nearBuf[2] = nearZ;
        fn_80010C58(primary, nearBuf);
        nearX = nearBuf[0];
        nearY = nearBuf[1];
        nearZ = nearBuf[2];
    }

    if (fabsf(nearY - child->pos.y) > lbl_8029C990) {
        f32 farX, farY, farZ;

        farX = candX + lbl_8029C998 * child->rot[0][0];
        farY = candY + lbl_8029C998 * child->rot[0][1];
        farZ = candZ + lbl_8029C998 * child->rot[0][2];

        if (rec[3] == 7 || rec[3] == 8) {
            farX += lbl_8029C8C0 * child->rot[2][0];
            farY += lbl_8029C8C0 * child->rot[2][1];
            farZ += lbl_8029C8C0 * child->rot[2][2];
        }

        {
            f32 farBuf[3];
            farBuf[0] = farX;
            farBuf[1] = farY;
            farBuf[2] = farZ;
            fn_80010C58(primary, farBuf);
            farX = farBuf[0];
            farY = farBuf[1];
            farZ = farBuf[2];
        }

        if (fabsf(nearY - child->pos.y) <= fabsf(farY - child->pos.y)) {
            primary->pos.x = nearX;
            primary->pos.y = nearY;
            primary->pos.z = nearZ;
        } else {
            Actor *rec8 = *(Actor **) (rec + 8);
            Actor *rec0xc = *(Actor **) (rec + 0xC);

            primary->pos.x = farX;
            primary->pos.y = farY;
            primary->pos.z = farZ;

            *(u32 *) ((u8 *) primary->extraData) |= 0x01000000;
            if (rec8 != NULL) {
                *(u32 *) ((u8 *) rec8->extraData) |= 0x01000000;
            }
            if (rec0xc != NULL) {
                *(u32 *) ((u8 *) rec0xc->extraData) |= 0x01000000;
            }
        }
    } else {
        primary->pos.x = nearX;
        primary->pos.y = nearY;
        primary->pos.z = nearZ;
    }

    primary = *(Actor **) (rec + 4);
    fn_80010C58(primary, &primary->pos.x);

    {
        Actor *rec8 = *(Actor **) (rec + 8);

        if (rec8 != NULL) {
            *(u32 *) &rec8->pos.x = *(u32 *) &primary->pos.x;
            *(u32 *) &rec8->pos.y = *(u32 *) &primary->pos.y;
            *(u32 *) &rec8->pos.z = *(u32 *) &primary->pos.z;
            *(u32 *) &rec8->rot[0][0] = *(u32 *) &primary->rot[0][0];
            *(u32 *) &rec8->rot[0][1] = *(u32 *) &primary->rot[0][1];
            *(u32 *) &rec8->rot[0][2] = *(u32 *) &primary->rot[0][2];
            *(u32 *) &rec8->rot[1][0] = *(u32 *) &primary->rot[1][0];
            *(u32 *) &rec8->rot[1][1] = *(u32 *) &primary->rot[1][1];
            *(u32 *) &rec8->rot[1][2] = *(u32 *) &primary->rot[1][2];
            *(u32 *) &rec8->rot[2][0] = *(u32 *) &primary->rot[2][0];
            *(u32 *) &rec8->rot[2][1] = *(u32 *) &primary->rot[2][1];
            *(u32 *) &rec8->rot[2][2] = *(u32 *) &primary->rot[2][2];
        }
    }

    {
        Actor *rec0xc = *(Actor **) (rec + 0xC);

        if (rec0xc != NULL) {
            *(u32 *) &rec0xc->pos.x = *(u32 *) &primary->pos.x;
            *(u32 *) &rec0xc->pos.y = *(u32 *) &primary->pos.y;
            *(u32 *) &rec0xc->pos.z = *(u32 *) &primary->pos.z;
            *(u32 *) &rec0xc->rot[0][0] = *(u32 *) &primary->rot[0][0];
            *(u32 *) &rec0xc->rot[0][1] = *(u32 *) &primary->rot[0][1];
            *(u32 *) &rec0xc->rot[0][2] = *(u32 *) &primary->rot[0][2];
            *(u32 *) &rec0xc->rot[1][0] = *(u32 *) &primary->rot[1][0];
            *(u32 *) &rec0xc->rot[1][1] = *(u32 *) &primary->rot[1][1];
            *(u32 *) &rec0xc->rot[1][2] = *(u32 *) &primary->rot[1][2];
            *(u32 *) &rec0xc->rot[2][0] = *(u32 *) &primary->rot[2][0];
            *(u32 *) &rec0xc->rot[2][1] = *(u32 *) &primary->rot[2][1];
            *(u32 *) &rec0xc->rot[2][2] = *(u32 *) &primary->rot[2][2];
        }
    }
}
