#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>
#include <dolphin/exi/EXIBios.h>
#include <string.h>

/* Real card-info array (size 0x110 per CARDControl, see include/dolphin/card.h)
 * - see dolphin/card/CARDBios.c's own comment for the other real-SDK users of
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

/* Real siblings, defined at the end of this file (matches the real SDK
 * source's own file order, which forward-declares both as `static`
 * before __CARDUnlock and defines them, without repeating `static`,
 * afterward). */
static void InitCallback(void *dspTask);
static void DoneCallback(void *dspTask);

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

static inline u32 exnor_1st(volatile long long data, u32 rshift) {
    u32 wk;
    u32 w = data;
    u32 i;

    for (i = 0; i < rshift; i++) {
        wk = ~(((w ^ (w >> 7)) ^ (w >> 15)) ^ (w >> 23));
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

/**
 * @note Address: 0x800E3B14
 * @note Size: 0x16C
 *
 * Real SDK function `bitrev` (Dolphin CARD library) - previously landed
 * generically as this file's own fn_800E3B14 (a size-only match against
 * pikmin2's identically-built src/Dolphin/card/CARDUnlock.c); ported
 * directly from that real source now that it's contiguous with this
 * file's own claim. TRUE 100%.
 */
u32 bitrev(u32 data) {
    u32 wk;
    u32 i;
    u32 k = 0;
    u32 j = 1;

    wk = 0;
    for (i = 0; i < 32; i++) {
        if (i > 15) {
            if (i == 31) {
                wk |= (((data & (0x01 << 31)) >> 31) & 0x01);
            } else {
                wk |= ((data & (0x01 << i)) >> j);
                j += 2;
            }
        } else {
            wk |= ((data & (0x01 << i)) << (31 - i - k));
            k++;
        }
    }
    return wk;
}

/**
 * @note Address: 0x800E3C80
 * @note Size: 0x144
 *
 * Real SDK function `ReadArrayUnlock` (Dolphin CARD library) - previously
 * landed generically as this file's own fn_800E3C80 (a size-only match
 * against pikmin2's identically-built src/Dolphin/card/CARDUnlock.c);
 * ported directly from that real source now that it's contiguous with
 * this file's own claim. TRUE 100%.
 */
s32 ReadArrayUnlock(s32 channel, u32 data, void *buffer, s32 rlen, s32 mode) {
    CARDControl *card;
    BOOL err;
    u8 cmd[5];

    card = (CARDControl *) (lbl_8026B000 + channel * 0x110);
    if (!EXISelect(channel, 0, 4)) {
        return CARD_RESULT_NOCARD;
    }

    data &= 0xfffff000;
    memset(cmd, 0, 5);
    cmd[0] = 0x52;
    if (mode == 0) {
        cmd[1] = (u8) ((data >> 29) & 0x03);
        cmd[2] = (u8) ((data >> 21) & 0xff);
        cmd[3] = (u8) ((data >> 19) & 0x03);
        cmd[4] = (u8) ((data >> 12) & 0x7f);
    } else {
        cmd[1] = (u8) ((data & 0xff000000) >> 24);
        cmd[2] = (u8) ((data & 0x00ff0000) >> 16);
    }

    err = FALSE;
    err |= !EXIImmEx(channel, cmd, 5, 1);
    err |= !EXIImmEx(channel, card->workArea->header.buffer, card->latency, 1);
    err |= !EXIImmEx(channel, buffer, rlen, 0);
    err |= !EXIDeselect(channel);

    return err ? CARD_RESULT_NOCARD : CARD_RESULT_READY;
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
 * @note Address: 0x800E3DC4
 * @note Size: 0xC4
 *
 * Real SDK function `DummyLen` (Dolphin CARD library) - previously landed
 * generically as this file's own fn_800E3DC4 (a size-only match against
 * pikmin2's identically-built src/Dolphin/card/CARDUnlock.c); ported
 * directly from that real source now that it's contiguous with this
 * file's own claim.
 *
 * 100% byte-exact match. Retail reserves 8 more stack-frame bytes than
 * the 4 named locals alone account for (0x28 vs 0x20, shifting the 3
 * callee-saved-register save/restore offsets accordingly) - reordering
 * the 4 real locals had no effect, but adding a genuinely unused 5th
 * `u32 pad` local (never read or written, matching pikmin2's own
 * identical 4-local source exactly otherwise) reproduces retail's frame
 * size exactly. Likely a real 5th local in retail's own source that -O4
 * fully dead-code-eliminated everywhere except its stack-slot
 * reservation.
 */
s32 DummyLen(void) {
    u32 tick;
    u32 wk;
    s32 tmp;
    u32 max;
    u32 pad;

    wk = 1;
    max = 0;
    tick = OSGetTick();
    CARDSrand(tick);

    tmp = CARDRand();
    tmp &= 0x0000001f;
    tmp += 1;
    while ((tmp < 4) && (max < 10)) {
        tick = OSGetTick();
        tmp = (s32) (tick << wk);
        wk++;
        if (wk > 16) {
            wk = 1;
        }
        CARDSrand((u32) tmp);
        tmp = CARDRand();
        tmp &= 0x0000001f;
        tmp += 1;
        max++;
    }
    if (tmp < 4) {
        tmp = 4;
    }

    return tmp;
}

/**
 * @note Address: 0x800E3E88
 * @note Size: 0xB58
 *
 * Real SDK function `__CARDUnlock` (Dolphin CARD library) - confirmed via
 * an exact-size match on 3 sibling functions in this same
 * previously-unclaimed blob (bitrev, 0x16C; ReadArrayUnlock, 0x144;
 * DummyLen, 0xC4 - all 3 now landed above, real sizes confirmed against
 * pikmin2's own identically-built Dolphin SDK, see kero_pikmin2_sdk_match
 * memory) plus this function's own real `lbl_8026B000[channel]`
 * (CARDControl, size 0x110) `+0x2C` scramble field access, which
 * include/dolphin/card.h already documents as "for __CARDUnlock()".
 * Ported directly from pikmin2's own byte-identical-SDK
 * src/Dolphin/card/CARDUnlock.c, adapted to this project's own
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
 * own done-callback, `DoneCallback` - not this function's own concern).
 *
 * TRUE 100% - every field offset/call argument checked against
 * build/GKREB2/asm/auto_01_800E37F4_text.s; the DSPAddTask call site's
 * real single-argument shape was confirmed the same way as
 * `fn_800E1E98`'s own comment. The prior 16-byte stack-frame tie-break
 * was closed by decomp-permuter: several local pointer/value aliases
 * (see the `card`/`task`/`&input[0]` accesses below going through a
 * temporary before use) plus widening `exnor_1st`'s parameter to
 * `volatile long long` reproduce retail's exact 0x120-byte frame and
 * register allocation. Raw instruction bytes independently verified
 * identical via objdump (726/726 words), not just the reported match
 * percentage.
 */
s32 __CARDUnlock(s32 channel, u8 flashID[12]) {
    u32 init_val;
    DSPTaskInfo *new_var3;
    u32 data;
    u32 *new_var4;
    s32 dummy;
    s32 rlen;
    u32 rshift;
    int new_var;
    u32 wk;
    u32 wk1;
    u32 Ans1 = 0;
    u32 Ans2 = 0;
    u32 *dp;
    u8 rbuf[64];
    u32 para1A = 0;
    CARDControl *new_var2;
    u32 para1B = 0;
    u32 para2A = 0;
    u32 para2B = 0;
    unsigned long long new_var5;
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

    dummy = DummyLen();
    rlen = dummy;
    if (ReadArrayUnlock(channel, init_val, rbuf, rlen, 0) < 0) {
        return new_var = CARD_RESULT_NOCARD;
    }

    rshift = (u32) (dummy * 8 + 1);
    wk = exnor_1st(init_val, rshift);
    wk1 = ~(wk ^ (wk >> 7) ^ (wk >> 15) ^ (wk >> 23));
    card->scramble = (wk | ((wk1 << 31) & 0x80000000));
    card->scramble = bitrev(card->scramble);
    dummy = DummyLen();
    rlen = 20 + dummy;
    data = 0;
    if (ReadArrayUnlock(channel, data, rbuf, rlen, 1) < 0) {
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
    new_var2 = card;
    new_var5 = 7;
    wk = exnor(new_var2->scramble, rshift);
    wk1 = ~(wk ^ (wk << new_var5) ^ (wk << 15) ^ (wk << 23));
    new_var2->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    para1B = (para1B ^ new_var2->scramble);
    rshift = 32;
    wk = exnor(new_var2->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    new_var2->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    Ans1 ^= card->scramble;
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    new_var2->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    para2A = (para2A ^ card->scramble);
    rshift = 32;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << new_var5) ^ (wk << 15) ^ (wk << 23));
    new_var2->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    para2B = (para2B ^ card->scramble);
    rshift = (u32) (dummy * 8);
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << new_var5) ^ (wk << 15) ^ (wk << 23));
    new_var2->scramble = (wk | ((wk1 >> 31) & 0x00000001));
    rshift = 32 + 1;
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    new_var4 = (u32 *) &input[0];
    *new_var4 = para2A;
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
    task->init_cb = InitCallback;
    task->res_cb = 0;
    task->done_cb = DoneCallback;
    new_var3 = task;
    new_var3->req_cb = 0;
    fn_800E1E98(task);

    dp = (u32 *) flashID;
    *dp++ = para1A;
    *dp++ = para1B;
    *dp = Ans1;

    return CARD_RESULT_READY;
}

/**
 * @note Address: 0x800E49E0
 * @note Size: 0x70
 *
 * Real SDK function `InitCallback` (Dolphin CARD library, file-static in
 * the real source) - DSPTaskInfo::init_cb for the DSP task __CARDUnlock
 * sets up above. Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDUnlock.c.
 */
static void InitCallback(void *dspTask) {
    s32 chan;
    CARDControl *card;
    DSPTaskInfo *task;
    CARDDecodeParameters *param;

    task = dspTask;
    for (chan = 0; chan < 2; ++chan) {
        card = (CARDControl *) (lbl_8026B000 + chan * 0x110);
        if ((DSPTaskInfo *) &card->task == task) {
            break;
        }
    }
    param = (CARDDecodeParameters *) card->workArea;

    DSPSendMailToDSP(0xff000000);
    while (DSPCheckMailToDSP()) { }

    DSPSendMailToDSP((u32) param);
    while (DSPCheckMailToDSP()) { }
}

/**
 * @note Address: 0x800E4A50
 * @note Size: 0x324
 *
 * Real SDK function `DoneCallback` (Dolphin CARD library, file-static in
 * the real source) - DSPTaskInfo::done_cb for the DSP task __CARDUnlock
 * sets up above; finishes decoding the scrambled flashID payload and
 * hands the final result to __CARDMountCallback. Ported directly from
 * pikmin2's identically-built src/Dolphin/card/CARDUnlock.c.
 */
static void DoneCallback(void *dspTask) {
    u8 rbuf[64];
    u32 data;
    s32 dummy;
    s32 rlen;
    u32 rshift;

    u8 unk;
    u32 wk, wk1;
    u32 Ans2;

    s32 chan;
    CARDControl *card;
    s32 result;
    DSPTaskInfo *task;
    CARDDecodeParameters *param;

    u8 *input;
    u8 *output;
    task = dspTask;
    for (chan = 0; chan < 2; ++chan) {
        card = (CARDControl *) (lbl_8026B000 + chan * 0x110);
        if ((DSPTaskInfo *) &card->task == task) {
            break;
        }
    }

    param = (CARDDecodeParameters *) card->workArea;
    input = (u8 *) ((u8 *) param + sizeof(CARDDecodeParameters));
    input = (u8 *) OSRoundUp32B(input);
    output = input + 32;

    Ans2 = *(u32 *) output;
    dummy = DummyLen();
    rlen = dummy;
    data = ((Ans2 ^ card->scramble) & 0xffff0000);
    if (ReadArrayUnlock(chan, data, rbuf, rlen, 1) < 0) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }

    rshift = (u32) ((dummy + 4 + card->latency) * 8 + 1);
    wk = exnor(card->scramble, rshift);
    wk1 = ~(wk ^ (wk << 7) ^ (wk << 15) ^ (wk << 23));
    card->scramble = (wk | ((wk1 >> 31) & 0x00000001));

    dummy = DummyLen();
    rlen = dummy;
    data = (((Ans2 << 16) ^ card->scramble) & 0xffff0000);
    if (ReadArrayUnlock(chan, data, rbuf, rlen, 1) < 0) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }
    result = __CARDReadStatus(chan, &unk);
    if (!EXIProbe(chan)) {
        EXIUnlock(chan);
        __CARDMountCallback(chan, CARD_RESULT_NOCARD);
        return;
    }
    if (result == CARD_RESULT_READY && !(unk & 0x40)) {
        EXIUnlock(chan);
        result = CARD_RESULT_IOERROR;
    }
    __CARDMountCallback(chan, result);
}
