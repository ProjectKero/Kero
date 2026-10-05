#include <dolphin/types.h>
#include "game/RenderSlotExtraData.h"
#include "game/MotionSweep.h"
#include "game/TickFrozo.h"
#include "game/TickFrozoSwing.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/StartActorEvent.h"
#include "game/HitComboTarget.h"
#include "game/Vec3NormalizeH.h"
#include "game/CalcProjectileRange.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/GrabFrog.h"
#include "game/RenderSlotAnim.h"
#include "game/MTRandom.h"
#include "game/PlayUISound.h"
#include "game/MathConstants.h"

extern u8 g_actorCode26Picks[8];      /* {1,2,3,0,0,0,0,0} - a "pick 1 of 3 real
                                  * candidate states (mod 3, then the
                                  * remaining slots are padding/unused)"
                                  * lookup table indexed by MTRandomSmall()%3. */

/**
 * @note Address: 0x80066F40
 * @note Size: 0x398
 * @note Match: 86.98% (fuzzy)
 *
 * Tick of Frozo (actor code 0x26, Bottle Cap #37; ice4 places 2), whose
 * club swing (TickFrozoSwing) hits its combo targets; the course script runs
 * the 1-2-3 timing countdown around it. Per-frame state machine for the actor kind game/InitActorCode29.c's own
 * sibling family spawns into (same `extra->0x74`/state-at-`+0x24`/
 * "owner at +0x50" shape). `a`'s own `+0x4` is the per-frame delta time
 * (same `a` idiom as game/TickActorCode0A.c's own doc comment); `self` is
 * only used to fetch `extra` at the very top, never read again directly.
 *
 * State 0 (idle/wait): accumulates `extra->0x20` by delta time; once it
 * passes `1.0f` (1.0f), sets bit `0x4` on the owner's
 * (`extra->0x50`) own flags if not already set, then - if a global
 * "current target" (`g_levelData->0x294`) exists and is in state 6
 * (`extraData->0x7a`) and its own `extraData->0x0` bit `0x80000000` is
 * clear and `g_levelData->0x4` doesn't have bits `0x820` set and the
 * squared XZ distance between the target and `extra->0x54/0x5c` (a
 * cached position) is at most `56.25f` (56.25, i.e. within 7.5
 * units) - plays SFX `0xea`, switches the owner's anim channel to 4,
 * caches the target into `extra->0x1c`, and advances to state 2. ONLY
 * on that successful-hit path: forwards event 1 to the owner (if its
 * own flags bit `0x800000` is set), calls
 * `GrabFrog(target, -1, 1)`, and resets `extra->0x20`
 * to 0 (confirmed via disasm - the whole tail is gated on the hit
 * actually landing, not merely on a target existing).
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
 * game/TickFrozoSwing.c's own launch logic on the next frame's state-3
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
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80066F40_text.s). Real struct/field names
 * beyond the confirmed `Actor.extraData` field are unconfirmed - kept
 * as raw offsets, same bar as this project's other sibling clusters
 * (game/HitActorCode13.c).
 */
