#include <dolphin/types.h>
#include "game/fn_80052F14.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/fn_800224DC.h"
#include "game/fn_80134D70.h"
#include "game/InvokeMarkerCallbackA.h"

extern const f32 lbl_8029D990; /* -0.5f */
extern const f32 lbl_8029D994; /* 0.0f */
extern const f32 lbl_8029D998; /* 2.0f */
extern const f32 lbl_8029D99C; /* 3.0f */
extern const f32 lbl_8029D9A0; /* 20.0f */
extern const u16 lbl_8029BD64; /* 0xFFFF sentinel, same "no animation/sub-state" value
                          * used throughout this file's own sibling functions */

/* Still-undecompiled - real signature inferred from this call site only:
 * reads r3 unchanged from this function's own entry (the `target`
 * argument, never reassigned before the call) and r4 (a Vec3 position,
 * `mover`'s own position field), returns a signed s32 (a negative value
 * means failure). */
extern s32 fn_80085980(Actor *target, f32 *pos);

/**
 * @note Address: 0x80052F14
 * @note Size: 0x1C4
 * @note Match: 82.17% (fuzzy)
 *
 * One of game/fn_8003E43C.c's own subtype-13 hit handlers (real
 * `(target, mover, moverPos)` signature already established by that
 * dispatcher; `moverPos` is a genuine dead argument here - never read).
 *
 * Fails (returns 2) if `g_levelData`'s own `+0x4` word has either of
 * bits 0x800/0x20 set, or if `mover` is NULL. Otherwise reads `mover`'s
 * own `extraData`; if its own `+0x0` byte has bit 0x80 set, returns 0
 * (a no-op skip). Otherwise calls the still-unclaimed `fn_80085980`
 * (target, mover's own position) - fails (returns 2) if it returns
 * negative. On success: `fn_800224DC(mover, 8)`, then initializes
 * `target`'s own `extraData` as an "attached projectile" record: caches
 * `fn_80085980`'s own return into its own `+0x54`, copies `mover`'s own
 * `extraData->0x18` float into its own `+0x3c`, sets its own `+0x34`/
 * `+0x20` to fixed `-0.5`/`0.0`, resets `target`'s own `+0x14` sentinel
 * to `0xFFFF`, sets the record's own `+0x56` state to 1, stores `mover`
 * into its own `+0x1c`, and copies `mover`'s own position into its own
 * `+0x48/+0x4c/+0x50`.
 *
 * Then compares the squared XZ distance between `target` and `mover`'s
 * positions against the record's own `+0x28` field (halved, squared):
 * if the distance is >= that radius, ORs bit 1 into the record's own
 * `+0x2c` flags, optionally forwards event `1` via `fn_80134D70`
 * (gated on `target->0x10` bit 0x800000) and plays SFX `0x105`;
 * otherwise ORs bit 2 into `+0x2c`, forwards event `2`, and plays SFX
 * `0x106` - both via `PlaySfxAtPositionB(id, &mover->posX, 20.0f)`.
 * Finally resets `target`'s own `+0x14` sentinel again and clears bit
 * `0x4` of `target`'s own `+0x10` word, then returns 1.
 *
 * NonMatching, 82.17% fuzzy: the near/far radius compare's own
 * `bge` compiles here via a `cror eq,lt,eq`/`bne` combination instead
 * of retail's direct single-bit `bge` off the `fcmpo` result - tried
 * both `distSq >= radiusSq` and the flipped `radiusSq <= distSq`,
 * same shape either way; left as an honest tiebreak.
 *
 * First-time decompile of a previously fully-unclaimed gap; real
 * struct/field names beyond the confirmed `Actor.extraData`/position
 * fields are unconfirmed - kept as raw offsets, same bar as this
 * file's own sibling hit-handler cluster (game/fn_8003E43C.c). Two
 * sibling functions remain unclaimed in the same original blob
 * (0x80053... region) - not landed this pass.
 */
s32 fn_80052F14(Actor *target, Actor *mover, void *moverPos) {
    u8 *extra;
    u8 *targetExtra;
    s32 result;
    f32 half, dx, dz, distSq, radiusSq;

    if (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x820) {
        return 2;
    }
    if (mover == NULL) {
        return 2;
    }

    extra = (u8 *) mover->extraData;
    if (*(u32 *) extra & 0x80) {
        return 0;
    }

    result = fn_80085980(target, &mover->pos.x);
    if (result < 0) {
        return 2;
    }

    fn_800224DC(mover, 8);

    targetExtra = (u8 *) target->extraData;
    *(u16 *) (targetExtra + 0x54) = (u16) result;
    *(f32 *) (targetExtra + 0x3c) = *(f32 *) ((u8 *) mover->extraData + 0x18);
    *(f32 *) (targetExtra + 0x34) = lbl_8029D990;
    *(f32 *) (targetExtra + 0x20) = lbl_8029D994;
    *(u16 *) ((u8 *) target + 0x14) = lbl_8029BD64;
    *(u16 *) (targetExtra + 0x56) = 1;
    *(Actor **) (targetExtra + 0x1c) = mover;
    *(s32 *) (targetExtra + 0x48) = *(s32 *) ((u8 *) mover + 0x38);
    *(s32 *) (targetExtra + 0x4c) = *(s32 *) ((u8 *) mover + 0x3c);
    *(s32 *) (targetExtra + 0x50) = *(s32 *) ((u8 *) mover + 0x40);

    half = *(f32 *) (targetExtra + 0x28) / lbl_8029D998;
    radiusSq = half * half;
    dx = target->pos.x - mover->pos.x;
    dz = target->pos.z - mover->pos.z;
    distSq = dx * dx + dz * dz;

    if (distSq >= radiusSq) {
        *(u16 *) (targetExtra + 0x2c) |= 1;
        if (*(u32 *) ((u8 *) target + 0x10) & 0x800000) {
            fn_80134D70(*(s32 *) ((u8 *) g_scene + 0x44), *(s16 *) ((u8 *) target + 0x18), (void *) target, 1);
        }
        PlaySfxAtPositionB(0x105, &mover->pos.x, lbl_8029D9A0);
    } else {
        *(u16 *) (targetExtra + 0x2c) |= 2;
        if (*(u32 *) ((u8 *) target + 0x10) & 0x800000) {
            fn_80134D70(*(s32 *) ((u8 *) g_scene + 0x44), *(s16 *) ((u8 *) target + 0x18), (void *) target, 2);
        }
        PlaySfxAtPositionB(0x106, &mover->pos.x, lbl_8029D9A0);
    }

    *(u16 *) ((u8 *) target + 0x14) = lbl_8029BD64;
    *(u32 *) ((u8 *) target + 0x10) &= ~0x4;

    return 1;
}
