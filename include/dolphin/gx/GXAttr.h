#ifndef _DOLPHIN_GXATTR_H
#define _DOLPHIN_GXATTR_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetVtxDesc(GXAttr attr, GXAttrType type);
void GXSetVtxAttrFmtv(GXVtxFmt format, GXVtxAttrFmtList *list); /* real body not yet ported */
void GXClearVtxDesc(void);
void GXSetVtxAttrFmt(GXVtxFmt format, GXAttr attr, GXCompCnt count, GXCompType type, u8 frac);
void __GXSetVCD(void);
void __GXCalculateVLim(void);

#ifdef __cplusplus
}
#endif

#endif
