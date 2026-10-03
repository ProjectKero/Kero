/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/sweep_data/sweep_data_80183BB8.h"
#include "game/sweep_data/sweep_data_8018BB38.h"

#pragma force_active on


/* The lookahead-descriptor tag itself - see CurveKey's own comment
 * above for the full cross-validation that makes `nextKeyCount`/
 * `nextFinalFrame` real (not guessed) names. */
typedef struct {
    u16 nextKeyCount;
    u16 nextFinalFrame;
} AnimCurveNextTag;


CurveKey g_textBannerCurves07Keys12[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_textBannerCurves07Keys14[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_textBannerCurves07Keys13[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_textBannerCurves07Keys15[7] = {
    {{0}, 0, 0},
    {{-1.42f}, 8, 0},
    {{-0.23f}, 13, 0},
    {{-0.72f}, 18, 0},
    {{-0.47f}, 23, 0},
    {{-0.47f}, 35, 1},
    {{-7.2f, 0.0f, 0.22f}, 40, 0},
};

CurveKey g_textBannerCurves07Keys16[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_textBannerCurves07Keys17[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_textBannerCurves07Keys18[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

struct {
    CurveKey selfCurve[5];
    AnimCurveNextTag nextTag;
    struct {
        CurveKey *ptr0;
        AnimCurveNextTag nextTag;
    } entries[19];
    CurveKey *p40;
} g_textBannerCurves07 = {
    {
        {{0}, 0, 0},
        {{1.5f, -1.5f}, 8, 0},
        {{0.25f, -0.25f}, 13, 0},
        {{0.75f, -0.75f}, 18, 0},
        {{0.5f, -0.5f}, 23, 0},
    },
    { 8, 40 },
    {
        { g_textBannerCurves07Keys00, { 5, 23 } },
        { g_textBannerCurves07Keys01, { 5, 23 } },
        { g_textBannerCurves07Keys02, { 5, 23 } },
        { g_textBannerCurves07Keys03, { 5, 23 } },
        { g_textBannerCurves07Keys04, { 8, 40 } },
        { g_textBannerCurves07Keys05, { 5, 23 } },
        { g_textBannerCurves07Keys06, { 5, 23 } },
        { g_textBannerCurves07Keys07, { 5, 23 } },
        { g_textBannerCurves07Keys08, { 5, 23 } },
        { g_textBannerCurves07Keys09, { 7, 40 } },
        { g_textBannerCurves07Keys10, { 5, 23 } },
        { g_textBannerCurves07Keys11, { 5, 23 } },
        { g_textBannerCurves07Keys12, { 5, 23 } },
        { g_textBannerCurves07Keys13, { 5, 23 } },
        { g_textBannerCurves07Keys14, { 7, 40 } },
        { g_textBannerCurves07Keys15, { 5, 23 } },
        { g_textBannerCurves07Keys16, { 5, 23 } },
        { g_textBannerCurves07Keys17, { 5, 23 } },
        { g_textBannerCurves07.selfCurve, { 5, 23 } },
    },
    g_textBannerCurves07Keys18,
};

CurveKey g_textBannerCurves08Keys00[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{3.0f}, 18, 0},
    {{1.45f}, 22, 1},
    {{1.5f}, 30, 0},
    {{8.5f}, 35, 0},
    {{1.5f}, 40, 1},
    {{1.5f}, 60, 1},
    {{5.0f, 4.0f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys01[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys02[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.4f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys04[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys03[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.4f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys05[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-1.0f}, 10, 0},
    {{-1.0f}, 18, 1},
    {{-2.7f}, 22, 1},
    {{-2.5f}, 30, 0},
    {{-7.5f}, 35, 0},
    {{-2.5f}, 40, 1},
    {{-2.5f}, 60, 1},
    {{-5.853f, 5.94f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys06[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys07[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.433f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys09[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys08[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.433f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys10[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{1.0f}, 10, 0},
    {{1.0f}, 18, 1},
    {{-0.7f}, 22, 1},
    {{-0.5f}, 30, 0},
    {{-1.5f}, 35, 0},
    {{-0.5f}, 40, 1},
    {{-0.5f}, 60, 1},
    {{-1.045f, 8.57f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys11[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys12[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys14[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys13[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys15[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-2.0f}, 10, 0},
    {{-2.0f}, 18, 1},
    {{-3.7f}, 22, 1},
    {{-3.5f}, 30, 0},
    {{-10.5f}, 35, 0},
    {{-3.5f}, 40, 1},
    {{-3.5f}, 60, 1},
    {{-7.545f, 4.1f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys16[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys17[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.5f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys19[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys18[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.5f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys20[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{5.0f}, 18, 0},
    {{3.25f}, 22, 1},
    {{3.49f, 0.0f, -0.0f}, 30, 0},
    {{8.5f}, 35, 0},
    {{3.49f, 0.0f, -0.0f}, 40, 1},
    {{3.49f, 0.0f, -0.0f}, 60, 1},
    {{6.439f, 6.16f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys21[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys22[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys24[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys23[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys25[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{2.0f}, 10, 0},
    {{2.0f}, 18, 1},
    {{0.15f}, 22, 1},
    {{0.5f}, 30, 0},
    {{1.5f}, 35, 0},
    {{0.5f}, 40, 1},
    {{0.5f}, 60, 1},
    {{1.211f, 8.51f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys26[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys27[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.2f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys29[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys28[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.2f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys30[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0}, 10, 0},
    {{0}, 18, 1},
    {{-1.8f}, 22, 1},
    {{-1.5f}, 30, 0},
    {{-4.5f}, 35, 0},
    {{-1.5f}, 40, 1},
    {{-1.5f}, 60, 1},
    {{-3.669f, 7.49f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys31[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys32[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.55f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys34[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys33[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.55f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys35[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{4.0f}, 18, 0},
    {{2.15f}, 22, 1},
    {{2.5f}, 30, 0},
    {{5.5f}, 35, 0},
    {{2.5f}, 40, 1},
    {{2.5f}, 60, 1},
    {{4.494f, 7.36f}, 65, 0},
};

CurveKey g_textBannerCurves08Keys36[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys37[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves08Keys38[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

struct {
    CurveKey selfCurve[7];
    AnimCurveNextTag nextTag;
    struct {
        CurveKey *ptr0;
        AnimCurveNextTag nextTag;
    } entries[39];
    CurveKey *p80;
} g_textBannerCurves08 = {
    {
        {{0.5f, -0.5f}, 0, 0},
        {{0.5f, -0.5f}, 5, 0},
        {{0.5f, -0.5f}, 18, 0},
        {{0.30000001192092896f, -0.5f}, 22, 0},
        {{0.5f, -0.5f}, 30, 0},
        {{1.5f, -1.5f}, 35, 0},
        {{0.5f, -0.5f}, 40, 0},
    },
    { 9, 65 },
    {
        { g_textBannerCurves08Keys00, { 7, 40 } },
        { g_textBannerCurves08Keys01, { 7, 40 } },
        { g_textBannerCurves08Keys02, { 7, 40 } },
        { g_textBannerCurves08Keys03, { 7, 40 } },
        { g_textBannerCurves08Keys04, { 10, 65 } },
        { g_textBannerCurves08Keys05, { 8, 40 } },
        { g_textBannerCurves08Keys06, { 8, 40 } },
        { g_textBannerCurves08Keys07, { 8, 40 } },
        { g_textBannerCurves08Keys08, { 8, 40 } },
        { g_textBannerCurves08Keys09, { 10, 65 } },
        { g_textBannerCurves08Keys10, { 8, 40 } },
        { g_textBannerCurves08Keys11, { 8, 40 } },
        { g_textBannerCurves08Keys12, { 8, 40 } },
        { g_textBannerCurves08Keys13, { 8, 40 } },
        { g_textBannerCurves08Keys14, { 10, 65 } },
        { g_textBannerCurves08Keys15, { 8, 40 } },
        { g_textBannerCurves08Keys16, { 8, 40 } },
        { g_textBannerCurves08Keys17, { 8, 40 } },
        { g_textBannerCurves08Keys18, { 8, 40 } },
        { g_textBannerCurves08Keys19, { 9, 65 } },
        { g_textBannerCurves08Keys20, { 7, 40 } },
        { g_textBannerCurves08Keys21, { 7, 40 } },
        { g_textBannerCurves08Keys22, { 7, 40 } },
        { g_textBannerCurves08Keys23, { 7, 40 } },
        { g_textBannerCurves08Keys24, { 10, 65 } },
        { g_textBannerCurves08Keys25, { 8, 40 } },
        { g_textBannerCurves08Keys26, { 8, 40 } },
        { g_textBannerCurves08Keys27, { 8, 40 } },
        { g_textBannerCurves08Keys28, { 8, 40 } },
        { g_textBannerCurves08Keys29, { 10, 65 } },
        { g_textBannerCurves08Keys30, { 8, 40 } },
        { g_textBannerCurves08Keys31, { 8, 40 } },
        { g_textBannerCurves08Keys32, { 8, 40 } },
        { g_textBannerCurves08Keys33, { 8, 40 } },
        { g_textBannerCurves08Keys34, { 9, 65 } },
        { g_textBannerCurves08Keys35, { 7, 40 } },
        { g_textBannerCurves08Keys36, { 7, 40 } },
        { g_textBannerCurves08Keys37, { 7, 40 } },
        { g_textBannerCurves08.selfCurve, { 7, 40 } },
    },
    g_textBannerCurves08Keys38,
};

CurveKey g_textBannerCurves09Keys00[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{5.5f}, 18, 0},
    {{2.72f}, 22, 1},
    {{1.2f}, 30, 0},
    {{3.6f}, 35, 0},
    {{1.2f}, 40, 1},
    {{1.2f}, 60, 1},
    {{3.0f, 6.8f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys01[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys02[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.4f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys04[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys03[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.4f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys05[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f}, 10, 0},
    {{-0.5f}, 18, 1},
    {{-3.4f}, 22, 1},
    {{-4.0f}, 30, 0},
    {{-12.0f}, 35, 0},
    {{-4.0f}, 40, 1},
    {{-4.0f}, 60, 1},
    {{-7.6f, 3.3f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys06[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys07[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.433f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys09[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys08[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.433f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys10[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{1.5f}, 10, 0},
    {{1.5f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-2.0f}, 30, 0},
    {{-6.0f}, 35, 0},
    {{-2.0f}, 40, 1},
    {{-2.0f}, 60, 1},
    {{-5.0f, 6.2f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys11[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys12[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys14[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys13[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys15[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-1.5f}, 10, 0},
    {{-1.5f}, 18, 1},
    {{-4.4f}, 22, 1},
    {{-5.0f}, 30, 0},
    {{-15.0f}, 35, 0},
    {{-5.0f}, 40, 1},
    {{-5.0f}, 60, 1},
    {{-8.0f, 1.4f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys16[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys17[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.5f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys19[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys18[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.5f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys20[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{4.5f}, 18, 0},
    {{1.66f}, 22, 1},
    {{0.38f}, 30, 0},
    {{1.2f}, 35, 0},
    {{0.38f}, 40, 1},
    {{0.38f}, 60, 1},
    {{1.0f, 7.0f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys21[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys22[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys24[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys23[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys25[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{2.5f}, 18, 1},
    {{-0.3f}, 22, 1},
    {{-1.1f}, 30, 0},
    {{-3.0f}, 35, 0},
    {{-1.1f}, 40, 1},
    {{-1.1f}, 60, 1},
    {{-3.0f, 6.8f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys26[8] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys27[8] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.2f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys29[8] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys28[8] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.2f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys30[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f}, 10, 0},
    {{0.5f}, 18, 1},
    {{-2.48f}, 22, 1},
    {{-3.0f}, 30, 0},
    {{-9.0f}, 35, 0},
    {{-3.0f}, 40, 1},
    {{-3.0f}, 60, 1},
    {{-6.8f, 5.2f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys31[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys32[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.55f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys34[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys33[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.55f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys35[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{3.5f}, 18, 0},
    {{0.6f}, 22, 1},
    {{-0.45f}, 30, 0},
    {{-1.2f}, 35, 0},
    {{-0.45f}, 40, 1},
    {{-0.45f}, 60, 1},
    {{-1.0f, 7.0f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys36[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys37[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys39[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys38[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys40[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{6.5f}, 18, 0},
    {{4.2f}, 22, 1},
    {{2.1f}, 30, 0},
    {{6.3f}, 35, 0},
    {{2.1f}, 40, 1},
    {{2.1f}, 60, 1},
    {{5.0f, 6.2f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys41[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys42[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys44[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys43[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys45[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{7.5f}, 18, 0},
    {{5.2f}, 22, 1},
    {{3.08f}, 30, 0},
    {{9.2f}, 35, 0},
    {{3.08f}, 40, 1},
    {{3.08f}, 60, 1},
    {{6.8f, 5.2f}, 65, 0},
};

/* ---- formerly game/sweep_data/sweep_data_80193A64.c (same retail translation unit) ---- */

/* Honest mechanical claim, part of a systematic pass over the large
   0x8016A5F8-0x80258A10 unclaimed .data span (see kero project notes for the
   full investigation writeup). Every byte range and size below comes
   directly from decomp-toolkit's own real relocation-based symbol inference
   (dtk emits a genuine error, "ends within symbol 'lbl_ADDR'", when a
   splits.txt boundary tries to cut through one of these - the same
   authoritative signal used to derive every boundary here); every byte
   value is extracted verbatim from the retail DOL (orig/GKREB2/sys/main.dol);
   and every POINTER field below is a REAL cross-reference, confirmed by
   reading the exact relocation entries (target symbol + addend) dtk itself
   generates for this range - not a guessed address. Many of these point at
   already-decompiled, real-named project functions (a genuine, high-
   confidence "this table dispatches to X" finding); others point at
   addresses inside this same still-mostly-unclaimed .data span, or into the
   separately still-unclaimed .rodata/.sdata2 spans (referenced here via a
   plain `extern u8 name[];` - the auto-generated blob object for whichever
   span currently owns that address exports it under this exact name, the
   same mechanism this project's own already-decompiled dolphin/os code
   already relies on for not-yet-claimed cross-references).

   What is NOT yet known for most symbols here is real field-level C
   struct/semantics beyond "this byte range is a symbol, these specific
   words are pointers to X" - each is claimed as an honest struct of opaque
   byte-array spans plus real typed pointer fields, rather than guessed at.
   A future pass should replace these with real named struct types as more
   content is understood - see the parent investigation notes for known
   clues (repeating strides, string/float content spotted during the
   initial survey, the real function names already surfaced here). */

/* FOLLOW-UP PASS (mechanical struct-array conversion): several of the flat,
   individually-numbered `pN`/`bN` field lists below actually turned out to be
   a real repeating record shape - the SAME (pointer, fixed-size byte blob)
   pair occurring 3+ times in a row with an EXACTLY matching blob size each
   time (dtk's own relocation boundaries are what expose the repeat; this
   isn't guessed). Those runs were rewritten from N separately-numbered flat
   fields into a real `struct { void* ptr; u8 data[SIZE]; } entries[N];`
   array - same bytes, same layout (C guarantees identical struct offsets
   whether you write N flat copies of a field sequence or one array of it),
   but now honestly typed as a real repeating array instead of an ad-hoc pile
   of unrelated-looking numbered fields. Any run shorter than 3, or with a
   mismatched blob size partway through, was deliberately left as individual
   fields rather than guessed at - see the parent investigation notes for the
   detection method (exact-size-match streak, verified byte-for-byte via a
   self-consistency check against the original field/value sequence before
   ever touching the file). The blob CONTENTS inside `data[SIZE]` are still
   opaque (real bytes, unconfirmed semantic meaning) except where a specific
   struct's own comment says otherwise - this pass only recovers the ARRAY
   SHAPE, not full field semantics. */


/* g_textBannerCurves09 and g_textBannerCurves10 are channel tables: an inline 7-key head,
   then { keys, count, last } entries whose count/last describe the NEXT
   entry's keys (CurveChannels, { keyCount, lastFrame, keys }, read four
   bytes out of phase). Each table's final entry points back at the table
   itself. */


typedef struct {
    CurveKey records[7];
    u16 nextRecordCount;
    u16 nextLastKey;
} SweepRecordChainHead; /* 312 bytes */

typedef struct {
    CurveKey* ptr;
    u16 nextRecordCount;
    u16 nextLastKey;
} SweepRecordChainEntry; /* 8 bytes */



CurveKey g_textBannerCurves09Keys46[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys47[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys49[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys48[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys50[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{8.5f}, 18, 0},
    {{6.25f}, 22, 1},
    {{4.0f}, 30, 0},
    {{12.0f}, 35, 0},
    {{4.0f}, 40, 1},
    {{4.0f}, 60, 1},
    {{7.6f, 3.3f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys51[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys52[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys54[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys53[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys55[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{9.5f}, 18, 0},
    {{7.25f}, 22, 1},
    {{5.0f}, 30, 0},
    {{15.0f}, 35, 0},
    {{5.0f}, 40, 1},
    {{5.0f}, 60, 1},
    {{8.0f, 1.4f}, 65, 0},
};

CurveKey g_textBannerCurves09Keys56[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys57[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves09Keys58[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

struct {
    SweepRecordChainHead head;
    SweepRecordChainEntry entries[59];
    CurveKey* wrapPtr;
} g_textBannerCurves09 = {
    {
        {
            {{0.5f, -0.5f}, 0, 0},
            {{0.5f, -0.5f}, 5, 0},
            {{0.5f, -0.5f}, 18, 0},
            {{0.3f, -0.5f}, 22, 0},
            {{0.5f, -0.5f}, 30, 0},
            {{1.5f, -1.5f}, 35, 0},
            {{0.5f, -0.5f}, 40, 0},
        },
        9, 65,
    },
    {
        { g_textBannerCurves09Keys00, 7, 40 },
        { g_textBannerCurves09Keys01, 7, 40 },
        { g_textBannerCurves09Keys02, 7, 40 },
        { g_textBannerCurves09Keys03, 7, 40 },
        { g_textBannerCurves09Keys04, 10, 65 },
        { g_textBannerCurves09Keys05, 8, 40 },
        { g_textBannerCurves09Keys06, 8, 40 },
        { g_textBannerCurves09Keys07, 8, 40 },
        { g_textBannerCurves09Keys08, 8, 40 },
        { g_textBannerCurves09Keys09, 10, 65 },
        { g_textBannerCurves09Keys10, 8, 40 },
        { g_textBannerCurves09Keys11, 8, 40 },
        { g_textBannerCurves09Keys12, 8, 40 },
        { g_textBannerCurves09Keys13, 8, 40 },
        { g_textBannerCurves09Keys14, 10, 65 },
        { g_textBannerCurves09Keys15, 8, 40 },
        { g_textBannerCurves09Keys16, 8, 40 },
        { g_textBannerCurves09Keys17, 8, 40 },
        { g_textBannerCurves09Keys18, 8, 40 },
        { g_textBannerCurves09Keys19, 9, 65 },
        { g_textBannerCurves09Keys20, 7, 40 },
        { g_textBannerCurves09Keys21, 7, 40 },
        { g_textBannerCurves09Keys22, 7, 40 },
        { g_textBannerCurves09Keys23, 7, 40 },
        { g_textBannerCurves09Keys24, 9, 65 },
        { g_textBannerCurves09Keys25, 8, 40 },
        { g_textBannerCurves09Keys26, 8, 40 },
        { g_textBannerCurves09Keys27, 8, 40 },
        { g_textBannerCurves09Keys28, 8, 40 },
        { g_textBannerCurves09Keys29, 10, 65 },
        { g_textBannerCurves09Keys30, 8, 40 },
        { g_textBannerCurves09Keys31, 8, 40 },
        { g_textBannerCurves09Keys32, 8, 40 },
        { g_textBannerCurves09Keys33, 8, 40 },
        { g_textBannerCurves09Keys34, 9, 65 },
        { g_textBannerCurves09Keys35, 7, 40 },
        { g_textBannerCurves09Keys36, 7, 40 },
        { g_textBannerCurves09Keys37, 7, 40 },
        { g_textBannerCurves09Keys38, 7, 40 },
        { g_textBannerCurves09Keys39, 9, 65 },
        { g_textBannerCurves09Keys40, 7, 40 },
        { g_textBannerCurves09Keys41, 7, 40 },
        { g_textBannerCurves09Keys42, 7, 40 },
        { g_textBannerCurves09Keys43, 7, 40 },
        { g_textBannerCurves09Keys44, 9, 65 },
        { g_textBannerCurves09Keys45, 7, 40 },
        { g_textBannerCurves09Keys46, 7, 40 },
        { g_textBannerCurves09Keys47, 7, 40 },
        { g_textBannerCurves09Keys48, 7, 40 },
        { g_textBannerCurves09Keys49, 9, 65 },
        { g_textBannerCurves09Keys50, 7, 40 },
        { g_textBannerCurves09Keys51, 7, 40 },
        { g_textBannerCurves09Keys52, 7, 40 },
        { g_textBannerCurves09Keys53, 7, 40 },
        { g_textBannerCurves09Keys54, 9, 65 },
        { g_textBannerCurves09Keys55, 7, 40 },
        { g_textBannerCurves09Keys56, 7, 40 },
        { g_textBannerCurves09Keys57, 7, 40 },
        { (CurveKey*)&g_textBannerCurves09, 7, 40 },
    },
    g_textBannerCurves09Keys58,
};

CurveKey g_textBannerCurves10Keys00[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{4.85f}, 18, 0},
    {{2.72f}, 22, 1},
    {{0.96f}, 30, 0},
    {{2.9f}, 35, 0},
    {{0.96f}, 40, 1},
    {{0.96f}, 60, 1},
    {{2.4f, 9.1f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys01[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys02[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.4f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys04[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys03[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.4f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys05[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.95f}, 10, 0},
    {{-0.95f}, 18, 1},
    {{-3.4f}, 22, 1},
    {{-4.4f}, 30, 0},
    {{-13.5f}, 35, 0},
    {{-4.4f}, 40, 1},
    {{-4.4f}, 60, 1},
    {{-9.5f, 3.5f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys06[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys07[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.433f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys09[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys08[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.433f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys10[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.95f}, 10, 0},
    {{0.95f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-2.48f}, 30, 0},
    {{-7.75f}, 35, 0},
    {{-2.48f}, 40, 1},
    {{-2.48f}, 60, 1},
    {{-6.9f, 7.4f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys11[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys12[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys14[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys13[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys15[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-1.9f}, 10, 0},
    {{-1.9f}, 18, 1},
    {{-4.4f}, 22, 1},
    {{-5.3f}, 30, 0},
    {{-16.5f}, 35, 0},
    {{-5.3f}, 40, 1},
    {{-5.3f}, 60, 1},
    {{-1.0e1f, 1.4f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys16[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys17[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.5f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys19[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys18[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.5f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys20[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{3.85f}, 18, 0},
    {{1.66f}, 22, 1},
    {{0.08f}, 30, 0},
    {{0.1f}, 35, 0},
    {{0.08f}, 40, 1},
    {{0.08f}, 60, 1},
    {{0.0f, 9.2f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys21[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys22[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys24[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys23[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys25[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{1.85f}, 10, 0},
    {{1.85f}, 18, 1},
    {{-0.3f}, 22, 1},
    {{-1.56f}, 30, 0},
    {{-5.1f}, 35, 0},
    {{-1.56f}, 40, 1},
    {{-1.56f}, 60, 1},
    {{-4.8f, 8.7f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys26[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys27[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.2f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys29[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys28[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.2f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys30[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0}, 10, 0},
    {{0}, 18, 1},
    {{-2.48f}, 22, 1},
    {{-3.44f}, 30, 0},
    {{-10.6f}, 35, 0},
    {{-3.44f}, 40, 1},
    {{-3.44f}, 60, 1},
    {{-8.7f, 5.6f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys31[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys32[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.55f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys34[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys33[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.55f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys35[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{2.85f}, 18, 0},
    {{0.6f}, 22, 1},
    {{-0.7f}, 30, 0},
    {{-2.35f}, 35, 0},
    {{-0.7f}, 40, 1},
    {{-0.7f}, 60, 1},
    {{-2.4f, 9.1f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys36[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys37[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys39[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys38[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys40[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{5.85f}, 18, 0},
    {{4.2f}, 22, 1},
    {{1.74f}, 30, 0},
    {{5.3f}, 35, 0},
    {{1.74f}, 40, 1},
    {{1.74f}, 60, 1},
    {{4.8f, 8.7f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys41[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys42[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys44[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys43[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys45[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{6.85f}, 18, 0},
    {{5.2f}, 22, 1},
    {{2.55f}, 30, 0},
    {{7.9f}, 35, 0},
    {{2.55f}, 40, 1},
    {{2.55f}, 60, 1},
    {{6.9f, 7.4f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys46[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys47[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys49[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys48[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys50[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{7.85f}, 18, 0},
    {{6.25f}, 22, 1},
    {{3.45f}, 30, 0},
    {{10.7f}, 35, 0},
    {{3.45f}, 40, 1},
    {{3.45f}, 60, 1},
    {{8.7f, 5.6f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys51[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys52[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys54[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys53[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys55[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{8.85f}, 18, 0},
    {{7.25f}, 22, 1},
    {{4.4f}, 30, 0},
    {{13.5f}, 35, 0},
    {{4.4f}, 40, 1},
    {{4.4f}, 60, 1},
    {{9.5f, 3.5f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys56[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys57[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys59[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys58[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.3f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys60[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{9.8f}, 18, 0},
    {{8.25f}, 22, 1},
    {{5.3f}, 30, 0},
    {{16.5f}, 35, 0},
    {{5.3f}, 40, 1},
    {{5.3f}, 60, 1},
    {{1.0e1f, 1.4f}, 65, 0},
};

CurveKey g_textBannerCurves10Keys61[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys62[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves10Keys63[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

struct {
    SweepRecordChainHead head;
    SweepRecordChainEntry entries[64];
    CurveKey* wrapPtr;
} g_textBannerCurves10 = {
    {
        {
            {{0.5f, -0.5f}, 0, 0},
            {{0.5f, -0.5f}, 5, 0},
            {{0.5f, -0.5f}, 18, 0},
            {{0.3f, -0.5f}, 22, 0},
            {{0.5f, -0.5f}, 30, 0},
            {{1.5f, -1.5f}, 35, 0},
            {{0.5f, -0.5f}, 40, 0},
        },
        9, 65,
    },
    {
        { g_textBannerCurves10Keys00, 7, 40 },
        { g_textBannerCurves10Keys01, 7, 40 },
        { g_textBannerCurves10Keys02, 7, 40 },
        { g_textBannerCurves10Keys03, 7, 40 },
        { g_textBannerCurves10Keys04, 10, 65 },
        { g_textBannerCurves10Keys05, 8, 40 },
        { g_textBannerCurves10Keys06, 8, 40 },
        { g_textBannerCurves10Keys07, 8, 40 },
        { g_textBannerCurves10Keys08, 8, 40 },
        { g_textBannerCurves10Keys09, 10, 65 },
        { g_textBannerCurves10Keys10, 8, 40 },
        { g_textBannerCurves10Keys11, 8, 40 },
        { g_textBannerCurves10Keys12, 8, 40 },
        { g_textBannerCurves10Keys13, 8, 40 },
        { g_textBannerCurves10Keys14, 10, 65 },
        { g_textBannerCurves10Keys15, 8, 40 },
        { g_textBannerCurves10Keys16, 8, 40 },
        { g_textBannerCurves10Keys17, 8, 40 },
        { g_textBannerCurves10Keys18, 8, 40 },
        { g_textBannerCurves10Keys19, 9, 65 },
        { g_textBannerCurves10Keys20, 7, 40 },
        { g_textBannerCurves10Keys21, 7, 40 },
        { g_textBannerCurves10Keys22, 7, 40 },
        { g_textBannerCurves10Keys23, 7, 40 },
        { g_textBannerCurves10Keys24, 10, 65 },
        { g_textBannerCurves10Keys25, 8, 40 },
        { g_textBannerCurves10Keys26, 8, 40 },
        { g_textBannerCurves10Keys27, 8, 40 },
        { g_textBannerCurves10Keys28, 8, 40 },
        { g_textBannerCurves10Keys29, 10, 65 },
        { g_textBannerCurves10Keys30, 8, 40 },
        { g_textBannerCurves10Keys31, 8, 40 },
        { g_textBannerCurves10Keys32, 8, 40 },
        { g_textBannerCurves10Keys33, 8, 40 },
        { g_textBannerCurves10Keys34, 9, 65 },
        { g_textBannerCurves10Keys35, 7, 40 },
        { g_textBannerCurves10Keys36, 7, 40 },
        { g_textBannerCurves10Keys37, 7, 40 },
        { g_textBannerCurves10Keys38, 7, 40 },
        { g_textBannerCurves10Keys39, 9, 65 },
        { g_textBannerCurves10Keys40, 7, 40 },
        { g_textBannerCurves10Keys41, 7, 40 },
        { g_textBannerCurves10Keys42, 7, 40 },
        { g_textBannerCurves10Keys43, 7, 40 },
        { g_textBannerCurves10Keys44, 9, 65 },
        { g_textBannerCurves10Keys45, 7, 40 },
        { g_textBannerCurves10Keys46, 7, 40 },
        { g_textBannerCurves10Keys47, 7, 40 },
        { g_textBannerCurves10Keys48, 7, 40 },
        { g_textBannerCurves10Keys49, 9, 65 },
        { g_textBannerCurves10Keys50, 7, 40 },
        { g_textBannerCurves10Keys51, 7, 40 },
        { g_textBannerCurves10Keys52, 7, 40 },
        { g_textBannerCurves10Keys53, 7, 40 },
        { g_textBannerCurves10Keys54, 9, 65 },
        { g_textBannerCurves10Keys55, 7, 40 },
        { g_textBannerCurves10Keys56, 7, 40 },
        { g_textBannerCurves10Keys57, 7, 40 },
        { g_textBannerCurves10Keys58, 7, 40 },
        { g_textBannerCurves10Keys59, 9, 65 },
        { g_textBannerCurves10Keys60, 7, 40 },
        { g_textBannerCurves10Keys61, 7, 40 },
        { g_textBannerCurves10Keys62, 7, 40 },
        { (CurveKey*)&g_textBannerCurves10, 7, 40 },
    },
    g_textBannerCurves10Keys63,
};

CurveKey g_textBannerCurves11Keys00[9] = {
    {{17.0f}, 0, 0},
    {{17.0f}, 10, 0},
    {{5.5f}, 18, 0},
    {{2.72f}, 22, 1},
    {{1.95f}, 30, 0},
    {{5.3f}, 35, 0},
    {{1.95f}, 40, 1},
    {{1.95f}, 60, 1},
    {{4.0f, 6.7f}, 65, 0},
};

CurveKey g_textBannerCurves11Keys01[7] = {
    {{-0.5f, 0.5f}, 0, 0},
    {{-0.5f, 0.5f}, 5, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys02[7] = {
    {{0.5f, 0.5f}, 0, 0},
    {{0.5f, 0.5f}, 5, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.4f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys04[7] = {
    {{-0.5f, -0.5f}, 0, 0},
    {{-0.5f, -0.5f}, 5, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys03[7] = {
    {{0.5f, -0.5f}, 0, 0},
    {{0.5f, -0.5f}, 5, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.4f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys05[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f}, 10, 0},
    {{-0.5f}, 18, 1},
    {{-3.4f}, 22, 1},
    {{-3.4f}, 30, 0},
    {{-10.5f}, 35, 0},
    {{-3.4f}, 40, 1},
    {{-3.4f}, 60, 1},
    {{-7.3f, 4.0f}, 65, 0},
};

CurveKey g_textBannerCurves11Keys06[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys07[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.433f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys09[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys08[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, -0.5f}, 10, 0},
    {{0.5f, -0.5f}, 18, 0},
    {{0.433f, -0.5f}, 22, 0},
    {{0.5f, -0.5f}, 30, 0},
    {{1.5f, -1.5f}, 35, 0},
    {{0.5f, -0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys10[10] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{1.4f}, 10, 0},
    {{1.5f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-1.45f}, 30, 0},
    {{-4.5f}, 35, 0},
    {{-1.45f}, 40, 1},
    {{-1.45f}, 60, 1},
    {{-4.0f, 6.7f}, 65, 0},
};

CurveKey g_textBannerCurves11Keys11[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, 0.5f}, 10, 0},
    {{-0.5f, 0.5f}, 18, 0},
    {{-0.5f, 0.5f}, 22, 0},
    {{-0.5f, 0.5f}, 30, 0},
    {{-1.5f, 1.5f}, 35, 0},
    {{-0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys12[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{0.5f, 0.5f}, 10, 0},
    {{0.5f, 0.5f}, 18, 0},
    {{0.3f, 0.5f}, 22, 0},
    {{0.5f, 0.5f}, 30, 0},
    {{1.5f, 1.5f}, 35, 0},
    {{0.5f, 0.5f}, 40, 0},
};

CurveKey g_textBannerCurves11Keys14[8] = {
    {{0}, 0, 0},
    {{0}, 5, 0},
    {{-0.5f, -0.5f}, 10, 0},
    {{-0.5f, -0.5f}, 18, 0},
    {{-0.5f, -0.5f}, 22, 0},
    {{-0.5f, -0.5f}, 30, 0},
    {{-1.5f, -1.5f}, 35, 0},
    {{-0.5f, -0.5f}, 40, 0},
};
