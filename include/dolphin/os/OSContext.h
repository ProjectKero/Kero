#ifndef _DOLPHIN_OS_OSCONTEXT
#define _DOLPHIN_OS_OSCONTEXT

#include <dolphin/types.h>

typedef struct OSContext {
    /* 0x000 */ u32 gpr[32];
    /* 0x080 */ u32 cr;
    /* 0x084 */ u32 lr;
    /* 0x088 */ u32 ctr;
    /* 0x08C */ u32 xer;
    /* 0x090 */ f64 fpr[32];
    /* 0x190 */ u32 field_0x190;
    /* 0x194 */ u32 fpscr;
    /* 0x198 */ u32 srr0;
    /* 0x19C */ u32 srr1;
    /* 0x1A0 */ u16 mode;
    /* 0x1A2 */ u16 state;
    /* 0x1A4 */ u32 gqr[8];
    /* 0x1C8 */ f64 ps[32];
} OSContext;

#define OS_CONTEXT_STATE_FPSAVED 0x01 /* real SDK value, verbatim (pikmin2 OS/OSContext.h) */

extern OSContext* OS_PHYSICAL_CONTEXT AT_ADDRESS(0x800000C0);
extern OSContext* OS_CURRENT_CONTEXT AT_ADDRESS(0x800000D4);
extern OSContext* OS_CURRENT_FPU_CONTEXT AT_ADDRESS(0x800000D8);

void OSSaveFPUContext(OSContext* context);
void OSSetCurrentContext(OSContext* context);
OSContext* OSGetCurrentContext(void);
u32 OSSaveContext(OSContext* context);
void OSLoadContext(OSContext* context);
u8* OSGetStackPointer(void);
u32 OSSwitchFiber(u32 pc, u32 newsp);
void OSClearContext(OSContext* context);
void OSInitContext(OSContext* context, u32 srr0, u32 stack);
void OSDumpContext(OSContext* context);
void __OSContextInit(void);

#endif
