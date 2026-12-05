/* The calls and macros the game makes into the desktop port. The game's
 * headers (game/PortHooks.h, game/ByteSwap.h) give each one its GameCube
 * meaning, which is nothing at all or the plain value; this header, force
 * included through kero_port.h, gives the port's. */
#ifndef KERO_PORT_HOOKS_H
#define KERO_PORT_HOOKS_H

#include <dolphin/types.h>

struct SceneView;
struct CourseMeshDecal;
struct Actor;
struct Vec;
struct AnimBone;
struct ShapeRecord;
struct PadSlot;

#include <math.h>

/* The play field's width for culling, as an aspect ratio: wider than the
 * screen's on the port, where the 3D scene extends past 4:3. */
f32 PortCullWidth(void);
#define KERO_CULL_ASPECT(aspect) ((aspect) / PortCullWidth())

/* While TRUE, 2D drawing spans the whole widescreen frame instead of its 4:3
 * middle: for full-screen fades, which must cover the widened play field. */
void PortDrawFullWidth(BOOL full);

/* A horizontal distance from the middle of the screen, widened to match:
 * while PortDrawFullWidth is on, the screen's width covers the whole frame,
 * so a texture laid across it is spread over the wider frame by this much to
 * keep its shape (the screen wipe). */
f32 PortFullWidthScale(void);
#define KERO_FULL_WIDTH_SPAN(x) ((x) * PortFullWidthScale())

/* While TRUE, draws are pulled slightly towards the camera. Decals are
 * course triangles drawn again over themselves with a LEQUAL depth test,
 * which needs both draws to compute bit-identical depths, and not every GPU
 * shader compiler keeps them identical. */
void PortSetDecalDepthOffset(BOOL on);

/* Whether any of a decal's square is in view. The game tests only the box of
 * the actor the decal stands for, which can be much smaller than the decal,
 * so on a wide screen a big decal vanishes while most of it is still in
 * view. */
BOOL PortDecalInView(struct SceneView *view, struct CourseMeshDecal *decal);

/* The box a particle node's task is depth-sorted by when it is drawn at the
 * near and far sides of its node: the two walls of a light beam (a Mystery
 * Space's, a frog-in's). The port gives it in view space, like every other
 * depth-sorted draw. The game uses ResolveNodeAabb, a world-space box, which
 * also moves a particle node's extents by its position though they are in
 * world space already; the walls then sort by a world coordinate against
 * everything else's distance from the camera, and whatever stands inside the
 * beam can draw over its front wall. */
void PortParticleSortBounds(struct SceneView *view, struct Actor *node, struct Vec *min, struct Vec *max);

/* Where a callback-drawn node (a number popup) is depth-sorted, in view
 * space. Its position is relative to its parent, which the game adds when
 * culling and drawing it but not when sorting it: the game sorts it by the
 * offset alone, as if it stood near the world's origin, so whatever it
 * floats in front of (the frog tube around the frog) can draw over it. */
void PortCallbackNodeViewPos(struct SceneView *view, struct Actor *node, struct Vec *out);

/* The game's frame loop starts. The port draws game states between ticks
 * only from then on. */
void PortStartFrameLoop(void);

/* A game state starts drawing its frame. When the port shows more frames
 * than the game's 30 ticks a second, it moves the cameras, actors and
 * animations part of the way from the last tick to this one first. */
void PortBeginFrameDraw(void);

/* A step that drawing code takes each time it draws, such as a fade or a
 * spin. KERO_FRAME_STEP splits a tick's worth of it between the frames
 * drawn for the tick, so it moves as fast as it does at 30 frames a second;
 * KERO_TICK_COUNT, for a whole count, takes it only in a tick's own frame.
 * KERO_FRAME_TICKS(ticks) is the ticks a frame covers, for a step the game
 * scales by the ticks it ran: on the port, the part of a tick the frame covers. */
#define KERO_FRAME_STEP(step) ((step) * PortFrameTicks())
#define KERO_FRAME_TICKS(ticks) PortFrameTicks()
#define KERO_TICK_COUNT(count) (PortTickFrame() ? (count) : 0)
f32 PortFrameTicks(void);
BOOL PortTickFrame(void);

/* A value the game is about to step for this tick, such as a menu tween or
 * a fade's clock: the frames before the next tick blend it from where it
 * is now to where the tick leaves it. */
#define KERO_TWEEN(value) PortInterpTween(value)
void PortInterpTween(f32 *value);
/* A tweened value that jumped this tick (a move finished and reset it):
 * the frames before the next tick show where it is now. */
