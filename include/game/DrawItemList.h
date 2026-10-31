#ifndef GAME_DRAWITEMLIST_H
#define GAME_DRAWITEMLIST_H

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

/* One item in a DrawItemList's items array: one TEV stage's color and
 * alpha presets and input remaps (SetSlotOption), and the texture object
 * settings of the texture it samples, if any. */
typedef struct DrawItemRecord {
    u8 type;   /* +0x0 - the stage's color preset (0 = the default texture-times-color stage); 0x16 instead makes it an indirect-texture item, see indMtx00 */
    u8 colorRemapTex;   /* +0x1 - SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, when type != 0 */
    u8 colorRemapPrev;  /* +0x2 - SLOT_OPTION_REMAP_COLOR_CPREV_APREV, when type != 0 */
    u8 unused03;        /* +0x3 - 1 in g_fontBindingDesc; never read */
    u8 alphaPreset;     /* +0x4 - the stage's alpha preset, 0 for the default */
    u8 alphaRemapTex;   /* +0x5 - SLOT_OPTION_REMAP_ALPHA_TEXA, when alphaPreset != 0 */
    u8 alphaRemapPrev;  /* +0x6 - SLOT_OPTION_REMAP_ALPHA_APREV, when alphaPreset != 0 */
    u8 unused07;        /* +0x7 - 1 in g_fontBindingDesc; never read */
    s16 texIndex;  /* +0x8 - the texture's g_renderState.texObjCache index; negative for an untextured stage */
    u8 padA;
    u8 texGenMode; /* +0xB - hi-nibble dispatch (0x20 no-op / 0 static / 0x10,0x30 reflection), see BindDrawItemTexture */
    u8 padC;
    u8 wrapS;      /* +0xD - GXInitTexObjWrapMode's wrapS */
    u8 wrapT;      /* +0xE */
    u8 magFilt;    /* +0xF - GXInitTexObjLOD's magFilt */
    u8 minFilt;    /* +0x10 */
    u8 unused11;   /* +0x11 - 1 by default, 0 for the sky dome; never read (probably the LOD bias clamp) */
    u8 maxAniso;   /* +0x12 - GXInitTexObjLOD's maxAniso */
    f32 lodBias;   /* +0x14 - GXInitTexObjLOD's lodBias */
    f32 indMtx00;  /* +0x18 - an indirect-texture item's 2x2 offset matrix (type 0x16): [0][0] */
    f32 indMtx10;  /* +0x1C - [1][0] */
    f32 indMtx01;  /* +0x20 - [0][1] */
    f32 indMtx11;  /* +0x24 - [1][1], stored negated */
} DrawItemRecord; /* 0x28 bytes */

/* A GXColor that code also moves around as one packed word. */
typedef union PackedColor {
    u32 packed;
    GXColor rgba;
} PackedColor;

/* DrawItemList.flags */
#define DRAW_ITEM_LIST_FLAG_UNUSED_02 0x2   /* set by the setup helpers; nothing tests it */
#define DRAW_ITEM_LIST_FLAG_UNUSED_08 0x8
#define DRAW_ITEM_LIST_FLAG_UNUSED_40 0x40
#define DRAW_ITEM_LIST_FLAG_UNUSED_100 0x100
#define DRAW_ITEM_LIST_FLAG_BLEND 0x10           /* blend */
#define DRAW_ITEM_LIST_FLAG_ALPHA_TEST 0x20      /* alpha test */
#define DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE 0x400 /* with the colour sources clear, the stage alpha comes from defaultChanColor too */
#define DRAW_ITEM_LIST_FLAG_COLOR_SOURCE_A 0x800 /* with COLOR_SOURCE_B, the stage material comes from the vertices when either is set */
#define DRAW_ITEM_LIST_FLAG_COLOR_SOURCE_B 0x1000
#define DRAW_ITEM_LIST_FLAG_REFLECTION_TILT 0x2000 /* tilts the reflection texgen */

/* A texture's draw setup: how to configure the TEV and channels, then a
 * list of per-texture-map items (a text-texture binding). */
typedef struct DrawItemList {
    PackedColor defaultChanColor; /* 0x00 - SetChannelParams' material color default */
    s32 unused04;                 /* 0x04 - set to -1 whenever a texture fade changes the alpha; never read */
    u8 pad08[4];
    PackedColor color0C;          /* 0x0C */
    u8 pad10[4];
    f32 transparency;             /* 0x14 - 0 opaque; sets both colors' alpha */
    PackedColor tevColor0;        /* 0x18 - fed to SetRenderOption(0x3C, ...) (tevColorCache[0]) when any item's remap field is 3 */
    u16 flags;                    /* 0x1C - 0x10 blend, 0x20 alpha test, 0x2000 tilts the reflection texgen; while 0x1800 (color) and 0x400 (alpha) are clear the stage material comes from defaultChanColor */
    u8 itemCount;                 /* 0x1E */
    u8 blendFactors;              /* 0x1F - packed nibbles: >>4 = blendSrcFactor default, &0xF = blendDstFactor default */
    DrawItemRecord *items;        /* 0x20 */
} DrawItemList;

/* A DrawItemList without its items pointer: the part a DrawItemListDesc
 * shares with it. */
#define DRAW_ITEM_LIST_HEADER_SIZE 0x20

/* The flattened form of a one-item DrawItemList that callers build and
 * AppendTextureCacheEntryIndex stores: the list header with its record
 * inline instead of behind the `items` pointer. */
typedef struct DrawItemListDesc {
    PackedColor defaultChanColor;  /* 0x00 */
    s32 unused04;                  /* 0x04 */
    u8 pad08[4];
    PackedColor color0C;           /* 0x0C */
    u8 pad10[4];
    f32 transparency;              /* 0x14 */
    PackedColor tevColor0;         /* 0x18 */
    u16 flags;                     /* 0x1C */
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

#endif
