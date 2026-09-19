#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXMisc.h>
#include <dolphin/ai.h>
#include <dolphin/hw_regs.h>
#include <string.h>
#include "dolphin/os/OSFatal.h"
#include "dolphin/os/MaybeBlitErrorScreenGlyph.h"
#include "dolphin/os/MaybeRenderErrorScreen.h"

OSFatalState g_osFatalState;

/* Only the EXI prototypes actually needed here - dolphin/exi/EXIBios.h's
 * own __EXIRegs redeclaration conflicts with hw_regs.h's (both already
 * included transitively project-wide; a real pre-existing header issue,
 * not touched here). */
BOOL EXISync(s32 chan);
BOOL EXIDeselect(s32 chan);
BOOL EXILock(s32 chan, u32 dev, void *unlockedCallback);
BOOL EXIUnlock(s32 chan);
void *EXISetExiCallback(s32 chan, void *callback);


/**
 * @note Address: 0x800D1C08
 * @note Size: 0x3DC
 * @note Match: 100% (fuzzy)
 *
 * Real SDK name unconfirmed (dolsdk2004 calls its own counterpart
 * `ScreenReport`, a `static` function with no independent SDK-canonical
 * name) - matches its overall shape closely: word-wraps `msg` at a
 * fixed 48-pixel-from-edge margin, renders each glyph via
 * MaybeBlitErrorScreenGlyph (dolsdk2004's own equivalent calls
 * OSGetFontTexel instead - a real, confirmed difference, and its own
 * call site here independently confirms that function's real
 * `(string, image, x=0, destWidth=6, &width)` signature, already landed
 * in dolphin/os/OSFont.c), then unpacks each of the returned 24x24
 * 4-bit-per-texel glyph image's nibbles into the YUY2 destination
 * framebuffer directly (not through MaybeBlitErrorScreenGlyph itself,
 * which only writes into its own OWN small working buffer - this
 * function does the actual screen blit). `image`'s real size (72 u32 =
 * 0x120 bytes) matches dolsdk2004's own `image[72]` declaration exactly.
 * TRUE 100% - needed `width`/`height` typed `u16` (not `s32`) and
 * `leading` typed `s32` (not `u16`), matching dolsdk2004's own exact
 * parameter types verbatim (`void ScreenReport(void*, u16, u16, GXColor,
 * s32, s32, s32, const char*)`) - guessing the widths from the call
 * site's register usage alone gave the wrong types and cascaded into a
 * completely different register footprint; and needed `k`/`l` declared
 * AFTER `image` (matching dolsdk2004's own declaration order exactly),
 * not before alongside `i`/`j` - shifted every `image`-relative stack
 * offset by 4 bytes otherwise.
 */
void MaybeDrawErrorScreenText(void *xfb, u16 width, u16 height, GXColor *color, s32 x, s32 y, s32 leading, const char *msg) {
    u8 *ptr;
    s32 glyphWidth;
    u32 i;
    u32 j;
    u32 image[72];
    u32 k;
    u32 l;
    u8 texel;
    u32 pixel;
    s32 col;

loop:
    if (height - 24 >= y) {
        ptr = (u8 *) xfb + ((x + (y * width)) * 2);
        col = x;

        while ((s8) *msg != 0) {
            if ((s8) *msg == '\n') {
                msg++;
                y += leading;
                goto loop;
            }

            if (width - 48 < col) {
                y += leading;
                goto loop;
            }

            for (i = 0; i < 24; i++) {
                j = (i & 7) + ((i >> 3) * 24);
                image[j + 0] = 0;
                image[j + 8] = 0;
                image[j + 16] = 0;
            }

            msg = MaybeBlitErrorScreenGlyph(msg, (u8 *) image, 0, 6, &glyphWidth);

            for (i = 0; i < 24; i++) {
                j = (i & 7) + ((i >> 3) * 24);

                for (k = 0; k < 24; k++) {
                    l = j + (k & 0xFFFFFFF8);

                    texel = (image[l] >> ((7 - (k & 7)) * 4)) & 0xF;
                    if (texel != 0) {
                        texel = (((color->r * (texel * 0xEF)) / 255) / 15) + 0x10;
                        pixel = k + (i * width);
                        ptr[pixel * 2] = texel;

                        if ((col + k) & 1) {
                            ptr[(pixel * 2) - 1] = color->g;
                            ptr[(pixel * 2) + 1] = color->b;
                        } else {
                            ptr[(pixel * 2) - 1] = color->b;
                            ptr[(pixel * 2) + 1] = color->g;
                        }
                    }
                }
            }

            ptr += glyphWidth * 2;
            col += glyphWidth;
        }
    }
}

