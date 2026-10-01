#include <dolphin/types.h>
#include "game/sweep_data/fn_8004DB6C.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/fn_80134C74.h"
#include "game/RenderSlotAnim.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_80022108.h"
#include "game/SharedConstants.h"
#include "game/FastSqrt.h"


/* True when the compare-actor at `sub+0x2c` exists and `target` is within
 * 6.0 units of it on the ground plane. Retail inlines this into states 0
 * and 1 separately. */
static inline BOOL IsNearCompareActor(u8 *sub, Actor *target) {
    Actor *cmp = *(Actor **) (sub + 0x2c);
    f32 dz, dx, distSq;

    if (target == NULL || cmp == NULL) {
        return FALSE;
    }
    dz = target->pos.z - cmp->pos.z;
    dx = target->pos.x - cmp->pos.x;
    distSq = dz * dz + dx * dx;
    return FastSqrt(distSq) < 6.0f;
}

/**
 * @note Address: 0x8004DB6C
 * @note Size: 0x5F0
 * @note Match: 86.15% (fuzzy)
 *
 * A real 2-argument `(a, self)` state machine, dispatched on `self`'s
 * own `extraData->0x1c` state byte (0-9, via `jumptable_80168968` -
 * still referenced as raw `fn_8004DB6C+offset` entries from
 * game/sweep_data/sweep_data_80167448_3.c since this function was
 * previously fully unclaimed). No-ops entirely if `extraData->0x1d`
 * is set or the state is out of range.
 *
 * States 0/1: wait for the active target (`g_levelData+0x294`) to
 * come within 6.0 units of the state's own `+0x2c` compare-actor
 * (`IsNearCompareActor` above); on success, flags the owner
 * actor's (`+0x28`) own extraData bit 0x40000000, sets the compare
 * actor's own extraData `+0x7a` to 8, advances to state 2, and
 * dispatches event 1.
 * State 2: plays SFX 0x126, advances to state 3, dispatches event 2.
 * State 3: sets the owner's own extraData bit 0x40000000 (again),
 * switches the owner's anim channel to 0, advances to state 4,
 * dispatches event 3.
 * State 4: if the owner's own extraData `+0xb8` counter exceeds
 * 0x14a, plays SFX 0x127 (once, via its own `+0x1f` guard byte); once
 * it reaches 0x3e8, advances to state 5 and dispatches event 4.
 * State 5/6: same counter gated at 0x7d0/0xbb8 - state 6 additionally
 * plays SFX 0x160 and seeds `+0x24` with 0.5 before advancing (SFX
 * `+0x24` becomes a countdown for state 7).
 * State 7: counts `+0x24` down by `delta`; once it reaches 0,
 * advances to state 8 and dispatches event 8.
 * State 8: computes the normalized owner-to-target direction into
 * the owner's own extraData `+0x110` sub-object's own `+0x24/+0x28/
 * +0x2c` Vec3 (rsqrt Newton-Raphson, same idiom as game/
 * fn_80052F14.c), calls `fn_80022108` on it, resets this state
 * machine back to state 0, and clears 2 owner flag bits.
 * State 9: no-ops if a target is already active; otherwise clears an
 * owner extraData flag, switches its anim channel to 0, integrates
 * `+0x34` by `delta`, and once it exceeds 2.0 (gated on the owner's
 * own extraData `+0x7a` being 0), sets owner flag bit 4, resets to
 * state 0, and dispatches event 7.
 *
 * Common tail (always runs): `AdvanceAnimTimerAndEvaluate(a, delta)`,
 * clears `extraData->0x1e`, and if `+0x20` is set, stores 8 into
 * `g_levelData`'s own current-target extraData `+0x7a`.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed Actor fields are
 * unconfirmed - kept as raw offsets, same bar as this project's other
 * opaque-cluster first cuts. NonMatching, honest first cut: control
 * flow/callees/constants confirmed against disasm, exact register/
 * branch shape not chased given the function's size.
 */
