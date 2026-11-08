#ifndef GAME_MODELACTORMODE_H
#define GAME_MODELACTORMODE_H

/* What a render-slot model actor (ACTOR_TYPE_MODEL) does each frame: its subtype byte (Actor::subtype, +0x17), which
 * UpdateModelActor switches on. Event scripts change it with OpSetActorSubtype (a character is held in a pose with
 * HELD and put back to WALKER afterwards). Type-12 actors keep an ActorCode there instead. */
typedef enum ModelActorMode {
    MODEL_MODE_INERT = 0,               /* does nothing each frame */
    MODEL_MODE_WALKER = 1,              /* a character walking and idling (UpdateActorWalker) */
    MODEL_MODE_MOVER = 2,               /* the frog's movement state machine (DispatchFrogMovementState) */
    MODEL_MODE_SNAP_ANIM_3 = 3,         /* goes back to animation 0 if another is playing */
    MODEL_MODE_INERT_4 = 4,             /* does nothing each frame */
    MODEL_MODE_SNAP_ANIM_5 = 5,         /* as SNAP_ANIM_3 */
    MODEL_MODE_PROP = 6,                /* the results screen's item and box models: only the animation clock runs */
    MODEL_MODE_HELD = 7,                /* held in the animation a script switched to: only the animation clock runs */
    MODEL_MODE_HUB_POSED_CHARACTER = 8, /* UpdateHubPosedCharacter */
    MODEL_MODE_HUB_FOLLOWER = 9,        /* UpdateHubFollower */
    MODEL_MODE_POSED = 10,              /* UpdatePosedActor */
    MODEL_MODE_IDLE = 11,               /* UpdateIdleModelActor: leaves the actor as it is */
    MODEL_MODE_WALKER_POSE = 12,        /* UpdateWalkerPose: the catapult */
    MODEL_MODE_FOLLOWER_13 = 13,        /* UpdateFollowerActor */
    MODEL_MODE_WALKER_PART = 14,        /* UpdateActorWalker for a part of a character, without the walker's lights */
    MODEL_MODE_FOLLOWER_15 = 15         /* UpdateFollowerActor: the results screen's second character */
} ModelActorMode;

#endif
