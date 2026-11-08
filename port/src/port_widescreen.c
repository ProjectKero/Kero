/* Widescreen play field. While a course is being played, the frame is as
 * wide as the window and every projection is narrowed back to the 4:3 middle,
 * so the HUD and 2D screens stay where they are on 4:3 while the 3D scene runs
 * on past the old edges. Everything else keeps 4:3 with black bars. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <string.h>

#include "game/GameState.h"
#include <aurora/aurora.h>
#include "kero_port.h"

void __real_GXSetProjection(const Mtx44 mtx, GXProjectionType type);
void __real_GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void __real_GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);

static Mtx44 sProjection;
static GXProjectionType sProjectionType;
static BOOL sHaveProjection;
static BOOL sFullViewport = TRUE;
static f32 sWidth = 1.0f;
static AuroraViewportPolicy sPolicy = AURORA_VIEWPORT_FIT;

static BOOL IsPlayingCourse(void) {
    switch (g_gameStateIndex) {
    case GAME_STATE_CHAMPION:
    case GAME_STATE_ATTRACT_MODE:
    case GAME_STATE_STROKE_PLAY:
    case GAME_STATE_HOLE_PREVIEW:
    case GAME_STATE_VS_ARENA:
        return TRUE;
    default:
        return FALSE;
    }
}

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

static void SendProjection(void) {
    Mtx44 narrowed;

    if (!sHaveProjection) {
        return;
    }
    if (sWidth == 1.0f || !sFullViewport) {
        __real_GXSetProjection(sProjection, sProjectionType);
        return;
    }
    memcpy(narrowed, sProjection, sizeof(Mtx44));
    narrowed[0][0] /= sWidth;
    narrowed[0][1] /= sWidth;
    narrowed[0][2] /= sWidth;
    narrowed[0][3] /= sWidth;
    __real_GXSetProjection(narrowed, sProjectionType);
}

/* Called once a frame: picks the frame shape for the current game state. A
 * window narrower than 4:3 keeps 4:3 with bars. */
void PortUpdateWidescreen(void) {
    AuroraWindowSize window = aurora_get_window_size();
    AuroraViewportPolicy policy = AURORA_VIEWPORT_FIT;
    u32 width;
    u32 height;
    f32 wide = 1.0f;

    if (IsPlayingCourse() && WidthOf(window.native_fb_width, window.native_fb_height) > 1.0f) {
        policy = AURORA_VIEWPORT_STRETCH;
    }
    if (policy != sPolicy) {
        sPolicy = policy;
        AuroraSetViewportPolicy(policy);
    }
    /* The new shape takes effect at the next frame; until then, go by the
     * frame as it is. */
    if (sPolicy == AURORA_VIEWPORT_STRETCH) {
        AuroraGetRenderSize(&width, &height);
        wide = WidthOf(width, height);
    }
    if (wide != sWidth) {
        sWidth = wide;
        SendProjection();
    }
}

void __wrap_GXSetProjection(const Mtx44 mtx, GXProjectionType type) {
    memcpy(sProjection, mtx, sizeof(Mtx44));
    sProjectionType = type;
    sHaveProjection = TRUE;
    SendProjection();
}

/* Only draws to the whole screen widen; a smaller viewport is a render to
 * texture, which keeps its own shape. */
static void NoteViewport(f32 left, f32 wd) {
    BOOL full = left == 0.0f && wd >= 640.0f;

    if (full != sFullViewport) {
        sFullViewport = full;
        SendProjection();
    }
}

void __wrap_GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz) {
    __real_GXSetViewport(left, top, wd, ht, nearz, farz);
    NoteViewport(left, wd);
}

void __wrap_GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field) {
    __real_GXSetViewportJitter(left, top, wd, ht, nearz, farz, field);
    NoteViewport(left, wd);
}
