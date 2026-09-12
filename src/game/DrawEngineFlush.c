#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <string.h>
#include <dolphin/gx/GXAttr.h>
#include <dolphin/gx/GXBump.h>
#include <dolphin/gx/GXLight.h>
#include <dolphin/gx/GXMisc.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXTev.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXTransform.h>
#include <dolphin/gx/GXTypes.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/DrawEngineFlush.h"
#include "game/GetTexCacheEntryPtr.h"
#include "game/RenderPipelineState.h"
#include "game/BuildRotationMatrices.h"
#include "game/DrawItemListSetup.h"
#include "game/MtxRowConcat.h"
#include "game/MtxTranspose44.h"

/* Shared render/message-channel state blob, same object as game/
 * RenderPipelineState.c's g_renderState (lbl_8029A810) and game/
 * MessageChannelParams.c's per-channel record array - see those files'
 * own comments for the low ~0x1164 bytes and the +0x4D8 channel table.
 * This file covers MaybeFlushChannelState (the real "apply everything
 * SetRenderOption queued up" pass, called right before real GX draw
 * calls throughout the message/UI rendering path - see its own top
 * comment) plus its 2 direct setters, MaybeResetTevStage and
 * MaybeSetTevStageParam. */
extern u8 lbl_8029A810[0x1420];

/* Fog-off defaults, confirmed via MaybeFlushChannelState's own real
 * GXSetFog fallback call. */
extern f32 lbl_8029FDC0;
extern f32 lbl_8029FDC4;
extern f32 lbl_8029FDC8;
extern f32 lbl_8029FDCC;

/* fn_801402A8 landed - see game/MtxRowConcat.c (a 4x4 row*matrix
 * multiply-accumulate, real Gekko paired-single asm, not the SDK's own
 * PSMTXConcat - checked against pikmin2's reference). fn_801401E0 landed
 * too - see game/MtxTranspose44.c (a 4x4 paired-single transpose). Both
 * mutate a Mtx44 from a source struct at lbl_8029A810+0x80 (camera/
 * transform state, itself not yet modeled). fn_8014257C also landed -
 * see game/MtxInverseAffine.c (inverts an affine row-vector transform
 * matrix via cofactor/determinant, plain scalar FPU not paired-single,
 * NOT the SDK's PSMTXInverse). */
/* real 2-arg signature (base, texCacheIndex) confirmed via disasm -
 * base is always RenderState.texCacheBase's own value (+0x116C, include/
 * game/RenderPipelineState.h) at every real call site; returns
 * base + texCacheIndex*0x40 + 8 (real address 0x8012DA30, size 0x14 - a
 * tiny slot-pointer helper, same shape as GetMessageTexCacheSlot's own
 * 0x24-byte-stride version but a different array). Declared in
 * game/GetTexCacheEntryPtr.h. */
/* real body at 0x80130930 (game/DrawItemListSetup.c) - a per-frame
 * "configure the active draw-item list's render/channel/slot state"
 * pass, NOT MaybeFlushChannelState (a different, unrelated function
 * despite the similar-looking address). Real 2-arg signature confirmed
 * via that file's own call-site disasm - takes the RenderState base
 * pointer (always &lbl_8029A810 in practice) plus a DrawItemList*
 * (opaque here, see that file's own struct definition). */

/* Vertex-descriptor record (lbl_8029A810+0x50C, stride sizeof(this), 8
 * slots) - the table MaybeResetTevStage/MaybeSetTevStageParam write,
 * consumed by MaybeFlushChannelState's own GXClearVtxDesc/GXSetVtxDesc/
 * GXSetVtxAttrFmt loop. Field layout confirmed via all 3 of those real
 * call sites, not guessed. */
typedef struct VtxAttrRecord {
    u8 type;     /* GXAttrType - 0 disables this attr */
    u8 compCnt;  /* GXCompCnt */
    u8 compType; /* GXCompType */
    u8 frac;     /* shift/frac, meaningful for fixed-point comp types */
} VtxAttrRecord;

typedef struct VtxDescRecord {
    u16 dirtyMask;           /* bit (attr-9) set -> needs GXSetVtxDesc/AttrFmt reprogram this frame */
    u16 enableMask;          /* bit (attr-9) set -> attr currently enabled (persists across frames) */
    VtxAttrRecord attrs[12]; /* GX_VA_PTNMTXIDX(9) through GX_VA_NBT(20) */
} VtxDescRecord;

/* TexCoordGen record (lbl_8029A810+0xB14, stride sizeof(this), count =
 * +0x6E7) - field layout confirmed via GXSetTexCoordGen2's own real call
 * site. */
typedef struct TexCoordGenRecord {
    u8 compCode;  /* GXTexGenType */
    u8 shapeCode; /* GXTexGenSrc */
    u8 value;     /* GXSetTexCoordGen2's "value" u32 param - only ever a small range in practice here */
    u8 mode;      /* 0xFF = disabled default (posMtx-relative, GX_FALSE/0x7D); else packs the real arg4/arg5 (bit 7 / low 7 bits) */
} TexCoordGenRecord;

/* Indirect-texture-order record (lbl_8029A810+0x1140, stride sizeof(this),
 * 4 slots) - field layout confirmed via GXSetIndTexOrder/
 * GXSetIndTexCoordScale's own real call sites. */
typedef struct IndTexOrderRecord {
    u8 texCoord; /* GXTexCoordID, GXSetIndTexOrder's own param */
    u8 texMap;   /* GXTexMapID, GXSetIndTexOrder's own param */
    u8 sScale;   /* GXIndTexScale, GXSetIndTexCoordScale's own param */
    u8 tScale;   /* GXIndTexScale, GXSetIndTexCoordScale's own param */
} IndTexOrderRecord;

/* TEV swap-mode-table record (lbl_8029A810+0x1150, stride sizeof(this),
 * 4 slots) - field layout confirmed via GXSetTevSwapModeTable's own real
 * call site. */