void fn_8004DB6C(void *a, Actor *self) {
    u8 *sub = (u8 *) self->extraData;
    f32 delta = *(f32 *) ((u8 *) a + 0x4);
    u8 state;

    if (sub[0x1d] != 0) {
        goto tail;
    }
    state = sub[0x1c];
    if (state > 9) {
        goto tail;
    }

    switch (state) {
    case 0: {
        Actor *target = *(Actor **) ((u8 *) g_levelData + 0x294);

        if (target == NULL) {
            break;
        }
        if (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x820) {
            break;
        }
        if (*(u8 *) ((u8 *) target->extraData + 0x7a) != 6) {
            break;
        }
        if (IsNearCompareActor(sub, target)) {
            Actor *owner = *(Actor **) (sub + 0x28);

            *(u32 *) owner->extraData |= 0x40000000;
            *(u8 *) ((u8 *) target->extraData + 0x7a) = 8;
            sub[0x1c] = 2;
            sub[0x20] = 1;
            fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 1);
        }
        break;
    }
    case 1: {
        Actor *target = *(Actor **) ((u8 *) g_levelData + 0x294);

        if (target == NULL) {
            break;
        }
        if (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x820) {
            sub[0x1c] = 0;
            break;
        }
        if (*(u8 *) ((u8 *) target->extraData + 0x7a) != 6) {
            break;
        }
        if (IsNearCompareActor(sub, target)) {
            Actor *owner = *(Actor **) (sub + 0x28);

            *(u32 *) owner->extraData |= 0x40000000;
            *(u8 *) ((u8 *) target->extraData + 0x7a) = 8;
            sub[0x1c] = 2;
            sub[0x20] = 1;
            fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 1);
        } else {
            sub[0x1c] = 0;
        }
        break;
    }
    case 2:
        sub[0x1c] = 3;
        PlaySfxAtPositionB(0x126, &self->pos.x, 50.0f);
        fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 2);
        break;
    case 3: {
        Actor *owner = *(Actor **) (sub + 0x28);
        u8 *ownerExtra = (u8 *) owner->extraData;

        *(u32 *) ownerExtra |= 0x40000000;
        SwitchAnimChannel(owner, 0);
        sub[0x1f] = 0;
        sub[0x1c] = 4;
        fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 3);
        break;
    }
    case 4: {
        Actor *owner = *(Actor **) (sub + 0x28);
        u8 *ownerExtra = (u8 *) owner->extraData;

        if (sub[0x1f] == 0 && *(u32 *) (ownerExtra + 0xb8) > 0x14a) {
            sub[0x1f] = 1;
            PlaySfxAtPositionB(0x127, &self->pos.x, 50.0f);
        }
        if (*(u32 *) (ownerExtra + 0xb8) >= 0x3e8) {
            sub[0x1c] = 5;
            fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 4);
        }
        break;
    }
    case 5: {
        Actor *owner = *(Actor **) (sub + 0x28);
        u8 *ownerExtra = (u8 *) owner->extraData;

        if (*(u32 *) (ownerExtra + 0xb8) >= 0x7d0) {
            sub[0x1c] = 6;
            fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 5);
        }
        break;
    }
    case 6: {
        Actor *owner = *(Actor **) (sub + 0x28);
        u8 *ownerExtra = (u8 *) owner->extraData;

        if (*(u32 *) (ownerExtra + 0xb8) >= 0xbb8) {
            PlaySfxAtPositionB(0x160, &self->pos.x, 50.0f);
            *(f32 *) (sub + 0x24) = 0.5f;
            sub[0x1c] = 7;
            fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 6);
        }
        break;
    }
    case 7: {
        f32 remaining = *(f32 *) (sub + 0x24) - delta;

        *(f32 *) (sub + 0x24) = remaining;
        if (remaining <= 0.0f) {
            sub[0x1c] = 8;
            fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 8);
        }
        break;
    }
    case 8: {
        Actor *owner = *(Actor **) (sub + 0x28);
        Actor *target = *(Actor **) ((u8 *) g_levelData + 0x294);
        u8 *ownerExtra = (u8 *) owner->extraData;
        void *ctx = *(void **) (ownerExtra + 0x110);
        f32 dz = target->pos.z - owner->pos.z;
        f32 dx = target->pos.x - owner->pos.x;
        f32 distSq = dz * dz + dx * dx;

        if (distSq != 0.0f) {
            f32 dist = FastSqrt(distSq);

            *(f32 *) ((u8 *) ctx + 0x24) = dx / dist;
            *(f32 *) ((u8 *) ctx + 0x28) = 0.0f;
            *(f32 *) ((u8 *) ctx + 0x2c) = dz / dist;
        }
        fn_80022108((Actor *) ctx, 0, 4.5f, -1.3f);
        sub[0x1c] = 0;
        *(f32 *) (sub + 0x34) = 0.0f;
        sub[0x20] = 0;
        *(u32 *) ((u8 *) owner + 0x10) &= ~0x18;
        break;
    }
    case 9: {
        Actor *target = *(Actor **) ((u8 *) g_levelData + 0x294);
        Actor *owner;
        u8 *ownerExtra;

        if (target != NULL) {
            break;
        }
        owner = *(Actor **) (sub + 0x28);
        ownerExtra = (u8 *) owner->extraData;
        if (*(u32 *) ownerExtra & 1) {
            *(u32 *) ownerExtra &= ~0x80;
            SwitchAnimChannel(owner, 0);
        }
        *(f32 *) (sub + 0x34) += delta;
        if (ownerExtra[0x7a] == 0 && *(f32 *) (sub + 0x34) > 2.0f) {
            owner->flags |= 4;
            sub[0x1c] = 0;
            fn_80134C74(g_scene->eventRecords, *(s32 *) (sub + 0x30), self, (void *) 7);
        }
        break;
    }
    }

tail:
    AdvanceAnimTimerAndEvaluate(*(void **) (sub + 0x28), delta);
    sub[0x1e] = 0;
    if (sub[0x20] != 0) {
        *(u8 *) ((u8 *) (*(Actor **) ((u8 *) g_levelData + 0x294))->extraData + 0x7a) = 8;
    }
}
