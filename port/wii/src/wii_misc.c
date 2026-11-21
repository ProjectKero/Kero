/* The port's platform hooks for the Wii build: the log, options, the
 * screen's shape, and the SDK libraries the Wii build has no hardware for. */
#include <ctype.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <dolphin/thp.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "kero_port.h"
#include "game/PortHooks.h"
#include "game/RenderPipelineState.h"
#include "thp/THPPlayer.h"
#include "port.h"
#include "wii.h"
#include "wii_sys.h"

void PortLogLine(const char *line) { WiiSysLog(line); }

/* --- Options ---------------------------------------------------------------- */

/* options.txt in the game's folder holds one `name=value` per line; a name
 * alone means 1. Lines starting with # are comments. */
#define MAX_OPTIONS 32

typedef struct Option {
    char name[32];
    char value[32];
} Option;

static Option sOptions[MAX_OPTIONS];
static s32 sOptionCount = -1;

static char *Trim(char *text) {
    char *end;

    while (isspace((unsigned char) *text)) {
        text++;
    }
    end = text + strlen(text);
    while (end > text && isspace((unsigned char) end[-1])) {
        end--;
    }
    *end = '\0';
    return text;
}

static void LoadOptions(void) {
    const char *folder = WiiSysAppFolder();
    char path[512];
    char line[128];
    FILE *file;

    sOptionCount = 0;
    if (folder == NULL) {
        return;
    }
    snprintf(path, sizeof(path), "%s/options.txt", folder);
    file = fopen(path, "r");
    if (file == NULL) {
        return;
    }
    while (sOptionCount < MAX_OPTIONS && fgets(line, sizeof(line), file) != NULL) {
        char *name = Trim(line);
        char *equals = strchr(name, '=');
        Option *option = &sOptions[sOptionCount];

        if (*name == '\0' || *name == '#') {
            continue;
        }
        if (equals != NULL) {
            *equals = '\0';
            snprintf(option->value, sizeof(option->value), "%s", Trim(equals + 1));
        } else {
            option->value[0] = '\0';
        }
        snprintf(option->name, sizeof(option->name), "%s", Trim(name));
        PortLog("option %s=%s", option->name, option->value);
        sOptionCount++;
    }
    fclose(file);
}

double PortQueryNumber(const char *name, double fallback) {
    s32 i;

    if (sOptionCount < 0) {
        LoadOptions();
    }
    for (i = 0; i < sOptionCount; i++) {
        if (strcasecmp(sOptions[i].name, name) == 0) {
            char *end;
            double number = strtod(sOptions[i].value, &end);

            return end == sOptions[i].value ? 1.0 : number;
        }
    }
    return fallback;
}

/* --- The screen ----------------------------------------------------------- */

/* With the console set to 16:9, the picture is drawn 16:9 squeezed into the
 * frame buffer's 640 pixels, and the TV stretches it back out. */
f32 PortScreenWidth(void) { return WiiVideoWidescreen() ? 4.0f / 3.0f : 1.0f; }

f32 PortFrameWidth(void) { return PortScreenWidth(); }

static f32 sPresentWidth = 1.0f;

void PortPresentWidth(f32 fraction) { sPresentWidth = fraction; }

/* The GPU blacks out the picture outside the middle that PortPresentWidth
 * asked to show, as part of the copy to the frame buffer: just before the
 * game's copy, each side strip of the EFB is copied out with a black clear,
 * so the game's copy carries black sides. The game's copy settings are kept
 * here to be put back after. */
static GXColor sCopyClearColor;
static u32 sCopyClearZ;
static u16 sCopySrcLeft;
static u16 sCopySrcTop;
static u16 sCopySrcWidth = 640;
static u16 sCopySrcHeight = 480;
static u16 sCopyDstWidth = 640;
static u16 sCopyDstHeight = 480;

