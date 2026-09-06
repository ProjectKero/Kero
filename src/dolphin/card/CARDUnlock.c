#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>

/* Real card-info array (size 0x110 per CARDControl, see include/dolphin/card.h)
 * - see game/AcquireResourceSlot.c's own comment for the shared-pool users of
 * this same still-unclaimed .bss global; kept as a local byte-array extern
 * here rather than __CARDBlock[2] to avoid a cross-file data-claim rename
 * outside this claim's own scope. */
extern u8 lbl_8026B000[0x220];

/* PRNG seed, real file-static global in the SDK source (`static u32 next`) -
 * still an unclaimed .sdata word in this project. Declared volatile: real
 * retail disasm keeps a genuine store-then-reload round trip through this
 * word across the (fully inlined) CARDSrand->CARDRand call boundary rather
 * than propagating the value through a register - a non-volatile extern
 * lets MWCC merge that away, dropping 2 real instructions (same class as
 * kero_spin_loop_volatile_gotcha memory). */
extern vu32 lbl_8029BED0;

/* Physical base for the DSP ucode image DSPAddTask uploads below - real
 * identity/contents not otherwise confirmed, out of this claim's own scope. */
extern u8 lbl_80259B40[];

/* Not yet decompiled (real address 0x800E3B14, size 0x16C) - exact size
 * match against the real SDK's own `bitrev(u32 data)` (Dolphin CARDUnlock.c),
 * called with a single argument at every real call site in this function;
 * out of this claim's own scope. */
extern u32 fn_800E3B14(u32 data);

/* Not yet decompiled (real address 0x800E3C80, size 0x144) - exact size
 * match against the real SDK's own `ReadArrayUnlock(s32 channel, u32 data,
 * void *buffer, s32 rlen, s32 mode)`; out of this claim's own scope. */
extern s32 fn_800E3C80(s32 channel, u32 data, void *buffer, s32 rlen, s32 mode);

/* Not yet decompiled (real address 0x800E3DC4, size 0xC4) - exact size
 * match against the real SDK's own 0-argument `DummyLen()`; out of this
 * claim's own scope. */
extern s32 fn_800E3DC4(void);

/* Real siblings, contiguous right after this function in the same
 * previously-unclaimed blob (sizes 0x70/0x324 - exact match against the
 * real SDK's own InitCallback/DoneCallback) - out of this claim's own
 * scope. */
extern void fn_800E49E0(void *task);
extern void fn_800E4A50(void *task);

/* Real DSPAddTask (include/dolphin/dsp.h) - called with only its own real
 * 1st argument here (the 2 extra m2c-guessed trailing args at this call
 * site are leftover live registers from the immediately preceding
 * task->init_cb/task->dsp_init_vector stores, not real arguments). Kept
 * under its own disasm-address name rather than the shared header
 * prototype since this exact address isn't independently confirmed as
 * DSPAddTask yet (out of this claim's own scope - dolphin/dsp/dsp.c
 * doesn't claim this address). */
extern void *fn_800E1E98(void *task);

/* Real static helpers, ported verbatim from pikmin2's identically-shaped
 * src/Dolphin/card/CARDUnlock.c (exact SDK build match, see
 * kero_pikmin2_sdk_match memory) - all 5 have NO independent real address
 * in either build (fully inlined at -O4 into every caller, confirmed by
 * pikmin2's own "@note Address: N/A" on each). */

static inline s32 CARDRand(void) {
    lbl_8029BED0 = lbl_8029BED0 * 0x41C64E6D + 0x3039;
    return (s32) ((lbl_8029BED0 / 0x10000) % 0x8000);
}

static inline void CARDSrand(u32 seed) {
    lbl_8029BED0 = seed;
}

static inline u32 exnor_1st(u32 data, u32 rshift) {
    u32 wk;
    u32 w = data;
    u32 i;

    for (i = 0; i < rshift; i++) {
        wk = ~(w ^ (w >> 7) ^ (w >> 15) ^ (w >> 23));
        w = (w >> 1) | ((wk << 30) & 0x40000000);
    }
    return w;
}

static inline u32 exnor(u32 data, u32 lshift) {
    u32 wk;
    u32 w = data;
    u32 i;

    for (i = 0; i < lshift; i++) {
        wk = ~(w ^ (w << 7) ^ (w << 15) ^ (w << 23));
        w = (w << 1) | ((wk >> 30) & 0x00000002);
    }
    return w;
}

static inline u32 GetInitVal(void) {
    u32 tmp;

    CARDSrand((u32) OSGetTick());
    tmp = 0x7FEC8000;
    tmp |= CARDRand();
    tmp &= 0xFFFFF000;
    return tmp;
}