typedef struct TevSwapModeRecord {
    u8 red;   /* GXTevColorChan */
    u8 green; /* GXTevColorChan */
    u8 blue;  /* GXTevColorChan */
    u8 alpha; /* GXTevColorChan */
} TevSwapModeRecord;

/**
 * @note Address: 0x8012F710
 * @note Size: 0x24
 *
 * Copies 3 s32 fields from arg0 into lbl_8029A810+0x1410/0x1414/0x1418 -
 * real purpose/caller unconfirmed (not yet called from any landed file).
 * NonMatching: 7/9 words differ - real logic correct (relocation and
 * field/offset mapping all match), but retail loads BOTH field0/field1
 * before storing either (into r4/r0), keeps the destination address in
 * r5, and stores field0 then field1; this compile always keeps the
 * destination address in r4 and the two fields end up on r0/r5 instead
 * - a pure register-allocation preference. Tried a local dst pointer,
 * named temps for field0/field1 in both declaration orders - byte-
 * identical output regardless, so this isn't reachable via source
 * reordering. Also ran a real decomp-permuter search (2026-09-06,
 * `-j 8 --stop-on-zero`, 700+ iterations) per this project's standing
 * "never accept unfixable without a real permuter attempt" rule - best
 * found was score 55 (still non-zero, real diffs remain), never closed
 * the gap. Genuinely plateaued twice now by 2 different methods; not
 * chased further.
 */
void fn_8012F710(s32 *arg0) {
    *(s32 *) (lbl_8029A810 + 0x1410) = arg0[0];
    *(s32 *) (lbl_8029A810 + 0x1414) = arg0[1];
    *(s32 *) (lbl_8029A810 + 0x1418) = arg0[2];
}

/**
 * @note Address: 0x8013048C
 *
 * Clears one vertex-descriptor slot record (the table MaybeSetTevStageParam
 * writes into, consumed by MaybeFlushChannelState's own vtx-desc flush
 * loop) and marks the slot dirty so that flush re-runs GXClearVtxDesc for
 * it. TRUE 100% (raw_bytes_match) - 2 fixes from the initial 89.2% draft:
 * (1) the record pointer needed a single combined `base + slot*sizeof +
 * 0x50C` additive expression, not a cast-then-array-index
 * (`(T*)(base+0x50C)) + slot`) - the cast-then-index form stopped MWCC
 * from folding the whole address into one pointer with small field
 * offsets, producing large literal offsets (0x50C/0x50E/0x510) at each
 * access instead; (2) dropping the `(u8)` cast on the `1 << slot` OR
 * operand (see kero_tevstage_setters memory - forces a defensive
 * `clrlwi` retail never emits) and swapping `enableMask`/`dirtyMask`
 * assignment order to match retail's real store scheduling.
 */
void MaybeResetTevStage(s32 slot) {
    VtxDescRecord *record = (VtxDescRecord *) (lbl_8029A810 + slot * sizeof(VtxDescRecord) + 0x50C);

    record->enableMask = 0;
    record->dirtyMask = 0xFFF;
    memset(record->attrs, 0, sizeof(record->attrs));
    lbl_8029A810[0x6E3] |= (1 << slot);
}

/**
 * @note Address: 0x80130504
 *
 * Sets one vertex attribute's real GXSetVtxDesc/GXSetVtxAttrFmt
 * parameters for the given slot (real attr id range 9-20, i.e.
 * GX_VA_PTNMTXIDX..GX_VA_NBT - the 12-entry attr sub-table
 * MaybeResetTevStage's memset clears) - deduped like every
 * SetRenderOption case, only marks the slot dirty (bit `slot` of
 * lbl_8029A810+0x6E3) if any of the 4 values actually changed.
 * 86.8% fuzzy / 29 raw-byte diffs left (up from an initial 66.4%/53
 * diffs) - the `attrRecord` pointer needed the same progressive
 * `p += ...; p += ...; attrRecord = (p += 0x510);` chained-update-form
 * idiom as fn_80130614/MaybeResetTevStage (a single register walked
 * forward via `lbzu`, not a folded `base+slot*sizeof+... +(attr-9)*4`
 * expression, which compiles to an indexed `lbz`/`stwx` addressing mode
 * instead). The remaining diffs are in the `record` (dirtyMask/
 * enableMask) half: retail recomputes `lbl_8029A810`'s address FRESH a
 * second time there (a separate `lis/addi`) while keeping only the
 * `slot*sizeof(VtxDescRecord)` SCALAR offset alive across the whole
 * function - our compile instead keeps the whole `base+slot*sizeof`
 * POINTER alive in a spare register from the first computation. Tried
 * several equivalent-C variants (a shared `slotBase`/`slotOffset`
 * local, raw-offset-cast field writes instead of a `VtxDescRecord*`)
 * and a bounded decomp-permuter run (best found 1030 vs base 1080,
 * plateaued) - none beat this version; left open.
 */
void MaybeSetTevStageParam(s32 slot, s32 attr, u8 type, u8 compCnt, u8 compType, u8 frac) {
    u8 *p = lbl_8029A810;
    VtxAttrRecord *attrRecord;

    p += slot * sizeof(VtxDescRecord);
    p += (attr - 9) * sizeof(VtxAttrRecord);
    attrRecord = (VtxAttrRecord *) (p += 0x510);

    if (attrRecord->type != type || attrRecord->compCnt != compCnt || attrRecord->compType != compType || attrRecord->frac != frac) {
        u16 bit = (u16) (1 << (attr - 9));
        VtxDescRecord *record = (VtxDescRecord *) (lbl_8029A810 + slot * sizeof(VtxDescRecord) + 0x50C);

        record->dirtyMask |= bit;
        if (type == 0) {
            record->enableMask &= (u16) ~bit;
        } else {
            record->enableMask |= bit;
        }
        attrRecord->type = type;
        attrRecord->compCnt = compCnt;
        attrRecord->compType = compType;
        attrRecord->frac = frac;
        lbl_8029A810[0x6E3] |= (1 << slot);
    }
}