/* Where the side strips are copied to; nothing reads it. */
#define STRIP_SCRATCH_SIZE (320 * 2 * 640)
static void *sStripScratch;

void __real_GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void __real_GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void __real_GXSetDispCopyDst(u16 wd, u16 ht);
/* The GPU's FIFO lives in MEM1: the processor interface's FIFO write
 * pointer, as the SDK sets it, only reaches the first 64MB of the address
 * space, so a FIFO in the game's heap (MEM2) would be written over MEM1. */
#define GX_FIFO_SIZE 0x40000
static u8 sGxFifo[GX_FIFO_SIZE] ATTRIBUTE_ALIGN(32);

GXFifoObj *__real_GXInit(void *base, u32 size);

GXFifoObj *__wrap_GXInit(void *base, u32 size) {
    (void) base;
    (void) size;
    return __real_GXInit(sGxFifo, sizeof(sGxFifo));
}

void __real_GXCopyDisp(void *dest, GXBool clear);

void __wrap_GXSetCopyClear(GXColor clear_clr, u32 clear_z) {
    sCopyClearColor = clear_clr;
    sCopyClearZ = clear_z;
    __real_GXSetCopyClear(clear_clr, clear_z);
}

void __wrap_GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    sCopySrcLeft = left;
    sCopySrcTop = top;
    sCopySrcWidth = wd;
    sCopySrcHeight = ht;
    __real_GXSetDispCopySrc(left, top, wd, ht);
}

void __wrap_GXSetDispCopyDst(u16 wd, u16 ht) {
    sCopyDstWidth = wd;
    sCopyDstHeight = ht;
    __real_GXSetDispCopyDst(wd, ht);
}

/* With the drawing resolution lowered (WiiSetRenderHeightScale), the frame
 * is drawn into the top of the EFB and the copy stretches it back out. */
static f32 sHeightScale = 1.0f;

static void *StripScratch(void) {
    if (sStripScratch == NULL) {
        u8 *lo = (u8 *) (((u32) WiiArena2Lo() + 31) & ~31u);

        sStripScratch = lo;
        WiiSetArena2Lo(lo + STRIP_SCRATCH_SIZE);
    }
    return sStripScratch;
}

/* The bottom row of the EFB a frame is drawn to, at `scale`. */
static u16 ScaledRow(u16 row, f32 scale) { return (u16) (row * scale + 0.5f) & ~1u; }

/* Called between frames. */
void WiiSetRenderHeightScale(f32 scale) {
    if (scale > sHeightScale) {
        /* The rows a bigger frame takes over were last cleared before the
         * frames shrank: clear them now, with a copy to the scratch. */
        u16 from = ScaledRow(sCopySrcTop + sCopySrcHeight, sHeightScale);
        u16 to = ScaledRow(sCopySrcTop + sCopySrcHeight, scale);

        StripScratch();
        while (from < to) {
            u16 rows = to - from;

            if (rows * sCopySrcWidth * 2 > STRIP_SCRATCH_SIZE) {
                rows = (u16) (STRIP_SCRATCH_SIZE / (sCopySrcWidth * 2)) & ~1u;
            }
            __real_GXSetDispCopySrc(sCopySrcLeft, from, sCopySrcWidth, rows);
            __real_GXSetDispCopyDst(sCopySrcWidth, rows);
            GXSetDispCopyYScale(1.0f);
            __real_GXCopyDisp(sStripScratch, GX_TRUE);
            from += rows;
        }
        __real_GXSetDispCopySrc(sCopySrcLeft, sCopySrcTop, sCopySrcWidth, sCopySrcHeight);
        __real_GXSetDispCopyDst(sCopyDstWidth, sCopyDstHeight);
    }
    sHeightScale = scale;
    PortSetRenderHeightScale(scale);
}

