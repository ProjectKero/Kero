#ifndef _DOLPHIN_GXTEV_H
#define _DOLPHIN_GXTEV_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetNumTevStages(u8 count);
void GXSetTevOrder(s32 stage, s32 coord, s32 map, s32 color); /* real body not yet ported */
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, GXBool doClamp, s32 outReg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, GXBool doClamp, s32 outReg);
void GXSetTevColor(s32 reg, GXColor color);
void GXSetTevColorS10(s32 reg, GXColorS10 color);
void GXSetTevKColor(s32 id, GXColor color);
void GXSetTevKColorSel(s32 stage, s32 sel);
void GXSetTevKAlphaSel(s32 stage, s32 sel);
void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
void GXSetTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha);
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
void GXSetZTexture(s32 op, s32 format, u32 bias);

#ifdef __cplusplus
}
#endif

#endif