#define KERO_TWEEN_DROP(value) PortInterpTweenDrop(value)
void PortInterpTweenDrop(f32 *value);
/* The same for an OverlayFade, whose alpha follows its level. */
#define KERO_TWEEN_FADE(fade) PortInterpTweenFade(&(fade)->level, &(fade)->alpha)
void PortInterpTweenFade(f32 *level, u8 *alpha);
/* The same for a sweep about to trace its path again (the aim arc): each
 * point and the landing blend from the last trace to the new one. */
#define KERO_TWEEN_PATH(sweep) PortInterpTweenPath(sweep)
struct MotionSweep;
void PortInterpTweenPath(struct MotionSweep *sweep);
/* The same for a spiderweb about to press its spoke to `depth`: the web's
 * points blend from the depth they show now. */
#define KERO_TWEEN_WEB(web, shape, depth) PortInterpTweenWeb(web, shape, depth)
struct TrampolineExtraData;
struct ShapeRecord;
void PortInterpTweenWeb(struct TrampolineExtraData *web, struct ShapeRecord *shape, f32 depth);
/* The same for an animation node about to turn a texture (a matrix spinner
 * or a UV rotation, such as a spinning glow): the turn blends between ticks. */
#define KERO_TWEEN_TEXTURE_SPIN(node, state) PortInterpTweenTextureSpin(node, state)
struct Actor;
struct AnimationNodeState;
void PortInterpTweenTextureSpin(struct Actor *node, struct AnimationNodeState *state);
/* A zone block is about to be freed: values marked for blending that point
 * into it are put back while it is still there, then dropped (see the tick
 * marks in port_interp.c). */
#define KERO_ZONE_FREE(ptr, size) PortInterpZoneFree(ptr, size)
void PortInterpZoneFree(void *ptr, u32 size);
/* An animation node about to scroll a texture (ANIMATION_KIND_SCROLL or
 * GROUP_SCROLL) by its speed over `dt`. */
#define KERO_TWEEN_UV_SCROLL(node, state, dt) PortInterpTweenUvScroll(node, state, dt)
void PortInterpTweenUvScroll(struct Actor *node, struct AnimationNodeState *state, f32 dt);
/* A vertex-animated actor's keyframe pair and weight, about to be stepped. */
#define KERO_TWEEN_SHAPE_BLEND(shown) PortInterpTweenShapeBlend(shown)
struct AnimBlendState;
void PortInterpTweenShapeBlend(struct AnimBlendState *shown);
/* A Snake grass burst about to move its blades. */
#define KERO_TWEEN_GRASS(actor, burst) PortInterpTweenGrass(actor, burst)
struct GrassBurst;
void PortInterpTweenGrass(struct Actor *actor, struct GrassBurst *burst);
/* `rider` just put at `host`'s attach point `point`. */
#define KERO_TWEEN_ATTACH(rider, host, point) PortInterpTweenAttach(rider, host, point)
void PortInterpTweenAttach(struct Actor *rider, struct Actor *host, u16 point);
/* `bit` of `flags` means "drawn this frame" and the game just cleared it
 * for this tick; it is cleared again before each frame until the next. */
#define KERO_FRAME_FLAG(flags, bit) PortInterpFrameFlag(flags, bit)
void PortInterpFrameFlag(u16 *flags, u16 bit);
/* A rotation matrix about to be turned for this tick (a Bottle Cap the
 * player turns in the gallery): the turn blends between ticks. */
#define KERO_TWEEN_ROTATION(mtx) PortInterpTweenRotation(mtx)
void PortInterpTweenRotation(f32 (*mtx)[4]);

/* The stage RunBootSequence starts at. The port leaves out the "Licensed by
 * Nintendo" screen, which only GameCube licensees had to show. */
#define KERO_FIRST_BOOT_STAGE BOOT_STAGE_LICENSE_SCREEN_EXIT

/* A spot where the GameCube code reads or writes past the end of an array.
 * That is harmless with the GameCube's memory layout, but the port lays
 * memory out differently, so it uses `safe` instead of `original`. */
#define KERO_PAST_END(original, safe) (safe)

/* The video mode the game sets up for the TV format it found: the platform
 * may pick another, such as a progressive one. */
#define KERO_RENDER_MODE(mode) PortRenderMode(mode)
struct _GXRenderModeObj *PortRenderMode(struct _GXRenderModeObj *mode);

