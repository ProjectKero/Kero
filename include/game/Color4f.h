#ifndef GAME_COLOR4F_H
#define GAME_COLOR4F_H

#include <dolphin/types.h>

/* Generic float RGBA color, each channel 0.0-1.0. */
typedef struct {
    f32 r, g, b, a;
} Color4f;

/* A Color4f the game keeps 16-byte aligned on the stack. */
typedef struct AlignedColor4f {
    Color4f c;
} AlignedColor4f __attribute__((aligned(16)));

#endif
