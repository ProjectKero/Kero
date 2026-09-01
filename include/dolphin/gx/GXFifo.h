#ifndef _DOLPHIN_GXFIFO_H
#define _DOLPHIN_GXFIFO_H

#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef u8 GXBool;
#define GX_TRUE ((GXBool)1)
#define GX_FALSE ((GXBool)0)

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

#define GX_BITFIELD(field, pos, size, value) (__rlwimi((field), (value), 31 - (pos) - (size) + 1, (pos), (pos) + (size) - 1))
#define GX_BITFIELD_SET(field, pos, size, value) ((field) = GX_BITFIELD(field, pos, size, value))
#define GX_SET_REG(reg, x, st, end) GX_BITFIELD_SET((reg), (st), ((end) - (st) + 1), (x))
#define GX_BITFIELD_TRUNC(field, pos, size, value) (__rlwimi((field), (value), 0, (pos), (pos) + (size) - 1))
#define GX_SET_TRUNC(reg, x, st, end) GX_BITFIELD_TRUNC((reg), (st), ((end) - (st) + 1), (x))
#define GX_BITGET(field, pos, size) (((field) >> (31 - (pos) - (size) + 1)) & ((1 << (size)) - 1))
#define GX_GET_REG(reg, st, end) GX_BITGET((reg), (st), ((end) - (st) + 1))

#define GX_FIFO_CMD_LOAD_BP_REG 0x61
#define GX_FIFO_CMD_LOAD_CP_REG 0x08
#define GX_FIFO_CMD_LOAD_XF_REG 0x10

#define GX_BP_LOAD_REG(data)         \
    do {                             \
        GXWGFifo.s8 = GX_FIFO_CMD_LOAD_BP_REG; \
        GXWGFifo.s32 = (data);       \
    } while (0)

#define GX_CP_LOAD_REG(addr, data)          \
    do {                                     \
        GXWGFifo.s8 = GX_FIFO_CMD_LOAD_CP_REG; \
        GXWGFifo.s8 = (addr);               \
        GXWGFifo.s32 = (data);              \
    } while (0)

#define GX_XF_LOAD_REG_HDR(addr)            \
    do {                                     \
        GXWGFifo.s8 = GX_FIFO_CMD_LOAD_XF_REG; \
        GXWGFifo.s32 = (addr);              \
    } while (0)

#define GX_XF_LOAD_REG(addr, data) \
    do {                            \
        GX_XF_LOAD_REG_HDR(addr);  \
        GXWGFifo.s32 = (data);     \
    } while (0)

#define GX_XF_LOAD_REGS(size, addr)    \
    {                                  \
        u32 cmd = (size) << 16 | (addr); \
        GX_XF_LOAD_REG_HDR(cmd);       \
    }

#define GX_WRITE_U8(val) (GXWGFifo.u8 = (val))
#define GX_WRITE_U16(val) (GXWGFifo.u16 = (val))
#define GX_WRITE_U32(val) (GXWGFifo.u32 = (u32)(val))
#define GX_WRITE_F32(val) (GXWGFifo.f32 = (f32)(val))

#define GX_CP_REG_VCD_LO 0x50
#define GX_CP_REG_VCD_HI 0x60
#define GX_XF_REG_INVERTEXSPEC 0x1008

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
