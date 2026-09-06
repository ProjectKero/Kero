#ifndef _DOLPHIN_GXGEOMETRY_H
#define _DOLPHIN_GXGEOMETRY_H

#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXBegin(GXPrimitive type, GXVtxFmt vtxfmt, u16 nverts);

/* Real SDK: provided for symmetry with GXBegin, does nothing (no hardware
 * "end primitive" command exists) - compiles to zero instructions, see
 * pikmin2/tww's own identical empty-inline GXEnd. */
static inline void GXEnd(void) {}

void GXSetLineWidth(u8 width, GXTexOffset offsets);
void GXSetPointSize(u8 size, GXTexOffset offsets);
void GXEnableTexOffsets(GXTexCoordID coord, GXBool line, GXBool point);
void GXSetCullMode(GXCullMode mode);
void GXSetCoPlanar(GXBool enable);
void __GXSendFlushPrim(void);
void __GXSetGenMode(void);
void __GXSetDirtyState(void);

#ifdef __cplusplus
}
#endif

#endif
