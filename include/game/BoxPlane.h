#ifndef GAME_BOXPLANE_H
#define GAME_BOXPLANE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One face of a node's local bounding box: a unit axis normal and the signed
 * distance term, `dot(normal, p) + dist`. */
typedef struct BoxPlane {
    Vec normal;
    f32 dist;
} BoxPlane;

/* The six faces in the order +X, -Z, -X, +Z, -Y, +Y with inward normals: the
 * distance of a point is positive inside the box. Shared scratch: each user
 * patches the `dist` terms from a node's extents before testing (see
 * TestAabbAgainstFrustum). */
extern BoxPlane g_nodeInsidePlanes[6];

/* The six faces in the order -X, +Z, +X, -Z, +Y, -Y with outward normals: the
 * distance of a point is positive outside the box. Shared scratch like
 * g_nodeInsidePlanes (ClipSegmentAgainstAabbPlanes, TestSweepVsNode). */
extern BoxPlane g_nodeOutsidePlanes[6];

#endif
