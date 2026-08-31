#ifndef GXINIT_H
#define GXINIT_H

#include <dolphin/types.h>

/* Kero's GXData layout matches the real SDK's (confirmed against tww's
 * dolphin/gx/GXInit.h) for every field checked so far - vNumNot/bpSentNot/
 * vNum/vLim at 0x0-0x6, vcdLo/vcdHi/vatA/vatB/vatC/indexBase/indexStride at
 * 0x14-0xA8, genMode at 0x204, inDispList/dlSaveContext/dirtyVAT at
 * 0x5A9-0x5AB - but this build's struct is larger overall (dirtyState
 * confirmed at 0x5AC here vs 0x4F4 in tww), so only fields actually
 * confirmed via Kero's own disasm are named; everything else is padding. */
typedef struct GXData {
    u16 vNumNot;    /* 0x000 */
    u16 bpSentNot;  /* 0x002 */
    u16 vNum;       /* 0x004 */
    u16 vLim;       /* 0x006 */
    u8 pad008[0x14 - 0x8];
    u32 vcdLo;      /* 0x014 */
    u32 vcdHi;      /* 0x018 */
    u32 vatA[8];    /* 0x01C */
    u32 vatB[8];    /* 0x03C */
    u32 vatC[8];    /* 0x05C */
    u8 pad07C[0x80 - 0x7C];
    u32 matIdxA;    /* 0x080 */
    u32 matIdxB;    /* 0x084 */
    u32 indexBase[4];   /* 0x088 */
    u32 indexStride[4]; /* 0x098 */
    u8 pad0A8[0x204 - 0xA8];
    u32 genMode;    /* 0x204 */
    u8 pad208[0x4D4 - 0x208];
    u8 unk4D4;      /* 0x4D4 */
    u8 unk4D5;      /* 0x4D5 */
    u8 pad4D6[0x5A9 - 0x4D6];
    u8 inDispList;  /* 0x5A9 */
    u8 dlSaveContext; /* 0x5AA */
    u8 dirtyVAT;    /* 0x5AB */
    u32 dirtyState; /* 0x5AC */
} GXData;

extern GXData* __GXData;

void GXSetDrawSync(u16 token);
void GXDrawDone(void);

#endif /* GXINIT_H */
