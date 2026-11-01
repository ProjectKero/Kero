#ifndef GAME_MODELEXTRADATA_H
#define GAME_MODELEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimSkeleton.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/ShapeRecord.h"

/* Actor.extraData for Actor.type == ACTOR_TYPE_MODEL, allocated via
 * AllocExtraBuffer(actor, 0x180, 0) in AllocActorFromKey and
 * InitActorFromTemplate (a separate init path from ActorTree.c's own
 * per-type dispatch). The pad ranges are bytes whose use is unknown. */
struct Actor;
struct MotionSweep;

/* ModelExtraData.pose of a frog (the player's model, set by SetMovementPose): the movement state
 * it is in. The handler for each pose is UpdateActorMovementState's switch. */
typedef enum MovementPose {
    MOVEMENT_POSE_IDLE = 0,             /* standing at its spot, idle animation */
    MOVEMENT_POSE_CATAPULT_READY = 1,   /* aiming at the catapult, ready to swing */
    MOVEMENT_POSE_CATAPULT_STRIKE = 2,  /* striking the catapult; the strike launches the frog */
    MOVEMENT_POSE_CATAPULT_WHIFF = 3,   /* falls over and bonks into the catapult: a whiff */
    MOVEMENT_POSE_RESTED = 4,           /* a second after coming to rest on a textured surface; idle animation */
    MOVEMENT_POSE_PATH_REPLAY = 5,      /* replays a recorded path node by node (script) */
    MOVEMENT_POSE_RESTING = 6,          /* has come to rest on the ground; what gadgets wait for before they take hold */
    MOVEMENT_POSE_GRABBED = 7,          /* has just been taken hold of (GrabFrog); the grab animation plays */
    MOVEMENT_POSE_CARRIED = 8,          /* held by a gadget: it does not move itself */
    MOVEMENT_POSE_LAUNCH_LOCKED = 9,    /* flies a simulated sweep (the locked variant, never entered) */
    MOVEMENT_POSE_LAUNCH = 10,          /* flies a simulated sweep after a launch or a hit */
    MOVEMENT_POSE_BOUNCE = 11,          /* bouncing along a lob sweep */
    MOVEMENT_POSE_FLY_RISING = 12,      /* flying along its track, still rising */
    MOVEMENT_POSE_FLY_FALLING = 13,     /* flying along its track, past the apex */
    MOVEMENT_POSE_LAND_PROBED = 14,     /* has landed where the probe found ground */
    MOVEMENT_POSE_LAND_PATH_END = 15,   /* has landed at the end of its track */
    MOVEMENT_POSE_DESCEND_PROBING = 16, /* walks its track down, probing the ground ahead */
    MOVEMENT_POSE_DESCEND_BLEND = 17,   /* touching down: blends its height onto the ground */
    MOVEMENT_POSE_DESCEND_WINDOW = 18,  /* touching down within a height window */
    MOVEMENT_POSE_SWING_ROTATE = 19,    /* rotates through its swing after a slide or a hit */
    MOVEMENT_POSE_SWING_HOP = 20,       /* hops along the ground with ground within reach */
    MOVEMENT_POSE_SWING_HOP_RISE = 21,  /* the rise of that hop */
    MOVEMENT_POSE_LANDING_SEARCH = 22,  /* walks its track looking for a surface to land on (script) */
    MOVEMENT_POSE_WALL_SPLAT = 23,       /* splats against a wall or steep face and drops; against the hole's own edge it counts as success (frog in) */
    MOVEMENT_POSE_CONVEYOR = 24,        /* carried along by a conveyor belt */
    MOVEMENT_POSE_SKID = 25,            /* skids to a stop after losing its ground contact */
    MOVEMENT_POSE_SLIDE_GROUND_300 = 26, /* slides on ground kind 0x300 */
    MOVEMENT_POSE_SLIDE_SLOPE = 27,     /* slides down a slope (ground kind 0x500) */
    MOVEMENT_POSE_SLIDE_GROUND_400 = 28, /* slides on ground kind 0x400 */
    MOVEMENT_POSE_SLIDE_GROUND_700 = 29, /* slides on ground kind 0x700 */
    MOVEMENT_POSE_TUBE = 30,            /* travelling through a tube */
    MOVEMENT_POSE_JUMP_TO_FLY = 31,     /* crouches, then jumps to the fly holding it */
    MOVEMENT_POSE_LAVA_SINK = 32,       /* sinking into lava after too many lava bounces */
    MOVEMENT_POSE_ACTION_ANIM = 33      /* plays a one-shot animation, then goes back to the previous pose (script) */
} MovementPose;

/* ModelExtraData.animIndex */
#define ANIM_INDEX_MASK 0x7FFF            /* the channel; the skeleton is chosen by the next bit */
#define ANIM_INDEX_SECOND_SKELETON 0x8000 /* A frog's kind, ModelExtraData.modelKind of the player's frog: its index in g_playerModelPresets, named for
 * its model file ("f_<code>.msf"); the characters are the ones whose code the roster gives. */