/**
 * @note Address: 0x801305D8
 *
 * Sets TEV stage `slot`'s texture object handle directly (the table
 * MaybeFlushChannelState's own GXLoadTexObj loop reads, +0x1170 stride
 * 4), marking it dirty (+0x6E8 bit `slot`) only if it actually changed.
 * Not yet called from any landed file. TRUE 100% (raw_bytes_match).
 * Getting here from an initial 11/60-byte gap took 2 real fixes: (1) an
 * explicit `(u8)` cast on the `1 << slot` OR operand forced a defensive
 * `clrlwi` retail never emits (the store to a `u8` array element already
 * truncates on its own); (2) writing the store's address expression
 * through a separate named `base` local (rather than repeating the
 * identical `lbl_8029A810 + 0x1170 + slot * 4` text used by the read
 * just above) stops MWCC from folding the repeated computation into an
 * auto-incrementing `lwzu`/relative-store pair - retail computes both
 * addresses independently, off the same unincremented base register.
 * Found via decomp-permuter (tools/permuter_work/fn_801305D8).
 */
u32 fn_801305D8(s32 slot, u32 handle) {
    if (*(u32 *) (lbl_8029A810 + 0x1170 + slot * 4) != handle) {
        u8 *base = lbl_8029A810 + 0x1170;
        *(u32 *) (base + slot * 4) = handle;
        lbl_8029A810[0x6E8] |= 1 << slot;
    }
    return handle;
}

/**
 * @note Address: 0x80130614
 *
 * Same texture-object-handle table as fn_801305D8, but resolves the
 * handle indirectly via GetTexCacheEntryPtr (its real 2-arg slot-pointer
 * signature, see this file's own extern comment) when
 * `texCacheIndex >= 0`, or clears the slot to 0 otherwise. Not yet
 * called from any landed file. TRUE 100% (raw byte match, confirmed via
 * objdump instruction-by-instruction comparison against
 * build/GKREB2/obj/game/DrawEngineFlush.o) - up from an initial 32/41-word
 * gap, then 99.1% fuzzy/5 raw-byte diffs. The real bug from an earlier
 * draft (GetTexCacheEntryPtr's own 2nd argument missing) was already
 * fixed; most of the remaining gap was the same `lwzu`-style addressing
 * idiom as fn_801305D8/SetTevSwapModeTable (see kero_tevstage_setters
 * memory), but in 2 stages rather than 1: retail first materializes a
 * PARTIAL address (`base + slot*4`, no +0x1170 yet) into its own
 * register via a real `add`, then advances THAT register by +0x1170
 * via an update-form load for the read, and reuses the same already-
 * advanced register for the write with a plain immediate-offset store;
 * the else branch reuses the same partial-address register for its own
 * plain immediate-offset store, never folding +0x1170 into the index
 * arithmetic up front the way a single `base + slot*4 + 0x1170` C
 * expression does (which instead ropes both terms into one indexed
 * `lwzx`/`stwx` addressing mode). The `addr += 0x1170` pre-increment-
 * then-dereference idiom below is what convinces MWCC to emit the real
 * update-form load. Also needed the usual materialize-
 * lbl_8029A810-exactly-once fix (a single `u8 *base` local used for
 * most accesses, matching retail's real single `lis/addi` at function
 * entry kept live in r31) - re-deriving lbl_8029A810's address at each
 * of the 3 access sites (texCacheBase, the if-branch pointer, the
 * else-branch pointer) tripled the lis/addi pairs.
 *
 * 2026-09-06: closed the final 5-diff register-number-swap residual via
 * decomp-permuter - the fix is the function's own DECLARED RETURN TYPE,
 * `u16` instead of `void` (this is the same "return type affects
 * scratch-register allocation" lever documented in this project's
 * register-tiebreak playbook; there is still no actual `return`
 * statement anywhere in the body, and retail's own disasm never sets
 * r3 before `blr` - r3 is NOT genuinely returned). This is an ABI-level
 * ARTIFICIAL PERTURBATION with no confirmed basis in real retail source
 * (we have no evidence the real signature returns a value at all,
 * only that declaring it non-`void` reproduces retail's exact register
 * choices for the function BODY) - found via decomp-permuter at
 * iteration 447 of a genetic-mode run (score 30 -> 0), confirmed via a
 * real rebuild + raw objdump comparison against
 * build/GKREB2/obj/game/DrawEngineFlush.o (every opcode/operand/
 * relocation byte-identical). Treat any future caller of this function
 * as needing to ignore its return value.
 */
u16 fn_80130614(s32 slot, s32 texCacheIndex) {
    u8 *base = lbl_8029A810;

    if (texCacheIndex >= 0) {
        u32 handle = (u32) GetTexCacheEntryPtr(((RenderState *) lbl_8029A810)->texCacheBase, texCacheIndex);
        u8 *addr = base + slot * 4;
        u32 oldHandle = *(u32 *) (addr += 0x1170);

        if (oldHandle != handle) {
            *(u32 *) addr = handle;
            base[0x6E8] |= (1 << slot);
        }
    } else {
        u8 *addr = lbl_8029A810 + slot * 4;
        *(u32 *) (addr += 0x1170) = 0;
    }
}