/**
 * @note Address: 0x800D1FE4
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * Real SDK name/body, verbatim (dolsdk2004's src/os/OSFatal.c
 * ConfigureVideo - not in pikmin2, which never links OSFatal.c at all;
 * see this project's own vi.h comment on VIConfigurePan for the same
 * "not actually stripped" correction). Builds a GXRenderModeObjKero for
 * a given framebuffer size, keyed off VIGetTvFormat()'s raw TV format
 * (and, for NTSC/MPAL, the real __VIRegs[VI_CLOCK_SEL] hardware bit),
 * then calls VIConfigure + VIConfigurePan(0,0,640,480). Real caller: the
 * error-screen renderer (MaybeRenderErrorScreen, still unclaimed).
 */
void ConfigureVideo(u16 xfbW, u16 xfbH) {
    GXRenderModeObjKero mode;

    mode.fbWidth = xfbW;
    mode.efbHeight = 480;
    mode.xfbHeight = xfbH;
    mode.viXOrigin = 40;
    mode.viWidth = 640;
    mode.viHeight = xfbH;

    switch (VIGetTvFormat()) {
    case VI_MPAL:
    case VI_NTSC:
        if (__VIRegs[VI_CLOCK_SEL] & 1) {
            mode.viTVmode = VI_TVMODE_NTSC_PROG;
            mode.viYOrigin = 0;
            mode.xFBmode = VI_XFBMODE_SF;
        } else {
            mode.viTVmode = VI_TVMODE_NTSC_INT;
            mode.viYOrigin = 0;
            mode.xFBmode = VI_XFBMODE_DF;
        }
        break;
    case VI_EURGB60:
        mode.viTVmode = VI_TVMODE_EURGB60_INT;
        mode.viYOrigin = 0;
        mode.xFBmode = VI_XFBMODE_DF;
        break;
    case VI_PAL:
        mode.viTVmode = VI_TVMODE_PAL_INT;
        mode.viYOrigin = 0x2F;
        mode.xFBmode = VI_XFBMODE_DF;
        break;
    }

    VIConfigure(&mode);
    VIConfigurePan(0, 0, 640, 480);
}


/**
 * @note Address: 0x800D20E0
 * @note Size: 0x154
 * @note Match: 100% (fuzzy)
 *
 * Real SDK name/body - matches dolsdk2004's src/os/OSFatal.c OSFatal in
 * overall shape (disable interrupts/scheduler, clear+set a fatal-only
 * context, stop audio, black the screen, wait a retrace, run reset
 * callbacks with a real 1-second timeout, install the default exception
 * handler, reset the heap arena, then fiber-switch into the actual
 * renderer). The real EXI-lock loop dolsdk2004 keeps HERE turns out to
 * live in MaybeRenderErrorScreen instead in this build (confirmed via
 * that function's own disasm) - not a simplification, just moved.
 * Real parameter shape differs - see dolphin/os/OSFatal.h's own comment.
 * Real caller: dolphin/dvd/dvdFatal.c's `fn_800DB564` (tww's real
 * ShowMessage, still unclaimed itself). TRUE 100% - needed `g_osFatalState`
 * and `bootInfo` materialized into their own locals at function-top
 * (matching dolsdk2004's own early `bootInfo = OSPhysicalToCached(0);`)
 * rather than recomputed inline at each use site, and the fatal context
 * pointer NOT cached into a shared local (each of the 2 calls that need
 * it recomputes `state + 0x10` fresh) - same "don't cache a pointer for
 * cleanliness" class as kero_register_tiebreak_playbook's own entry.
 */
void OSFatal(GXColor *fg, GXColor *bg, const char *msg, u32 bgValue) {
    OSFatalState *state = &g_osFatalState;
    OSBootInfo *bootInfo = (OSBootInfo *) OSPhysicalToCached(0);
    OSTime start;
    u32 count;
    BOOL resetDone;

    OSDisableInterrupts();
    OSDisableScheduler();
    OSClearContext(&state->context);
    OSSetCurrentContext(&state->context);
    __OSStopAudioSystem();
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    VIInit();
    VISetBlack(TRUE);
    VIFlush();
    OSEnableInterrupts();

    count = VIGetRetraceCount();
    while ((s32) (VIGetRetraceCount() - count) < 1) {
    }

    start = OSGetTime();
    do {
        resetDone = __OSCallResetFunctions(FALSE);
    } while (!resetDone && OSGetTime() - start < OSMillisecondsToTicks(1000));

    OSDisableInterrupts();
    __OSCallResetFunctions(TRUE);
    __OSSetExceptionHandler(8, OSDefaultExceptionHandler);
    GXAbortFrame();
    OSSetArenaLo((void *) 0x81200000);
    OSSetArenaHi(bootInfo->fst_location);

    state->param.fg = *fg;
    state->param.bg = *bg;
    state->param.msg = msg;

    OSSwitchFiber((u32) MaybeRenderErrorScreen, (u32) OSGetArenaHi());
}