void __wrap_GXCopyDisp(void *dest, GXBool clear) {
    static const GXColor kBlack = {0, 0, 0, 0xFF};
    u16 side = (u16) ((1.0f - sPresentWidth) * 0.5f * (f32) sCopySrcWidth) & ~1u;
    u16 top = sCopySrcTop;
    u16 height = sCopySrcHeight;
    u16 xfbHeight = g_renderState.renderMode.xfbHeight;

    if (sHeightScale != 1.0f) {
        top = ScaledRow(sCopySrcTop, sHeightScale);
        height = ScaledRow(sCopySrcTop + sCopySrcHeight, sHeightScale) - top;
        GXSetDispCopyYScale(GXGetYScaleFactor(height, xfbHeight));
        __real_GXSetDispCopySrc(sCopySrcLeft, top, sCopySrcWidth, height);
    }
    if (sPresentWidth < 1.0f && side != 0) {
        StripScratch();
        __real_GXSetCopyClear(kBlack, sCopyClearZ);
        __real_GXSetDispCopyDst((u16) ((side + 15) & ~15u), sCopyDstHeight);
        __real_GXSetDispCopySrc(sCopySrcLeft, top, side, height);
        __real_GXCopyDisp(sStripScratch, GX_TRUE);
        __real_GXSetDispCopySrc((u16) (sCopySrcLeft + sCopySrcWidth - side), top, side, height);
        __real_GXCopyDisp(sStripScratch, GX_TRUE);
        __real_GXSetDispCopySrc(sCopySrcLeft, top, sCopySrcWidth, height);
        __real_GXSetDispCopyDst(sCopyDstWidth, sCopyDstHeight);
        __real_GXSetCopyClear(sCopyClearColor, sCopyClearZ);
    }
    __real_GXCopyDisp(dest, clear);
    if (sHeightScale != 1.0f) {
        __real_GXSetDispCopySrc(sCopySrcLeft, sCopySrcTop, sCopySrcWidth, sCopySrcHeight);
    }
}

/* The GameCube's depth buffer is the same on every draw, so decals sit
 * exactly on their surfaces without help. */
void PortSetDecalDepthOffset(BOOL on) { (void) on; }

/* --- Matrix library -----------------------------------------------------------
 * The SDK's matrix library, in C (the GameCube's is paired-single assembly). */

void PSMTXIdentity(Mtx m) {
    memset(m, 0, sizeof(Mtx));
    m[0][0] = m[1][1] = m[2][2] = 1.0f;
}

void PSMTXCopy(const Mtx src, Mtx dst) { memmove(dst, src, sizeof(Mtx)); }

void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab) {
    Mtx out;
    s32 i;

    for (i = 0; i < 3; i++) {
        out[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0];
        out[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1];
        out[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2];
        out[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3] + a[i][3];
    }
    memcpy(ab, out, sizeof(Mtx));
}

u32 PSMTXInverse(const Mtx src, Mtx inv) {
    Mtx out;
    f32 det = src[0][0] * src[1][1] * src[2][2] + src[0][1] * src[1][2] * src[2][0] +
              src[0][2] * src[1][0] * src[2][1] - src[2][0] * src[1][1] * src[0][2] -
              src[1][0] * src[0][1] * src[2][2] - src[0][0] * src[2][1] * src[1][2];
    s32 i;

    if (det == 0.0f) {
        return 0;
    }
    det = 1.0f / det;
    out[0][0] = (src[1][1] * src[2][2] - src[2][1] * src[1][2]) * det;
    out[0][1] = -(src[0][1] * src[2][2] - src[2][1] * src[0][2]) * det;
    out[0][2] = (src[0][1] * src[1][2] - src[1][1] * src[0][2]) * det;
    out[1][0] = -(src[1][0] * src[2][2] - src[2][0] * src[1][2]) * det;
    out[1][1] = (src[0][0] * src[2][2] - src[2][0] * src[0][2]) * det;
    out[1][2] = -(src[0][0] * src[1][2] - src[1][0] * src[0][2]) * det;
    out[2][0] = (src[1][0] * src[2][1] - src[2][0] * src[1][1]) * det;
    out[2][1] = -(src[0][0] * src[2][1] - src[2][0] * src[0][1]) * det;
    out[2][2] = (src[0][0] * src[1][1] - src[1][0] * src[0][1]) * det;
    for (i = 0; i < 3; i++) {
        out[i][3] = -(out[i][0] * src[0][3] + out[i][1] * src[1][3] + out[i][2] * src[2][3]);
    }
    memcpy(inv, out, sizeof(Mtx));
    return 1;
}

