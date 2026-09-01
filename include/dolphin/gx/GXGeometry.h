#ifndef _DOLPHIN_GXGEOMETRY_H
#define _DOLPHIN_GXGEOMETRY_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXBegin(s32 type, s32 fmt, u16 vertNum);
void GXSetLineWidth(u8 width, s32 offsets);
void GXSetPointSize(u8 size, s32 offsets);
void GXEnableTexOffsets(s32 coord, u8 line, u8 point);
void GXSetCullMode(s32 mode);
void GXSetCoPlanar(u8 enable);
void __GXSendFlushPrim(void);
void __GXSetGenMode(void);
void __GXSetDirtyState(void);

#ifdef __cplusplus
}
#endif

#endif