typedef enum FrogKind {
    FROG_KIND_PURI = 0,  /* Scooter */
    FROG_KIND_BASK = 1,  /* Picwick */
    FROG_KIND_REFE = 2,
    FROG_KIND_PAND = 3,  /* Pan-Pan */
    FROG_KIND_HIME = 4,  /* Princess Tippi */
    FROG_KIND_IWAO = 5,  /* Lunk */
    FROG_KIND_TANE = 6,  /* Pepe, Pappy and Papoo */
    FROG_KIND_PENR = 7,  /* Sir Waddlelot */
    FROG_KIND_POCH = 8,  /* Sparky and Whoosh */
    FROG_KIND_ADAM = 9,  /* Kosmo */
    FROG_KIND_BOSS = 10, /* Gumbah-Goo */
    FROG_KIND_SUPR = 11, /* keeps its strokeIndex as its energy (see FrogEnergy) */
    FROG_KIND_KUSA = 12, /* always normal energy */
    FROG_KIND_KING = 13, /* King Hippity-Hop */
    FROG_KIND_BOOC = 14  /* Captain Oinka */
} FrogKind;

/* picks link->skeletons[1] */

typedef struct ModelExtraData {
    u32 flags;       /* 0x00: RENDER_SLOT_* */
    struct Actor *supportNode; /* 0x04: the steppable collision node the actor stands on or faces (FindSteppableNodeAhead; the movement states) */
    struct Actor *contact; /* 0x08: the node the walker stands on or last hit, NULL for none */
    u8 pad0C[4];
    f32 poseParam;   /* 0x10: per pose: seconds in the pose (cleared entering poses 6 and 0x20; the
                      * fly-jump crouch, the textured-surface roll), or the ground reach fraction
                      * that scales the root motion's stride (the swing poses) */
    f32 crouchDuration; /* 0x14: seconds the crouch before a jump to a fly lasts (0.7) */
    f32 scale;       /* 0x18: default kModelDefaultScale, mirrored at 0xC4 */
    struct Actor *groundNode; /* 0x1C: the node the actor was last found standing on (a conveyor belt's, for the conveyor-belt movement state) */
    Vec replayEndPos; /* 0x20: movement state 5 puts the actor here once its replay reaches replayPathEnd */
    union {
        Vec moveVelocity; /* 0x2C: the walker's integrated velocity; copied to `velocity` after each step */
        u32 replayPathEnd; /* 0x2C: movement state 5 walks the sweep path up to this point index */
    };
    u8 pad38[0x44 - 0x38];
    union {
        u8 poseRepeats; /* 0x44: idle poses: loops left of the current idle animation, counted down */
        u8 bounceCount; /* 0x44: a shot: landing bounces so far, counted up to bounceLimit (TryLandingBounce) */
    };
    u8 bounceLimit;  /* 0x45: landing bounces the shot gets (the preset's bounces plus a random bit) */
    u8 swingStage;   /* 0x46: the swing poses' sub-stage, advanced at fixed animation times */
    u8 sparkFrames;  /* 0x47: frames left of sparks under the actor (SparkUnderShapeMidpoint) */
    u8 pad48[0x60 - 0x48];
    Vec wallNormal;  /* 0x60: the normal of the steep face that stopped the actor (pose 0x17) */
    union {
        Vec moveAccel;   /* 0x6C: a walker's: added into moveVelocity each step, then cleared */
        struct {
            u8 pad6C[0x74 - 0x6C];
            f32 walkRequest; /* 0x74: UpdateHubCharacterWalkPose's walker walks while this is nonzero; SetHubCharacterPose clears it */
        };
    };
    u16 modelKind;   /* 0x78: which g_courseSelectModels row a hub planet was spawned from; a character part's Character (SpawnCharacterActor), indexing g_frogKindSfxIds */
    u8 pose;         /* 0x7A: a frog's MovementPose (SetMovementPose); other model actors use it as their own pose */
    u8 prevPose;     /* 0x7B: the pose SetMovementPose replaced */
    u8 pad7C[0x7E - 0x7C];
    union {
        u8 markerTime;  /* 0x7E: the animation time at which a walker plays markerSfx (ActorWalker) */
        u8 lavaBounces; /* 0x7E: the frog's bounces on a liquid (0x1000) surface it cannot swim
                         * in; past 4 the shot is lost (LEVEL_FLAG_SHOT_LOST). Cleared at rest
                         * (pose 1) and when a spiderweb catches the frog. */
    };
    f32 modelScale;  /* 0x80: the spawning model table row's scale */
    f32 verticalOffset; /* 0x84: a scripted sway (UpdateAnimationNode kind 4) sets it */
    Vec prevRootPos; /* 0x88: rootPos when the animation last changed */
    Vec rootPos;     /* 0x94: the skeleton root's translation when last sampled */
    Vec rootDelta;   /* 0xA0: how far the root moved this frame (scaled by the node) */
    Vec velocity;    /* 0xAC: the walker's velocity (a rail ride writes it each step) */
    u32 animTime;    /* 0xB8 */
    s32 animIndex;   /* 0xBC: bit 0x8000 picks link->skeletons[1] */
    s32 pendingAnim; /* 0xC0: started when the current one ends; -1 for none */
    f32 animSpeed;   /* 0xC4: initialised to `scale` */
    s32 animDuration; /* 0xC8 */
    f32 rootZOffset;  /* 0xCC: subtracted from rootPos.z when anchoring the root */
    ParsedBlobHeader *link; /* 0xD0: the slot's model */
    AnimSkeleton *skeleton; /* 0xD4: &link->skeletons[animIndex >= 0x8000] */
    ShapeSkinVertex *vertexCursor; /* 0xD8: where SkinShapePrimitive writes the
                                    * next primitive's skinned vertices */
    void *vertexBuffer; /* 0xDC: AllocShapeVertexBuffer(link), only set when link != NULL */
    u16 firstTexIndex; /* 0xE0: copied from link->firstTexIndex */
    u16 firstTexBindingIndex; /* 0xE2: copied from link->firstTexBindingIndex */
    u16 padE4;
    s16 playerIndex; /* 0xE6: the player a spawned model belongs to (ChampionLevel) */
    f32 forceDepthSort; /* 0xE8: while positive, every primitive is drawn depth-sorted */
    Vec prevPos;     /* 0xEC: position at the start of this frame's movement step (DispatchActorMovementState) */
    Vec moveDir;     /* 0xF8: the direction the actor is moving; launches aim along it */
    Vec probeOffset; /* 0x104: world-space offset to the track node's box centre (EnsureProbeOffset) */
    struct MotionSweep *sweep; /* 0x110: the launch arc the actor follows (StartWalkerSweep, StartJumpToFly) */
    union {
        u16 markerSfx; /* 0x114: the sound played when the animation reaches markerTime, 0xFFFF once it has */
        u16 surface;   /* the ground state under the actor: SURFACE_* in the upper byte, a signed blend selector in the low byte */
    };
    struct PlayerKindPreset *preset; /* 0x118: the player's kind preset, set when its turn starts */
    f32 stateTime;   /* 0x11C: seconds in the current movement state (cleared on a rail grab) */
    struct Actor *sfxEmitter; /* 0x120: the looping sound a conveyor-belt ride plays, or NULL */
    u8 pad124[0x128 - 0x124];
    f32 height;      /* 0x128: the node's extentMax.y - extentMin.y (ResolveCircleOverlapXZ's vertical band) */
    u8 pad12C[0x180 - 0x12C];
} ModelExtraData;

