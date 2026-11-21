/* The window's shape for port_widescreen.c, and the decal depth offset:
 * the parts of the screen that go through Aurora. */
#include <aurora/aurora.h>
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>

#include "kero_port.h"
#include "game/PortHooks.h"
#include "../port.h"

/* How many times wider than 4:3 a width x height frame is (1 when it is not
 * wider). */
static f32 WidthOf(u32 width, u32 height) {
    f32 wide;

    if (height == 0) {
        return 1.0f;
    }
    wide = (width * 3.0f) / (height * 4.0f);
    return wide > 1.0f ? wide : 1.0f;
}

f32 PortScreenWidth(void) {
    AuroraWindowSize window = aurora_get_window_size();

    return WidthOf(window.native_fb_width, window.native_fb_height);
}

/* A window wider than 4:3 gets a frame as wide as it is; any other keeps
 * 4:3 with bars. */
f32 PortFrameWidth(void) {
    static AuroraViewportPolicy sPolicy = AURORA_VIEWPORT_FIT;
    AuroraViewportPolicy policy = PortScreenWidth() > 1.0f ? AURORA_VIEWPORT_STRETCH : AURORA_VIEWPORT_FIT;
    u32 width;
    u32 height;

    if (policy != sPolicy) {
        sPolicy = policy;
        AuroraSetViewportPolicy(policy);
    }
    /* A new shape takes effect at the next frame; until then, go by the
     * frame as it is. */
    if (sPolicy != AURORA_VIEWPORT_STRETCH) {
        return 1.0f;
    }
    AuroraGetRenderSize(&width, &height);
    return WidthOf(width, height);
}

void PortPresentWidth(f32 fraction) { AuroraSetPresentWidth(fraction); }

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

/* Aurora draws the frame at the window's own size, whatever the mode. */
GXRenderModeObj *PortRenderMode(GXRenderModeObj *mode) { return mode; }
