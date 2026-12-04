#ifndef GAME_PORTHOOKS_H
#define GAME_PORTHOOKS_H

#include <dolphin/types.h>

/* Points where the desktop port (port/) changes what the game does. On the
 * GameCube each is nothing at all or the plain value, so the game uses them
 * unconditionally; the port defines its own in port/include/kero_port_hooks.h. */
#ifndef KERO_PORT
#define KERO_CULL_ASPECT(aspect) (aspect)
#define KERO_FIRST_BOOT_STAGE BOOT_STAGE_LICENSE_SCREEN
#define PortDrawFullWidth(full) ((void) 0)
#define KERO_FULL_WIDTH_SPAN(x) (x)
#define PortSetDecalDepthOffset(on) ((void) 0)
#define PortDecalInView(view, decal) FALSE
#define PortParticleSortBounds(view, node, min, max) ResolveNodeAabb(node, min, max)
#define PortCallbackNodeViewPos(view, node, out) TransformPoint(out, &(node)->pos, (view)->viewMtx)
#define KERO_FOLLOW_ANGLE_LIMIT(view) DEG_TO_RAD(15.0f)
#define KERO_FOLLOW_COS_LIMIT(view) COS_15_DEG
#define PortSwapDemoArchiveSection(index, data) ((void) 0)
#define PortAnimBoneChildren(indices, count) (indices)
#define PortFreeAnimBoneChildren(children) ((void) 0)
#define PortShapeTableRoom(data) 0
#define PortShapeRecordTable(offsets, count, room) ((struct ShapeRecord **) (offsets))
#define PortWritableText(text) ((char *) (text))
#define PortPickAttractCourses(order) ((void) 0)
#define PortStartFrameLoop() ((void) 0)
#define PortBeginFrameDraw() ((void) 0)
#define KERO_FRAME_STEP(step) (step)
#define KERO_TICK_COUNT(count) (count)
#define KERO_FRAME_TICKS(ticks) (ticks)
#define KERO_TWEEN(value) ((void) 0)
#define KERO_TWEEN_DROP(value) ((void) 0)
#define KERO_TWEEN_FADE(fade) ((void) 0)
#define KERO_TWEEN_PATH(sweep) ((void) 0)
#define KERO_TWEEN_WEB(web, shape, depth) ((void) 0)
#define KERO_TWEEN_TEXTURE_SPIN(node, state) ((void) 0)
#define KERO_ZONE_FREE(ptr, size) ((void) 0)
#define KERO_TWEEN_UV_SCROLL(node, state, dt) ((void) 0)
#define KERO_TWEEN_SHAPE_BLEND(shown) ((void) 0)
#define KERO_TWEEN_GRASS(actor, burst) ((void) 0)
#define KERO_TWEEN_ATTACH(rider, host, point) ((void) 0)
#define KERO_FRAME_FLAG(flags, bit) ((void) 0)
#define KERO_TWEEN_ROTATION(mtx) ((void) 0)
#define PortSkipIntroMovie(pad, intro) FALSE
#define KERO_PAST_END(original, safe) (original)
#define KERO_RENDER_MODE(mode) (mode)
#endif

#endif
