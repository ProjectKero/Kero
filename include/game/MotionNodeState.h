#ifndef GAME_MOTIONNODESTATE_H
#define GAME_MOTIONNODESTATE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/DrawItemListSetup.h"
#include "game/ShapeRecord.h"

/* MotionNodeState::target of a node that moves the scene's active camera
 * instead of a node. */
#define MOTION_TARGET_VIEW ((void *) -1)

/* MotionNodeState::flags */
/* Which of kind 1's motions run together. */
#define MOTION_FLAG_SLIDE 0x1
#define MOTION_FLAG_TURN 0x2
#define MOTION_FLAG_FOV 0x4

#define MOTION_FLAG_DONE 0x2000  /* the timer ran out (a looping motion never sets it) */
#define MOTION_FLAG_LOCAL 0x4000 /* target is a LocalMotionTarget, not a node */
#define MOTION_FLAG_LOOP 0x8000  /* the timer runs on and ping-pongs, up to twice the duration */

/* What a MOTION_FLAG_LOCAL motion drives, in place of a node. */
typedef struct LocalMotionTarget {
    s32 kind;        /* 0x00: 1 has a position, 3 a direction, 2 neither */
    u8 pad04[0xC];
    Vec position;    /* 0x10 */
    Vec direction;   /* 0x1C */
    f32 scalar;      /* 0x28: kind 1's field of view */
} LocalMotionTarget;

struct MotionCallback;

/* Called by a kind 26 motion each frame with the target's first word and the block. */
typedef void (*MotionCallbackFn)(void *arg, struct MotionCallback *block);

/* The block of a callback (kind 26) motion at MotionNodeState + 0x10. */
typedef struct MotionCallback {
    u8 pad00[0x24];
    MotionCallbackFn callback; /* 0x24: called with the target's first word and this block */
} MotionCallback;

/* The block of a fade (kind 27) motion at MotionNodeState + 0x10. */
struct MotionFade;

/* Called with the fade block when a fade finishes. */
typedef s32 (*FadeDoneFn)(struct MotionFade *fade);

typedef struct MotionFade {
    u8 pad10[2];
    u8 mode;         /* 0x12: 1 fades out, 2 fades in and shows its target on finishing */
    u8 pad13[1];
    ActorDrawHook prevDraw; /* 0x14: the target's own draw callback before the fade replaced it */
    f32 amount;      /* 0x18: the eased progress */
    f32 remaining;   /* 0x1C: amount, or 1 - amount for mode 2 */
    Actor *target; /* 0x20 */
    FadeDoneFn onDone; /* 0x24 */
} MotionFade;

/* The block of a frame sequence (kind 18) at MotionNodeState + 0x10: a
 * sequence of frames, each held for its own time. */
struct MotionFrames;

/* MotionFrames.onFrame: called with the block and its onFrameArg each time
 * an entry starts. */
typedef void (*MotionFrameFn)(struct MotionFrames *seq, void *arg);

typedef struct MotionFrames {
    u16 frame;       /* 0x00: the frame being shown */
    u16 nextFrame;   /* 0x02: the one after it */
    f32 blend;       /* 0x04: how far it is from frame to nextFrame */
    f32 hold;        /* 0x08: a fixed blend to show instead, or 0 to animate it */
    void *vertexBuffer; /* 0x0C: a shape child's skinned vertex buffer (AllocChildActorWithShapeRecordBuffer) */
    s32 vertexStride;   /* 0x10: its bytes per vertex, 0x14 or 0x18 */
    u8 index;        /* 0x14: the entry that plays next */
    u8 count;        /* 0x15: entries in the sequence, 0 for none */
    u8 armed;        /* 0x16: set when an entry starts, cleared once onFrame has been called */
    u8 pad17;
    s16 repeatsLeft; /* 0x18: runs of the sequence left after entry 0 comes round again */
    s8 modes[22];    /* 0x1A: each entry's mode, set by AppendMotionFrame (0 or 3) */
    u16 frames[22];  /* 0x30 */
    f32 durations[22]; /* 0x5C: seconds each entry is held */
    f32 pause;       /* 0xB4: seconds to wait before the next entry starts */
    MotionFrameFn onFrame; /* 0xB8 */
    void *onFrameArg; /* 0xBC */
} MotionFrames;

/* The block of the texture keyframes (kind 17) at MotionNodeState + 0x10: the
 * timer walks through the keys, each held until its threshold. */
