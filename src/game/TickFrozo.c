#include <dolphin/types.h>
#include "game/RenderSlotExtraData.h"
#include "game/FrozoExtraData.h"
#include "game/MotionSweep.h"
#include "game/TickFrozo.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/KeroVM.h"
#include "game/BillboardNumberActor.h"
#include "game/Vec3Math.h"
#include "game/ProjectileSweep.h"
#include "game/ActorMovement.h"
#include "game/ShapeSkinning.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/PlayUISound.h"
#include "game/MathConstants.h"

/* The candidate states, picked by MTRandomSmall() % 3. */
u8 g_actorCode26Picks[8] = {1, 2, 3};

/**
 * @note Address: 0x800672D8
 * @note Size: 0x23C
 * @note Match: 100%
 *
 * Only caller is this file's own `TickFrozo`'s state-3 case (tail
 * call, `TickFrozoSwing(a, self, extra)`); `a`/`self` (the first 2 params)
 * are both genuinely dead here (never read - same class of gap as this
 * project's other documented dead-argument cases), only `extra` is
 * used. `target` is `extra->0x1c` (cached by state 0/2's own handlers).
 *
 * `owner` is `extra->0x50` (same field as `TickFrozo`'s own); reads
 * `ownerExtra = owner->extraData` and sets bit `0x4000` on its own
 * `+0x0` word unconditionally. If that word's own MSB (`0x80000000`) is
 * SET: computes the XZ delta from `owner` to `target` (as a real Vec3
 * via 2 paired-single subtracts, only x/z lanes meaningful) into the
 * anchor of the target's own sweep (its extra data's +0x110), normalizes
 * it (`NormalizeVec3`), computes a launch speed from that sweep's gravity
 * scale (`CalcProjectileSpeed(15.0f, -0.96f, sweep->0x10)`), fires
 * `ResetWalkerForLaunch(target, 0, speed, -0.96f)`, clears `extra->0x1c`,
 * forwards event 7 to the owner (flags bit `0x800000` gate), clears owner
 * flags bit `0x4`, advances to state 4, clears 2 bits
 * (`0x8`/`0x4`) of `g_levelData->0x4`, and returns.
 *
 * Otherwise (MSB clear): runs 3 independent, order-dependent cooldown
 * checks against `ownerExtra->0xb8` (a frame counter) and `extra->0x26`
 * (a small "already fired" bitmask), each firing once: at `>=3000`
 * (bit `0x4`) - sweeps `extra->0x28`'s own 10-entry actor-pointer array,
 * calling `HitBonusBubble` on each non-null entry whose own flags bit
 * `0x20000000` is clear, then forwards event 5 (flags-bit-`0x100`
 * gated), plays SFX `0x160`, sets `extra->0x26` bit `0x4`, plays SFX
 * `0xeb`; at `>=1000` (bit `0x1`) - forwards event 3, sets the bit; at
 * `>=2000` (bit `0x2`) - forwards event 4, sets the bit. Returns 1 when
 * it launched the target and 0 otherwise (the only caller ignores it).
 */
s32 TickFrozoSwing(void *a, Actor *self, void *extra) {
    Actor *target;
    RenderSlotExtraData *ownerExtra;
    FrozoExtraData *rec;

    rec = extra;
    target = rec->target;
    ownerExtra = rec->model->extraData;

    ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;

    if (ownerExtra->flags & RENDER_SLOT_ANIM_DONE) {
        MotionSweep *sweep = ((RenderSlotExtraData *) target->extraData)->sweep;
        f32 speed;

        SubVecXZ(&sweep->anchor, &target->pos, &rec->model->pos);
        NormalizeVec3(&sweep->anchor);
        speed = CalcProjectileSpeed(15.0f, -DEG_TO_RAD(55.0f), sweep->gravityScale);
        ResetWalkerForLaunch(target, 0, speed, -DEG_TO_RAD(55.0f));

        rec->target = NULL;
        if (rec->model->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, rec->model->eventIndex, rec->model, 7);
        }
        rec->model->flags &= ~ACTOR_FLAG_SOLID;
        rec->state = 4;
        g_levelData->flags &= ~0xCU;
        return 1;
    }

    if (ownerExtra->animTime >= 3000 && !(rec->swingEvents & 0x4)) {
        s32 i;

        for (i = 0; i < 10; i++) {
            Actor *child = rec->bonusBubbles[i];

            if (child != NULL && !(child->flags & ACTOR_FLAG_DISABLED)) {
                HitBonusBubble(child, rec->target, &child->pos);
            }
        }

        if (rec->model->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, rec->model->eventIndex, rec->model, 5);
        }
        PlayUISound(0x160);
        rec->swingEvents |= 0x4;
        PlayUISound(0xeb);
    }

    if (ownerExtra->animTime >= 1000 && !(rec->swingEvents & 0x1)) {
        if (rec->model->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, rec->model->eventIndex, rec->model, 3);
        }
        rec->swingEvents |= 0x1;
    }

    if (ownerExtra->animTime >= 2000 && !(rec->swingEvents & 0x2)) {
        if (rec->model->flags & 0x800000) {
            StartKeroEvent(g_scene->vm, rec->model->eventIndex, rec->model, 4);
        }
        rec->swingEvents |= 0x2;
    }
    return 0;
}

