#ifndef _DOLPHIN_GXATTR_H
#define _DOLPHIN_GXATTR_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetVtxDesc(s32 attr, s32 type);
void GXSetVtxAttrFmtv(s32 format, GXVtxAttrFmtList *list); /* real body not yet ported */
void GXClearVtxDesc(void);
void GXSetVtxAttrFmt(s32 format, s32 attr, s32 count, s32 type, u8 frac);
void __GXSetVCD(void);
void __GXCalculateVLim(void);

#ifdef __cplusplus
}
#endif

#endif
