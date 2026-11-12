#ifndef GAME_ANIMATIONNODESTATE_H
#define GAME_ANIMATIONNODESTATE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/DrawItemList.h"
#include "game/ShapeRecord.h"

/* AnimationNodeState::kind: what an animation node does each frame (UpdateAnimationNode switches on it).
 * Kinds 2, 7, 10, 12, 13, 25 and 28 are not used by any script or allocator found so far. */
enum AnimationKind {
    ANIMATION_KIND_TRACKS = 0,            /* position and rotation keyframe tracks of a target */
    ANIMATION_KIND_TRANSITION = 1,        /* the camera transition: slide, turn and field of view together */
    ANIMATION_KIND_FOV = 3,               /* field of view */
    ANIMATION_KIND_SWAY = 4,
    ANIMATION_KIND_SLIDE = 5,
    ANIMATION_KIND_TURN = 6,
    ANIMATION_KIND_SNAP_TO_TRIANGLE = 8,  /* the parent's basis onto a triangle of its own vertices */
    ANIMATION_KIND_PLACE = 9,             /* a point in the parent's frame */
    ANIMATION_KIND_PLACE_ROTATED = 11,    /* the same, and the target's basis rotated from three rows */
    ANIMATION_KIND_CURVE = 14,            /* a curve of position and angles */
    ANIMATION_KIND_SCROLL = 15,           /* a shape's texture coordinates scroll */
    ANIMATION_KIND_KEYFRAME_TIMER = 16,
    ANIMATION_KIND_TEXTURE_KEYFRAMES = 17,
    ANIMATION_KIND_FRAMES = 18,           /* a frame sequence (AnimationFrames) */
    ANIMATION_KIND_SEQUENCE = 19,         /* the next entry of a sequence of timer runs */
    ANIMATION_KIND_YAW_SPIN = 20,
    ANIMATION_KIND_MATRIX_SPIN = 21,      /* a texture-matrix spinner */
    ANIMATION_KIND_SPIN = 22,             /* a spin about an axis */
    ANIMATION_KIND_GROUP_SCROLL = 23,     /* scrolls the texture coordinates of every shape under its target (SCROLL does one shape) */
    ANIMATION_KIND_CONVEYOR_BELT = 24,   /* a conveyor belt (OpInitConveyorBeltAnimation) */
    ANIMATION_KIND_CALLBACK = 26,         /* calls a function each frame */
    ANIMATION_KIND_FADE = 27,
    ANIMATION_KIND_FOLLOW = 29,           /* the parent's position plus an offset */
    ANIMATION_KIND_UV_ROTATE = 30         /* turns a texture matrix */
};

/* AnimationNodeState::easing: the curve that turns timer progress into eased progress
 * (StepAnimationProgress in Animation.c). Linear and smoothstep ping-pong past 1. */
enum AnimationEasing {
    ANIMATION_EASING_LINEAR = 0,
    ANIMATION_EASING_SMOOTHSTEP = 1,
    ANIMATION_EASING_EASE_OUT = 2,
    ANIMATION_EASING_EASE_IN = 3
};

/* AnimationNodeState::target of a node that moves the scene's active camera
 * instead of a node. */
#define ANIMATION_TARGET_VIEW ((void *) -1)

/* AnimationNodeState::flags */
/* Which of ANIMATION_KIND_TRANSITION's motions run together. */
#define ANIMATION_FLAG_SLIDE 0x1

#define ANIMATION_FLAG_TURN 0x2

#define ANIMATION_FLAG_FOV 0x4

#define ANIMATION_FLAG_DONE 0x2000 /* the timer ran out (a looping motion never sets it) */

#define ANIMATION_FLAG_LOCAL 0x4000 /* target is a LocalAnimationTarget, not a node */

#define ANIMATION_FLAG_LOOP 0x8000 /* the timer runs on and ping-pongs, up to twice the duration */

