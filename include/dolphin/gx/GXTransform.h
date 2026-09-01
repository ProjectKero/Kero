#ifndef _DOLPHIN_GXTRANSFORM_H
#define _DOLPHIN_GXTRANSFORM_H

#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXSetProjection(f32 (*proj)[4], s32 type);
void GXSetProjectionv(const f32 *proj);
void GXLoadPosMtxImm(Mtx mtx, u32 id);
void GXLoadNrmMtxImm(Mtx mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXLoadTexMtxImm(const Mtx mtx, u32 id, s32 type);
void __GXSetViewport(void);
void GXSetViewportJitter(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ, u32 field);
void GXSetViewport(f32 left, f32 top, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
void GXSetScissorBoxOffset(s32 x, s32 y);
void GXSetClipMode(s32 mode);
void __GXSetMatrixIndex(GXAttr index);

#ifdef __cplusplus
}
#endif

#endif