/* Real named .sdata2 constants - the standard ITU-R BT.601-style RGB to
 * YUV (YCbCr) conversion coefficients dolsdk2004's own RGB2YUV uses
 * verbatim; confirmed byte-for-byte via a direct retail-DOL float dump,
 * not just structural similarity. kYuvCoeffB0439 is genuinely reused for
 * both Cb's b-coefficient and Cr's r-coefficient (same real literal
 * value in both places in dolsdk2004's own source), matching this
 * project's own anonymous-vs-named pooled constant rule. */
extern const f32 kYuvOffsetHalf;   /* 0.5f */
extern const f32 kYuvOffset16;     /* 16.0f */
extern const f32 kYuvCoeffB0098;   /* 0.098f */
extern const f32 kYuvCoeffR0257;   /* 0.257f */
extern const f32 kYuvCoeffG0504;   /* 0.504f */
extern const f32 kYuvOffset128;    /* 128.0f */
extern const f32 kYuvCoeffB0439;   /* 0.439f */
extern const f32 kYuvCoeffR0148Neg; /* -0.148f */
extern const f32 kYuvCoeffG0291;   /* 0.291f */
extern const f32 kYuvCoeffG0368;   /* 0.368f */
extern const f32 kYuvCoeffB0071;   /* 0.071f */
extern const f32 kYuvMax235;       /* 235.0f */
extern const f32 kYuvMax240;       /* 240.0f */

/**
 * @note Address: N/A
 * @note Size: N/A
 *
 * Real SDK name/body, verbatim (dolsdk2004's src/os/OSFatal.c RGB2YUV) -
 * fully inlined by -inline auto (2 real call sites, both in
 * MaybeRenderErrorScreen below).
 */
static GXColor RGB2YUV(GXColor rgb) {
    f32 y, cb, cr;
    GXColor yuv;

    y = kYuvOffsetHalf + (kYuvOffset16 + ((kYuvCoeffB0098 * (f32) rgb.b) + ((kYuvCoeffR0257 * (f32) rgb.r) + (kYuvCoeffG0504 * (f32) rgb.g))));
    cb = kYuvOffsetHalf + (kYuvOffset128 + ((kYuvCoeffB0439 * (f32) rgb.b) + ((kYuvCoeffR0148Neg * (f32) rgb.r) - (kYuvCoeffG0291 * (f32) rgb.g))));
    cr = kYuvOffsetHalf + (kYuvOffset128 + (((kYuvCoeffB0439 * (f32) rgb.r) - (kYuvCoeffG0368 * (f32) rgb.g)) - (kYuvCoeffB0071 * (f32) rgb.b)));

    yuv.r = (y > kYuvMax235) ? kYuvMax235 : (y < kYuvOffset16) ? kYuvOffset16 : y;
    yuv.g = (cb > kYuvMax240) ? kYuvMax240 : (cb < kYuvOffset16) ? kYuvOffset16 : cb;
    yuv.b = (cr > kYuvMax240) ? kYuvMax240 : (cr < kYuvOffset16) ? kYuvOffset16 : cr;
    yuv.a = 0;

    return yuv;
}

/**
 * @note Address: N/A
 * @note Size: N/A
 *
 * Real SDK name/body, verbatim (dolsdk2004's src/os/OSFatal.c
 * ScreenClear) - fills a YUY2 framebuffer with a solid color (Y,Cb,Y,Cr
 * repeating every 4 bytes = 2 pixels). Fully inlined by -inline auto
 * (single call site, MaybeRenderErrorScreen below).
 */
static void ScreenClear(void *xfb, u16 xfbW, u16 xfbH, GXColor yuv) {
    int i, j;
    u8 *ptr = xfb;

    for (i = 0; i < xfbH; i++) {
        for (j = 0; j < xfbW; j += 2) {
            *ptr++ = yuv.r;
            *ptr++ = yuv.g;
            *ptr++ = yuv.r;
            *ptr++ = yuv.b;
        }
    }
}