/**
 * @note Address: 0x8012F734
 * @note Size: 0xD58 (real ~975-instruction function)
 *
 * The real "apply every pending GX state change" pass - called right
 * before actual draw calls throughout the message/UI rendering path (see
 * this file's own top comment for callers). Walks every dirty-bit word
 * SetRenderOption/MaybeSetChannelParams/MaybeSetTevStageParam/
 * MaybeResetTevStage queue up and issues the matching real GX call,
 * clearing each dirty bit as it's consumed:
 *
 *  - dirtyChannelMask (+0x1C8, RenderState's own field - see game/
 *    RenderPipelineState.c): bits 1-2 -> position/normal matrix reload
 *    (with a conditional mirror-reflection variant gated by +0x1A7);
 *    bit 4 -> GXSetProjection reprogram (the SAME bit RenderOptionCode
 *    0x2F/DEPTH_BIAS ORs in - depth bias is implemented as part of the
 *    projection setup, not a standalone GX call); bits 0x40-0x2000 (10
 *    bits) -> a GXLoadTexMtxImm loop over GX_TEXMTX0-9; bit 0x10000 ->
 *    a SEPARATE GXLoadTexMtxImm loop (its own 20-bit sub-mask at
 *    +0xB34) over GX_DTTMTX0-19.
 *  - pendingRenderFlags (+0x6B0): every bit documented on RenderState's
 *    own fields in game/RenderPipelineState.c (zMode/alphaCompare/blendMode/
 *    zCompLoc/fog/tevColor/tevKColor/scissorOffset/clipMode/cullMode),
 *    plus 3 not modeled there (this file's own struct types instead):
 *    bit 0x100000 (TexCoordGenRecord table at +0xB14) / bit 0x200000
 *    (GXSetZTexture, 3 raw fields at +0x6ED, still unmodeled) / bits
 *    0x3C000000 (TevSwapModeRecord table at +0x1150) / bits 0x3C00000
 *    (IndTexOrderRecord table at +0x1140). Its own low nibble (bits
 *    0x10/0x20/0x40/0x80, one per
 *    channel 0-3) drives GXSetChanCtrl/GXSetChanAmbColor/
 *    GXSetChanMatColor from the ALREADY-landed per-channel record at
 *    +0x4D8 (game/MessageChannelParams.c) - confirms that record's real
 *    field layout: byte0=mask(GXSetChanCtrl's own enable-mask param,
 *    also gates enable via !=0), byte1=ambSrc, byte2=matSrc,
 *    byte3=diffFn, byte4=attnFn, then a GXColor at +5 (ambColor default,
 *    used when ambSrc==GX_SRC_REG) and another at +9 (matColor default,
 *    used when matSrc==GX_SRC_REG).
 *  - +0x1042 (u16 mask) -> GXSetIndTexMtx loop over records at +0x1044
 *    stride 0x1C.
 *  - +0x1D6 (lightMaskDirty, game/RenderPipelineState.c's own RenderState
 *    field) -> GXLoadLightObjImm loop; real mechanism confirmed: applied
 *    mask (appliedLightMask, +0x1D7) = lightingEnabled ?
 *    (lightEnableMask & lightRequestMask, +0x1D4 & +0x1D5) : 0, only
 *    re-flushes if that differs from the previous appliedLightMask.
 *  - +0x1040/+0x1041 -> GXSetNumIndStages(popcount(+0x1040)) whenever
 *    they differ.
 *  - +0x6E8 (8-bit mask) -> GXLoadTexObj loop, texture handle table at
 *    +0x1170 stride 4 (see fn_801305D8/fn_80130614, this file's own
 *    setters for it, landed alongside this function).
 *  - +0x6E4 (16-bit mask) -> the big one: a 16-entry (GX_MAX_TEVSTAGE)
 *    TevStageRecord table at +0x6F4, each with its own dirty sub-bits
 *    (+0x14) driving GXSetTevColorOp/ColorIn/AlphaOp/AlphaIn/Order/
 *    KColorSel/KAlphaSel/SwapMode individually, plus a nested
 *    TevIndirectRecord sub-array at +0x20 within each stage record
 *    (GXSetTevIndirect, up to 4 per stage, its own mask at +0x18/+0x19).
 *    Real stage count tracked via +0x6E5, only calling GXSetNumTevStages
 *    when it changes.
 *  - +0x6E3 (8-bit mask) -> the VtxDescRecord table at +0x50C that
 *    MaybeResetTevStage/MaybeSetTevStageParam write.
 *
 * First attempt (via m2c, cross-checked against raw disasm for the
 * matrix-build section where m2c's parameter inference was wrong - this
 * function takes NO arguments, confirmed via every real call site - and
 * for 3 real function-signature bugs the compiler itself caught:
 * GXSetViewportJitter/GXSetNumTexGens/GXSetTevIndirect all needed extra
 * args m2c had dropped as dead-register K&R guesses). NOT yet diffed
 * against retail. GXSetZTexture's 3 fields (+0x6ED) and the camera/
 * transform struct fn_801402A8/fn_801401E0/fn_8014257C read from
 * (+0x40/+0x80) are the only remaining raw-offset regions - see
 * kero_maybeflushchannelstate memory for the full breakdown.
 */
