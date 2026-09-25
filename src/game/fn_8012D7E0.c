#include <dolphin/types.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXGet.h>
#include <string.h>
#include "game/fn_8012D7E0.h"
#include "game/fn_8012D560.h"
#include "game/InitCounterState.h"

/* The 0x40-byte-stride message/glyph texture cache reached via
 * `*(void**)(lbl_8029A810 + 0x116C)` (the same base game/GetTexCacheEntryPtr.c
 * documents - 0x40-byte stride, +8 field offset). lbl_8029A810 is the
 * shared MessageChannelParams blob (see game/MessageChannelParams.c's own
 * extern comment). */
extern u8 lbl_8029A810[0x1420];

/* Pooled sdata2 constants this function's own disasm loads directly
 * (lfs f0, 0xB508(r2) / lfd f1, 0xB510(r2) - plain sdata2 constant loads,
 * NOT table-indexed despite the auto-.s's @sda21(r0) display). Kept as
 * volatile so the compiler reproduces the real load+fmuls/fsubs sequence
 * instead of constant-folding the 16.0 - 16.5 arithmetic away. */
extern const f32 lbl_8029FDA8;
extern const f64 lbl_8029FDB0;

/* The 0x30-byte game-side texture descriptor `entry->0` points at: the same
 * width/height/format/mips front as the cache slot, a source size word, and
 * the raw image data at +0x20. */
typedef struct SrcTexObj {
    u16 width;    /* 0x0 */
    u16 height;   /* 0x2 */
    u8 format;    /* 0x4 */
    u8 mips;      /* 0x5 */
    u16 flags;    /* 0x6 */
    s32 size;     /* 0x8 */
    u8 pad10[0x18];
    void *data;   /* 0x20 - image data, DCFlushRange'd */
} SrcTexObj;

/* One 0x40-byte cache slot: a 0x10-byte game front (width/height/format/
 * mips/flags/size/image ptr) followed by the opaque GXTexObj (u32[8]) the
 * slot's own disasm addresses as `slot + 0x20`. The GXTexObj's own field
 * offsets (confirmed via the slot's own lbz/lhz/lfs accesses and the
 * project's landed GXGetTexObjLODAll body) are: scaleLod 0x14, biasLod
 * 0x18, maxLod 0x1C, texelAspect 0x20, clampS 0x21, clampT 0x22, wrapS
 * 0x23, wrapT 0x24, imageFmt 0x25, mipMap 0x26, width 0x28, height 0x2A,
 * image_ptr 0x2C. */
/* One 0x40-byte cache slot. The 0x20-byte front holds the game-side
 * descriptor (width/height/format/mips/flags/size/image ptr) followed by a
 * shadow copy of the LOD/filter params (f10-f1C) that the slot's own disasm
 * writes after GXGetTexObjLODAll and reads back for GXInitTexObjLOD. The
 * opaque GXTexObj (u32[8]) sits at 0x20. NOTE: the source `flags` low byte is
 * stored to 0xB - the low byte of `size` - so there is no separate field there. */
/* The 0x8 word is a bitfield: an 8-bit high byte (preserved) over a 24-bit
 * low field. Retail writes the low field with a single `rlwimi r0, r4, 8, 0,
 * 0x17` = `(word & 0xFF000000) | ((src->size << 8) & 0x00FFFFFF)` - the
 * signature MWCC emits for a 24-bit bitfield assigned `x << 8`. A plain
 * `(word & 0xFF000000) | (src->size << 8)` decomposes into rlwinm+slwi+or
 * instead, so the bitfield spelling is what reproduces the retail byte. */
/* NOTE field order: MWCC lays out bitfields low-end-first, so `lo` must be
 * declared first to occupy bits 0-23 (the low 24 bits). That geometry is what
 * makes `lo = src->size << 8` emit retail's `rlwimi rD, rA, 8, 0, 0x17`
 * (24-bit mask at bit 0, source shifted 8). Reversing the order puts `lo` at
 * bits 8-31 and emits `rlwimi ..., 0, 8, 0x1f` instead. */
