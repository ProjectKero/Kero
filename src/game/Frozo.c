#include <dolphin/types.h>
#include <stddef.h>

#include "game/ModelExtraData.h"
#include "game/FrozoExtraData.h"
#include "game/MotionSweep.h"
#include "game/Frozo.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/BillboardNumberActor.h"
#include "game/Vec3Math.h"
#include "game/ProjectileSweep.h"
#include "game/ActorMovement.h"
#include "game/ShapeSkinning.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/SoundPlayback.h"
#include "game/MathConstants.h"
#include "game/PsVec.h"
#include "game/ActorEvent.h"
#include "game/SfxIds.h"
#include "game/ActorCode.h"
#include "game/ActorTreeOps.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"

/* The candidate states, picked by MTRandomSmall() % 3. */
u8 g_frozoIdlePicks[8] = {1, 2, 3};

/**
 * @note Address: 0x800675CC
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Allocates a coded actor whose extra data (subtype 0x26, FROZO_STATE_RESET) points
 * back at its owner `model`, and records the owner's position plus twice its
 * +0x5C vector at +0x54. Then snaps the owner to the ground and returns the
 * new actor.
 */
Actor *SpawnFrozo(Actor *model) {
    Actor *newActor = AllocActor(ACTOR_TYPE_SHAPE, model, -1);
    Actor *owner;
    FrozoExtraData *extra;

    InitCtxSubtypeAndAllocExtraData(newActor, ACTOR_CODE_FROZO);
    extra = newActor->extraData;
    extra->state = FROZO_STATE_RESET;
    extra->model = model;

    owner = extra->model;
    ScaleAddVec(&extra->grabPoint, &owner->rot[2], 2.0f, &owner->pos);
    owner = extra->model;

    SnapActorToGroundHeight(owner);

    return newActor;
}

/**
 * @note Address: 0x80067514
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Registers `bubble` as one of the Frozo `actor`'s bonus bubbles, in the
 * first empty slot of bonusBubbles. With all ten taken it is written one
 * past the end. Sole caller: OpAddFrozoBonusBubble, which no course script calls: ice4 spawns
 * Frozo without registering a bubble, and pays it out by timing grade (an unused feature).
 */
void AddFrozoBonusBubble(Actor *actor, Actor *bubble) {
    s32 index;
    FrozoExtraData *extra = actor->extraData;

    for (index = 0; index < 10; index++) {
        if (extra->bonusBubbles[index] == NULL) {
            break;
        }
    }

    extra->bonusBubbles[index] = bubble; /* index 10 lands on `model` */
}