void TickFrozo(void *a, Actor *self) {
    u8 *extra = (u8 *) self->extraData;
    u8 state = extra[0x24];

    switch (state) {
    case 0: {
        Actor *owner = *(Actor **) (extra + 0x50);
        Actor *target;
        u8 *targetExtra;

        *(f32 *) (extra + 0x20) += *(f32 *) ((u8 *) a + 0x4);
        if (*(f32 *) (extra + 0x20) > 1.0f) {
            owner->flags |= ACTOR_FLAG_SOLID;
        }

        target = g_levelData->player;
        if (target != NULL) {
            s32 result = 0;

            targetExtra = (u8 *) target->extraData;
            if (!(*(u32 *) targetExtra & 0x80)
                && !(g_levelData->flags & 0x820)
                && targetExtra[0x7a] == 6) {
                f32 dx = target->pos.x - *(f32 *) (extra + 0x54);
                f32 dz = target->pos.z - *(f32 *) (extra + 0x5c);

                if (dx * dx + dz * dz <= 56.25f) {
                    PlayUISound(0xea);
                    SwitchAnimChannel(owner, 4);
                    *(Actor **) (extra + 0x1c) = target;
                    extra[0x24] = 2;
                    result = 1;
                }
            }

            if (result != 0) {
                if ((*(Actor **) (extra + 0x50))->flags & 0x800000) {
                    StartActorEvent(g_scene->eventRecords, owner->unk18, owner, 1);
                }
                GrabFrog(target, -1, 1);
                *(f32 *) (extra + 0x20) = 0.0f;
            }
        } else if (*(f32 *) (extra + 0x20) > 8.0f) {
            RenderSlotExtraData *ownerExtra = owner->extraData;

            /* Retail stores the masked flags back, clearing every bit but
             * 0x80000000. */
            if (ownerExtra->flags &= RENDER_SLOT_ANIM_DONE) {
                u32 r = MTRandomSmall() % 3;

                ownerExtra->pendingAnim = g_actorCode26Picks[r];
                extra[0x24] = 5;
            } else {
                ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
            }
        }
        break;
    }
    case 1: {
        Actor *owner = *(Actor **) (extra + 0x50);
        RenderSlotExtraData *ownerExtra = owner->extraData;

        ownerExtra->pendingAnim = 0;
        ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
        owner->flags |= ACTOR_FLAG_SOLID;
        *(u16 *) (extra + 0x26) = 0;
        *(f32 *) (extra + 0x20) = 0.0f;
        extra[0x24] = 0;
        break;
    }
    case 2: {
        Actor *owner = *(Actor **) (extra + 0x50);
        RenderSlotExtraData *ownerExtra = owner->extraData;

        if (ownerExtra->animIndex == 4) {
            ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
            if (ownerExtra->flags & RENDER_SLOT_ANIM_DONE) {
                if ((*(Actor **) (extra + 0x50))->flags & 0x800000) {
                    StartActorEvent(g_scene->eventRecords, owner->unk18, owner, 2);
                }
                ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
                ownerExtra->pendingAnim = 5;
                extra[0x24] = 3;
            }
        }
        break;
    }
    case 3:
        TickFrozoSwing(a, self, extra);
        break;
    case 4: {
        if (g_levelData->player == NULL) {
            Actor *owner = *(Actor **) (extra + 0x50);
            RenderSlotExtraData *ownerExtra = owner->extraData;

            ownerExtra->pendingAnim = 0;
            ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
            extra[0x24] = 1;
        }
        break;
    }
    case 5: {
        Actor *owner = *(Actor **) (extra + 0x50);
        RenderSlotExtraData *ownerExtra = owner->extraData;
        u32 msb = ownerExtra->flags & RENDER_SLOT_ANIM_DONE;

        /* Real disasm destructively clobbers ownerExtra->0x0 down to just
         * the tested MSB (or 0) - reproduced literally, not a mistake. */
        ownerExtra->flags = msb;

        if (msb != 0) {
            *(f32 *) (extra + 0x20) = 0.0f;
            ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
            ownerExtra->pendingAnim = 0;
            extra[0x24] = 0;
        } else if (g_levelData->player == NULL) {
            ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;
        } else {
            SwitchAnimChannel(owner, 0);
            *(f32 *) (extra + 0x20) = 0.0f;
            ownerExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
            extra[0x24] = 0;
        }
        break;
    }
    default:
        break;
    }

    AdvanceAnimTimerAndEvaluate(*(Actor **) (extra + 0x50), *(f32 *) ((u8 *) a + 0x4));
}

