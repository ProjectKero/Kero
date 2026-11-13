#ifndef GAME_PORTHOOKS_H
#define GAME_PORTHOOKS_H

#include <dolphin/types.h>

struct SceneView;
struct CourseMeshDecal;
struct AnimBone;
struct ShapeRecord;

/* Calls the game makes into the browser port (port/src). On the GameCube
 * each one is nothing at all, so the game calls them unconditionally. */
#ifdef KERO_PORT
#include <math.h>

/* The play field's width for culling, as an aspect ratio: wider than the
 * screen's on the port, where the 3D scene extends past 4:3. */
f32 PortCullWidth(void);
#define KERO_CULL_ASPECT(aspect) ((aspect) / PortCullWidth())

/* While TRUE, 2D drawing spans the whole widescreen frame instead of its 4:3
 * middle: for full-screen fades, which must cover the widened play field. */
void PortDrawFullWidth(BOOL full);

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

/* The stage RunBootSequence starts at. The port leaves out the "Licensed by
 * Nintendo" screen, which only GameCube licensees had to show. */
#define KERO_FIRST_BOOT_STAGE BOOT_STAGE_LICENSE_SCREEN_EXIT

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
struct AnimBone **PortAnimBoneChildren(struct AnimBone **indices, s32 count);
void PortFreeAnimBoneChildren(struct AnimBone **children);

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

#ifdef KERO_PORT_64BIT
/* A pointer kept in one of the game's 32-bit slots (a script value, a face
 * mesh link): the pointer's offset from the start of main memory, which
 * reaches the game's heap and, with main memory mapped near the program,
 * its globals. NULL stays 0 and the (void *) -1 marker stays -1. */
s32 PortOffsetFromPtr(const void *ptr);
void *PortPtrFromOffset(s32 offset);
#endif
#else
#define KERO_CULL_ASPECT(aspect) (aspect)
#define KERO_FIRST_BOOT_STAGE BOOT_STAGE_LICENSE_SCREEN
#define PortDrawFullWidth(full) ((void) 0)
#define PortSetDecalDepthOffset(on) ((void) 0)
#define PortDecalInView(view, decal) FALSE
#define KERO_FOLLOW_ANGLE_LIMIT(view) DEG_TO_RAD(15.0f)
#define KERO_FOLLOW_COS_LIMIT(view) COS_15_DEG
#define PortSwapDemoArchiveSection(index, data) ((void) 0)
#define PortAnimBoneChildren(indices, count) (indices)
#define PortFreeAnimBoneChildren(children) ((void) 0)
#define PortShapeTableRoom(data) 0
#define PortShapeRecordTable(offsets, count, room) ((struct ShapeRecord **) (offsets))
#define PortWritableText(text) ((char *) (text))
#define PortPickAttractCourses(order) ((void) 0)
#endif

#endif
