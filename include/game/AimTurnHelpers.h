#ifndef _GAME_AIMTURNHELPERS
#define _GAME_AIMTURNHELPERS

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FrogMovement.h"
#include "game/GameState.h"
#include "game/ChampionLevel.h"
#include "game/ShapeSkinning.h"
#include "game/ActorWalker.h"
#include "game/ModelAnim.h"

/* The pieces of the aim phase that stroke play's SetupStrokePlayAimTurnState
 * and attract mode's SetupAimTurnState both repeat. */

/* Shows the active player's frog and parts and hides everyone else's;
 * every catapult is hidden. */
static inline void ShowOnlyActivePlayer(LevelData *level, s32 active) {
    s32 i;
    PlayerState *cur = level->playerStates;

    for (i = 0; i < level->playerCount; i++, cur++) {
        if (i == active) {
            cur->parts[0]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
            if (cur->parts[1] != NULL) {
                cur->parts[1]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
            }
            if (cur->parts[2] != NULL) {
                cur->parts[2]->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
            }
            cur->frog->flags &= ~(ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN);
        } else {
            cur->parts[0]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            if (cur->parts[1] != NULL) {
                cur->parts[1]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            if (cur->parts[2] != NULL) {
                cur->parts[2]->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
            }
            cur->frog->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
        }
        cur->catapult->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
    }
}

/* Shows or hides the active player's aim reticle (its marker part) and
 * restarts the aim animation, by whether the throw target is locked
 * (`flags` bit 0). */
static inline void RefreshAimReticle(LevelData *level) {
    PlayerState *rec = &level->playerStates[level->activePlayer];
    Actor *frog = rec->frog;
    Actor *marker = rec->catapult;

    if (!(level->flags & 1)) {
        PlaceAimTurnChildActors(rec, frog, marker);
        marker->flags &= ~(0x20000000 | 0x40);
        HoldModelPose(marker, 0);
        SetMovementPose(frog, 1);
    } else {
        PlaceAimTurnChildActors(rec, frog, NULL);
        marker->flags |= 0x20000000 | 0x40;
        SetMovementPose(frog, 1);
        SwitchAnimChannel(frog, FROG_ANIM_STAND);
    }
}

/* Locks the aim target once the aim is within `lockDistance` of it and
 * unlocks it past `unlockDistance` (by aimDistance), redrawing the reticle when that changes,
 * and flags whether the launch power is above its limit (bit 1). */
static inline void UpdateAimTargetLock(LevelData *level, f32 unlockDistance, f32 lockDistance) {
    LevelData *lv = level;

    if (lv->sweep.speed > lv->sweep.maxSpeed) {
        lv->flags |= 2;
    } else {
        lv->flags &= ~2;
    }
    if (lv->flags & 1) {
        if (lv->aimDistance > unlockDistance) {
            lv->flags &= ~1;
            RefreshAimReticle(level);
        }
    } else if (lv->aimDistance < lockDistance) {
        lv->flags |= 1;
        RefreshAimReticle(level);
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
    SetModelPose(rec->parts[0], kind);
    if (rec->parts[1] != NULL) {
        SetModelPose(rec->parts[1], kind);
    }
    if (rec->parts[2] != NULL) {
        SetModelPose(rec->parts[2], kind);
    }
}

#endif