/* What a ANIMATION_FLAG_LOCAL motion drives, in place of a node. */
typedef struct LocalAnimationTarget {
    s32 kind;        /* 0x00: 1 has a position, 3 a direction, 2 neither */
    u8 pad04[0xC];
    Vec position;    /* 0x10 */
    Vec direction;   /* 0x1C */
    f32 scalar;      /* 0x28: ANIMATION_KIND_TRANSITION's field of view */
} LocalAnimationTarget;

struct AnimationCallback;

/* Called by an ANIMATION_KIND_CALLBACK motion each frame with the target's
 * first word, the block and the frame time. */
typedef void (*AnimationCallbackFn)(void *arg, struct AnimationCallback *block, f32 dt);

/* The flicker state of an AnimationCallback (StepCloudElectricity). */
typedef struct FlickerAnim {
    u16 textureIds[8];     /* 0x00 */
    u8 cursor;             /* 0x10: the next of textureIds */
    f32 countdown;         /* 0x14: seconds to the next texture */
    f32 brightness;        /* 0x18: 0-1, drains and restarts at random */
} FlickerAnim;

/* The block of a callback (ANIMATION_KIND_CALLBACK) motion at
 * AnimationNodeState + 0x10 (0x48 bytes). AttachCallbackAnimation also makes
 * it the target's extra data, drawn by DrawShapePrimitiveListed. Its one
 * user is the thundercloud electricity SpawnCloudElectricity makes: StepCloudElectricity
 * cycles `texture` through eight texture bindings while its alpha flickers. */
typedef struct AnimationCallback {
    DrawItemList texture;          /* 0x00: CopyTexBindingCacheEntry fills it; tevColor0 takes the alpha */
    AnimationCallbackFn callback;  /* 0x24: called with the target's parent and this block */
    u8 textureReady;               /* 0x28: set once `texture` holds a texture; until then the shape's own is drawn */
    FlickerAnim flicker;           /* 0x2C */
} AnimationCallback;

/* The block of a fade (ANIMATION_KIND_FADE) motion at
 * AnimationNodeState + 0x10. */
struct AnimationFade;

/* Called with the fade block when a fade finishes. */
typedef s32 (*FadeDoneFn)(struct AnimationFade *fade);

typedef struct AnimationFade {
    u8 pad10[2];
    u8 mode;         /* 0x12: 1 fades out, 2 fades in and shows its target on finishing */
    ActorDrawHook prevDraw; /* 0x14: the target's own draw callback before the fade replaced it */
    f32 amount;      /* 0x18: the eased progress */
    f32 remaining;   /* 0x1C: amount, or 1 - amount for mode 2 */
    Actor *target; /* 0x20 */
    FadeDoneFn onDone; /* 0x24 */
} AnimationFade;

/* The block of a frame sequence (ANIMATION_KIND_FRAMES) at
 * AnimationNodeState + 0x10: a sequence of frames, each held for its own time. */
struct AnimationFrames;

/* AnimationFrames.onFrame: called with the block and its onFrameArg each time
 * an entry starts. */
typedef void (*AnimationFrameFn)(struct AnimationFrames *seq, void *arg);

typedef struct AnimationFrames {
    u16 frame;       /* 0x00: the frame being shown */
    u16 nextFrame;   /* 0x02: the one after it */
    f32 blend;       /* 0x04: how far it is from frame to nextFrame */
    f32 hold;        /* 0x08: a fixed blend to show instead, or 0 to animate it */
    void *vertexBuffer; /* 0x0C: a shape child's skinned vertex buffer (AllocShapeFramesAnimation) */
    s32 vertexStride;   /* 0x10: its bytes per vertex, 0x14 or 0x18 */
    u8 index;        /* 0x14: the entry that plays next */
    u8 count;        /* 0x15: entries in the sequence, 0 for none */
    u8 armed;        /* 0x16: set when an entry starts, cleared once onFrame has been called */
    s16 repeatsLeft; /* 0x18: runs of the sequence left after entry 0 comes round again */
    s8 modes[22];    /* 0x1A: each entry's mode, set by AppendAnimationFrame (0 or 3) */
    u16 frames[22];  /* 0x30 */
    f32 durations[22]; /* 0x5C: seconds each entry is held */
    f32 pause;       /* 0xB4: seconds to wait before the next entry starts */
    AnimationFrameFn onFrame; /* 0xB8 */
    void *onFrameArg; /* 0xBC */
    union {
        Actor *decal;    /* 0xC0: the decal actor InitFrogLauncher hangs on the marker's carrier */
        void *backLink;  /* 0xC0: InitBlackHolePair and InitBubbleGhost point their shape child
                          * back at themselves here (the actor, the extra data) */
    };
} AnimationFrames;

