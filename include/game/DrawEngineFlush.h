#ifndef GAME_DRAWENGINEFLUSH_H
#define GAME_DRAWENGINEFLUSH_H

#include <dolphin/types.h>

/* See src/game/DrawEngineFlush.c's own top comment for the full
 * pending-render-state field-by-field breakdown. */

/* TEV-stage record (lbl_8029A810+0x6F4, stride sizeof(this), 16 stages,
 * GX_MAX_TEVSTAGE) - field layout confirmed via MaybeFlushChannelState's
 * own GXSetTevColorOp/ColorIn/AlphaOp/AlphaIn/Order/KColorSel/KAlphaSel/
 * SwapMode/Indirect call sites. */
typedef struct TevIndirectRecord {
    u8 format;    /* GXIndTexFormat */
    u8 bias;      /* GXIndTexBiasSel */
    u8 mtxId;     /* GXIndTexMtxID */
    u8 sWrap;     /* GXIndTexWrap */
    u8 tWrap;     /* GXIndTexWrap */
    u8 doAddPrev; /* GXBool */
    u8 isIndLOD;  /* GXBool */
    u8 alphaSel;  /* GXIndTexAlphaSel */
} TevIndirectRecord;

typedef struct TevStageRecord {
    u8 terminator;    /* +0x0 - the flush loop stops (real stage count reached) once this == 1 */
    u8 colorOp;       /* +0x1 GXTevOp */
    u8 colorBias;     /* +0x2 GXTevBias */
    u8 colorScale;    /* +0x3 GXTevScale */
    u8 colorClamp;    /* +0x4 GXBool */
    u8 colorOutReg;   /* +0x5 GXTevRegID */
    u8 colorInA;      /* +0x6 GXTevColorArg */
    u8 colorInB;      /* +0x7 */
    u8 colorInC;      /* +0x8 */
    u8 colorInD;      /* +0x9 */
    u8 pad0A;         /* +0xA - real gap, confirmed via disasm (alphaOp starts at +0xB not +0xA) */
    u8 alphaOp;       /* +0xB GXTevOp */
    u8 alphaBias;     /* +0xC GXTevBias */
    u8 alphaScale;    /* +0xD GXTevScale */
    u8 alphaClamp;    /* +0xE GXBool */
    u8 alphaOutReg;   /* +0xF GXTevRegID */
    u8 alphaInA;      /* +0x10 GXTevAlphaArg */
    u8 alphaInB;      /* +0x11 */
    u8 alphaInC;      /* +0x12 */
    u8 alphaInD;      /* +0x13 */
    u8 dirty;         /* +0x14 - bits 1/2/4/8/0x10/0x20/0x40/0x80, see MaybeFlushChannelState's own comment */
    u8 texCoord;      /* +0x15 GXTexCoordID */
    u8 texMap;        /* +0x16 GXTexMapID */
    u8 channel;       /* +0x17 GXChannelID - ALSO fed into MaybeFlushChannelState's own channel-type-mask switch (case 4 / 1,3,5) */
    u8 indMaskA;      /* +0x18 - ANDed with indMaskB to get the active indirect count for this stage */
    u8 indMaskB;      /* +0x19 */
    u8 kColorSel;     /* +0x1A GXTevKColorSel */
    u8 kAlphaSel;     /* +0x1B GXTevKAlphaSel */
    u8 rasSwap;       /* +0x1C GXTevSwapSel */
    u8 texSwap;       /* +0x1D GXTevSwapSel */
    u8 pad1E[2];      /* +0x1E-0x1F */
    TevIndirectRecord indirects[4]; /* +0x20 */
} TevStageRecord;

void MaybeResetTevStage(s32 slot);
void MaybeSetTevStageParam(s32 slot, s32 attr, u8 type, u8 compCnt, u8 compType, u8 frac);
void MaybeFlushChannelState(void);

u32 fn_801305D8(s32 slot, u32 handle);
void fn_80130614(s32 slot, s32 texCacheIndex);
void fn_8013069C(void *list);

#endif
