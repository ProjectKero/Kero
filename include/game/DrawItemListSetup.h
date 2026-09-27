#ifndef _GAME_DRAWITEMLISTSETUP
#define _GAME_DRAWITEMLISTSETUP

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

/* One item in a DrawItemList's items array - real field layout only
 * partially confirmed (this function only reads the fields below; the
 * ~0xE-byte gap and remaining tail are unconfirmed). */
typedef struct DrawItemRecord {
    u8 type;   /* +0x0 - 0x16 selects the indirect-texture-matrix path below; 0 vs nonzero also branches the slot color setup */
    u8 unk1;   /* +0x1 - src blend-ish factor slot A when type != 0 */
    u8 unk2;   /* +0x2 - dst blend-ish factor slot A when type != 0 */
    u8 pad3;
    u8 unk4;   /* +0x4 - second mode byte, same shape as type/unk1/unk2 for a 2nd slot pair */
    u8 unk5;   /* +0x5 */
    u8 unk6;   /* +0x6 */
    u8 pad7;
    s16 unk8;  /* +0x8 - signed, >=0 selects an active-texgen path; ALSO the real 2nd param to GetTexCacheEntryPtr's texture lookup */
    u8 padA;
    u8 texGenMode; /* +0xB - hi-nibble dispatch (0x20 no-op / 0 static / 0x10,0x30 reflection), confirmed via fn_8013148C */
    u8 padC;
    u8 wrapS;      /* +0xD - GXInitTexObjWrapMode's own param, confirmed via fn_8013148C */
    u8 wrapT;      /* +0xE */
    u8 magFilt;    /* +0xF - GXInitTexObjLOD's own param, confirmed via fn_8013148C */
    u8 minFilt;    /* +0x10 */
    u8 unk11;      /* +0x11 - 1 by default */
    u8 maxAniso;   /* +0x12 - GXInitTexObjLOD's real maxAniso arg. Was mislabeled `lodBias` - fn_8013148C's
                    * GXInitTexObjLOD call site had swapped this field with `lodBias` below (args 4-6 vs
                    * 7-9 were passed as two whole swapped groups) - a real bug, confirmed and fixed via
                    * ground-truth disasm at the real call site (0x801315a0-0x801315b8): retail loads
                    * `lfs f1,0x14(item)`/`lfs f2,0x18(tex)`.../`lbz r8,0x12(item)` in that exact order,
                    * not the field order this file previously used. */
    u8 pad13;
    f32 lodBias;   /* +0x14 - GXInitTexObjLOD's real (float) lodBias arg. Was mislabeled `lodParam` - see
                    * `maxAniso` above for the real call-site evidence. */
    f32 unk18; /* +0x18 - indirect-texture-matrix source data (see the type==0x16 path below) */
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} DrawItemRecord; /* 0x28 bytes */

/* The flattened form of a one-item DrawItemList that callers build and
 * AppendTextureCacheEntryIndex stores as a binding: the list header with
 * its record inline instead of behind the `items` pointer. */
typedef struct DrawItemListDesc {
    u32 defaultChanColor;  /* 0x00 */
    u8 pad04[0x18];
    u16 flags;             /* 0x1C - DrawItemList.unk1C */
    u8 itemCount;          /* 0x1E */
    u8 blendFactors;       /* 0x1F */
    DrawItemRecord item;   /* 0x20 */
} DrawItemListDesc;

/* Opaque forward declaration - real definition is game/DrawItemListSetup.c's
 * own local DrawItemList (only a pointer to it is needed here). */
typedef struct DrawItemList DrawItemList;

void InitDrawItemRecord(DrawItemRecord *record);
void fn_80130930(RenderState *rs, DrawItemList *list);
s32 fn_8013148C(RenderState *rs, s32 itemIndex, DrawItemRecord *item, s16 texGenId, DrawItemList *list);

#endif