/**
 * @note Address: 0x800672D8
 * @note Size: 0x23C
 * @note Match: 100%
 *
 * Only caller is this file's own `TickFrozo`'s FROZO_STATE_SWING case (tail
 * call, `TickFrozoSwing(a, self, extra)`); `scene`/`actor` (the first 2 params)
 * are both genuinely dead here (never read - same class of gap as this
 * project's other documented dead-argument cases), only `extra` is
 * used. `target` is `extra->0x1c` (cached by the IDLE and GRAB_ANIM handlers).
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
 * flags bit `0x4`, advances to FROZO_STATE_WAIT_PLAYER_GONE, clears 2 bits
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
s32 TickFrozoSwing(void *scene, Actor *actor, void *extra) {
    Actor *target;
    ModelExtraData *ownerExtra;
    FrozoExtraData *rec;

    rec = extra;
    target = rec->target;
    ownerExtra = rec->model->extraData;

    ownerExtra->flags |= MODEL_ANIM_HOLD;

    if (ownerExtra->flags & MODEL_ANIM_DONE) {
        MotionSweep *sweep = ((ModelExtraData *) target->extraData)->sweep;
        f32 speed;

        SubVecXZ(&sweep->anchor, &target->pos, &rec->model->pos);
        NormalizeVec3(&sweep->anchor);
        speed = CalcProjectileSpeed(15.0f, -DEG_TO_RAD(55.0f), sweep->gravityScale);
        ResetWalkerForLaunch(target, 0, speed, -DEG_TO_RAD(55.0f));

        rec->target = NULL;
        StartActorEvent(rec->model, FROZO_EVENT_THROWN);
        rec->model->flags &= ~ACTOR_FLAG_SOLID;
        rec->state = FROZO_STATE_WAIT_PLAYER_GONE;
        g_levelData->flags &= ~(LEVEL_FLAG_FOLLOW_CAMERA | LEVEL_FLAG_REBOUND_CAMERA);
        return 1;
    }

    if (ownerExtra->animTime >= 3000 && !(rec->swingEvents & FROZO_SWING_EVENT_3000)) {
        s32 i;

        /* Unused feature: no script registers a bubble, so this pops nothing in the shipped game. */
        for (i = 0; i < 10; i++) {
            Actor *child = rec->bonusBubbles[i];

            if (child != NULL && !(child->flags & ACTOR_FLAG_DISABLED)) {
                HitBonusBubble(child, rec->target, &child->pos);
            }
        }

        StartActorEvent(rec->model, FROZO_EVENT_SWING_3000);
        PlayUISound(SFX_HOLD_RELEASE);
        rec->swingEvents |= FROZO_SWING_EVENT_3000;
        PlayUISound(SFX_FROZO_SWING);
    }

    if (ownerExtra->animTime >= 1000 && !(rec->swingEvents & FROZO_SWING_EVENT_1000)) {
        StartActorEvent(rec->model, FROZO_EVENT_SWING_1000);
        rec->swingEvents |= FROZO_SWING_EVENT_1000;
    }

    if (ownerExtra->animTime >= 2000 && !(rec->swingEvents & FROZO_SWING_EVENT_2000)) {
        StartActorEvent(rec->model, FROZO_EVENT_SWING_2000);
        rec->swingEvents |= FROZO_SWING_EVENT_2000;
    }
    return 0;
}

static s32 TryFrozoGrab(Actor *frozo, Actor *target);

/* Releases the owner's held anim for `anim` and enters state `next`. */
static inline void SetFrozoAnim(ModelExtraData *ownerExtra, s32 anim, FrozoExtraData *extra, s32 next) {
    ownerExtra->flags &= ~MODEL_ANIM_HOLD;
    ownerExtra->pendingAnim = anim;
    extra->state = next;
}

/* TickFrozo's FROZO_STATE_IDLE: waits for the frog to stand within reach and grabs it. */
static inline void TickFrozoIdle(Scene *scene, Actor *actor, FrozoExtraData *extra) {
    ModelExtraData *ownerExtra;
    Actor *target;

    extra->timer += ((Scene *) scene)->frameDt;
    if (extra->timer > 1.0f) {
        extra->model->flags |= ACTOR_FLAG_SOLID;
    }

    target = g_levelData->player;
    ownerExtra = extra->model->extraData;
    if (target != NULL) {
        s32 result = TryFrozoGrab(actor, target);

        if (result != 0) {
            StartActorEvent(extra->model, FROZO_EVENT_GRAB);
            GrabFrog(target, -1, 1);
            extra->timer = 0.0f;
        }
    } else if (extra->timer > 8.0f) {
        /* Stores the masked flags back, clearing every bit but
         * 0x80000000. */
        if (ownerExtra->flags &= MODEL_ANIM_DONE) {
            u32 r = MTRandomSmall() % 3;

            ownerExtra->pendingAnim = g_frozoIdlePicks[r];
            extra->state = FROZO_STATE_IDLE_ANIM;
        } else {
            ownerExtra->flags |= MODEL_ANIM_HOLD;
        }
    }
}

/* TickFrozo's FROZO_STATE_RESET: puts the owner's anim back and returns to idle. */
static inline void TickFrozoReset(Scene *scene, Actor *actor, FrozoExtraData *extra) {
    ModelExtraData *ownerExtra = extra->model->extraData;

    ownerExtra->pendingAnim = 0;
    ownerExtra->flags &= ~MODEL_ANIM_HOLD;
    extra->model->flags |= ACTOR_FLAG_SOLID;
    extra->swingEvents = 0;
    extra->timer = 0.0f;
    extra->state = FROZO_STATE_IDLE;
}

