#ifndef _GAME_SPUNQUADCORNERS
#define _GAME_SPUNQUADCORNERS

#include <dolphin/types.h>

/* A particle quad's corners turned about its centre: (-a, b), (b, a),
 * (a, -b), (-b, -a), in the plane z = 0. */
static inline void SetSpunQuadCorners(f32 (*quad)[3], f32 a, f32 b) {
    quad[0][0] = -a;
    quad[0][1] = b;
    quad[0][2] = 0.0f;
    quad[1][0] = b;
    quad[1][1] = a;
    quad[1][2] = 0.0f;
    quad[2][0] = a;
    quad[2][1] = -b;
    quad[2][2] = 0.0f;
    quad[3][0] = -b;
    quad[3][1] = -a;
    quad[3][2] = 0.0f;
}

#endif