/* AnimationNodeState keys.flags */
#define ANIM_KEYS_FLAG_PAUSED 1 /* the keyframes are paused */

/* The block of the texture keyframes (ANIMATION_KIND_TEXTURE_KEYFRAMES) at
 * AnimationNodeState + 0x10: the timer walks through the keys, each held until
 * its threshold. */
typedef struct AnimationKeyframes {
    f32 timer;           /* 0x00 */
    f32 thresholds[6];   /* 0x04: when each key ends, seconds */
    u8 keyCount;         /* 0x1C */
    u16 flags;           /* 0x1E: bit 0 pauses, bit 1 loops */
    u8 pad20[2];
    s16 out0;            /* 0x22: the current key's item texture */
    s16 out1;            /* 0x24: the current key's texture id */
    s16 index;           /* 0x26 */
    u16 changed;         /* 0x28 */
    s16 table0[6];       /* 0x2A: the keys' item textures */
    s16 table1[6];       /* 0x36: the keys' texture ids */
} AnimationKeyframes;

/* The block of a follow motion (ANIMATION_KIND_FOLLOW) at
 * AnimationNodeState + 0x10: places the node at its parent plus an offset, and
 * ends it by callback or timer. */
struct AnimationFollow;

/* A follow motion's hook, given the node and its follow block. */
typedef s32 (*FollowHook)(Actor *node, struct AnimationFollow *follow);

/* AnimationFollow.status */
typedef enum FollowStatus {
    FOLLOW_STATUS_IDLE = 0,           /* only follows the parent */
    FOLLOW_STATUS_WAIT_FINISH = 1,    /* releases the node once `canFinish` agrees (at once with none) */
    FOLLOW_STATUS_TIMER = 2,          /* counts up to `limit`, calls `onLimit`, then goes IDLE */
    FOLLOW_STATUS_TIMER_THEN_WAIT = 3 /* counts up to `limit`, calls `onLimit`, then goes to WAIT_FINISH */
} FollowStatus;

typedef struct AnimationFollow {
    u8 status;       /* 0x00: a FollowStatus */
    f32 elapsed;     /* 0x04 */
    f32 limit;       /* 0x08 */
    FollowHook onLimit;   /* 0x0C: called when the limit is reached; its result is unused */
    FollowHook canFinish; /* 0x10: FOLLOW_STATUS_WAIT_FINISH releases the node when this returns nonzero */
    u8 pad14[4];
    Vec offset;      /* 0x18: from the parent's position */
} AnimationFollow;

/* The block of a sequence of timer runs (ANIMATION_KIND_SEQUENCE) at
 * AnimationNodeState + 0x10: each time the timer finishes, the next entry's
 * duration starts it again. */
typedef struct AnimationSequence {
    u8 pad00[0x18];
    u8 index;        /* 0x18: the entry that runs next */
    u8 count;        /* 0x19 */
    s16 repeatsLeft; /* 0x1A */
    u8 pad1C[0x44];
    f32 durations[1]; /* 0x60, indexed */
} AnimationSequence;

/* The block of the color keyframes (ANIMATION_KIND_KEYFRAME_TIMER) at
 * AnimationNodeState + 0x10: the timer walks through up to 7 colors, each held
 * for its own time (AppendColorKeyframe). The Frog Launcher's rainbow is one:
 * its curve's draw hook (TrailDecalPrimitiveHook) colors the primitive with
 * `textureId` by the blend of the current color and the next. */
