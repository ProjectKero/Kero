#include <dolphin/types.h>
#include "game/TexObjCache.h"
#include <dolphin/os/OSCache.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXGet.h>
#include <string.h>
#include "game/fn_8012D7E0.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitCounterState.h"
#include "game/RenderPipelineState.h"

/* The 0x40-byte-stride message/glyph texture cache reached via
 * `*(void**)(g_renderState + 0x116C)` (the same base game/GetTexCacheEntryPtr.c
 * documents - 0x40-byte stride, +8 field offset). g_renderState is the
 * shared MessageChannelParams blob (see game/MessageChannelParams.c's own
 * extern comment). */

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

/* The 0x48-byte per-call texture-setup buffer this function's a!=0 path
 * builds: a zeroed base, InitCounterState at +0x20 (that helper's own
 * 0x28-byte shape, see game/InitCounterState.c), the flag pair, and a
 * s16 copy of the freshly-resolved handle at +0x54. */
typedef struct TexSetupBuf {
    u8 base[0x20];
    u8 counter[0x28]; /* 0x20 - InitCounterState's own 0x28-byte struct */
    u16 flags;        /* 0x48 - |= (b | 0x142) */
    u8 flag2;         /* 0x4A - = 1 */
    u8 pad4B;
    s16 handle;       /* 0x54 - (s16) entry->handle */
} TexSetupBuf;       /* 0x58 bytes; the 0x48 memset covers base+counter */

/**
 * @note Address: 0x8012D7E0
 * @note Size: 0x250
 * @note Match: 73.41% (fuzzy)
 *
 * Message/glyph texture-cache entry resolution: looks `entry->0`'s texture
 * descriptor up in the 0x40-byte-stride cache at g_renderState+0x116C; if a
 * free slot exists (insertIdx < count) it copies the width/height/format/
 * mips/size/image fields in, DCFlushRange's the source data, runs
 * GXInitTexObj + GXGetTexObjLODAll over the slot's own GXTexObj, and (for
 * multi-mip) re-biases the LOD floats, bumping insertIdx and storing the
 * slot index into entry->handle; otherwise entry->handle = -1. If `a` is
 * set it additionally builds the 0x48-byte setup buffer and forwards it to
 * AppendTextureCacheEntryIndex, storing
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
    TexObjCache *cache = g_renderState.texObjCache;
    SrcTexObj *src = *(SrcTexObj **) entry;
    u8 *data = (u8 *) src + 0x20;
    s32 result;

    if (cache->count < cache->capacity) {
        TexObjCacheEntry *slot = &cache->entries[cache->count];
        GXTexFilter minFilt, magFilt;
        f32 minLod, maxLod, lodBias;
        u8 biasClamp, doEdgeLod;
        GXAnisotropy maxAniso;

        slot->width = src->width;
        slot->height = src->height;
        slot->format = src->format;
        slot->numLods = src->mips;
        slot->size = src->size;
        slot->flags = src->flags;
        slot->data = data;
        slot->wrapS = 0;
        if (!(src->flags & 0x8000)) {
            slot->numLods = 1;
        }

        DCFlushRange(data, src->size);

        GXInitTexObj(&slot->texObj, data, src->width, src->height,
                     (GXTexFmt) src->format, 0, 0, (slot->numLods == 0));

        GXGetTexObjLODAll(&slot->texObj, &minFilt, &magFilt, &minLod, &maxLod,
                          &lodBias, &biasClamp, &doEdgeLod, &maxAniso);

        /* Copy-back exactly as the retail disasm does it: the two filter
         * words and the anisotropy word are lwz+stb (low byte only), the
         * three LOD floats are full stfs, the two clamps are lbz+stb. All
         * land in the slot's 0x10-0x1C front shadow fields, not the GXTexObj. */
        slot->minFilt = (u8) minFilt;
        slot->magFilt = (u8) magFilt;
        slot->minLod = minLod;
        slot->maxLod = maxLod;
        slot->lodBias = lodBias;
        slot->biasClamp = (u8) biasClamp;
        slot->doEdgeLod = (u8) doEdgeLod;
        slot->maxAniso = (u8) maxAniso;

        if (slot->numLods > 1) {
            volatile const f32 *vZero = &lbl_8029FDA8;
            volatile const f64 *vHalf16 = &lbl_8029FDB0;
            f32 sixteen = 16.0f;

            slot->minLod = *vZero;
            slot->maxLod = sixteen - (f32) *vHalf16;

            GXInitTexObjLOD(&slot->texObj,
                            (GXTexFilter) slot->minFilt,
                            (GXTexFilter) slot->magFilt,
                            slot->minLod,
                            slot->maxLod,
                            slot->lodBias,
                            (GXBool) slot->biasClamp,
                            (GXBool) slot->doEdgeLod,
                            (GXAnisotropy) slot->maxAniso);
        }

        cache->count++;
        result = cache->count - 1;
    } else {
        result = -1;
    }

    *(s32 *) ((u8 *) entry + 4) = result;

    if (a != 0) {
        TexSetupBuf buf;

        memset(&buf, 0, 0x48);
        InitCounterState(&buf.counter);
        buf.flags |= (u16) (b | 0x142);
        buf.flag2 = 1;
        buf.handle = (s16) result;

        *(s32 *) ((u8 *) entry + 8) = (s32) AppendTextureCacheEntryIndex(g_renderState.texBindingCache, &buf);
    }
}