static s32 TryFrozoGrab(Actor *frozo, Actor *target);

/**
 * @note Address: 0x80066F40
 * @note Size: 0x398
 * @note Match: 99.59% (fuzzy) 18 (objcmp) 18 (rawdiff) equivalent
 *
 * Tick of Frozo (actor code 0x26, Bottle Cap #37; ice4 places 2), whose
 * club swing (TickFrozoSwing) hits its combo targets; the course script runs
 * the 1-2-3 timing countdown around it. Per-frame state machine for the actor kind game/InitMountaintop.c's own
 * sibling family spawns into (same `extra->0x74`/state-at-`+0x24`/
 * "owner at +0x50" shape). `a`'s own `+0x4` is the per-frame delta time
 * (same `a` idiom as game/TickMammothEvent.c's own doc comment); `self` is
 * only used to fetch `extra` at the very top, never read again directly.
 *
 * State 0 (idle/wait): accumulates `extra->0x20` by delta time; once it
 * passes `1.0f` (1.0f), sets bit `0x4` on the owner's (`extra->0x50`) own
 * flags if not already set, then - if a global "current target"
 * (`g_levelData->0x294`) exists and is in state 6 (`extraData->0x7a`) and its
 * own `extraData->0x0` bit `0x80000000` is clear and `g_levelData->0x4`
 * doesn't have bits `0x820` set and the squared XZ distance between the
 * target and `extra->0x54/0x5c` (a cached position) is at most `56.25f`
 * (56.25, i.e. within 7.5 units) - plays SFX `0xea`, switches the owner's
 * anim channel to 4, caches the target into `extra->0x1c`, and advances to
 * state 2. ONLY on that successful-hit path: forwards event 1 to the owner
 * (if its own flags bit `0x800000` is set), calls `GrabFrog(target, -1, 1)`,
 * and resets `extra->0x20` to 0.
 *
 * State 1 (windup): zeroes `extra->0x1c`'s own target extraData `+0xc0`
 * field and clears its own bit-field-shaped `+0x0` word's low 2 bits
 * (`rlwinm ...,2,0`, a "clear a 2-bit sub-field" idiom), sets bit `0x4`
 * on the owner's flags, resets `extra->0x26` (a small flags byte) and
 * `extra->0x20` to 0, and advances to state 0 - effectively a
 * self-cancelling "did nothing new" no-op reset seen from this
 * project's own established idle-reset pattern.
 *
 * State 2 (aim-hold): reads `extra->0x1c`'s own target-extraData `+0xbc`
 * field; if it equals 4, sets bit `0x40000000` unconditionally
 * on the target's own `+0x0` word, then - if that word's own MSB (bit
 * `0x80000000`) is clear - forwards event 2 to the owner (same flags-bit
 * `0x100` gate) and clears the target's own low 2-bit sub-field, sets
 * `extra->0xc0` to `0x5`, and advances to state 3 (releases into
 * TickFrozoSwing's own launch logic on the next frame's state-3
 * dispatch).
 *
 * State 3: tail-calls `TickFrozoSwing(a, self, extra)` (this file's own
 * sibling) directly, returning through its own real launch/cooldown
 * logic.
 *
 * State 4: if the global target is still absent, sets `extra->0x1c`'s
 * own target-extraData `+0xc0` to 1, clears its own low 2-bit
 * sub-field, and advances to state 1 (re-arm).
 *
 * State 5: clears `extra->0x1c`'s own target-extraData `+0x0` low 2-bit
 * sub-field; if that succeeds (word was already all-zero in that
 * sub-field), resets `extra->0x20`/`+0xc0`/state to 0/0/0 directly. If
 * the global target STILL doesn't exist, sets `extra->0xc0` to 0
 * unconditionally; otherwise switches the OWNER's anim channel to 0,
 * resets `extra->0x20`/state, and finally sets `0x40000000`
 * on the target's own `+0x0` word (an idle/cleanup path with a mix of
 * "target present" and "not present" sub-cases).
 *
 * `>= 6`: falls straight through to the shared tail (no-op).
 *
 * Every path ends with the shared tail:
 * `AdvanceAnimTimerAndEvaluate(extra->0x50, a->0x4)`.
 *
 * Declaring `target` before `ownerExtra` puts `a` in retail's r30.
 *
 * NonMatching: the player and ownerExtra still trade r28/r29.
 */
