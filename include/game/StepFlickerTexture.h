#ifndef GAME_STEPFLICKERTEXTURE_H
#define GAME_STEPFLICKERTEXTURE_H

#include <dolphin/types.h>

/* `owner` is not read. */
struct FlickerTextureMotion;

void StepFlickerTexture(void *owner, struct FlickerTextureMotion *rec, f32 dt);

#endif