typedef struct SizeWord {
    u32 lo : 24;   /* bits 0-23  - = (src->size << 8) & 0xFFFFFF */
    u32 top : 8;   /* bits 24-31 - preserved */
} SizeWord;

typedef struct TexCacheSlot {
    u16 width;        /* 0x0 */
    u16 height;       /* 0x2 */
    u8 format;        /* 0x4 */
    u8 mips;          /* 0x5 */
    u8 flags;         /* 0x6 */
    u8 unk7;          /* 0x7 */
    SizeWord size;    /* 0x8 */
    void *data;       /* 0xC - image data */
    u8 f10;           /* 0x10 - minFilt */
    u8 f11;           /* 0x11 - magFilt */
    u8 f12;           /* 0x12 - maxAniso */
    u8 f13;           /* 0x13 - biasClamp */
    f32 f14;          /* 0x14 - minLod */
    f32 f18;          /* 0x18 - maxLod */
    f32 f1C;          /* 0x1C - lodBias */
    GXTexObj tex;     /* 0x20 */
} TexCacheSlot;      /* 0x40 bytes */

typedef struct TexCacheHeader {
    s32 count;        /* 0x0 */
    s32 insertIdx;    /* 0x4 */
    TexCacheSlot slots[1]; /* 0x8, 0x40-byte stride */
} TexCacheHeader;

/* The 0x48-byte per-call texture-setup buffer this function's a!=0 path
 * builds: a zeroed base, MaybeInitCounterState at +0x20 (that helper's own
 * 0x28-byte shape, see game/InitCounterState.c), the flag pair, and a
 * s16 copy of the freshly-resolved handle at +0x54. */
typedef struct TexSetupBuf {
    u8 base[0x20];
    u8 counter[0x28]; /* 0x20 - MaybeInitCounterState's own 0x28-byte struct */
    u16 flags;        /* 0x48 - |= (b | 0x142) */
    u8 flag2;         /* 0x4A - = 1 */
    u8 pad4B;
    s16 handle;       /* 0x54 - (s16) entry->handle */
} TexSetupBuf;       /* 0x58 bytes; the 0x48 memset covers base+counter */

/**
 * @note Address: 0x8012D7E0
 * @note Size: 0x250
 * @note Match: NonMatching - faithful port, 0x230 vs 0x250 (register-alloc /
 *              instruction-scheduling tiebreak residual; see below).
 *
 * Message/glyph texture-cache entry resolution: looks `entry->0`'s texture
 * descriptor up in the 0x40-byte-stride cache at lbl_8029A810+0x116C; if a
 * free slot exists (insertIdx < count) it copies the width/height/format/
 * mips/size/image fields in, DCFlushRange's the source data, runs
 * GXInitTexObj + GXGetTexObjLODAll over the slot's own GXTexObj, and (for
 * multi-mip) re-biases the LOD floats, bumping insertIdx and storing the
 * slot index into entry->handle; otherwise entry->handle = -1. If `a` is
 * set it additionally builds the 0x48-byte setup buffer and forwards it to
 * fn_8012D560 (3-arg canonical, see include/game/fn_8012D560.h), storing
 * the result into entry->boundIndex. Called from ~21 real sites (all the
 * Draw-family/message-UI render pass, typically `fn_8012D7E0(entry, 1, 0x430)`).
 *
 * Faithful port - control flow, field offsets, call arguments, and the
 * 0x40-byte slot layout all cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8012D7E0_text.s). One non-obvious shape was
 * nailed exactly: the 0x8 `size` word is a 24-bit C bitfield (declared
 * `lo:24` FIRST so MWCC places it at bits 0-23) whose `lo = src->size << 8`
 * reproduces retail's `rlwimi rD,rA,8,0,0x17` byte-for-byte.
 *
 * NonMatching residual (codegen tiebreak, NOT a logic bug): retail
 * allocates src->r28 / slot->r30 where this port gets r30/r28; it uses one
 * `rlwimi` where this emits `clrlwi` for the `flags &= 0xF` fiddle; it
 * interleaves the field load/stores in a different order; and the multi-mip
 * bias arithmetic (retail loads a double whose low word is fiddled by a
 * separate store, then fsubs the 16.5 sdata2 constant) is not reproduced
 * byte-exact by the plain `16.0f - (f32)*vHalf16` spelling here. Net 140 vs
 * 148 insns (0x230 vs 0x250). Needs the permuter to close the gap before it
 * can flip to Matching.
 */
