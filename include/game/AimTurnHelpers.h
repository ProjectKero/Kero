#ifndef _GAME_AIMTURNHELPERS
#define _GAME_AIMTURNHELPERS

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/RenderSlotAnim.h"
#include "game/SettleYOnGround.h"
#include "game/SetTargetIdAndFlag.h"

/* The pieces of the aim phase that stroke play's SetupStrokePlayAimTurnState
 * and attract mode's SetupAimTurnState both repeat. Retail inlines each of
 * them at several sites, re-reading the active player's record every time. */

/* Shows or hides the active player's aim reticle (its marker part) and
 * restarts the aim animation, by whether the throw target is locked
 * (`flags` bit 0). Retail inlines this at four sites, each re-reading the
 * active player's record. */
static inline void RefreshAimReticle(u8 *ctx) {
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
    Actor *frog = *(Actor **) (rec + 0x10);
    Actor *marker = *(Actor **) (rec + 0x14);

    if (!(((LevelData *) ctx)->flags & 1)) {
        PlaceAimTurnChildActors(rec, frog, marker);
        marker->flags &= ~(0x20000000 | 0x40);
        SetTargetIdAndFlag(marker, 0);
        FireActorMovementEvent(frog, 1);
    } else {
        PlaceAimTurnChildActors(rec, frog, NULL);
        marker->flags |= 0x20000000 | 0x40;
        FireActorMovementEvent(frog, 1);
        SwitchAnimChannel(frog, 0);
    }
}

/* Locks the aim target once the aim is within `lockDistance` of it and
 * unlocks it past `unlockDistance`, redrawing the reticle when that changes (ctx+0x484 is the distance),
 * and flags whether the launch power is above its limit (bit 1). */
static inline void UpdateAimTargetLock(u8 *ctx, f32 unlockDistance, f32 lockDistance) {
    LevelData *lv = (LevelData *) ctx;

    if (*(f32 *) (ctx + 0x300) > *(f32 *) (ctx + 0x304)) {
        lv->flags |= 2;
    } else {
        lv->flags &= ~2;
    }
    if (lv->flags & 1) {
        if (*(f32 *) (ctx + 0x484) > unlockDistance) {
            lv->flags &= ~1;
            RefreshAimReticle(ctx);
        }
    } else if (*(f32 *) (ctx + 0x484) < lockDistance) {
        lv->flags |= 1;
        RefreshAimReticle(ctx);
    }
}

/* Lays the active player's frog's second and third parts on the first. */
static inline void SettleAimParts(u8 *rec) {
    Actor *first = *(Actor **) (rec + 4);

    SettleYOnGround(first, &first->pos);
    if (*(Actor **) (rec + 8) != NULL) {
        (*(Actor **) (rec + 8))->pos = first->pos;
    }
    if (*(Actor **) (rec + 0xC) != NULL) {
        (*(Actor **) (rec + 0xC))->pos = first->pos;
    }
}

#endif