typedef struct AnimationColorKeys {
    f32 timer;           /* 0x00: seconds */
    union {
        struct {
            f32 blend;     /* 0x04: how far the timer is through the current color, 0 to 1 */
            f32 keyEnd[7]; /* 0x08: when each color ends, seconds */
        };
        f32 keyStart[8];   /* 0x04: the same table as when each color starts; color 0 starts
                            * at 0, so its slot holds `blend` */
    };
    PackedColor colors[7]; /* 0x24 */
    u8 index;            /* 0x40: the current color */
    u8 count;            /* 0x41 */
    u16 textureId;       /* 0x42: the primitive the hook colors */
    u16 drawCount;       /* 0x44: draws by the hook since the last step */
    u16 flags;           /* 0x46: bit 0 pauses, bit 1 loops */
    Actor *target;       /* 0x48: the texture keyframes (ANIMATION_KIND_TEXTURE_KEYFRAMES) whose texture the hook binds */
} AnimationColorKeys;

/* An animation node: the extraData of an ACTOR_TYPE_ANIMATION actor, an invisible helper that
 * moves or animates something else over time. Scripts create one with an allocator op and
 * fill in its target, kind (enum AnimationKind), easing and timing; UpdateAnimationNode (Animation.c)
 * then steps it every frame by its kind and the node ends itself (ANIMATION_FLAG_DONE) or loops.
 * `u` holds the kind's own data, overlaid on the same bytes for every kind. Every kind but
 * the first few runs on the shared timer (time/duration). */