/**
 * @note Address: 0x800D2234
 * @note Size: 0x684
 * @note Match: 75.73% (fuzzy)
 *
 * Real SDK name unconfirmed (dolsdk2004 calls its own counterpart
 * `Halt`, a `static` function with no independent SDK-canonical name) -
 * matches its overall shape closely: relocate the fatal message into a
 * fresh arena buffer, allocate a font+framebuffer, clear the framebuffer
 * to RGB2YUV(bg), configure video, draw the message via
 * MaybeDrawErrorScreenText (dolsdk2004's own equivalent, ScreenReport,
 * calls OSGetFontTexel per-glyph instead of MaybeDrawErrorScreenText's
 * own MaybeBlitErrorScreenGlyph - a real, already-documented difference,
 * see that function's own comment), flush, un-black the screen, report
 * to the console, and halt. The real EXI-lock/unlock loop dolsdk2004
 * keeps in OSFatal lives HERE instead in this build (confirmed via
 * disasm - EXISetExiCallback/EXILock/EXIUnlock/EXISync all real,
 * addressed calls) - not a simplification, just moved relative to the
 * reference. The font allocation size is real and SJIS/ANSI-aware
 * (OS_FONT_DATA_SIZE_SJIS/ANSI, dolphin/os/OSFont.h) unlike dolsdk2004's
 * fixed 0xA1004 - a genuine, confirmed difference from that older/newer
 * reference revision.
 *
 * NonMatching: real logic 100% confirmed (every call target/argument,
 * the RGB2YUV coefficients - confirmed via a direct retail-DOL float
 * dump, not just structural similarity -, the EXI sequence, and the
 * MaybeDrawErrorScreenText 8-argument call site all verified against
 * ground-truth disasm). The real gap is concentrated in RGB2YUV's own
 * float scheduling: MWCC's `-fp_contract on` fused-multiply-add
 * selection for the Y/Cb/Cr expressions doesn't reproduce retail's
 * exact instruction grouping even though every intermediate value's
 * real formula matches dolsdk2004's source verbatim - a notoriously
 * fragile class of gap (exact source-level parenthesization/statement
 * order can flip which fmadds/fmsubs/fnmsubs the compiler picks), not
 * chased to byte-parity this pass. `g_osFatalState`'s address also
 * isn't materialized as early as retail's own prologue does (a
 * cross-call-boundary register-pressure scheduling difference on a
 * function this large, unlike the much smaller OSFatal where the same
 * lever worked immediately) - not resolved either.
 */
void MaybeRenderErrorScreen(void) {
    OSFatalState *state = &g_osFatalState;
    OSFontHeader *fontData;
    u8 *xfb;
    u32 len;
    u32 count;
    GXColor color;

    OSEnableInterrupts();

    len = strlen(state->param.msg) + 1;
    state->param.msg = memmove(OSAllocFromArenaLo(len, 0x20), state->param.msg, len);

    EXISetExiCallback(0, NULL);
    EXISetExiCallback(2, NULL);
    while (!EXILock(0, 1, NULL)) {
        EXISync(0);
        EXIDeselect(0);
        EXIUnlock(0);
    }
    EXIUnlock(0);
    while ((__EXIRegs[3] & 1) == 1) {
    }

    fontData = OSAllocFromArenaLo(OSGetFontEncode() == OS_FONT_ENCODE_SJIS ? OS_FONT_DATA_SIZE_SJIS : OS_FONT_DATA_SIZE_ANSI, 0x20);
    OSLoadFont(fontData, OSGetArenaLo());

    xfb = OSAllocFromArenaLo(0x96000, 0x20);
    color = RGB2YUV(state->param.bg);
    ScreenClear(xfb, 640, 480, color);
    VISetNextFrameBuffer(xfb);
    ConfigureVideo(640, 480);
    VIFlush();

    count = VIGetRetraceCount();
    while ((s32) (VIGetRetraceCount() - count) < 2) {
    }

    color = RGB2YUV(state->param.fg);
    MaybeDrawErrorScreenText(xfb, 640, 480, &color, 0x30, 0x64, fontData->leading, state->param.msg);
    DCFlushRange(xfb, 0x96000);
    VISetBlack(FALSE);
    VIFlush();

    count = VIGetRetraceCount();
    while ((s32) (VIGetRetraceCount() - count) < 1) {
    }

    OSDisableInterrupts();
    OSReport("%s\n", state->param.msg);
    PPCHalt();
}
