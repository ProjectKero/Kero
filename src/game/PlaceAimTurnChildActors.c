#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <math.h>
#include "game/PlaceAimTurnChildActors.h"
#include "game/SettleYOnGround.h"
#include "game/fabsf.h"
#include "game/PsVec.h"

/* Real .sdata2 float constants - referenced by name instead of as C float
 * literals so MWCC emits the SAME existing @sda2-relative loads retail
 * uses. Values confirmed via direct retail DOL float read. */
extern const f32 lbl_8029C984; /* 0.334f - childB "near" blend distance along child's own rot row 2 */
extern const f32 lbl_8029C988; /* 0.636f - "far-from-childB" blend distance along child's own rot row 2 */
extern const f32 lbl_8029C98C; /* -0.6f  - "near" candidate blend distance along child's own rot row 0 */
extern const f32 lbl_8029C998; /* 0.6f   - "far" candidate blend distance along child's own rot row 0 */
extern const f64 lbl_8029C990; /* 0.25  - ground-height-match acceptance threshold; a real retail DOUBLE constant (loaded via lfd, not lfs) */

/**
 * @note Address: 0x8000B680
 * @note Size: 0x47C
 * @note Match: 100.00% (fuzzy)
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
 * further along row 2 by +0.2), then calls
 * `SettleYOnGround(primary, &near)` (a ground-height/steppable-node snap
 * utility - see game/FindNearestSteppableNodeY.c's own top comment,
 * which documents that function's real internal helper) to snap `near`
 * in place. If the snapped `near.y` ends up within 0.25 of `child`'s own
 * Y, `near` is used as `primary`'s final position outright. Otherwise, a
 * SECOND candidate ("far") is built the same way using +0.6 instead of
 * -0.6, also snapped via `SettleYOnGround`; whichever of `near`/`far` ends up
 * with a Y closer to `child`'s own Y wins - if `far` wins, an extra
 * "adjusted position" flag (bit 0x01000000) is OR'd into the +0x74
 * extra-data flags word of `rec[4]`, `rec[8]` (if set), and `rec[0xc]`
 * (if set); if `near` wins (either on the first try or after losing the
 * comparison to `near` again), that flag is left untouched - a real,
 * confirmed asymmetry in retail's own control flow, not a guess.
 *
 * Finally, re-fetches `rec[4]` and snaps its own (now-final) position
 * in place via one more `SettleYOnGround(primary, &primary->pos)` call
 * (the same generic "snap my own position" idiom used standalone
 * elsewhere in this project, e.g. game/SetupAimTurnState.c's own
 * `SettleYOnGround(slotBuf, (u8*)slotBuf + 0x38)`), then propagates
 * `primary`'s complete position+rotation (12 words, +0x38..+0x68) to
 * `rec[8]` and `rec[0xc]` if they're set.
 *
 * Retail quirk: in the far candidate's kind 7/8 adjustment, the +0.2 nudge
 * along row 2 is applied to the near position, not the far one.
 */
void PlaceAimTurnChildActors(void *ctx, Actor *child, Actor *childB) {
    u8 *rec = (u8 *) ctx;
    Actor *primary = *(Actor **) (rec + 4);
    Vec cand;
    Vec nearPos;
    Vec farPos;

    primary->rot[0] = child->rot[0];
    primary->rot[1] = child->rot[1];
    primary->rot[2] = child->rot[2];

    if (childB != NULL) {
        childB->rot[0] = child->rot[0];
        childB->rot[1] = child->rot[1];
        childB->rot[2] = child->rot[2];

        ScaleAddVec(&childB->pos, &child->rot[2], lbl_8029C984, &child->pos);
        ScaleAddVec(&cand, &child->rot[2], lbl_8029C988, &child->pos);
    } else {
        cand = child->pos;
    }

    /* Clear the "adjusted position pending" flag on all three actor slots
     * before the near/far height comparison decides whether to set it
     * again. */
    *(u32 *) ((u8 *) primary->extraData) &= ~0x01000000;
    {
        Actor *rec8 = *(Actor **) (rec + 8);
        Actor *rec0xc;

        if (rec8 != NULL) {
            *(u32 *) ((u8 *) rec8->extraData) &= ~0x01000000;
        }
        rec0xc = *(Actor **) (rec + 0xC);
        if (rec0xc != NULL) {
            *(u32 *) ((u8 *) rec0xc->extraData) &= ~0x01000000;
        }
    }

    ScaleAddVec(&nearPos, &child->rot[0], lbl_8029C98C, &cand);
    if (rec[3] == 7 || rec[3] == 8) {
        ScaleAddVec(&nearPos, &child->rot[2], lbl_8029C8C0, &nearPos);
    }
    SettleYOnGround(primary, &nearPos);

    if (fabsf(nearPos.y - child->pos.y) > lbl_8029C990) {
        ScaleAddVec(&farPos, &child->rot[0], lbl_8029C998, &cand);
        if (rec[3] == 7 || rec[3] == 8) {
            /* Retail applies this offset to the near position, not the far
             * one (a copy-paste slip in the original). */
            ScaleAddVec(&nearPos, &child->rot[2], lbl_8029C8C0, &nearPos);
        }
        SettleYOnGround(primary, &farPos);

        if (fabsf(nearPos.y - child->pos.y) > fabsf(farPos.y - child->pos.y)) {
            Actor *rec8;
            Actor *rec0xc;

            primary->pos = farPos;

            *(u32 *) ((u8 *) primary->extraData) |= 0x01000000;
            rec8 = *(Actor **) (rec + 8);
            if (rec8 != NULL) {
                *(u32 *) ((u8 *) rec8->extraData) |= 0x01000000;
            }
            rec0xc = *(Actor **) (rec + 0xC);
            if (rec0xc != NULL) {
                *(u32 *) ((u8 *) rec0xc->extraData) |= 0x01000000;
            }
        } else {
            primary->pos = nearPos;
        }
    } else {
        primary->pos = nearPos;
    }

    primary = *(Actor **) (rec + 4);
    SettleYOnGround(primary, &primary->pos);

    if (*(Actor **) (rec + 8) != NULL) {
        (*(Actor **) (rec + 8))->pos = primary->pos;
        (*(Actor **) (rec + 8))->rot[0] = primary->rot[0];
        (*(Actor **) (rec + 8))->rot[1] = primary->rot[1];
        (*(Actor **) (rec + 8))->rot[2] = primary->rot[2];
    }

    if (*(Actor **) (rec + 0xC) != NULL) {
        (*(Actor **) (rec + 0xC))->pos = primary->pos;
        (*(Actor **) (rec + 0xC))->rot[0] = primary->rot[0];
        (*(Actor **) (rec + 0xC))->rot[1] = primary->rot[1];
        (*(Actor **) (rec + 0xC))->rot[2] = primary->rot[2];
    }
}
