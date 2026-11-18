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

/* The stage RunBootSequence starts at. The port leaves out the "Licensed by
 * Nintendo" screen, which only GameCube licensees had to show. */
#define KERO_FIRST_BOOT_STAGE BOOT_STAGE_LICENSE_SCREEN_EXIT

/* A spot where the GameCube code reads or writes past the end of an array.
 * That is harmless with the GameCube's memory layout, but the port lays
 * memory out differently, so it uses `safe` instead of `original`. */
#define KERO_PAST_END(original, safe) (safe)

/* How far, in radians, the hub camera may turn from straight ahead to
 * follow the player: less on a wide screen, so the view's edge stops where
 * it did on 4:3, before the room's walls run out. */
#define KERO_FOLLOW_ANGLE_LIMIT(view) PortFollowAngleLimit(view)
#define KERO_FOLLOW_COS_LIMIT(view) cosf(PortFollowAngleLimit(view))
f32 PortFollowAngleLimit(struct SceneView *view);

/* Converts a demo archive section to native byte order once it is
 * inflated (nothing for a NULL section). */
void PortSwapDemoArchiveSection(int index, void *data);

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

/* Data files are big-endian and parsed in place: KERO_BYTESWAP(Format, ptr)
 * converts a freshly loaded `Format` buffer to native byte order with
 * PortSwap<Format> (port/src/port_swap.c). A GXColor's fields run a, b, g, r
 * in memory here, so it still reads as the packed 0xRRGGBBAA word. */
#define KERO_BYTESWAP(format, ptr) PortSwap##format(ptr)
#define KERO_COLOR_BYTES(word) ((u8 *) &(u32) { __builtin_bswap32(*(u32 *) &(word)) })
#define KERO_COLOR_BYTE(i) (3 - (i))
#define KERO_GXCOLOR(r, g, b, a) { a, b, g, r }

#endif