typedef struct MotionKeyframes {
    f32 timer;           /* 0x00 */
    f32 thresholds[6];   /* 0x04: when each key ends, seconds */
    u8 keyCount;         /* 0x1C */
    u8 pad1D;
    u16 flags;           /* 0x1E: bit 0 pauses, bit 1 loops */
    u8 pad20[2];
    s16 out0;            /* 0x22: the current key's item texture */
    s16 out1;            /* 0x24: the current key's texture id */
    s16 index;           /* 0x26 */
    u16 changed;         /* 0x28 */
    s16 table0[6];       /* 0x2A: the keys' item textures */
    s16 table1[6];       /* 0x36: the keys' texture ids */
} MotionKeyframes;

/* The block of a follow motion (kind 29) at MotionNodeState + 0x10: places
 * the node at its parent plus an offset, and ends it by callback or timer. */
typedef struct MotionFollow {
    u8 status;       /* 0x00: 0 idle, 1 waits for canFinish, 2 and 3 count up to limit */
    u8 pad01[3];
    f32 elapsed;     /* 0x04 */
    f32 limit;       /* 0x08 */
    void (*onLimit)(Actor *, void *); /* 0x0C: called when the limit is reached */
    s32 (*canFinish)(Actor *, void *); /* 0x10: status 1 releases the node when this returns nonzero */
    u8 pad14[4];
    Vec offset;      /* 0x18: from the parent's position */
} MotionFollow;

/* A node's extraData when its treeState is 8 (a scripted motion): what the
 * motion drives, which kind of motion it is, and that kind's own data.
 * Every kind but the first few runs on the shared timer (time/duration). */