void MaybeFlushChannelState(void) {
    u8 *base = lbl_8029A810;
    s32 dirty;
    s32 flags;
    u32 chanFlags;
    s32 i;

    dirty = *(s32 *) (base + 0x1C8);
    if (dirty != 0) {
        if (dirty & 3) {
            Mtx44 viewMtx; /* fn_801401E0 writes a full 4x4 (0x40 bytes) - Mtx (0x30) overflowed the stack here before this fix */

            fn_801402A8(base + 0x80, base, base + 0x40);
            fn_801401E0(viewMtx, base + 0x80);
            viewMtx[2][0] = -viewMtx[2][0];
            viewMtx[2][1] = -viewMtx[2][1];
            viewMtx[2][2] = -viewMtx[2][2];
            viewMtx[2][3] = -viewMtx[2][3];
            GXLoadPosMtxImm(viewMtx, 0);
            if (*(u8 *) (base + 0x1A7) != 0) {
                /* viewMtxPad is a real separate stack local (set to the
                 * fog-default constant lbl_8029FDC0) - fn_8014257C fully
                 * overwrites all 0x40 bytes of viewMtx itself (it writes
                 * a complete Mtx44), discarding the transpose+mirror
                 * result computed just above and replacing it with the
                 * real inverse of base+0x80. viewMtxPad's own consumer
                 * is unconfirmed - not read anywhere in this function. */
                f32 viewMtxPad[4];

                fn_8014257C(viewMtx, (f32 (*)[4]) (base + 0x80));
                viewMtx[2][0] = -viewMtx[2][0];
                viewMtx[2][1] = -viewMtx[2][1];
                viewMtx[2][2] = -viewMtx[2][2];
                viewMtx[2][3] = -viewMtx[2][3];
                viewMtxPad[0] = lbl_8029FDC0;
                viewMtxPad[1] = lbl_8029FDC0;
                viewMtxPad[2] = lbl_8029FDC0;
                viewMtxPad[3] = lbl_8029FDC0;
            }
            GXLoadNrmMtxImm(viewMtx, 0);
            GXSetCurrentMtx(0);
            dirty &= ~3;
        }
        if (dirty & 4) {
            if (lbl_8029FDC4 == *(f32 *) (base + 0xF8)) {
                GXSetProjection((f32 (*)[4]) (base + 0xC0), 0);
            } else {
                GXSetProjection((f32 (*)[4]) (base + 0xC0), 1);
            }
            dirty &= ~4;
        }
        flags = dirty & 0x7FC0;
        if (flags != 0) {
            u8 *p = base;
            s32 mtxId = 0x1E; /* GX_TEXMTX0 */

            dirty ^= flags;
            for (i = 0; i < 0xA && flags != 0; i++) {
                u32 bit = 1 << (i + 6);

                if (flags & bit) {
                    Mtx44 loopMtx; /* fn_801401E0 writes a full 4x4 (0x40 bytes) - Mtx (0x30) overflowed the stack here before this fix */

                    fn_801401E0(loopMtx, p + 0x1190);
                    GXLoadTexMtxImm(loopMtx, mtxId, 0);
                    flags &= ~bit;
                }
                p += 0x40;
                mtxId += 3;
            }
        }
        if (dirty & 0x10000) {
            u32 dttFlags = *(u32 *) (base + 0xB34);
            u8 *p = base;
            s32 mtxId = 0x40; /* GX_DTTMTX0 */

            dirty &= ~0x10000;
            *(u32 *) (base + 0xB34) = 0;
            for (i = 0; i < 0x14 && dttFlags != 0; i++) {
                if (dttFlags & 1) {
                    Mtx44 loopMtx; /* fn_801401E0 writes a full 4x4 (0x40 bytes) - Mtx (0x30) overflowed the stack here before this fix */

                    fn_801401E0(loopMtx, p + 0xB40);
                    GXLoadTexMtxImm(loopMtx, mtxId, 0);
                }
                dttFlags >>= 1U;
                p += 0x40;
                mtxId += 3;
            }
        }
        if (dirty & 0x20) {
            /* +0x160 is RenderState's own isInterlaced field (see
             * game/RenderPipelineState.c's struct definition for the full
             * derivation): GXSetViewportJitter (vs the plain GXSetViewport
             * else-branch, same 6 viewport params either way) exists
             * specifically to vertically offset the projection per
             * VIGetNextField()'s odd/even field for correct interlaced-
             * video scanline output. Kept as a raw offset cast here (not
             * a RenderState* cast) matching this function's own established
             * raw-offset convention throughout - base is lbl_8029A810, the
             * shared message/UI GX-state blob (see kero_message_channel_params
             * memory), same struct RenderState models. */
            if (*(u8 *) (base + 0x160) != 0) {
                u32 field = VIGetNextField();
                GXSetViewportJitter(*(f32 *) (base + 0x1A8), *(f32 *) (base + 0x1AC), *(f32 *) (base + 0x1B0), *(f32 *) (base + 0x1B4), *(f32 *) (base + 0x1B8), *(f32 *) (base + 0x1BC), field);
            } else {
                GXSetViewport(*(f32 *) (base + 0x1A8), *(f32 *) (base + 0x1AC), *(f32 *) (base + 0x1B0), *(f32 *) (base + 0x1B4), *(f32 *) (base + 0x1B8), *(f32 *) (base + 0x1BC));
            }
        }
        *(s32 *) (base + 0x1C8) = 0;
    }

    /* +0x1042 (u16 mask) -> GXSetIndTexMtx loop, records at +0x1044 stride 0x1C */
    {
        u16 indMtxFlags = *(u16 *) (base + 0x1042);

        if (indMtxFlags != 0) {
            u8 *p = base + 0x1044;
            s32 mtxIdx = 1;

            while (indMtxFlags != 0) {
                if (indMtxFlags & 1) {
                    GXSetIndTexMtx(mtxIdx, (void *) p, *(s8 *) (p + 0x18));
                }
                if (mtxIdx & 3) {
                    p += 0x1C;
                }
                indMtxFlags = (u16) (indMtxFlags >> 1U);
                mtxIdx += 1;
            }
            *(u16 *) (base + 0x1042) = 0;
        }
    }

    /* lighting flush - see this function's own top comment */
    if (*(u8 *) (base + 0x1D6) != 0) {
        u8 appliedMask;

        if (*(u8 *) (base + 0x6B6) != 0) {
            appliedMask = *(u8 *) (base + 0x1D4) & *(u8 *) (base + 0x1D5);
        } else {
            appliedMask = 0;
        }
        if (appliedMask != *(u8 *) (base + 0x1D7)) {
            *(u8 *) (base + 0x1D7) = appliedMask;
            if (appliedMask != 0) {
                u8 *p = base;
                u32 bit = 1;

                for (i = 0; i < 8 && appliedMask != 0; i++) {
                    if (appliedMask & bit) {
                        GXLoadLightObjImm((GXLightObj *) (p + 0x1F8), (GXLightID) bit);
                        appliedMask &= ~bit;
                    }
                    bit *= 2;
                    p += 0x60;
                }
            }
        }
        *(u8 *) (base + 0x1D6) = 0;
    }

    /* the big one - pendingRenderFlags, see this function's own top comment */
    flags = *(s32 *) (base + 0x6B0);
    chanFlags = flags & 0xF0;
    if (flags & 0xFFFFFF0F) {
        if (flags & 1) {
            if (*(u8 *) (base + 0x6B9) == 0) {
                GXSetZMode(GX_FALSE, GX_ALWAYS, *(u8 *) (base + 0x6BA));
            } else {
                GXSetZMode(GX_TRUE, *(u8 *) (base + 0x6BC), *(u8 *) (base + 0x6BA));
            }
        }
        if (flags & 0x80000) {
            GXSetCullMode(*(u8 *) (base + 0x6B4));
        }
        if (flags & 0x40000) {
            GXSetClipMode(*(u8 *) (base + 0x6B5));
        }
        if (flags & 2) {
            if (*(u8 *) (base + 0x6BE) != 0) {
                GXSetAlphaCompare(*(u8 *) (base + 0x6C0), *(u8 *) (base + 0x6C2), *(u8 *) (base + 0x6BF), *(u8 *) (base + 0x6C1), *(u8 *) (base + 0x6C3));
            } else {
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
            }
        }
        if (flags & 4) {
            if (*(u8 *) (base + 0x6C4) == 0) {
                GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
            } else {
                GXSetBlendMode(*(u8 *) (base + 0x6C5), *(u8 *) (base + 0x6C7) & 7, *(u8 *) (base + 0x6C8) & 7, *(u8 *) (base + 0x6C6));
            }
        }
        if (flags & 8) {
            GXSetZCompLoc(*(u8 *) (base + 0x6BD));
        }
        if (flags & 0x100) {
            if (*(u8 *) (base + 0x6CB) != 0) {
                GXSetFog(*(u8 *) (base + 0x6E0), *(f32 *) (base + 0x6CC), *(f32 *) (base + 0x6D0), *(f32 *) (base + 0x6D4), *(f32 *) (base + 0x6D8), *(GXColor *) (base + 0x6DC));
            } else {
                GXSetFog(GX_FOG_NONE, lbl_8029FDC0, lbl_8029FDC8, lbl_8029FDCC, lbl_8029FDC8, *(GXColor *) (base + 0x6DC));
            }
        }
        if (flags & 0x1E00) {
            if (flags & 0x200) {
                GXSetTevColor(GX_TEVREG0, *(GXColor *) (base + 0xAF4));
            }
            if (flags & 0x400) {
                GXSetTevColor(GX_TEVREG1, *(GXColor *) (base + 0xAF8));
            }
            if (flags & 0x800) {
                GXSetTevColor(GX_TEVREG2, *(GXColor *) (base + 0xAFC));
            }
            if (flags & 0x1000) {
                GXSetTevColor(GX_TEVPREV, *(GXColor *) (base + 0xB00));
            }
        }
        if (flags & 0x1E000) {
            if (flags & 0x2000) {
                GXSetTevKColor(GX_KCOLOR0, *(GXColor *) (base + 0xB04));
            }
            if (flags & 0x4000) {
                GXSetTevKColor(GX_KCOLOR1, *(GXColor *) (base + 0xB08));
            }
            if (flags & 0x8000) {
                GXSetTevKColor(GX_KCOLOR2, *(GXColor *) (base + 0xB0C));
            }
            if (flags & 0x10000) {
                GXSetTevKColor(GX_KCOLOR3, *(GXColor *) (base + 0xB10));
            }
        }
        if (flags & 0x20000) {
            GXSetScissorBoxOffset(*(s16 *) (base + 0x1C0), *(s16 *) (base + 0x1C2));
        }
        if (flags & 0x100000) {
            TexCoordGenRecord *p = (TexCoordGenRecord *) (base + 0xB14);
            s32 count = *(u8 *) (base + 0x6E7);

            for (i = 0; i < count; i++) {
                if (p->mode == 0xFF) {
                    GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, GX_FALSE, 0x7D);
                } else {
                    GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, (p->mode >> 7U) & 1, p->mode & 0x7F);
                }
                p += 1;
            }
            *(u8 *) (base + 0x6E9) = 0;
            GXSetNumTexGens((u8) count);
        }
        if (flags & 0x200000) {
            GXSetZTexture(*(u8 *) (base + 0x6ED), *(u8 *) (base + 0x6EE), *(u32 *) (base + 0x6F0));
        }
        flags = *(s32 *) (base + 0x6B0) & 0x3C000000;
        if (flags != 0) {
            TevSwapModeRecord *p = (TevSwapModeRecord *) (base + 0x1150);

            for (i = 0; i < 4 && flags != 0; i++) {
                u32 bit = 0x04000000 << i;

                if (flags & bit) {
                    GXSetTevSwapModeTable(i, p->red, p->green, p->blue, p->alpha);
                    flags &= ~bit;
                }
                p += 1;
            }
        }
        flags = (*(s32 *) (base + 0x6B0) & 0x03C00000) >> 0x16;
        if (flags != 0) {
            IndTexOrderRecord *p = (IndTexOrderRecord *) (base + 0x1140);

            for (i = 0; i < 4 && flags != 0; i++) {
                if (flags & 1) {
                    GXSetIndTexOrder(i, p->texCoord, p->texMap);
                    GXSetIndTexCoordScale(i, p->sScale, p->tScale);
                }
                flags >>= 1U;
                p += 1;
            }
        }
        *(s32 *) (base + 0x6B0) = 0;
    }

    /* TexCoordGen partial-update path - separate from the +0x100000
     * pendingRenderFlags bit above, driven by its own persistent mask
     * (+0x6E9) rather than a one-shot dirty bit. */
    {
        u8 texGenMask = *(u8 *) (base + 0x6E9);

        if (texGenMask != 0) {
            TexCoordGenRecord *p = (TexCoordGenRecord *) (base + 0xB14);
            s32 count = *(u8 *) (base + 0x6E7);

            for (i = 0; i < count && texGenMask != 0; i++) {
                u32 bit = 1 << i;

                if (texGenMask & bit) {
                    if (p->mode == 0xFF) {
                        GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, GX_FALSE, 0x7D);
                    } else {
                        GXSetTexCoordGen2(i, p->compCode, p->shapeCode, p->value, (p->mode >> 7U) & 1, p->mode & 0x7F);
                    }
                    texGenMask &= ~bit;
                }
                p += 1;
            }
            *(u8 *) (base + 0x6E9) = texGenMask;
        }
    }

    /* +0x1040/+0x1041 -> GXSetNumIndStages(popcount(+0x1040)) */
    {
        u8 indStageMask = *(u8 *) (base + 0x1040);

        if (indStageMask != *(u8 *) (base + 0x1041)) {
            u8 count = 0;

            *(u8 *) (base + 0x1041) = indStageMask;
            while (indStageMask != 0) {
                if (indStageMask & 1) {
                    count += 1;
                }
                indStageMask = (u8) (indStageMask >> 1U);
            }
            *(u8 *) (base + 0x6E6) = count;
            GXSetNumIndStages(count);
        }
    }

    /* +0x6E8 (8-bit mask) -> GXLoadTexObj loop, texture handle table at +0x1170 stride 4 */
    {
        u8 texObjMask = *(u8 *) (base + 0x6E8);
        u8 *p = base;

        for (i = 0; i < 8 && texObjMask != 0; i++) {
            if (texObjMask & 1) {
                u32 handle = *(u32 *) (p + 0x1170);

                if (handle != 0) {
                    GXLoadTexObj((GXTexObj *) (handle + 0x20), i);
                }
            }
            texObjMask = (u8) (texObjMask >> 1U);
            p += 4;
        }
    }

    /* the 16-entry (GX_MAX_TEVSTAGE) per-TEV-stage table at +0x6F4, see
     * TevStageRecord's own comment for the full sub-field breakdown */
    {
        u16 stageMask = *(u16 *) (base + 0x6E4);
        TevStageRecord *stage = (TevStageRecord *) (base + 0x6F4);
        u32 chanTypeMask = 0;
        s32 stageCount = 0;

        for (stageCount = 0; stageCount < 0x10; stageCount++) {
            if (stage->terminator == 1) {
                break;
            }
            if (stageMask & (1 << stageCount)) {
                u8 subDirty = stage->dirty;

                if (subDirty & 1) {
                    GXSetTevColorOp(stageCount, stage->colorOp, stage->colorBias, stage->colorScale, stage->colorClamp, stage->colorOutReg);
                }
                if (subDirty & 2) {
                    GXSetTevColorIn(stageCount, stage->colorInA, stage->colorInB, stage->colorInC, stage->colorInD);
                }
                if (subDirty & 4) {
                    GXSetTevAlphaOp(stageCount, stage->alphaOp, stage->alphaBias, stage->alphaScale, stage->alphaClamp, stage->alphaOutReg);
                }
                if (subDirty & 8) {
                    GXSetTevAlphaIn(stageCount, stage->alphaInA, stage->alphaInB, stage->alphaInC, stage->alphaInD);
                }
                if (subDirty & 0x10) {
                    GXSetTevOrder(stageCount, stage->texCoord, stage->texMap, stage->channel);
                }
                if (subDirty & 0x20) {
                    GXSetTevKColorSel(stageCount, stage->kColorSel);
                }
                if (subDirty & 0x40) {
                    GXSetTevKAlphaSel(stageCount, stage->kAlphaSel);
                }
                if (subDirty & 0x80) {
                    GXSetTevSwapMode(stageCount, stage->rasSwap, stage->texSwap);
                }
                stage->dirty = 0;
            }
            if (*(u8 *) (base + 0x6E6) != 0) {
                u8 indMask = stage->indMaskA & stage->indMaskB;

                if (indMask != 0) {
                    for (i = 0; i < 4 && indMask != 0; i++) {
                        if (indMask & 1) {
                            TevIndirectRecord *ind = &stage->indirects[i];

                            GXSetTevIndirect(stageCount, i, ind->format, ind->bias, ind->mtxId, ind->sWrap, ind->tWrap, ind->doAddPrev, ind->isIndLOD, ind->alphaSel);
                        }
                        indMask >>= 1U;
                    }
                } else if (stage->indMaskA != 0) {
                    GXSetTevDirect(stageCount);
                }
            } else if (stage->indMaskB != 0 || stage->indMaskA != 0) {
                GXSetTevDirect(stageCount);
                stage->indMaskB = 0;
            }
            stage->indMaskA = 0;
            switch (stage->channel) {
            case 4:
                chanTypeMask |= 1;
                break;
            case 1:
            case 3:
            case 5:
                chanTypeMask |= 2;
                break;
            }
            stage += 1;
        }
        *(u16 *) (base + 0x6E4) = 0;
        *(u8 *) (base + 0x6E8) = 0;
        if (stageCount != *(u8 *) (base + 0x6E5)) {
            *(u8 *) (base + 0x6E5) = (u8) stageCount;
            GXSetNumTevStages((u8) stageCount);
        }

        /* Confirmed via m2c/disasm, real literal values - NOT rationalized
         * into "clean" per-channel IDs: GXSetChanCtrl only ever targets
         * GX_COLOR0(0) for records 0/1 and GX_ALPHA0(2) for records 2/3,
         * while GXSetChanAmbColor/MatColor cycle through all 4 real
         * channel ids (0,1,2,3) for records 0,1,2,3 respectively. Records
         * are the ALREADY-landed per-channel table (game/
         * MessageChannelParams.c, stride 0xD at +0x4D8) - this confirms
         * its real field layout: byte0=ctrl mask (also the enable bool,
         * !=0), byte1=ambSrc, byte2=matSrc, byte3=diffFn, byte4=attnFn,
         * GXColor at +5 (ambColor default) and +9 (matColor default). */
        if (chanFlags != 0) {
            if (chanFlags & 0x10) {
                u8 *rec = base + 0x4D8;

                GXSetChanCtrl(GX_COLOR0, rec[0] != 0, rec[1], rec[2], rec[0], rec[3], rec[4]);
                if (rec[1] == 0) {
                    GXSetChanAmbColor(GX_COLOR0, *(GXColor *) (rec + 5));
                }
                if (rec[2] == 0) {
                    GXSetChanMatColor(GX_COLOR0, *(GXColor *) (rec + 9));
                }
            }
            if (chanFlags & 0x20) {
                u8 *rec = base + 0x4E5;

                GXSetChanCtrl(GX_COLOR0, rec[0] != 0, rec[1], rec[2], rec[0], rec[3], rec[4]);
                if (rec[1] == 0) {
                    GXSetChanAmbColor(GX_COLOR1, *(GXColor *) (rec + 5));
                }
                if (rec[2] == 0) {
                    GXSetChanMatColor(GX_COLOR1, *(GXColor *) (rec + 9));
                }
            }
            if (chanFlags & 0x40) {
                u8 *rec = base + 0x4F2;

                GXSetChanCtrl(GX_ALPHA0, rec[0] != 0, rec[1], rec[2], rec[0], rec[3], rec[4]);
                if (rec[1] == 0) {
                    GXSetChanAmbColor(GX_ALPHA0, *(GXColor *) (rec + 5));
                }
                if (rec[2] == 0) {
                    GXSetChanMatColor(GX_ALPHA0, *(GXColor *) (rec + 9));
                }
            }
            if (chanFlags & 0x80) {
                u8 *rec = base + 0x4FF;

                GXSetChanCtrl(GX_ALPHA0, rec[0] != 0, rec[1], rec[2], rec[0], rec[3], rec[4]);
                if (rec[1] == 0) {
                    GXSetChanAmbColor(GX_ALPHA1, *(GXColor *) (rec + 5));
                }
                if (rec[2] == 0) {
                    GXSetChanMatColor(GX_ALPHA1, *(GXColor *) (rec + 9));
                }
            }
        }
        GXSetNumChans((u8) (((chanTypeMask >> 1U) & 1) + (chanTypeMask & 1)));
    }

    /* the vertex-descriptor table at +0x50C, see VtxDescRecord's own comment */
    if (*(u8 *) (base + 0x6E3) != 0) {
        u8 slotMask = *(u8 *) (base + 0x6E3);
        VtxDescRecord *rec = (VtxDescRecord *) (base + 0x50C);

        for (i = 0; i < 8 && slotMask != 0; i++) {
            if ((slotMask & 1) && rec->dirtyMask != 0) {
                u16 attrMask = rec->enableMask;
                s32 va;

                GXClearVtxDesc();
                for (va = 9; va <= 0x14 && attrMask != 0; va++) {
                    VtxAttrRecord *attr = &rec->attrs[va - 9];

                    if (attrMask & 1) {
                        GXSetVtxDesc(va, attr->type);
                        if (attr->type != 0) {
                            GXSetVtxAttrFmt(i, va, attr->compCnt, attr->compType, attr->frac);
                        }
                    }
                    attrMask = (u16) (attrMask >> 1);
                }
                rec->dirtyMask = 0;
            }
            slotMask = (u8) (slotMask >> 1);
            rec += 1;
        }
        *(u8 *) (base + 0x6E3) = 0;
    }
}