/* TickFrozo's FROZO_STATE_GRAB_ANIM: waits out the grab anim, then starts the swing. */
static inline void TickFrozoGrabAnim(Scene *scene, Actor *actor, FrozoExtraData *extra) {
    ModelExtraData *ownerExtra = extra->model->extraData;

    if (ownerExtra->animIndex == 4) {
        ownerExtra->flags |= MODEL_ANIM_HOLD;
        if (ownerExtra->flags & MODEL_ANIM_DONE) {
            StartActorEvent(extra->model, FROZO_EVENT_SWING);
            SetFrozoAnim(ownerExtra, 5, extra, FROZO_STATE_SWING);
        }
    }
}

/* TickFrozo's FROZO_STATE_WAIT_PLAYER_GONE: waits for the level's player to leave. */
static inline void TickFrozoWaitPlayerGone(Scene *scene, Actor *actor, FrozoExtraData *extra) {
    if (g_levelData->player == NULL) {
        ((ModelExtraData *) extra->model->extraData)->pendingAnim = 0;
        ((ModelExtraData *) extra->model->extraData)->flags &= ~MODEL_ANIM_HOLD;
        extra->state = FROZO_STATE_RESET;
    }
}

/* TickFrozo's FROZO_STATE_IDLE_ANIM: plays out an idle pick, then returns to idle. */
static inline void TickFrozoIdleAnim(Scene *scene, Actor *actor, FrozoExtraData *extra) {
    Actor *owner = extra->model;
    ModelExtraData *ownerExtra = owner->extraData;
    u32 msb = ownerExtra->flags & MODEL_ANIM_DONE;

    /* Clobbers the owner's flags down to just the tested MSB (or 0). */
    ownerExtra->flags = msb;

    if (msb != 0) {
        extra->timer = 0.0f;
        SetFrozoAnim(ownerExtra, 0, extra, FROZO_STATE_IDLE);
    } else if (g_levelData->player != NULL) {
        SwitchAnimChannel(extra->model, 0);
        extra->timer = 0.0f;
        ownerExtra->flags &= ~MODEL_ANIM_HOLD;
        extra->state = FROZO_STATE_IDLE;
    } else {
        ownerExtra->flags |= MODEL_ANIM_HOLD;
    }
}