/**
 * @note Address: 0x800672D8
 * @note Size: 0x23C
 * @note Match: 82.19% (fuzzy)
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
 * via 2 paired-single subtracts, only x/z lanes meaningful) into
 * `ownerExtra->0x110`'s own `+0x24` sub-object, normalizes it
 * (`NormalizeVec3`), computes a launch speed
 * (`CalcProjectileSpeed(15.0f, -0.96f, ownerExtra->0x110->0x10)`), fires
 * `ResetWalkerForLaunch(target, 0, speed, -0.96f)`, clears `extra->0x1c`,
 * forwards event 7 to the owner (flags bit `0x800000` gate), clears owner
 * flags bit `0x4`, advances to state 4, clears 2 bits
 * (`0x8`/`0x4`) of `g_levelData->0x4`, and returns.
 *
 * Otherwise (MSB clear): runs 3 independent, order-dependent cooldown
 * checks against `ownerExtra->0xb8` (a frame counter) and `extra->0x26`
 * (a small "already fired" bitmask), each firing once: at `>=3000`
 * (bit `0x4`) - sweeps `extra->0x28`'s own 10-entry actor-pointer array,
 * calling `HitComboTarget` on each non-null entry whose own flags bit
 * `0x20000000` is clear, then forwards event 5 (flags-bit-`0x100`
 * gated), plays SFX `0x160`, sets `extra->0x26` bit `0x4`, plays SFX
 * `0xeb`; at `>=1000` (bit `0x1`) - forwards event 3, sets the bit; at
 * `>=2000` (bit `0x2`) - forwards event 4, sets the bit. Returns 1 when
 * it launched the target and 0 otherwise (the only caller ignores it).
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80066F40_text.s). Real struct/field names
 * beyond the confirmed `Actor.extraData` field are unconfirmed - kept
 * as raw offsets, same bar as this file's own sibling `TickFrozo`.
 */
s32 TickFrozoSwing(void *a, Actor *self, void *extra) {
    u8 *rec = (u8 *) extra;
    Actor *target = *(Actor **) (rec + 0x1c);
    Actor *owner = *(Actor **) (rec + 0x50);
    RenderSlotExtraData *ownerExtra = owner->extraData;

    ownerExtra->flags |= RENDER_SLOT_ANIM_HOLD;

    if (ownerExtra->flags & RENDER_SLOT_ANIM_DONE) {
        MotionSweep *sweep = ownerExtra->sweep;
        f32 speed;

        SubVecXZ(&sweep->anchor, &target->pos, &owner->pos);
        NormalizeVec3(&sweep->anchor);
        speed = CalcProjectileSpeed(15.0f, -DEG_TO_RAD(55.0f), sweep->gravityScale);
        ResetWalkerForLaunch(target, 0, speed, -DEG_TO_RAD(55.0f));

        *(s32 *) (rec + 0x1c) = 0;
        if ((*(Actor **) (rec + 0x50))->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, owner->unk18, owner, 7);
        }
        owner->flags &= ~ACTOR_FLAG_SOLID;
        rec[0x24] = 4;
        g_levelData->flags &= ~0xCU;
        return 1;
    }

    if (ownerExtra->animTime >= 3000 && !(*(u16 *) (rec + 0x26) & 0x4)) {
        s32 i;
        u8 *p = rec;

        for (i = 0; i < 10; i++, p += 4) {
            Actor *child = *(Actor **) (p + 0x28);

            if (child != NULL && !(child->flags & ACTOR_FLAG_DISABLED)) {
                HitComboTarget(child, *(Actor **) (rec + 0x1C), &child->pos);
            }
        }

        if ((*(Actor **) (rec + 0x50))->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, owner->unk18, owner, 5);
        }
        PlayUISound(0x160);
        *(u16 *) (rec + 0x26) |= 0x4;
        PlayUISound(0xeb);
    }

    if (ownerExtra->animTime >= 1000 && !(*(u16 *) (rec + 0x26) & 0x1)) {
        if ((*(Actor **) (rec + 0x50))->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, owner->unk18, owner, 3);
        }
        *(u16 *) (rec + 0x26) |= 0x1;
    }

    if (ownerExtra->animTime >= 2000 && !(*(u16 *) (rec + 0x26) & 0x2)) {
        if ((*(Actor **) (rec + 0x50))->flags & 0x800000) {
            StartActorEvent(g_scene->eventRecords, owner->unk18, owner, 4);
        }
        *(u16 *) (rec + 0x26) |= 0x2;
    }
    return 0;
}