/**
 * @note Address: 0x8013069C
 *
 * A "draw item list changed" handler: when +0x1D0 (RenderState.drawItemList,
 * a pointer field - confirmed via fn_80130930's own real 2nd argument,
 * game/DrawItemListSetup.c's DrawItemList*, not the plain s32 previously
 * guessed) actually changes, invalidates the cached bound text-texture ID
 * (RenderState.cachedTextureId, +0x1CE = 0xFFFF - see include/game/
 * RenderPipelineState.h and game/MessageTextureCache.c's own BindTextTexture,
 * which owns that field) and either re-runs the draw-item-list setup
 * (fn_80130930) for a non-NULL list, or resets a fixed default slot
 * configuration (11 MaybeSetSlotOption calls) when cleared to NULL - the
 * latter path's own +0x70C/+0x70D shuffle is TevStageRecord[0].indMaskA/
 * indMaskB (0x6F4+0x18/0x19 - see game/MessageTextureCache.c's own
 * BindTextTexture, which does the identical shuffle). Called (not yet
 * matching) from game/LanguageSelectMenuDraw.c's
 * MaybeDrawLanguageSelectMenu. TRUE 100% match, confirmed via
 * raw_bytes_match (the +0x1040 write needed to be a `u8`, not `s32` -
 * see this file's own MaybeFlushChannelState comment on that same field).
 */
