#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/fn_800B0384.h"

/* Real 3-arg/s32-return signature confirmed via ground-truth disasm (only
 * r3/r4/r5 are read - ctx/point/outDist). Matches the local extern
 * game/UpdateSwingCorridorMovementState.c's own call site already uses;
 * the shared include/game/FindNearestNodeAndStoreResult.h prototype is
 * stale (4 args, void return) - several OTHER already-landed callers pass
 * extra, genuinely-dead trailing float args via their own K&R-style local
 * externs instead (see game/FindNearestNodeAndStoreResult.c's own extern
 * comment), so that shared header isn't safe to include here either. */
extern s32 FindNearestNodeAndStoreResult(void *tree, void *pos, f32 *out);

extern f32 lbl_8029ED50; /* real meaning/value unconfirmed - see game/fn_800B2058.c's own extern */

/**
 * @note Address: 0x800B1B38
 * @note Size: 0x120
 * @note Match: 97.15% (fuzzy)
 *
 * Ground-snap step run as the last part of "finalize a freshly spawned
 * actor" (called by game/CourseSelectStateInit.c, game/LevelStateAttractMode.c,
 * game/LevelStateStrokePlay.c, game/SpawnResultsPodiumActor.c, always right
 * after the actor's own position/scale fields are set up) - picks a
 * candidate ground Y for `entity` from up to 2 independent height sources
 * and, if it clears a sentinel floor, writes it into `entity`'s own
 * position Y (`entity+0x3c`).
 *
 * Source 1: `g_actorManager->field0x1C` (a collision/ground-probe context,
 * see that field's own struct comment) is queried via
 * `FindNearestNodeAndStoreResult(ctx, entity+0x38, &candidate)` using the
 * actor's own XYZ position as the query point. On failure (no context, or
 * the search itself reports nothing found), `candidate` instead starts at
 * the `lbl_8029ED50` sentinel.
 *
 * Source 2: `fn_800B0384`, a separate floor/ceiling collision-node
 * classification search, run against the SAME query point via a small
 * caller-owned scratch buffer (`probe`, `fn_800B0384`'s own `outBuf` -
 * only the input XYZ at `+4/+8/+0xc` and its 2 real output floats at
 * `+0x1c`/`+0x24` are used here; `+0x34..+0x3c` is dead scratch as far as
 * this caller is concerned). Its low 2 return bits select how `candidate`
 * gets refined: bit 0 means a floor (`probe+0x24`) was found, bit 1 means
 * a ceiling (`probe+0x1c`) was found.
 * - floor only: `candidate` raised to the floor height if higher.
 * - ceiling only: `candidate` replaced by the ceiling height if
 *   `candidate` is still exactly the `lbl_8029ED50` sentinel, or if the
 *   ceiling is lower than `candidate`.
 * - both: `candidate` raised to the floor height if higher, THEN clamped
 *   down to the ceiling height if the ceiling is lower - i.e. squeezed
 *   into the found floor/ceiling gap.
 * - neither: `candidate` is left exactly as source 1 produced it.
 *
 * Finally, if `candidate` clears the `lbl_8029ED50` sentinel, it's written
 * into `entity+0x3c` (position Y); otherwise the actor's existing Y (0,
 * already zeroed by every known caller before this call) is left alone.
 * Always returns TRUE - every known caller discards the result.
 *
 * NonMatching at 97.15% fuzzy (3/72 words raw-differ, same length as
 * retail (0x120/0x120) - logic is confirmed correct). Sole remaining
 * residual: the 3-word `entity->0x38/0x3c/0x40` -> `probe` XYZ copy
 * (already confirmed to be a raw 32-bit word copy, not a float one, per
 * retail's own `lwz`/`stw` vs this function's initial wrong `lfs`/`stfs`
 * draft) schedules its 2 loads/2 stores sequentially through a single
 * scratch register here, where retail keeps the X word alive in its own
 * register across the Y load before storing both together - a pure
 * register-allocation/instruction-scheduling tie, tried several
 * declaration-order/temp-variable variants (all either no better or
 * worse) with no improvement.
 */
BOOL SnapActorToGroundHeight(void *entity) {
    u8 *e = (u8 *) entity;
    void *ctx = g_actorManager->field0x1C;
    f32 candidate;
    u8 probe[0x40];
    s32 bits;

    if (ctx == NULL || FindNearestNodeAndStoreResult(ctx, e + 0x38, &candidate) == 0) {
        candidate = lbl_8029ED50;
    }

    *(u32 *) (probe + 0x4) = *(u32 *) (e + 0x38);
    *(u32 *) (probe + 0x8) = *(u32 *) (e + 0x3c);
    *(u32 *) (probe + 0xc) = *(u32 *) (e + 0x40);

    bits = fn_800B0384(probe) & 3;

    switch (bits) {
    case 0:
        break;
    case 1: {
        f32 floorY = *(f32 *) (probe + 0x24);
        if (floorY > candidate) {
            candidate = floorY;
        }
        break;
    }
    case 2:
        if (lbl_8029ED50 == candidate || *(f32 *) (probe + 0x1c) < candidate) {
            candidate = *(f32 *) (probe + 0x1c);
        }
        break;
    case 3: {
        f32 floorY = *(f32 *) (probe + 0x24);
        if (floorY > candidate) {
            candidate = floorY;
        }
        {
            f32 ceilY = *(f32 *) (probe + 0x1c);
            if (ceilY < candidate) {
                candidate = ceilY;
            }
        }
        break;
    }
    default:
        break;
    }

    if (candidate > lbl_8029ED50) {
        *(f32 *) (e + 0x3c) = candidate;
    }

    return TRUE;
}