/**
 * @note Address: 0x80066F40
 * @note Size: 0x398
 * @note Match: 100%
 *
 * Tick of Frozo (actor code 0x26, Bottle Cap #37; ice4 places 2), whose
 * club swing (TickFrozoSwing) hits its combo targets; the course script runs
 * the 1-2-3 timing countdown around it. Per-frame state machine for the actor kind InitFlyingWhale's own
 * sibling family spawns into (same `extra->0x74`/state-at-`+0x24`/
 * "owner at +0x50" shape). `scene`'s own `+0x4` is the per-frame delta time
 * (same `scene` idiom as TickMammothEvent's own doc comment); `actor` is
 * only used to fetch `extra` at the very top, never read again directly.
 *
 * FROZO_STATE_IDLE: accumulates `extra->0x20` by delta time; once it
 * passes `1.0f`, sets bit `0x4` on the owner's (`extra->0x50`) own
 * flags if not already set, then - if a global "current target"
 * (`g_levelData->0x294`) exists and is in MOVEMENT_POSE_RESTING (`extraData->0x7a`) and its
 * own `extraData->0x0` bit `0x80000000` is clear and `g_levelData->0x4`
 * doesn't have bits `0x820` set and the squared XZ distance between the
 * target and `extra->0x54/0x5c` (a cached position) is at most `56.25f`
 * (56.25, i.e. within 7.5 units) - plays SFX `0xea`, switches the owner's
 * anim channel to 4, caches the target into `extra->0x1c`, and advances to
 * FROZO_STATE_GRAB_ANIM. ONLY on that successful-hit path: forwards event 1 to the owner
 * (if its own flags bit `0x800000` is set), calls `GrabFrog(target, -1, 1)`,
 * and resets `extra->0x20` to 0.
 *
 * FROZO_STATE_RESET: zeroes `extra->0x1c`'s own target extraData `+0xc0`
 * field and clears its own `+0x0` word's low 2 bits, sets bit `0x4`
 * on the owner's flags, resets `extra->0x26` (a small flags byte) and
 * `extra->0x20` to 0, and advances to FROZO_STATE_IDLE.
 *
 * FROZO_STATE_GRAB_ANIM: reads `extra->0x1c`'s own target-extraData `+0xbc`
 * field; if it equals 4, sets bit `0x40000000` unconditionally
 * on the target's own `+0x0` word, then - if that word's own MSB (bit
 * `0x80000000`) is clear - forwards event 2 to the owner (same flags-bit
 * `0x100` gate) and clears the target's own low 2-bit sub-field, sets
 * `extra->0xc0` to `0x5`, and advances to FROZO_STATE_SWING (TickFrozoSwing's
 * launch logic runs from the next frame on).
 *
 * FROZO_STATE_SWING: tail-calls `TickFrozoSwing(a, self, extra)` (this file's own
 * sibling) directly, returning through its own real launch/cooldown
 * logic.
 *
 * FROZO_STATE_WAIT_PLAYER_GONE: if the global target is still absent, sets `extra->0x1c`'s
 * own target-extraData `+0xc0` to 1, clears its own low 2-bit
 * sub-field, and advances to FROZO_STATE_RESET.
 *
 * FROZO_STATE_IDLE_ANIM: clears `extra->0x1c`'s own target-extraData `+0x0` low 2-bit
 * sub-field; if that succeeds (word was already all-zero in that
 * sub-field), resets `extra->0x20`/`+0xc0` to 0 and the state to IDLE directly. If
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
 */
void TickFrozo(Scene *scene, Actor *actor) {
    FrozoExtraData *extra = actor->extraData;
    u8 state = extra->state;

    switch (state) {
    case FROZO_STATE_IDLE:
        TickFrozoIdle(scene, actor, extra);
        break;
    case FROZO_STATE_RESET:
        TickFrozoReset(scene, actor, extra);
        break;
    case FROZO_STATE_GRAB_ANIM:
        TickFrozoGrabAnim(scene, actor, extra);
        break;
    case FROZO_STATE_SWING:
        TickFrozoSwing(scene, actor, extra);
        break;
    case FROZO_STATE_WAIT_PLAYER_GONE:
        TickFrozoWaitPlayerGone(scene, actor, extra);
        break;
    case FROZO_STATE_IDLE_ANIM:
        TickFrozoIdleAnim(scene, actor, extra);
        break;
    default:
        break;
    }

    AdvanceAnimTimerAndEvaluate(extra->model, ((Scene *) scene)->frameDt);
}

/* Grabs the frog if it is standing still within reach of the gadget. */
static s32 TryFrozoGrab(Actor *frozo, Actor *target) {
    FrozoExtraData *extra = frozo->extraData;
    ModelExtraData *targetExtra = target->extraData;
    f32 dx;
    f32 dz;

    if (targetExtra->flags & MODEL_REWOUND) {
        return 0;
    }
    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if (targetExtra->pose == MOVEMENT_POSE_RESTING) {
        dx = target->pos.x;
        dz = target->pos.z;
        dx -= extra->grabPoint.x;
        dz -= extra->grabPoint.z;
        dx *= dx;
        dx += dz * dz;
        if (dx <= 56.25f) {
            PlayUISound(SFX_FROZO_GRAB);
            SwitchAnimChannel(extra->model, 4);
            extra->target = target;
            extra->state = FROZO_STATE_GRAB_ANIM;
            return 1;
        }
    }
    return 0;
}
