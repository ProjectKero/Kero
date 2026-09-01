#ifndef _DOLPHIN_GXFIFO_H
#define _DOLPHIN_GXFIFO_H

#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXTypes.h>
#include <dolphin/gx/GXHardware.h>
#include <dolphin/gx/GXVert.h>

#ifdef __cplusplus
extern "C" {
#endif

/* real struct per the reference decomps' Dolphin/GX/GXFifo.h (size 0x80) */
typedef struct _GXFifoObj {
    u8 padding[0x80];
} GXFifoObj;

/* real struct per the reference decomps; layout confirmed via disasm of
 * GXInitFifoBase (base/end/size/rwDistance offsets match exactly) */
typedef struct _GXFifoObjPriv {
    void *base;          /* 0x00 */
    void *end;            /* 0x04 */
    u32 size;              /* 0x08 */
    u32 highWatermark;     /* 0x0C */
    u32 lowWatermark;      /* 0x10 */
    void *readPtr;         /* 0x14 */
    void *writePtr;        /* 0x18 */
    s32 rwDistance;        /* 0x1C */
    u8 _20[0x60];
} GXFifoObjPriv;

typedef void (*GXBreakPtCallback)(void);

/* real hardware register access, per the reference decomps' GXData.h -
 * __cpReg/__piReg are plain small-data pointer globals (confirmed via
 * disasm of GXSetCPUFifo: sda21-relative load, not a fixed MMIO immediate) */
extern void *__cpReg;
extern void *__piReg;

#define GX_GET_CP_REG(offset) (*(volatile u16 *)((volatile u16 *)(__cpReg) + (offset)))
#define GX_SET_CP_REG(offset, val) (*(volatile u16 *)((volatile u16 *)(__cpReg) + (offset)) = (val))
#define GX_GET_PI_REG(offset) (*(volatile u32 *)((volatile u32 *)(__piReg) + (offset)))
#define GX_SET_PI_REG(offset, val) (*(volatile u32 *)((volatile u32 *)(__piReg) + (offset)) = (val))

/* GX_BITFIELD/GX_BITFIELD_TRUNC/GX_BITGET now come from dolphin/gx/GXTypes.h,
 * and GX_GET_REG/GX_SET_REG/GX_SET_TRUNC/GX_BP_LOAD_REG/GX_CP_LOAD_REG/
 * GX_XF_LOAD_REG_HDR/GX_XF_LOAD_REG/GX_XF_LOAD_REGS from
 * dolphin/gx/GXHardware.h (both real SDK homes, per pikmin2's
 * byte-identical-SDK headers) rather than being re-defined here.
 * GX_FIFO_CMD_LOAD_BP_REG/CP_REG/XF_REG and GX_CP_REG_VCD_LO/HI/
 * GX_XF_REG_INVERTEXSPEC likewise now come from the real dolphin/gx/GXEnum.h
 * enums instead of being re-#defined here. */

#define GX_WRITE_U8(val) (GXWGFifo.u8 = (val))
#define GX_WRITE_U16(val) (GXWGFifo.u16 = (val))
#define GX_WRITE_U32(val) (GXWGFifo.u32 = (u32)(val))
#define GX_WRITE_F32(val) (GXWGFifo.f32 = (f32)(val))

void __GXFifoInit(void);
void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size);
void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr);
void GXInitFifoLimits(GXFifoObj *fifo, u32 highWatermark, u32 lowWatermark);
void GXSetCPUFifo(GXFifoObj *fifo);
void GXSetGPFifo(GXFifoObj *fifo);
void GXSaveCPUFifo(GXFifoObj *fifo);
void __GXSaveCPUFifoAux(GXFifoObj *fifo);
GXFifoObj *GXGetCPUFifo(void);
GXFifoObj *GXGetGPFifo(void);
GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback callback);
void __GXFifoReadEnable(void);
void __GXFifoReadDisable(void);
void __GXFifoLink(u8 link);
void __GXWriteFifoIntEnable(u32 p1, u32 p2);
void __GXWriteFifoIntReset(u32 p1, u32 p2);
void __GXCleanGPFifo(void);

#ifdef __cplusplus
}
#endif

#endif
