#ifndef GAME_SCENELIGHTRESOURCE_H
#define GAME_SCENELIGHTRESOURCE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A light in an event script's resource table (GetKeroResource), as
 * OpAddSceneLight reads it into a LightDesc: three RGB colors (0-1), then
 * the parameters of its type, packed. */
typedef struct SceneLightResource {
    u8 pad00[4];
    s32 type;               /* 0x04: LIGHT_* */
    f32 color[3];           /* 0x08: LightDesc.color */
    f32 specular[3];        /* 0x14: specular color; when nonzero the light is specular */
    f32 ambient[3];         /* 0x20: RGB added into the lit channels' ambient color (LightDesc flags bit 0) */
    union {
        struct {            /* LIGHT_POINT */
            Vec pos;        /* 0x2C */
            f32 range;      /* 0x38 */
            f32 brightness; /* 0x3C: probably the brightness at `range`; nothing reads it */
            f32 attnK[3];   /* 0x40 */
            u32 flags;      /* 0x4C */
        } point;
        struct {            /* LIGHT_SPOT */
            Vec pos;        /* 0x2C */
            Vec dir;        /* 0x38 */
            f32 range;      /* 0x44 */
            f32 brightness; /* 0x48: as point.brightness */
            f32 attnK[3];   /* 0x4C */
            f32 spotAngle;  /* 0x58 */
            f32 spotFalloff; /* 0x5C: probably how the cone fades out; nothing reads it */
            u32 flags;      /* 0x60 */
        } spot;
        struct {            /* LIGHT_DIRECTIONAL */
            Vec dir;        /* 0x2C */
            u32 flags;      /* 0x38 */
        } directional;
    };
} SceneLightResource;

#endif
