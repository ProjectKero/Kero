/* Widescreen play field. When the window is wider than 4:3, the frame is as
 * wide as the window and every full-screen projection is narrowed back to the
 * 4:3 middle, so the HUD and 2D screens stay where they are on 4:3. While a
 * course is being played, the 3D scene runs on past the old edges and only 2D
 * drawing is clipped to the middle. The hub and the planet carousel do the
 * same, but show no more than 16:9. On every other screen, all drawing is clipped to the
 * middle and only the middle is presented, so the sides are black. */
#include <dolphin/gx.h>
#include <math.h>
#include <string.h>

#include "game/GameState.h"
#include "game/Scene.h"
#include "game/SelectScreenState.h"
#include "game/WorldHubState.h"
#include "game/TrigPoly.h"
#include "kero_port.h"
#include "game/PortHooks.h"
#include "port.h"

/* Aurora takes the matrix as const void *. */
void __real_GXSetProjection(const void *mtx, GXProjectionType type);
void __real_GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void __real_GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);
void __real_GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);

/* The widest the game culls for when the window is narrower: 21:9. */
#define CULL_WIDTH_MIN 1.75f

/* 16:9, as a width relative to 4:3. */
#define WIDTH_16_9 (4.0f / 3.0f)

static Mtx44 sProjection;
static GXProjectionType sProjectionType;
static BOOL sHaveProjection;
static BOOL sFullViewport = TRUE;
static f32 sWidth = 1.0f;
static BOOL sWidePlay;
static BOOL sFullWidth;
static f32 sCullWidth;
static u32 sScissor[4] = {0, 0, 640, 480};
static f32 sWidthScale = 1.0f;
/* The game's last viewport, as it asked for it. */
static f32 sViewport[6] = {0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f};
static u32 sViewportField;
static BOOL sViewportJitter;

/* A course is on screen, as opposed to a menu or the title card and loading
 * screen shown before a hole. */
static BOOL IsPlayingCourse(void) {
    switch (g_gameStateIndex) {
    case GAME_STATE_CHAMPION:
    case GAME_STATE_ATTRACT_MODE:
    case GAME_STATE_STROKE_PLAY:
        break;
    default:
        return FALSE;
    }
    if (g_levelData != NULL) {
        switch (g_levelData->subState) {
        case LEVEL_PHASE_COURSE_INTRO:
        case LEVEL_PHASE_LOADING_SCREEN:
            return FALSE;
        }
    }
    return TRUE;
}

/* How much wider than 4:3 this frame's 3D scene may show: no limit while
 * playing a course; 16:9 in the hub's FUV room and on the planet carousel
 * (VS mode's Planet Select and the hub's course select), which fit in 16:9
 * but whose sets run out past it; and 1 (4:3) everywhere else, including
 * the hub's cutscenes. The FUV room's camera turns less to make up for it
 * (PortFollowAngleLimit). */
static f32 WideLimit(void) {
    if (IsPlayingCourse()) {
        return sWidth;
    }
    if (g_gameStateIndex == GAME_STATE_PLANET_SELECT) {
        return WIDTH_16_9;
    }
    if (g_gameStateIndex == GAME_STATE_WORLD_HUB && g_selectScreenState.worldHub != NULL) {
        switch (g_selectScreenState.worldHub->phase) {
        case WORLD_HUB_PHASE_MOVIE:
        case WORLD_HUB_PHASE_HOLD:
        case WORLD_HUB_PHASE_START_COURSE:
            break;
        default:
            return WIDTH_16_9;
        }
    }
    return 1.0f;
}

f32 PortFollowAngleLimit(SceneView *view) {
    f32 limit = 15.0f * (3.14159265f / 180.0f);
    f32 wide = sWidth < WideLimit() ? sWidth : WideLimit();
    f32 t;

    if (wide <= 1.0f) {
        return limit;
    }
    /* Take off what the wider view adds to each side. */
    t = tanf(view->fovY / 2.0f) / view->aspect;
    limit -= atanf(t * wide) - atanf(t);
    return limit > 0.0f ? limit : 0.0f;
}

f32 PortCullWidth(void) {
    f32 wide = PortScreenWidth();

    return wide > CULL_WIDTH_MIN ? wide : CULL_WIDTH_MIN;
}

/* Clips to the 4:3 middle, where the game's own scissor would be on 4:3, or
 * to the game's scissor as it is. */
static void SendScissor(BOOL narrow) {
    u32 left = sScissor[0];
    u32 wd = sScissor[2];

    if (narrow) {
        wd = (u32) (sScissor[2] / sWidth);
        left += (sScissor[2] - wd) / 2;
    }
    if (sWidthScale != 1.0f && sFullViewport) {
        u32 right = (u32) ((left + wd) * sWidthScale + 0.5f);

        left = (u32) (left * sWidthScale + 0.5f);
        wd = right - left;
    }
    __real_GXSetScissor(left, sScissor[1], wd, sScissor[3]);
}

