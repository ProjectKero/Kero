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
    u8 unk3;
    u8 unk4;   /* +0x4 - second mode byte, same shape as type/unk1/unk2 for a 2nd slot pair */
    u8 unk5;   /* +0x5 */
    u8 unk6;   /* +0x6 */
    u8 unk7;
    s16 unk8;  /* +0x8 - signed, >=0 selects an active-texgen path; ALSO the real 2nd param to GetTexCacheEntryPtr's texture lookup */
    u8 padA;
    u8 texGenMode; /* +0xB - hi-nibble dispatch (0x20 no-op / 0 static / 0x10,0x30 reflection), confirmed via BindDrawItemTexture */
    u8 padC;
    u8 wrapS;      /* +0xD - GXInitTexObjWrapMode's own param, confirmed via BindDrawItemTexture */
    u8 wrapT;      /* +0xE */
    u8 magFilt;    /* +0xF - GXInitTexObjLOD's own param, confirmed via BindDrawItemTexture */
    u8 minFilt;    /* +0x10 */
    u8 unk11;      /* +0x11 - 1 by default */
    u8 maxAniso;   /* +0x12 - GXInitTexObjLOD's real maxAniso arg. Was mislabeled `lodBias` - BindDrawItemTexture's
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

/* A GXColor that code also moves around as one packed word. */
typedef union PackedColor {
    u32 packed;
    GXColor rgba;
} PackedColor;

/* A texture's draw setup: how to configure the TEV and channels, then a
 * list of per-texture-map items (a text-texture binding). */
typedef struct DrawItemList {
    PackedColor defaultChanColor; /* 0x00 - SetChannelParams' material color default */
    s32 unk04;                    /* 0x04 - set to -1 when a texture fade starts (FlushTextureCacheEntry) */
    u8 pad08[4];
    PackedColor color0C;          /* 0x0C */
    u8 pad10[4];
    f32 transparency;             /* 0x14 - 0 opaque; sets both colors' alpha */
    u32 unk18;                    /* 0x18 - fed to SetRenderOption(0x3C, ...) (tevColorCache[0]) when any item's slot 2/6 field == 3 */
    u16 unk1C;                    /* 0x1C - flags, tested against 0x10/0x20/0x400/0x800/0x1000/0x1800 */
    u8 itemCount;                 /* 0x1E */
    u8 blendFactors;              /* 0x1F - packed nibbles: >>4 = blendSrcFactor default, &0xF = blendDstFactor default */
    DrawItemRecord *items;        /* 0x20 */
} DrawItemList;

/* The scratch copy of a draw item list that callbacks such as PreDrawActorCode33
 * modify before selecting it. */
typedef struct ScratchDrawItemList {
    DrawItemList list;
    u8 pad24[4];
} ScratchDrawItemList;

extern ScratchDrawItemList g_scratchDrawItemList;

/* A DrawItemList without its items pointer: the part a DrawItemListDesc
 * shares with it. */
#define DRAW_ITEM_LIST_HEADER_SIZE 0x20

/* The flattened form of a one-item DrawItemList that callers build and
 * AppendTextureCacheEntryIndex stores: the list header with its record
 * inline instead of behind the `items` pointer. */
typedef struct DrawItemListDesc {
    PackedColor defaultChanColor;  /* 0x00 */
    u8 pad04[8];
    PackedColor color0C;           /* 0x0C */
    u8 pad10[4];
    f32 transparency;              /* 0x14 */
    u32 unk18;                     /* 0x18 */
    u16 flags;                     /* 0x1C - DrawItemList.unk1C */
    u8 itemCount;                  /* 0x1E */
    u8 blendFactors;               /* 0x1F */
    DrawItemRecord item;           /* 0x20 */
} DrawItemListDesc;

/* The binding the text renderer draws the font with; its item's texture
 * is set to font atlas 0's texture. */
extern DrawItemListDesc g_fontBindingDesc;

/* The text-texture binding table (g_renderState.texBindingCache): the
 * DrawItemLists plus a shared pool their items are allocated from. */
typedef struct TexBindingCache {
    s32 capacity;             /* 0x00 */
    s32 count;                /* 0x04 */
    s32 recordCapacity;       /* 0x08 - four records per entry */
    s32 recordCount;          /* 0x0C - pool records handed out */
    DrawItemRecord *records;  /* 0x10 */
    DrawItemList entries[1];  /* 0x14 - really `capacity` entries */
} TexBindingCache;

s32 AppendTextureCacheEntryIndex(TexBindingCache *cache, DrawItemListDesc *desc);
DrawItemList *AppendTextureCacheEntry(TexBindingCache *cache, DrawItemListDesc *desc);
void ClearTexBindingCache(TexBindingCache *cache);
TexBindingCache *AllocTexBindingCache(s32 capacity);



void InitDrawItemRecord(DrawItemRecord *record);
void ApplyDrawItemList(RenderState *rs, DrawItemList *list);
s32 BindDrawItemTexture(RenderState *rs, s32 itemIndex, DrawItemRecord *item, s32 texSlot, DrawItemList *list);

#endif