typedef struct AnimationNodeState {
    void *target;    /* 0x00: the Actor it moves, ANIMATION_TARGET_VIEW, or a LocalAnimationTarget */
    u8 kind;         /* 0x04: enum AnimationKind */
    u8 easing;       /* 0x05: enum AnimationEasing */
    u16 flags;       /* 0x06: ANIMATION_FLAG_* */
    f32 time;        /* 0x08: seconds */
    f32 duration;    /* 0x0C: seconds */
    union AnimationNodeData {
        AnimationTracks tracks; /* 0x10: ANIMATION_KIND_TRACKS */
        struct {             /* ANIMATION_KIND_FOV */
            u32 startTick;   /* 0x10: 4800 ticks a second */
            f32 from;        /* 0x14 */
            u32 endTick;     /* 0x18 */
            f32 to;          /* 0x1C */
        } fov;
        struct {             /* ANIMATION_KIND_SWAY */
            f32 base;        /* 0x10 */
            f32 phase;       /* 0x14 */
            f32 rate;        /* 0x18 */
            f32 amplitude;   /* 0x1C */
            f32 offset;      /* 0x20 */
        } sway;
        struct {             /* ANIMATION_KIND_SLIDE, and the slide of ANIMATION_KIND_TRANSITION */
            Vec from;        /* 0x10 */
            f32 fovFrom;     /* 0x1C: ANIMATION_KIND_TRANSITION's field of view at the start */
            Vec to;          /* 0x20 */
            f32 fovTo;       /* 0x2C: ANIMATION_KIND_TRANSITION's field of view at the end */
            u8 pad30[0x20];
            Vec current;     /* 0x50: where the last step left it */
        } slide;
        struct {             /* ANIMATION_KIND_TURN */
            u8 pad10[0x20];
            Quaternion from; /* 0x30 */
            Quaternion to;   /* 0x40 */
            u8 pad50[0x10];
            Quaternion last; /* 0x60: where the last step left it */
        } turn;
        struct {             /* ANIMATION_KIND_YAW_SPIN */
            u16 unused10;    /* 0x10: cleared by SetYawSpinRate, never read */
            u8 unused12;     /* 0x12: likewise */
            u8 pad13;
            f32 rate;        /* 0x14: radians per second about Y */
        } yawSpin;
        struct {             /* ANIMATION_KIND_SPIN */
            Vec axis;        /* 0x10 */
            f32 angle;       /* 0x1C: the full turn, radians */
        } spin;
        struct {             /* ANIMATION_KIND_SNAP_TO_TRIANGLE */
            u16 vertices[3]; /* 0x10: the parent's attach points the node sits between */
        } snap;
        struct {             /* ANIMATION_KIND_PLACE and ANIMATION_KIND_PLACE_ROTATED */
            u8 pad10[8];
            Vec point;       /* 0x18 */
            union {
                struct {
                    Vec direction;   /* 0x24 */
                    u8 pad30[0xC];
                    Vec localDirection; /* 0x3C */
                };
                Vec basis[3];        /* 0x24: ANIMATION_KIND_PLACE_ROTATED rotates the target's basis rows from these three
                                      * (OpSetAnimationPlaceRotation fills them) */
            };
        } place;
        CurveChannel curve;  /* 0x10: ANIMATION_KIND_CURVE */
        AnimationSequence sequence; /* ANIMATION_KIND_SEQUENCE */
        AnimationCallback call; /* ANIMATION_KIND_CALLBACK */
        AnimationFade fade;     /* ANIMATION_KIND_FADE */
        AnimationFrames frames; /* ANIMATION_KIND_FRAMES */
        AnimationColorKeys colorKeys; /* ANIMATION_KIND_KEYFRAME_TIMER */
        AnimationKeyframes keys; /* ANIMATION_KIND_TEXTURE_KEYFRAMES */
        AnimationFollow follow;  /* ANIMATION_KIND_FOLLOW */
        struct {             /* ANIMATION_KIND_MATRIX_SPIN */
            s16 *frames;     /* 0x10: four frame numbers, or NULL */
            u8 running;      /* 0x14: 1 while the matrices are updated */
            s8 index;        /* 0x15: 0 to 3 */
            u8 pad16[2];
            s16 frame;       /* 0x18: the texture the owner's DrawWeightBlendedActor binds while running, -1 for the item's own */
            u8 pad1A[2];
            f32 timer;       /* 0x1C: seconds since the last frame change */
            Mtx44 clipToTexture; /* 0x20: AttachMatrixSpinAnimation fills it with a mapping that
                              * halves x and y (y flipped) and moves them by 0.5 */
            Mtx44 shown;     /* 0x60: the spin re-centered, for drawing (channel 6's texture matrix) */
            Mtx44 spin;      /* 0xA0: the spin so far */
        } spinner;
        struct {             /* ANIMATION_KIND_SCROLL and ANIMATION_KIND_GROUP_SCROLL */
            f32 speedU;      /* 0x10: texture units per second, times 1024 */
            f32 speedV;      /* 0x14 */
            s16 unused18;    /* 0x18: cleared with minU by InitScrollAnimation, never read */
            s16 minU;        /* 0x1A: the smallest u after the last step */
            s16 unused1C;    /* 0x1C: cleared with minV, never read */
            s16 minV;        /* 0x1E */
            ShapeRecord *target; /* 0x20 */
        } scroll;
        struct {             /* the two RGBA colors OpConvertActorColorPairToHsv converts in place */
            f32 first[4];    /* 0x10 */
            f32 second[4];   /* 0x20 */
        } colors;
        struct {             /* set by OpSetAnimationShapes from two nodes' shapes */
            ShapeRecord *first;  /* 0x10 */
            ShapeRecord *second; /* 0x14 */
        } shapes;
        struct {             /* ANIMATION_KIND_CONVEYOR_BELT (OpInitConveyorBeltAnimation) */
            f32 scrollU;     /* 0x10: how fast its texture coordinate u runs, per second */
            f32 scrollV;     /* 0x14: and v */
            s32 slotOffset;  /* 0x18: the render slot of the surface's model relative to the node's own */
        } conveyorBelt;
        struct {             /* ANIMATION_KIND_UV_ROTATE */
            DrawItemList *texture; /* 0x10: whose item `entry` has its texture matrix turned */
            s32 entry;       /* 0x14 */
            f32 m[4];        /* 0x18: the rotation to start from */
            f32 angle;       /* 0x28 */
            f32 rate;        /* 0x2C */
        } uv;
    } u;
} AnimationNodeState;

#endif