typedef struct MotionNodeState {
    void *target;    /* 0x00: the Actor it moves, MOTION_TARGET_VIEW, or a LocalMotionTarget */
    u8 kind;         /* 0x04: 0 tracks, 3 field of view, 4 sway, 5 slide, 6 turn, 8 snap to a
                      * triangle, 9/11 place from the parent, 14 curve, 19 next entry, 22 spin,
                      * 27 fade, 30 texture rotation; the rest go to their own updaters */
    u8 easing;       /* 0x05: 0 linear, 1 smoothstep, 2 ease out, 3 ease in (ping-pongs at 0 and 1) */
    u16 flags;       /* 0x06: MOTION_FLAG_* */
    f32 time;        /* 0x08: seconds */
    f32 duration;    /* 0x0C: seconds */
    union MotionNodeData {
        MotionTracks tracks; /* 0x10: kind 0 */
        struct {             /* kind 3 */
            u32 startTick;   /* 0x10: 4800 ticks a second */
            f32 from;        /* 0x14 */
            u32 endTick;     /* 0x18 */
            f32 to;          /* 0x1C */
        } fov;
        struct {             /* kind 4 */
            f32 base;        /* 0x10 */
            f32 phase;       /* 0x14 */
            f32 rate;        /* 0x18 */
            f32 amplitude;   /* 0x1C */
            f32 offset;      /* 0x20 */
        } sway;
        struct {             /* kind 5, and the slide of kind 1 */
            Vec from;        /* 0x10 */
            f32 fovFrom;     /* 0x1C: kind 1's field of view at the start */
            Vec to;          /* 0x20 */
            f32 fovTo;       /* 0x2C: kind 1's field of view at the end */
            u8 pad30[0x20];
            Vec current;     /* 0x50: where the last step left it */
        } slide;
        struct {             /* kind 6 */
            u8 pad10[0x20];
            Quaternion from; /* 0x30 */
            Quaternion to;   /* 0x40 */
            u8 pad50[0x10];
            Quaternion last; /* 0x60: where the last step left it */
        } turn;
        struct {             /* kind 20 */
            u16 unk10;       /* 0x10: cleared by SetYawSpinRate */
            u8 unk12;        /* 0x12: likewise */
            u8 pad13;
            f32 rate;        /* 0x14: radians per second about Y */
        } yawSpin;
        struct {             /* kind 22 */
            Vec axis;        /* 0x10 */
            f32 angle;       /* 0x1C: the full turn, radians */
        } spin;
        struct {             /* kind 8 */
            u16 vertices[3]; /* 0x10: the parent's attach points the node sits between */
        } snap;
        struct {             /* kinds 9 and 11 */
            u8 pad10[8];
            Vec point;       /* 0x18 */
            union {
                struct {
                    Vec direction;   /* 0x24 */
                    u8 pad30[0xC];
                    Vec localDirection; /* 0x3C */
                };
                Vec basis[3];        /* 0x24: kind 11 rotates the target's basis rows from these three
                                      * (OpSetMotionPlaceRotation fills them) */
            };
        } place;
        CurveChannel curve;  /* 0x10: kind 14 */
        struct {             /* kind 19 */
            u8 pad10[0x18];
            u8 index;        /* 0x28: the entry that runs next */
            u8 count;        /* 0x29 */
            s16 repeatsLeft; /* 0x2A */
            u8 pad2C[0x44];
            f32 durations[1]; /* 0x70, indexed */
        } sequence;
        MotionCallback call; /* kind 26 */
        MotionFade fade;     /* kind 27 */
        MotionFrames frames; /* kind 18 */
        MotionKeyframes keys; /* kind 17 */
        MotionFollow follow;  /* kind 29 */
        struct {             /* kind 21 */
            s16 *frames;     /* 0x10: four frame numbers, or NULL */
            u8 running;      /* 0x14: 1 while the matrices are updated */
            s8 index;        /* 0x15: 0 to 3 */
            u8 pad16[2];
            s16 frame;       /* 0x18 */
            u8 pad1A[2];
            f32 timer;       /* 0x1C: seconds since the last frame change */
            Mtx44 unk20;     /* 0x20: AttachType8ControllerActor fills it with a mapping that
                              * halves x and y (y flipped) and moves them by 0.5 */
            Mtx44 shown;     /* 0x60: the spin re-centered, for drawing */
            Mtx44 spin;      /* 0xA0: the spin so far */
        } spinner;
        struct {             /* kinds 15 and 23 */
            f32 speedU;      /* 0x10: texture units per second, times 1024 */
            f32 speedV;      /* 0x14 */
            s16 unk18;       /* 0x18: cleared by InitScrollMotion */
            s16 minU;        /* 0x1A: the smallest u after the last step */
            s16 unk1C;       /* 0x1C: cleared by InitScrollMotion */
            s16 minV;        /* 0x1E */
            ShapeRecord *target; /* 0x20 */
        } scroll;
        struct {             /* the two RGBA colors OpConvertActorColorPairToHsv converts in place */
            f32 first[4];    /* 0x10 */
            f32 second[4];   /* 0x20 */
        } colors;
        struct {             /* set by OpCopySceneLookupFieldsToExtraData from two nodes' shapes */
            ShapeRecord *first;  /* 0x10 */
            ShapeRecord *second; /* 0x14 */
        } shapes;
        struct {             /* kind 24, a scrolling surface (OpInitScrollSurfaceMotion) */
            f32 scrollU;     /* 0x10: how fast its texture coordinate u runs, per second */
            f32 scrollV;     /* 0x14: and v */
            s32 slotOffset;  /* 0x18: the render slot of the surface's model relative to the node's own */
        } scrollSurface;
        struct {             /* kind 30 */
            DrawItemList *texture; /* 0x10: whose item `entry` has its texture matrix turned */
            s32 entry;       /* 0x14 */
            f32 m[4];        /* 0x18: the rotation to start from */
            f32 angle;       /* 0x28 */
            f32 rate;        /* 0x2C */
        } uv;
    } u;
} MotionNodeState;

/* Sets up a texture-matrix rotation (kind 30) on `state`: the texture `node`'s shape
 * uses, its item `entry`, turning at `degreesPerSecond`. */
void InitUvRotateMotion(MotionNodeState *state, Actor *node, s32 entry, f32 degreesPerSecond);

/* The out-of-line copy of the timed motions' shared timer step; see MotionProgress.h. */
f32 AdvanceMotionProgress(MotionNodeState *state, f32 dt);

/* The updaters of the kinds UpdateMotionNode forwards. */
void UpdateTransitionMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateScrollMotion(Actor *node, MotionNodeState *state, f32 dt);
void InitScrollMotion(Actor *node, f32 speedU, f32 speedV);
void UpdateFrameSequenceMotion(Actor *node, MotionNodeState *state, f32 dt);
void StepKeyframeTimerMotion(Actor *node, MotionNodeState *state, f32 dt);
void StepTextureKeyframeMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateYawSpinMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateMatrixSpinMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateTreeScrollMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateFadeMotion(Actor *node, MotionNodeState *state, f32 dt);
void UpdateFollowMotion(Actor *node, MotionNodeState *state, f32 dt);
void InvokeOptionalFieldCallback(Actor *node, MotionNodeState *state);

#endif
