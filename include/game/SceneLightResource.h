#ifndef GAME_SCENELIGHTRESOURCE_H
#define GAME_SCENELIGHTRESOURCE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A light in an event script's resource table (ResolveRelOffsetEntry), as
 * OpAddSceneLight reads it into a LightDesc: three RGB colors (0-1), then
 * the parameters of its type, packed. */
typedef struct SceneLightResource {
    u8 pad00[4];
    s32 type;               /* 0x04: LIGHT_* */
    f32 color[3];           /* 0x08: LightDesc.color */
    f32 unk08[3];           /* 0x14: LightDesc.unk08 */
    f32 unk0C[3];           /* 0x20: LightDesc.unk0C */
    union {
        struct {            /* LIGHT_POINT */
            Vec pos;        /* 0x2C */
            f32 range;      /* 0x38 */
            f32 unk2C;      /* 0x3C */
            f32 attnK[3];   /* 0x40 */
            u32 flags;      /* 0x4C */
        } point;
        struct {            /* LIGHT_SPOT */
            Vec pos;        /* 0x2C */
            Vec dir;        /* 0x38 */
            f32 range;      /* 0x44 */
            f32 unk2C;      /* 0x48 */
            f32 attnK[3];   /* 0x4C */
            f32 spotAngle;  /* 0x58 */
            f32 unk40;      /* 0x5C */
            u32 flags;      /* 0x60 */
        } spot;
        struct {            /* LIGHT_DIRECTIONAL */
            Vec dir;        /* 0x2C */
            u32 flags;      /* 0x38 */
        } directional;
    };
} SceneLightResource;

#endif
