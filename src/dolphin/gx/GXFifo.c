#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>

/* real globals per the reference decomps' Dolphin/gx/GXFifo.c - NOT static:
 * the not-yet-ported GXCPInterruptHandler (fn_800EA658) also references
 * these, so a static/local-binding symbol would break that region's link
 * (same lesson as gTRKFramingState, see kero_pikmin2_port_worklist memory).
 * __cpReg/__piReg are already-confirmed real symbols (0x8029C4B0/0x8029C4B4)
 * from earlier work, still living in an unclaimed retail bss blob - declared
 * extern here rather than defined, since nothing in src/ owns that range yet. */
GXFifoObj *CPUFifo;
GXFifoObj *GPFifo;
OSThread *__GXCurrentThread;
u8 CPGPLinked;
BOOL GXOverflowSuspendInProgress;
GXBreakPtCallback BreakPointCB;

void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size) {
    GXFifoObjPriv *pFifo = (GXFifoObjPriv *)fifo;
    pFifo->base = base;
    pFifo->end = (void *)((u32)base + size - 4);
    pFifo->size = size;
    pFifo->rwDistance = 0;
    GXInitFifoLimits(fifo, size - 0x4000, OSRoundDown32B(size / 2));
    GXInitFifoPtrs(fifo, base, base);
}

void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr) {
    GXFifoObjPriv *pFifo = (GXFifoObjPriv *)fifo;
    int interrupts = OSDisableInterrupts();
    pFifo->readPtr = readPtr;
    pFifo->writePtr = writePtr;
    pFifo->rwDistance = (u32)writePtr - (u32)readPtr;
    if (pFifo->rwDistance < 0) {
        pFifo->rwDistance += pFifo->size;
    }
    OSRestoreInterrupts(interrupts);
}

void GXInitFifoLimits(GXFifoObj *fifo, u32 highWatermark, u32 lowWatermark) {
    GXFifoObjPriv *pFifo = (GXFifoObjPriv *)fifo;
    pFifo->highWatermark = highWatermark;
    pFifo->lowWatermark = lowWatermark;
}

void GXSetCPUFifo(GXFifoObj *fifo) {
    BOOL interrupts;
    interrupts = OSDisableInterrupts();

    CPUFifo = fifo;

    if (fifo == GPFifo) {
        u32 reg;
        GX_SET_PI_REG(3, (u32)((GXFifoObjPriv *)fifo)->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)((GXFifoObjPriv *)fifo)->end & 0x3FFFFFFF);
        reg = 0;
        GX_SET_REG(reg, (u32)((GXFifoObjPriv *)fifo)->writePtr >> 5, 6, 26);
        GX_SET_REG(reg, 0, 5, 5);
        GX_SET_PI_REG(5, reg);

        CPGPLinked = GX_TRUE;

        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        u32 reg;
        if (CPGPLinked) {
            __GXFifoLink(0);
            CPGPLinked = GX_FALSE;
        }
        __GXWriteFifoIntEnable(0, 0);

        GX_SET_PI_REG(3, (u32)((GXFifoObjPriv *)fifo)->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)((GXFifoObjPriv *)fifo)->end & 0x3FFFFFFF);
        reg = 0;
        GX_SET_REG(reg, (u32)((GXFifoObjPriv *)fifo)->writePtr >> 5, 6, 26);
        GX_SET_REG(reg, 0, 5, 5);
        GX_SET_PI_REG(5, reg);
    }

    PPCSync();

    OSRestoreInterrupts(interrupts);
}

