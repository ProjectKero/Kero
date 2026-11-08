#ifndef GAME_SCENELIGHT_H
#define GAME_SCENELIGHT_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"
#include "game/SkyDome.h"
#include <dolphin/gx/GXStruct.h>

struct SceneView;

/* SceneLight.desc.flags bits owned by the scene light table (the low bits
 * are LightDesc's own). */
#define SCENE_LIGHT_FADING  0x2000 /* UpdateSceneLightFades is animating intensity */
#define SCENE_LIGHT_ENABLED 0x8000 /* SubmitSceneLights sends it to GX */

/* One of the scene's lights: what SetLight is given, plus the intensity
 * fade that scales its color. */
typedef struct SceneLight {
    LightDesc desc;    /* +0x00 - desc.color is baseColor * intensity while fading */
    GXColor baseColor; /* +0x48 - the color at intensity 1.0 */
    f32 intensity;     /* +0x4C */
    f32 fadeFrom;      /* +0x50 - intensity at fadeTime 0 */
    f32 fadeTo;        /* +0x54 - intensity at fadeDuration */
    f32 fadeDuration;  /* +0x58 */
    f32 fadeTime;      /* +0x5C */
} SceneLight;

/* The scene's lights (Scene.lights): the course's lights, copied in when a
 * scene loads, plus any that game code adds. */
typedef struct SceneLightTable {
    s32 capacity;         /* +0x0 */
    s32 count;            /* +0x4 */
    s32 submittedCount;   /* +0x8 - how many SubmitSceneLights last gave GX (at most 8) */
    SceneLight lights[1]; /* +0xC - `capacity` entries */
} SceneLightTable;

void RestoreSceneLightColor(SceneLightTable *table, s32 index);
void StartSceneLightFade(SceneLightTable *table, s32 index, f32 from, f32 to, f32 duration);
void UpdateSceneLightFades(SceneLightTable *table, f32 dt);
void SubmitSceneLights(SceneLightTable *table, struct SceneView *view);
void SetSceneLightEnabled(SceneLightTable *table, s32 index, BOOL enabled);
SceneLight *GetSceneLight(SceneLightTable *table, s32 index);
SceneLight *AddSceneLight(SceneLightTable *table);
void RemoveAllSceneLights(SceneLightTable *table);
SceneLightTable *AllocSceneLightTable(s32 capacity);

#endif