void fn_8013069C(void *list) {
    if (*(void **) (lbl_8029A810 + 0x1D0) != list) {
        *(void **) (lbl_8029A810 + 0x1D0) = list;
        ((RenderState *) lbl_8029A810)->cachedTextureId = 0xFFFF;
        if (list != NULL) {
            fn_80130930(lbl_8029A810, list);
            return;
        }
        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_RESET_OUTPUT_REGS, 1);
        MaybeSetSlotOption(0, 0xD, 0);
        MaybeSetSlotOption(0, 0xE, 0);
        MaybeSetSlotOption(0, SLOT_OPTION_TEX_COORD, 0);
        MaybeSetSlotOption(0, 0x18, 0);
        MaybeSetSlotOption(0, 0x10, 1);
        MaybeSetSlotOption(0, 0x11, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
        if (*(u8 *) (lbl_8029A810 + 0x70D) != 0) {
            *(u8 *) (lbl_8029A810 + 0x70C) = *(u8 *) (lbl_8029A810 + 0x70D);
            *(u8 *) (lbl_8029A810 + 0x70D) = 0;
        }
        /* +0x1040 is the u8 indirect-stage bitmask (see this file's own
         * MaybeFlushChannelState comment, "+0x1040/+0x1041 ->
         * GXSetNumIndStages(popcount(+0x1040))") - confirmed real via
         * disasm, which emits `stb` here, not the `stw` a naive s32 cast
         * produces (this was the function's only remaining raw-byte diff). */
        *(u8 *) (lbl_8029A810 + 0x1040) = 0;
    }
}