void GXSetGPFifo(GXFifoObj *fifo) {
    GXFifoObjPriv *pFifo = (GXFifoObjPriv *)fifo;
    int interrupts = OSDisableInterrupts();
    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);
    GPFifo = fifo;
    GX_SET_CP_REG(16, (u16)pFifo->base);
    GX_SET_CP_REG(18, (u16)pFifo->end);
    GX_SET_CP_REG(24, (u16)pFifo->rwDistance);
    GX_SET_CP_REG(26, (u16)pFifo->writePtr);
    GX_SET_CP_REG(28, (u16)pFifo->readPtr);
    GX_SET_CP_REG(20, (u16)pFifo->highWatermark);
    GX_SET_CP_REG(22, (u16)pFifo->lowWatermark);

    GX_SET_CP_REG(17, ((u32)pFifo->base & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(19, ((u32)pFifo->end & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(25, (pFifo->rwDistance) >> 16);
    GX_SET_CP_REG(27, ((u32)pFifo->writePtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(29, ((u32)pFifo->readPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(21, (pFifo->highWatermark) >> 16);
    GX_SET_CP_REG(23, (pFifo->lowWatermark) >> 16);

    PPCSync();

    if (CPUFifo == GPFifo) {
        CPGPLinked = 1;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        CPGPLinked = 0;
        __GXWriteFifoIntEnable(0, 0);
        __GXFifoLink(0);
    }
    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(interrupts);
}

GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback cb) {
    GXBreakPtCallback oldCallback = BreakPointCB;
    int interrupts = OSDisableInterrupts();
    BreakPointCB = cb;
    OSRestoreInterrupts(interrupts);
    return oldCallback;
}

extern u32 __GXOverflowCount; /* real dolphin/gx/GXFifo.c static, see game/OSInternalStateGap5.c's own comment for why it's declared there */

/**
 * @note Address: N/A
 * @note Size: 0x50
 *
 * Direct port of pikmin2's real GXFifo.c GXOverflowHandler - no standalone
 * address in pikmin2's own build either (always inlined into
 * GXCPInterruptHandler below, confirmed via that function's own disasm
 * matching this body instruction-for-instruction).
 */
static void GXOverflowHandler(void) {
    __GXOverflowCount += 1;
    __GXWriteFifoIntEnable(0, 1);
    __GXWriteFifoIntReset(1, 0);
    GXOverflowSuspendInProgress = GX_TRUE;
    OSSuspendThread(__GXCurrentThread);
}

/**
 * @note Address: N/A
 * @note Size: 0x44
 *
 * Direct port of pikmin2's real GXFifo.c GXUnderflowHandler - same
 * always-inlined-into-GXCPInterruptHandler class as GXOverflowHandler above.
 */
static void GXUnderflowHandler(void) {
    OSResumeThread(__GXCurrentThread);
    GXOverflowSuspendInProgress = GX_FALSE;
    __GXWriteFifoIntReset(1, 1);
    __GXWriteFifoIntEnable(1, 0);
}

/**
 * @note Address: N/A
 * @note Size: 0x80
 *
 * Direct port of pikmin2's real GXFifo.c GXBreakPointHandler - same
 * always-inlined-into-GXCPInterruptHandler class as the 2 handlers above.
 */
static void GXBreakPointHandler(OSContext *context) {
    OSContext bpContext;
    GX_SET_REG(__GXData->cpEnable, 0, 26, 26);
    GX_SET_CP_REG(1, __GXData->cpEnable);

    if (BreakPointCB) {
        OSClearContext(&bpContext);
        OSSetCurrentContext(&bpContext);
        BreakPointCB();
        OSClearContext(&bpContext);
        OSSetCurrentContext(context);
    }
}

/**
 * @note Address: 0x800EA658
 * @note Size: 0x134
 *
 * Direct port of pikmin2's real GXFifo.c GXCPInterruptHandler - confirmed
 * via direct disasm that retail fully inlines all 3 of GXOverflowHandler/
 * GXUnderflowHandler/GXBreakPointHandler here (matches pikmin2's own build,
 * where all 3 also have no standalone address - "N/A" in pikmin2's own doc
 * comments). Every literal bit position (cpEnable>>3&1, cpStatus>>1&1, etc)
 * and call was read directly off real Kero disasm before being cross-
 * checked against pikmin2's source, not assumed.
 */
void GXCPInterruptHandler(__OSInterrupt interrupt, OSContext *context) {
    __GXData->cpStatus = GX_GET_CP_REG(0);

    if ((__GXData->cpEnable >> 3 & 1) && (__GXData->cpStatus >> 1 & 1)) {
        GXUnderflowHandler();
    }

    if ((__GXData->cpEnable >> 2 & 1) && (__GXData->cpStatus >> 0 & 1)) {
        GXOverflowHandler();
    }

    if ((__GXData->cpEnable >> 5 & 1) && (__GXData->cpStatus >> 4 & 1)) {
        GXBreakPointHandler(context);
    }
}

void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    __GXCurrentThread = OSGetCurrentThread();
    GXOverflowSuspendInProgress = FALSE;
    CPUFifo = NULL;
    GPFifo = NULL;
}

void __GXFifoReadEnable(void) {
    GXData *p = __GXData;
    GX_SET_REG(p->cpEnable, GX_TRUE, 31, 31);
    GX_SET_CP_REG(1, p->cpEnable);
}

void __GXFifoReadDisable(void) {
    GXData *p = __GXData;
    GX_SET_REG(p->cpEnable, GX_FALSE, 31, 31);
    GX_SET_CP_REG(1, p->cpEnable);
}

void __GXFifoLink(u8 link) {
    GXData *p;
    u32 b;
    if (link) {
        b = 1;
    } else {
        b = 0;
    }
    p = __GXData;
    GX_SET_REG(p->cpEnable, b, 27, 27);
    GX_SET_CP_REG(1, p->cpEnable);
}

void __GXWriteFifoIntEnable(u32 p1, u32 p2) {
    GXData *p = __GXData;
    GX_SET_REG(p->cpEnable, p1, 29, 29);
    GX_SET_REG(p->cpEnable, (u8)p2, 28, 28);
    GX_SET_CP_REG(1, p->cpEnable);
}

void __GXWriteFifoIntReset(u32 p1, u32 p2) {
    GXData *p = __GXData;
    GX_SET_REG(p->cpClr, p1, 31, 31);
    GX_SET_REG(p->cpClr, (u8)p2, 30, 30);
    GX_SET_CP_REG(2, p->cpClr);
}

void __GXCleanGPFifo(void) {
    BOOL interrupts;
    GXFifoObjPriv tempObj;
    u32 i, j, k;
    GXFifoObjPriv *gpFifo;
    GXFifoObjPriv *cpuFifo;
    void *tempPtr;

    gpFifo = (GXFifoObjPriv *)GXGetGPFifo();
    if (!gpFifo) {
        return;
    }

    cpuFifo = (GXFifoObjPriv *)GXGetCPUFifo();
    tempPtr = gpFifo->base;

    tempObj = *gpFifo;

    interrupts = OSDisableInterrupts();

    tempObj.readPtr = tempPtr;
    tempObj.writePtr = tempPtr;
    tempObj.rwDistance = 0;
    if (tempObj.rwDistance < 0) {
        tempObj.rwDistance += tempObj.size;
    }

    OSRestoreInterrupts(interrupts);

    GXSetGPFifo((GXFifoObj *)&tempObj);

    if (cpuFifo == gpFifo) {
        GXSetCPUFifo((GXFifoObj *)&tempObj);
    }

    interrupts = OSDisableInterrupts();

    gpFifo->readPtr = tempPtr;
    gpFifo->writePtr = tempPtr;
    gpFifo->rwDistance = 0;

    if (gpFifo->rwDistance < 0) {
        gpFifo->rwDistance += gpFifo->size;
    }
    OSRestoreInterrupts(interrupts);

    GXSetGPFifo((GXFifoObj *)gpFifo);
    if (cpuFifo == gpFifo) {
        GXSetCPUFifo((GXFifoObj *)cpuFifo);
    }
}

GXFifoObj *GXGetCPUFifo(void) {
    return CPUFifo;
}

GXFifoObj *GXGetGPFifo(void) {
    return GPFifo;
}