void fn_8012D7E0(void *entry, s32 a, s32 b) {
    TexCacheHeader *cache = *(TexCacheHeader **) (lbl_8029A810 + 0x116C);
    SrcTexObj *src = *(SrcTexObj **) entry;
    u8 *data = (u8 *) src + 0x20;
    s32 result;

    if (cache->insertIdx < cache->count) {
        TexCacheSlot *slot = &cache->slots[cache->insertIdx];
        GXTexFilter minFilt, magFilt;
        f32 minLod, maxLod, lodBias;
        u8 biasClamp, doEdgeLod;
        GXAnisotropy maxAniso;

        slot->width = src->width;
        slot->height = src->height;
        slot->format = src->format;
        slot->mips = src->mips;
        slot->size.lo = src->size << 8;
        ((u8 *) &slot->size)[3] = (u8) src->flags;
        slot->data = data;
        slot->flags &= 0xF;
        if (!(src->flags & 0x8000)) {
            slot->mips = 1;
        }

        DCFlushRange(data, src->size);

        GXInitTexObj(&slot->tex, data, src->width, src->height,
                     (GXTexFmt) src->format, 0, 0, (slot->mips == 0));

        GXGetTexObjLODAll(&slot->tex, &minFilt, &magFilt, &minLod, &maxLod,
                          &lodBias, &biasClamp, &doEdgeLod, &maxAniso);

        /* Copy-back exactly as the retail disasm does it: the two filter
         * words and the anisotropy word are lwz+stb (low byte only), the
         * three LOD floats are full stfs, the two clamps are lbz+stb. All
         * land in the slot's 0x10-0x1C front shadow fields, not the GXTexObj. */
        slot->f10 = (u8) minFilt;
        slot->f11 = (u8) magFilt;
        slot->f14 = minLod;
        slot->f18 = maxLod;
        slot->f1C = lodBias;
        slot->f13 = (u8) biasClamp;
        slot->unk7 = (u8) doEdgeLod;
        slot->f12 = (u8) maxAniso;

        if (slot->mips > 1) {
            volatile const f32 *vZero = &lbl_8029FDA8;
            volatile const f64 *vHalf16 = &lbl_8029FDB0;
            f32 sixteen = 16.0f;

            slot->f14 = *vZero;
            slot->f18 = sixteen - (f32) *vHalf16;

            GXInitTexObjLOD(&slot->tex,
                            (GXTexFilter) slot->f10,
                            (GXTexFilter) slot->f11,
                            slot->f14,
                            slot->f18,
                            slot->f1C,
                            (GXBool) slot->f13,
                            (GXBool) slot->unk7,
                            (GXAnisotropy) slot->f12);
        }

        cache->insertIdx++;
        result = cache->insertIdx - 1;
    } else {
        result = -1;
    }

    *(s32 *) ((u8 *) entry + 4) = result;

    if (a != 0) {
        TexSetupBuf buf;

        memset(&buf, 0, 0x48);
        MaybeInitCounterState(&buf.counter);
        buf.flags |= (u16) (b | 0x142);
        buf.flag2 = 1;
        buf.handle = (s16) result;

        *(s32 *) ((u8 *) entry + 8) = (s32) fn_8012D560(
            *(void **) (lbl_8029A810 + 0x1168), &buf, (void *) -1);
    }
}
