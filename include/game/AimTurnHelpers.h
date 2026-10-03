#ifndef _GAME_AIMTURNHELPERS
#define _GAME_AIMTURNHELPERS

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/RenderSlotAnim.h"
#include "game/SettleYOnGround.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/SetTargetIdAndFlag.h"

/* The pieces of the aim phase that stroke play's SetupStrokePlayAimTurnState
 * and attract mode's SetupAimTurnState both repeat. Retail inlines each of
 * them at several sites, re-reading the active player's record every time. */

/* Shows or hides the active player's aim reticle (its marker part) and
 * restarts the aim animation, by whether the throw target is locked
 * (`flags` bit 0). Retail inlines this at four sites, each re-reading the
 * active player's record. */
static inline void RefreshAimReticle(u8 *ctx) {
    PlayerState *rec = &((LevelData *) ctx)->playerStates[ctx[0xE]];
    Actor *frog = rec->frog;
    Actor *marker = rec->catapult;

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

/* Settles the player's character model on the ground and moves its
 * gimmick models onto it. */
static inline void SettleAimParts(PlayerState *rec) {
    Actor *first = rec->parts[0];

    SettleYOnGround(first, &first->pos);
    if (rec->parts[1] != NULL) {
        rec->parts[1]->pos = first->pos;
    }
    if (rec->parts[2] != NULL) {
        rec->parts[2]->pos = first->pos;
    }
}

/* Sets how the player's character model and its gimmick models react. */
static inline void SetCharacterReaction(PlayerState *rec, u32 kind) {
    SetActorReactionKindAndSwitchAnim(rec->parts[0], kind);
    if (rec->parts[1] != NULL) {
        SetActorReactionKindAndSwitchAnim(rec->parts[1], kind);
    }
    if (rec->parts[2] != NULL) {
        SetActorReactionKindAndSwitchAnim(rec->parts[2], kind);
    }
}

#endif