void PSMTXMultVec(const Mtx m, const Vec *src, Vec *dst) {
    Vec out;

    out.x = m[0][0] * src->x + m[0][1] * src->y + m[0][2] * src->z + m[0][3];
    out.y = m[1][0] * src->x + m[1][1] * src->y + m[1][2] * src->z + m[1][3];
    out.z = m[2][0] * src->x + m[2][1] * src->y + m[2][2] * src->z + m[2][3];
    *dst = out;
}

void PSMTXMultVecSR(const Mtx m, const Vec *src, Vec *dst) {
    Vec out;

    out.x = m[0][0] * src->x + m[0][1] * src->y + m[0][2] * src->z;
    out.y = m[1][0] * src->x + m[1][1] * src->y + m[1][2] * src->z;
    out.z = m[2][0] * src->x + m[2][1] * src->y + m[2][2] * src->z;
    *dst = out;
}

void C_VECAdd(const Vec *a, const Vec *b, Vec *ab) {
    ab->x = a->x + b->x;
    ab->y = a->y + b->y;
    ab->z = a->z + b->z;
}

void C_VECSubtract(const Vec *a, const Vec *b, Vec *a_b) {
    a_b->x = a->x - b->x;
    a_b->y = a->y - b->y;
    a_b->z = a->z - b->z;
}

void C_VECScale(const Vec *src, Vec *dst, f32 scale) {
    dst->x = src->x * scale;
    dst->y = src->y * scale;
    dst->z = src->z * scale;
}

f32 C_VECDotProduct(const Vec *a, const Vec *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

void C_VECCrossProduct(const Vec *a, const Vec *b, Vec *axb) {
    Vec out;

    out.x = a->y * b->z - a->z * b->y;
    out.y = a->z * b->x - a->x * b->z;
    out.z = a->x * b->y - a->y * b->x;
    *axb = out;
}

f32 C_VECSquareMag(const Vec *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

f32 PSVECSquareMag(const Vec *v) { return C_VECSquareMag(v); }

f32 C_VECMag(const Vec *v) { return sqrtf(C_VECSquareMag(v)); }

f32 C_VECSquareDistance(const Vec *a, const Vec *b) {
    Vec diff;

    C_VECSubtract(a, b, &diff);
    return C_VECSquareMag(&diff);
}

void PSMTXTranspose(const Mtx src, Mtx xPose) {
    Mtx out;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out[i][j] = src[j][i];
        }
        out[i][3] = 0.0f;
    }
    memcpy(xPose, out, sizeof(Mtx));
}

/* --- Movies ------------------------------------------------------------------ */

/* The decoder writes the frame's textures through the CPU's cache; the GPU
 * reads memory, so they are stored out before the player draws them. */
s32 __real_THPVideoDecode(void *file, void *tileY, void *tileU, void *tileV, void *work);

s32 __wrap_THPVideoDecode(void *file, void *tileY, void *tileU, void *tileV, void *work) {
    s32 result = __real_THPVideoDecode(file, tileY, tileU, tileV, work);
    u32 lumaSize = g_thpPlayer->videoInfo.xSize * g_thpPlayer->videoInfo.ySize;

    DCStoreRange(tileY, lumaSize);
    DCStoreRange(tileU, lumaSize / 4);
    DCStoreRange(tileV, lumaSize / 4);
    return result;
}