/**
 * @note Address: 0x800E3E88
 * @note Size: 0xB58
 *
 * Real SDK function `__CARDUnlock` (Dolphin CARD library) - confirmed via
 * an exact-size match on 3 sibling out-of-scope functions in this same
 * previously-unclaimed blob (fn_800E3B14 = bitrev, 0x16C; fn_800E3C80 =
 * ReadArrayUnlock, 0x144; fn_800E3DC4 = DummyLen, 0xC4 - all 3 real sizes
 * confirmed against pikmin2's own identically-built Dolphin SDK, see
 * kero_pikmin2_sdk_match memory) plus this function's own real
 * `lbl_8026B000[channel]` (CARDControl, size 0x110) `+0x2C` scramble
 * field access, which include/dolphin/card.h already documents as
 * "for __CARDUnlock()". Ported directly from pikmin2's own byte-identical-
 * SDK src/Dolphin/card/CARDUnlock.c, adapted to this project's own
 * not-yet-claimed globals/siblings (see each extern's own comment above).
 *
 * Real logic (see the ported source below): generates a randomized
 * unlock challenge (GetInitVal, seeded from OSGetTick), sends it to the
 * card via ReadArrayUnlock, derives a scramble value from the response
 * length (exnor_1st), reads back 5 words and unscrambles each via
 * successive `exnor` calls (a Galois-style bit-serial shift register),
 * then hands the final 8-byte scrambled payload to the DSP (via a DMA
 * descriptor at `card->workArea` and a DSPTaskInfo at `card->task`) for
 * decoding, returning the still-scrambled `flashID` output immediately
 * (the actual unscrambled/verified result arrives later via the DSP's
 * own done-callback, `fn_800E4A50` - not this function's own concern).
 *
 * NonMatching, 99.98% fuzzy match (raw instruction diff: 714/726 words
 * byte-identical) - every field offset/call argument checked against
 * build/GKREB2/asm/auto_01_800E37F4_text.s; the 3 unclaimed sibling
 * helpers and the DSPAddTask call site's real single-argument shape were
 * confirmed the same way as `fn_800E1E98`'s own comment. Remaining gap
 * is a genuine 16-byte stack-frame-size tie-break (retail's frame is
 * 0x120 bytes, this compile's is 0x110) cascading into 12 total
 * stack-offset-immediate differences - not chased further; declaring
 * pikmin2's own extra (genuinely dead/unused) `u8 fsts;` local made no
 * difference, so the missing 16 bytes come from elsewhere in MWCC's own
 * frame layout heuristics.
 */
s32 __CARDUnlock(s32 channel, u8 flashID[12]) {
    u32 init_val;
    u32 data;

    s32 dummy;
    s32 rlen;
    u32 rshift;

    u32 wk, wk1;
    u32 Ans1 = 0;
    u32 Ans2 = 0;
    u32 *dp;
    u8 rbuf[64];
    u32 para1A = 0;
    u32 para1B = 0;
    u32 para2A = 0;
    u32 para2B = 0;

    CARDControl *card;
    DSPTaskInfo *task;
    CARDDecodeParameters *param;
    u8 *input;
    u8 *output;

    card = (CARDControl *) (lbl_8026B000 + channel * 0x110);
    task = (DSPTaskInfo *) ((u8 *) card + 0x30);
    param = (CARDDecodeParameters *) card->workArea;
    input = (u8 *) ((u8 *) param + sizeof(CARDDecodeParameters));
    input = (u8 *) OSRoundUp32B(input);
    output = input + 32;

    init_val = GetInitVal();

    dummy = fn_800E3DC4();
    rlen = dummy;
    if (fn_800E3C80(channel, init_val, rbuf, rlen, 0) < 0) {
        return CARD_RESULT_NOCARD;
    }

    rshift = (u32) (dummy * 8 + 1);
    wk = exnor_1st(init_val, rshift);
    wk1 = ~(wk ^ (wk >> 7) ^ (wk >> 15) ^ (wk >> 23));
    card->scramble = (wk | ((wk1 << 31) & 0x80000000));
    card->scramble = fn_800E3B14(card->scramble);
    dummy = fn_800E3DC4();
    rlen = 20 + dummy;
    data = 0;
    if (fn_800E3C80(channel, data, rbuf, rlen, 1) < 0) {
        return CARD_RESULT_NOCARD;
    }
    dp = (u32 *) rbuf;
    para1A = *dp++;
    para1B = *dp++;
    Ans1 = *dp++;
    para2A = *dp++;
    para2B = *dp++;
    para1A = (para1A ^ card->scramble);
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    para1B = (para1B ^ card->scramble);
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    Ans1 ^= card->scramble;
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    para2A = (para2A ^ card->scramble);
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    para2B = (para2B ^ card->scramble);
    rshift = (u32) (dummy * 8);
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    rshift = 32 + 1;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    *(u32 *) &input[0] = para2A;
    *(u32 *) &input[4] = para2B;

    param->inputAddr = input;
    param->inputLength = 8;
    param->outputAddr = output;
    param->aramAddr = 0;

    DCFlushRange(input, 8);
    DCInvalidateRange(output, 4);
    DCFlushRange(param, sizeof(CARDDecodeParameters));

    task->priority = 255;
    task->iram_mmem_addr = (u16 *) OSPhysicalToCached(lbl_80259B40);
    task->iram_length = 0x160;
    task->iram_addr = 0;
    task->dsp_init_vector = 0x10;
    task->init_cb = fn_800E49E0;
    task->res_cb = 0;
    task->done_cb = fn_800E4A50;
    task->req_cb = 0;
    fn_800E1E98(task);

    dp = (u32 *) flashID;
    *dp++ = para1A;
    *dp++ = para1B;
    *dp = Ans1;

    return CARD_RESULT_READY;
}