/* ModelExtraData.flags */
#define MODEL_FALLING 0x00000001       /* airborne, coming down (past the top of the arc, or sinking) */
#define MODEL_LANDED 0x00000002        /* touched down on ground */
#define MODEL_RISING 0x00000004        /* airborne, still going up; turns into FALLING at the top */
#define MODEL_REWOUND 0x00000080       /* rewound to a snapshot (RewindActorSnapshot); held there while set */
#define MODEL_POSE_SET 0x00000800     /* set whenever the pose changes */
#define MODEL_MARKER1_DONE 0x00000010 /* the model animation passed its marker 1 (one-shot actions on a hub character) */
#define MODEL_MARKER4_DONE 0x00000020 /* ... and its marker 4 */
#define MODEL_STEP1_PLAYED 0x00001000 /* a hub character's first footstep sound has played this stride */
#define MODEL_STEP2_PLAYED 0x00002000 /* ... and the second (shares its bit with PROBE_OFFSET) */
#define MODEL_ABOVE_GROUND 0x00000008   /* a walker on a track has been above the ground height at its position */
#define MODEL_GROUND_DAMPED 0x00000100 /* the walker's moveVelocity is damped by g_groundMoveDamping */
#define MODEL_GROUND_TOUCHED 0x00000010 /* a walking frog's first ground touch sound has played (shares MARKER1_DONE's bit) */
#define MODEL_GROUND_AHEAD 0x00001000   /* FindGroundReachFraction or FindSteppableNodeAhead found ground within reach: the swing goes on into the trajectory pose (shares STEP1_PLAYED's bit) */
#define MODEL_PROBE_OFFSET 0x00002000 /* probeOffset is computed for this frame (EnsureProbeOffset) */
#define MODEL_UNUSED_200 0x00000200 /* never set; only cleared with the pose bits */
#define MODEL_CATAPULT_HIT 0x00004000 /* the frog struck (or whiffed on) the catapult; cleared when the pose changes, never read */
#define MODEL_ANIM_DONE 0x80000000 /* the animation reached its end */
#define MODEL_ANIM_HOLD 0x40000000 /* stop at the end instead of looping */
/* How PoseActorSkeleton keeps the animated root in place: */
#define MODEL_CANCEL_ROOT_POSE 0x08000000 /* undo the root bone's whole pose */
#define MODEL_PIN_ROOT 0x10000000         /* undo its position (with CANCEL_ROOT_POSE: keep its translation cancelled too) */
#define MODEL_PIN_ROOT_HEIGHT 0x20000000 /* hold its height at rootZOffset */
#define MODEL_MIRRORED 0x01000000   /* drawn with the node's first basis row negated */
#define MODEL_SKIP_CULL 0x04000000 /* drawn once without the view-cull test, then cleared */

#endif
