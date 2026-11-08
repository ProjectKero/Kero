/* Decals: see PortSetDecalDepthOffset in kero_port.h. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>

#include "kero_port.h"

/* In depth-buffer units: a constant and a slope term, enough to cover the
 * last-bit differences between two shaders' positions. */
#define DECAL_OFFSET -4.0f
#define DECAL_SLOPE -1.0f

void PortSetDecalDepthOffset(BOOL on) {
    if (on) {
        GX2SetPolygonOffset(DECAL_OFFSET, DECAL_SLOPE, DECAL_OFFSET, DECAL_SLOPE, 0.0f);
    } else {
        GX2SetPolygonOffset(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}
