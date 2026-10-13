#include <dolphin/types.h>
#include <stddef.h>
#include <string.h>
#include "game/SceneLight.h"
#include "doom/z_zone.h"
#include "game/Scene.h"
#include "game/RenderPipeline.h"
#include "game/PsVec.h"

static void EndFinishedFade(SceneLight *light, f32 t);

static inline SceneLightTable *HeapAllocSceneLightTable(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x800A6378
 * @note Size: 0x64
 *
 * An empty table with room for `capacity` lights, or NULL.
 */
SceneLightTable *AllocSceneLightTable(s32 capacity) {
    s32 size = capacity * sizeof(SceneLight) + offsetof(SceneLightTable, lights);
    SceneLightTable *table = HeapAllocSceneLightTable(size);

    if (table != NULL) {
        memset(table, 0, size);
        table->capacity = capacity;
    }
    return table;
}

/**
 * @note Address: 0x800A636C
 * @note Size: 0xC
 * @note Match: 100%
 */
void RemoveAllSceneLights(SceneLightTable *table) {
    table->count = 0;
}

/**
 * @note Address: 0x800A631C
 * @note Size: 0x50
 *
 * Appends a zeroed (so disabled) light. Doesn't check the capacity.
 */
SceneLight *AddSceneLight(SceneLightTable *table) {
    SceneLight *light = &table->lights[table->count++];

    memset(light, 0, sizeof(SceneLight));
    return light;
}

/**
 * @note Address: 0x800A62EC
 * @note Size: 0x30
 *
 * Light `index`, or NULL if there's no such light. (A third argument the
 * decompilation passed was a leftover register: without it both callers
 * compile identically.)
 */
SceneLight *GetSceneLight(SceneLightTable *table, s32 index) {
    if (index < 0 || index >= table->count) {
        return NULL;
    }
    return &table->lights[index];
}

/**
 * @note Address: 0x800A62B4
 * @note Size: 0x38
 * @note Match: 100%
 */
void SetSceneLightEnabled(SceneLightTable *table, s32 index, BOOL enabled) {
    if (enabled) {
        table->lights[index].desc.flags |= SCENE_LIGHT_ENABLED;
    } else {
        table->lights[index].desc.flags &= ~SCENE_LIGHT_ENABLED;
    }
}

/**
 * @note Address: 0x800A61D8
 * @note Size: 0xDC
 *
 * Loads the first 8 enabled lights into GX (skipping ones faded out to
 * nothing). A camera light shines along `view`'s forward direction, as a
 * directional light.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void SubmitSceneLights(SceneLightTable *table, struct SceneView *view) {
    s32 i;
    s32 n;
    SceneLight *light;

    ClearLights();
    light = table->lights;
    for (i = 0, n = 0; i < table->count; i++, light++) {
        if (!(light->desc.flags & SCENE_LIGHT_ENABLED)) {
            continue;
        }
        if ((light->desc.flags & SCENE_LIGHT_FADING) && light->intensity <= 0.0f) {
            continue;
        }
        if (light->desc.type == LIGHT_CAMERA) {
            light->desc.type = LIGHT_DIRECTIONAL;
            light->desc.dir = view->camera.forward;
            SetLight(n, &light->desc);
            light->desc.type = LIGHT_CAMERA;
        } else {
            SetLight(n, &light->desc);
        }
        n++;
        if (n >= 8) {
            break;
        }
    }
    table->submittedCount = n;
}

/**
 * @note Address: 0x800A6118
 * @note Size: 0xC0
 *
 * Advances every enabled, fading light by `dt`: its intensity moves
 * linearly from fadeFrom to fadeTo and scales its color. A fade that ends
 * at full intensity stops being a fade.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void UpdateSceneLightFades(SceneLightTable *table, f32 dt) {
    s32 i;
    SceneLight *light = table->lights;

    for (i = 0; i < table->count; i++, light++) {
        if ((light->desc.flags & (SCENE_LIGHT_ENABLED | SCENE_LIGHT_FADING)) ==
                (SCENE_LIGHT_ENABLED | SCENE_LIGHT_FADING) &&
            light->fadeTime < light->fadeDuration) {
            f32 t;

            light->fadeTime += dt;
            if (light->fadeTime > light->fadeDuration) {
                light->fadeTime = light->fadeDuration;
            }
            t = light->fadeTime / light->fadeDuration;
            light->intensity = light->fadeFrom + (light->fadeTo - light->fadeFrom) * t;
            ScaleColor(&light->desc.color, &light->baseColor, light->intensity);
            EndFinishedFade(light, t);
        }
    }
}

/**
 * @note Address: 0x800A60C0
 * @note Size: 0x58
 *
 * Fades light `index`'s intensity from `from` to `to` over `duration`
 * (see UpdateSceneLightFades), keeping its current color as the
 * full-intensity one.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 */
void StartSceneLightFade(SceneLightTable *table, s32 index, f32 from, f32 to, f32 duration) {
    SceneLight *light = &table->lights[index];

    light->intensity = light->fadeFrom = from;
    light->fadeTo = to;
    light->fadeDuration = duration;
    light->fadeTime = 0.0f;
    light->baseColor = light->desc.color;
    light->desc.flags |= SCENE_LIGHT_FADING;
    ScaleColor(&light->desc.color, &light->baseColor, light->intensity);
}

/* Ends `light`'s fade once it has run its course (`t` is its progress,
 * 0 to 1) to full intensity. UpdateSceneLightFades inlines it; it is a
 * plain static defined here because retail pools its 1.0f ahead of
 * StartSceneLightFade's 0.0f. */
static void EndFinishedFade(SceneLight *light, f32 t) {
    if (t == 1.0f && light->intensity == 1.0f) {
        light->desc.flags &= ~SCENE_LIGHT_FADING;
    }
}

/**
 * @note Address: 0x800A60A8
 * @note Size: 0x18
 *
 * Puts light `index`'s full-intensity color back (a running fade still
 * rescales it on its next update).
 * @note Match: 100%
 */
void RestoreSceneLightColor(SceneLightTable *table, s32 index) {
    SceneLight *light = &table->lights[index];

    light->desc.color = light->baseColor;
}
