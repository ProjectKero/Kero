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

/* Blacks out the frame buffer outside the middle that PortPresentWidth asked
 * to show. It writes past the CPU's cache, to the memory the GPU copied the
 * frame to. */
void WiiBlackenSides(void *xfb, u32 width, u32 height) {
    u32 side = (u32) ((1.0f - sPresentWidth) * 0.5f * (f32) width) & ~1u;
    volatile u32 *row = (volatile u32 *) OSCachedToUncached(xfb);
    u32 y;

    if (sPresentWidth >= 1.0f || side == 0) {
        return;
    }
    for (y = 0; y < height; y++) {
        u32 x;

        /* Two pixels a word, as Y Cb Y Cr: black. */
        for (x = 0; x < side / 2; x++) {
            row[x] = 0x10801080;
            row[width / 2 - 1 - x] = 0x10801080;
        }
        row += width / 2;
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

/* --- Movies ------------------------------------------------------------------
 * The THP decoder is paired-single assembly; until it has a C version, the
 * movies are skipped. */

BOOL THPInit(void) { return FALSE; }

s32 THPVideoDecode(void *file, void *tileY, void *tileU, void *tileV, void *work) {
    (void) file;
    (void) tileY;
    (void) tileU;
    (void) tileV;
    (void) work;
    return 1;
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