static void SendProjection(void) {
    Mtx44 narrowed;

    if (!sHaveProjection) {
        return;
    }
    if (sWidth == 1.0f || !sFullViewport || sFullWidth) {
        __real_GXSetProjection(sProjection, sProjectionType);
        SendScissor(FALSE);
        return;
    }
    SendScissor(!sWidePlay || sProjectionType == GX_ORTHOGRAPHIC);
    memcpy(narrowed, sProjection, sizeof(Mtx44));
    narrowed[0][0] /= sWidth;
    narrowed[0][1] /= sWidth;
    narrowed[0][2] /= sWidth;
    narrowed[0][3] /= sWidth;
    __real_GXSetProjection(narrowed, sProjectionType);
}

/* The game builds its culling planes only when a view is set up, so the
 * left and right ones are rebuilt here when the window changes shape, as
 * UpdateSceneViewProjection builds them. Only those two: the rest of that
 * function also resets state a screen may have changed since, such as the
 * fog range. */
static void UpdateSideCullPlanes(SceneView *view) {
    f32 s;
    f32 c;

    SinCosPoly(&s, &c, view->fovY / 2.0f);
    SinCosPoly(&s, &c, ArcTanPoly(s / (KERO_CULL_ASPECT(view->aspect) * c)));
    view->cameraPlanes[0].normal.x = -c;
    view->cameraPlanes[0].normal.z = s;
    view->cameraPlanes[2].normal.x = c;
    view->cameraPlanes[2].normal.z = s;
}

/* Called once a frame, before any drawing: matches the frame to the screen's
 * shape, and decides whether this frame shows the wide play field. A window
 * narrower than 4:3 keeps 4:3 with bars. */
void PortUpdateWidescreen(void) {
    f32 limit;

    sWidth = PortFrameWidth();
    if (PortCullWidth() != sCullWidth && g_scene != NULL && g_scene->activeView != NULL) {
        sCullWidth = PortCullWidth();
        UpdateSideCullPlanes(g_scene->activeView);
    }
    limit = WideLimit();
    sWidePlay = limit > 1.0f;
    PortPresentWidth(limit < sWidth ? limit / sWidth : 1.0f);
    SendProjection();
}

void PortDrawFullWidth(BOOL full) {
    sFullWidth = full;
    SendProjection();
}

f32 PortFullWidthScale(void) {
    return sFullViewport ? sWidth : 1.0f;
}

void __wrap_GXSetProjection(const Mtx44 mtx, GXProjectionType type) {
    memcpy(sProjection, mtx, sizeof(Mtx44));
    sProjectionType = type;
    sHaveProjection = TRUE;
    SendProjection();
}

/* Only draws to the whole screen widen; a smaller viewport is a render to
 * texture, which keeps its own shape. */
static BOOL NoteViewport(f32 left, f32 wd) {
    BOOL full = left == 0.0f && wd >= 640.0f;

    if (full != sFullViewport) {
        sFullViewport = full;
        return TRUE;
    }
    return FALSE;
}

/* A lowered drawing resolution narrows only full-screen draws: a smaller
 * viewport draws a texture, at its own size. */
static void SendViewport(void) {
    f32 scale = sFullViewport ? sWidthScale : 1.0f;
    f32 left = sViewport[0] * scale;
    f32 wd = sViewport[2] * scale;

    if (sViewportJitter) {
        __real_GXSetViewportJitter(left, sViewport[1], wd, sViewport[3], sViewport[4], sViewport[5], sViewportField);
    } else {
        __real_GXSetViewport(left, sViewport[1], wd, sViewport[3], sViewport[4], sViewport[5]);
    }
}

static void KeepViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz) {
    sViewport[0] = left;
    sViewport[1] = top;
    sViewport[2] = wd;
    sViewport[3] = ht;
    sViewport[4] = nearz;
    sViewport[5] = farz;
}

void __wrap_GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz) {
    BOOL changed = NoteViewport(left, wd);

    KeepViewport(left, top, wd, ht, nearz, farz);
    sViewportJitter = FALSE;
    SendViewport();
    if (changed) {
        SendProjection();
    }
}

void __wrap_GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field) {
    BOOL changed = NoteViewport(left, wd);

    KeepViewport(left, top, wd, ht, nearz, farz);
    sViewportJitter = TRUE;
    sViewportField = field;
    SendViewport();
    if (changed) {
        SendProjection();
    }
}

void PortSetRenderWidthScale(f32 scale) {
    if (scale != sWidthScale) {
        sWidthScale = scale;
        SendViewport();
        SendProjection();
        if (!sHaveProjection) {
            SendScissor(FALSE);
        }
    }
}

void __wrap_GXSetScissor(u32 left, u32 top, u32 wd, u32 ht) {
    sScissor[0] = left;
    sScissor[1] = top;
    sScissor[2] = wd;
    sScissor[3] = ht;
    SendProjection();
    if (!sHaveProjection) {
        SendScissor(FALSE);
    }
}