void TickFrozo(void *a, Actor *self) {
    FrozoExtraData *extra = self->extraData;
    u8 state = extra->state;

    switch (state) {
    case 0: {
        Actor *target;
        RenderSlotExtraData *ownerExtra;

        extra->timer += ((Scene *) a)->frameDt;
        if (extra->timer > 1.0f) {
            extra->model->flags |= ACTOR_FLAG_SOLID;
        }

        target = g_levelData->player;
        ownerExtra = extra->model->extraData;
        if (target != NULL) {
            s32 result = TryFrozoGrab(self, target);

            if (result != 0) {
                if (extra->model->flags & 0x800000) {
                    StartKeroEvent(g_scene->vm, extra->model->eventIndex, extra->model, 1);
                }
                GrabFrog(target, -1, 1);
                extra->timer = 0.0f;
            }
        } else if (extra->timer > 8.0f) {
            /* Retail stores the masked flags back, clearing every bit but
             * 0x80000000. */
            if (ownerExtra->flags &= RENDER_SLOT_ANIM_DONE) {
                u32 r = MTRandomSmall() % 3;

                ownerExtra->pendingAnim = g_actorCode26Picks[r];
                extra->state = 5;
            } else {
                ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
            }
        }
        break;
    }
    case 1: {
        RenderSlotExtraData *ownerExtra = extra->model->extraData;

        ownerExtra->pendingAnim = 0;
        ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
        extra->model->flags |= ACTOR_FLAG_SOLID;
        extra->swingEvents = 0;
        extra->timer = 0.0f;
        extra->state = 0;
        break;
    }
    case 2: {
        RenderSlotExtraData *ownerExtra = extra->model->extraData;

        if (ownerExtra->animIndex == 4) {
            ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
            if (ownerExtra->flags & RENDER_SLOT_ANIM_DONE) {
                if (extra->model->flags & 0x800000) {
                    StartKeroEvent(g_scene->vm, extra->model->eventIndex, extra->model, 2);
                }
                ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
                ownerExtra->pendingAnim = 5;
                extra->state = 3;
            }
        }
        break;
    }
    case 3:
        TickFrozoSwing(a, self, extra);
        break;
    case 4: {
        if (g_levelData->player == NULL) {
            ((RenderSlotExtraData *) extra->model->extraData)->pendingAnim = 0;
            ((RenderSlotExtraData *) extra->model->extraData)->flags &= ~RENDER_SLOT_ANIM_HOLD;
            extra->state = 1;
        }
        break;
    }
    case 5: {
        Actor *owner = extra->model;
        RenderSlotExtraData *ownerExtra = owner->extraData;
        u32 msb = ownerExtra->flags & RENDER_SLOT_ANIM_DONE;

        /* Retail destructively clobbers ownerExtra->0x0 down to just
         * the tested MSB (or 0) - reproduced literally, not a mistake. */
        ownerExtra->flags = msb;

        if (msb != 0) {
            extra->timer = 0.0f;
            ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
            ownerExtra->pendingAnim = 0;
            extra->state = 0;
        } else if (g_levelData->player != NULL) {
            SwitchAnimChannel(extra->model, 0);
            extra->timer = 0.0f;
            ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
            extra->state = 0;
        } else {
            ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
        }
        break;
    }
    default:
        break;
    }

    AdvanceAnimTimerAndEvaluate(extra->model, ((Scene *) a)->frameDt);
}

/* Grabs the frog if it is standing still within reach of the gadget.
 * A plain static defined after TickFrozo, as retail's pool shows: MWCC
 * compiles it before TickFrozo (deferred functions go in reverse), so
 * 56.25f is pooled ahead of TickFrozo's 1.0f, then inlines it into
 * TickFrozo; the linker strips the unused out-of-line copy. The distance
 * test is computed in place in dx, as retail's register reuse shows. */
static s32 TryFrozoGrab(Actor *frozo, Actor *target) {
    FrozoExtraData *extra = frozo->extraData;
    RenderSlotExtraData *targetExtra = target->extraData;
    f32 dx;
    f32 dz;

    if (targetExtra->flags & 0x80) {
        return 0;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if (targetExtra->pose == 6) {
        dx = target->pos.x;
        dz = target->pos.z;
        dx -= extra->grabPoint.x;
        dz -= extra->grabPoint.z;
        dx *= dx;
        dx += dz * dz;
        if (dx <= 56.25f) {
            PlayUISound(0xea);
            SwitchAnimChannel(extra->model, 4);
            extra->target = target;
            extra->state = 2;
            return 1;
        }
    }
    return 0;
}