/* FlushChannelState sends a vertex format's whole layout to the GPU each
 * time the game redescribes it, which it does before most draws, though the
 * layout is usually the one the GPU already has. On the Wii,
 * PortVtxFormatLoaded says when it is (and the sending can be skipped), and
 * PortVtxFormatSent notes what was just sent. */
struct VtxDescRecord;
#ifdef KERO_PORT_WII
BOOL PortVtxFormatLoaded(s32 fmt, const struct VtxDescRecord *rec);
void PortVtxFormatSent(s32 fmt, const struct VtxDescRecord *rec);
#else
#define PortVtxFormatLoaded(fmt, rec) FALSE
#define PortVtxFormatSent(fmt, rec) ((void) 0)
#endif

/* How far, in radians, the hub camera may turn from straight ahead to
 * follow the player: less on a wide screen, so the view's edge stops where
 * it did on 4:3, before the room's walls run out. */
#define KERO_FOLLOW_ANGLE_LIMIT(view) PortFollowAngleLimit(view)
#define KERO_FOLLOW_COS_LIMIT(view) cosf(PortFollowAngleLimit(view))
f32 PortFollowAngleLimit(struct SceneView *view);

/* Converts a demo archive section to native byte order once it is
 * inflated (nothing for a NULL section). */
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define PortSwapDemoArchiveSection(index, data) ((void) 0)
#else
void PortSwapDemoArchiveSection(int index, void *data);
#endif

/* A bone's child list. The skeleton data holds `count` 32-bit bone indices,
 * which the game turns into AnimBone pointers in place; where a pointer is
 * wider than that, the list is copied out to room of its own first, which
 * PortFreeAnimBoneChildren gives back when the skeleton is freed. */
union AnimBoneLink *PortAnimBoneChildren(union AnimBoneLink *indices, s32 count);
void PortFreeAnimBoneChildren(union AnimBoneLink *children);

/* A model's shape table: `count` 32-bit offsets the game turns into
 * ShapeRecord pointers in place. Where a pointer is wider, the table is
 * rebuilt in `room`, which the model's allocation sets aside past its data:
 * PortShapeTableRoom(data) bytes, none where a pointer is 32 bits. */
s32 PortShapeTableRoom(void *data);
struct ShapeRecord **PortShapeRecordTable(void *offsets, s32 count, void *room);

/* Text the game may write to while drawing it (DrawMultilineText ends each
 * line in place). A desktop program keeps string literals in read-only
 * memory, so there it is drawn from a copy. */
char *PortWritableText(const char *text);

/* With ?attractcycle (KERO_ATTRACTCYCLE=1), attract mode demonstrates every
 * course in turn, four per demo, instead of four random courses of one
 * world: for recording the pipelines the whole game draws with. */
void PortPickAttractCourses(u16 *order);

/* Whether to stop the movie playing now: TRUE while START and A are both
 * held, if it is the new game's opening movie (`intro`). */
BOOL PortSkipIntroMovie(const struct PadSlot *pad, BOOL intro);

#ifdef KERO_PORT_64BIT
/* A pointer kept in one of the game's 32-bit slots (a script value, a face
 * mesh link): the pointer's offset from the start of main memory, which
 * reaches the game's heap and, with main memory mapped near the program,
 * its globals. NULL stays 0 and the (void *) -1 marker stays -1. */
s32 PortOffsetFromPtr(const void *ptr);
void *PortPtrFromOffset(s32 offset);
#endif

#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
/* A big-endian port (the Wii) reads the data files as they are, as the
 * GameCube does. */
#define KERO_BYTESWAP(format, ptr) ((void) 0)
#define KERO_COLOR_BYTES(word) ((u8 *) &(word))
#define KERO_COLOR_BYTE(i) (i)
#define KERO_GXCOLOR(r, g, b, a) { r, g, b, a }
#else
/* Data files are big-endian and parsed in place: KERO_BYTESWAP(Format, ptr)
 * converts a freshly loaded `Format` buffer to native byte order with
 * PortSwap<Format> (port/src/port_swap.c). A GXColor's fields run a, b, g, r
 * in memory here, so it still reads as the packed 0xRRGGBBAA word. */
#define KERO_BYTESWAP(format, ptr) PortSwap##format(ptr)
#define KERO_COLOR_BYTES(word) ((u8 *) &(u32) { __builtin_bswap32(*(u32 *) &(word)) })
#define KERO_COLOR_BYTE(i) (3 - (i))
#define KERO_GXCOLOR(r, g, b, a) { a, b, g, r }
#endif

#endif
