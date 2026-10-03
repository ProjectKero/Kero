/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/sweep_data/sweep_data_80183BB8.h"
#include "game/sweep_data/sweep_data_801733B0.h"

#pragma force_active on


/* The lookahead-descriptor tag itself - see CurveKey's own comment
 * above for the full cross-validation that makes `nextKeyCount`/
 * `nextFinalFrame` real (not guessed) names. */
typedef struct {
    u16 nextKeyCount;
    u16 nextFinalFrame;
} AnimCurveNextTag;


CurveKey g_unusedCurveSet04Keys04[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys03[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys05[8] = {
    {{0}, 0, 0},
    {{-1.06f}, 1, 0},
    {{-7.7f}, 8, 0},
    {{-1.32f}, 13, 0},
    {{-3.9f}, 18, 0},
    {{-2.64f}, 23, 0},
    {{-2.64f}, 35, 1},
    {{-11.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys06[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys07[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys09[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys08[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys10[8] = {
    {{0}, 0, 0},
    {{-0.3f}, 1, 0},
    {{-2.2f}, 8, 0},
    {{-0.39f}, 13, 0},
    {{-1.18f}, 18, 0},
    {{-0.835f}, 23, 0},
    {{-0.835f}, 35, 1},
    {{-9.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys11[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys12[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys14[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys13[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys15[8] = {
    {{0}, 0, 0},
    {{-1.45f}, 1, 0},
    {{-10.65f}, 8, 0},
    {{-1.81f}, 13, 0},
    {{-5.35f}, 18, 0},
    {{-3.6f}, 23, 0},
    {{-3.6f}, 35, 1},
    {{-12.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys16[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys17[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys19[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys18[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys20[8] = {
    {{0}, 0, 0},
    {{0.38f}, 1, 0},
    {{2.8f}, 8, 0},
    {{0.47f}, 13, 0},
    {{1.38f}, 18, 0},
    {{0.935f}, 23, 0},
    {{0.935f}, 35, 1},
    {{10.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys21[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys22[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys24[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys23[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys25[8] = {
    {{0}, 0, 0},
    {{-0.69f}, 1, 0},
    {{-4.9f}, 8, 0},
    {{-0.86f}, 13, 0},
    {{-2.54f}, 18, 0},
    {{-1.76f}, 23, 0},
    {{-1.76f}, 35, 1},
    {{-10.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys26[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys27[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys29[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys28[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys30[8] = {
    {{0}, 0, 0},
    {{0.74f}, 1, 0},
    {{5.7f}, 8, 0},
    {{0.92f}, 13, 0},
    {{2.74f}, 18, 0},
    {{1.84f}, 23, 0},
    {{1.84f}, 35, 1},
    {{11.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys31[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys32[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys34[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys33[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys35[8] = {
    {{-4.5f}, 0, 0},
    {{-1.85f}, 1, 0},
    {{-13.6f}, 8, 0},
    {{-2.3f}, 13, 0},
    {{-6.8f}, 18, 0},
    {{-4.56f}, 23, 0},
    {{-4.56f}, 35, 1},
    {{-13.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys36[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys37[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys39[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys38[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys40[8] = {
    {{3.5f}, 0, 0},
    {{1.08f}, 1, 0},
    {{8.2f}, 8, 0},
    {{1.35f}, 13, 0},
    {{4.03f}, 18, 0},
    {{2.69f}, 23, 0},
    {{2.69f}, 35, 1},
    {{12.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys41[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys42[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys44[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys43[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys45[8] = {
    {{4.5f}, 0, 0},
    {{1.45f}, 1, 0},
    {{10.9f}, 8, 0},
    {{1.81f}, 13, 0},
    {{5.38f}, 18, 0},
    {{3.6f}, 23, 0},
    {{3.6f}, 35, 1},
    {{13.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys46[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys47[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys49[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys48[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys50[8] = {
    {{5.5f}, 0, 0},
    {{1.85f}, 1, 0},
    {{13.6f}, 8, 0},
    {{2.3f}, 13, 0},
    {{6.8f}, 18, 0},
    {{4.56f}, 23, 0},
    {{4.6f}, 35, 1},
    {{14.2f}, 40, 0},
};

CurveKey g_unusedCurveSet04Keys51[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys52[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet04Keys53[5] = {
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
    } entries[54];
    CurveKey *p110;
} g_unusedCurveSet04 = {
    {
        {{0}, 0, 0},
        {{1.5f, -1.5f}, 8, 0},
        {{0.25f, -0.25f}, 13, 0},
        {{0.75f, -0.75f}, 18, 0},
        {{0.5f, -0.5f}, 23, 0},
    },
    { 8, 40 },
    {
        { g_unusedCurveSet04Keys00, { 5, 23 } },
        { g_unusedCurveSet04Keys01, { 5, 23 } },
        { g_unusedCurveSet04Keys02, { 5, 23 } },
        { g_unusedCurveSet04Keys03, { 5, 23 } },
        { g_unusedCurveSet04Keys04, { 8, 40 } },
        { g_unusedCurveSet04Keys05, { 5, 23 } },
        { g_unusedCurveSet04Keys06, { 5, 23 } },
        { g_unusedCurveSet04Keys07, { 5, 23 } },
        { g_unusedCurveSet04Keys08, { 5, 23 } },
        { g_unusedCurveSet04Keys09, { 8, 40 } },
        { g_unusedCurveSet04Keys10, { 5, 23 } },
        { g_unusedCurveSet04Keys11, { 5, 23 } },
        { g_unusedCurveSet04Keys12, { 5, 23 } },
        { g_unusedCurveSet04Keys13, { 5, 23 } },
        { g_unusedCurveSet04Keys14, { 8, 40 } },
        { g_unusedCurveSet04Keys15, { 5, 23 } },
        { g_unusedCurveSet04Keys16, { 5, 23 } },
        { g_unusedCurveSet04Keys17, { 5, 23 } },
        { g_unusedCurveSet04Keys18, { 5, 23 } },
        { g_unusedCurveSet04Keys19, { 8, 40 } },
        { g_unusedCurveSet04Keys20, { 5, 23 } },
        { g_unusedCurveSet04Keys21, { 5, 23 } },
        { g_unusedCurveSet04Keys22, { 5, 23 } },
        { g_unusedCurveSet04Keys23, { 5, 23 } },
        { g_unusedCurveSet04Keys24, { 8, 40 } },
        { g_unusedCurveSet04Keys25, { 5, 23 } },
        { g_unusedCurveSet04Keys26, { 5, 23 } },
        { g_unusedCurveSet04Keys27, { 5, 23 } },
        { g_unusedCurveSet04Keys28, { 5, 23 } },
        { g_unusedCurveSet04Keys29, { 8, 40 } },
        { g_unusedCurveSet04Keys30, { 5, 23 } },
        { g_unusedCurveSet04Keys31, { 5, 23 } },
        { g_unusedCurveSet04Keys32, { 5, 23 } },
        { g_unusedCurveSet04Keys33, { 5, 23 } },
        { g_unusedCurveSet04Keys34, { 8, 40 } },
        { g_unusedCurveSet04Keys35, { 5, 23 } },
        { g_unusedCurveSet04Keys36, { 5, 23 } },
        { g_unusedCurveSet04Keys37, { 5, 23 } },
        { g_unusedCurveSet04Keys38, { 5, 23 } },
        { g_unusedCurveSet04Keys39, { 8, 40 } },
        { g_unusedCurveSet04Keys40, { 5, 23 } },
        { g_unusedCurveSet04Keys41, { 5, 23 } },
        { g_unusedCurveSet04Keys42, { 5, 23 } },
        { g_unusedCurveSet04Keys43, { 5, 23 } },
        { g_unusedCurveSet04Keys44, { 8, 40 } },
        { g_unusedCurveSet04Keys45, { 5, 23 } },
        { g_unusedCurveSet04Keys46, { 5, 23 } },
        { g_unusedCurveSet04Keys47, { 5, 23 } },
        { g_unusedCurveSet04Keys48, { 5, 23 } },
        { g_unusedCurveSet04Keys49, { 8, 40 } },
        { g_unusedCurveSet04Keys50, { 5, 23 } },
        { g_unusedCurveSet04Keys51, { 5, 23 } },
        { g_unusedCurveSet04Keys52, { 5, 23 } },
        { g_unusedCurveSet04.selfCurve, { 5, 23 } },
    },
    g_unusedCurveSet04Keys53,
};

CurveKey g_unusedCurveSet05Keys00[8] = {
    {{0}, 0, 0},
    {{0.309f}, 1, 0},
    {{4.1f}, 8, 0},
    {{0.7f}, 13, 0},
    {{2.1f}, 18, 0},
    {{1.4f}, 23, 0},
    {{1.4f}, 35, 1},
    {{8.2f}, 40, 0},
};

CurveKey g_unusedCurveSet05Keys01[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys02[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys04[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys03[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys05[8] = {
    {{0}, 0, 0},
    {{-0.309f}, 1, 0},
    {{-4.1f}, 8, 0},
    {{-0.7f}, 13, 0},
    {{-2.1f}, 18, 0},
    {{-1.4f}, 23, 0},
    {{-1.4f}, 35, 1},
    {{-8.2f}, 40, 0},
};

CurveKey g_unusedCurveSet05Keys06[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys07[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys09[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys08[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys10[7] = {
    {{0}, 0, 0},
    {{1.36f}, 8, 0},
    {{0.225f}, 13, 0},
    {{0.7f}, 18, 0},
    {{0.465f}, 23, 0},
    {{0.465f}, 35, 1},
    {{7.2f}, 40, 0},
};

CurveKey g_unusedCurveSet05Keys11[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys12[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys14[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys13[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys15[7] = {
    {{0}, 0, 0},
    {{-1.5f}, 8, 0},
    {{-0.25f}, 13, 0},
    {{-0.75f}, 18, 0},
    {{-0.5f}, 23, 0},
    {{-0.5f}, 35, 1},
    {{-7.2f, 0.0f, 0.22f}, 40, 0},
};

CurveKey g_unusedCurveSet05Keys16[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys17[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet05Keys18[5] = {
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
} g_unusedCurveSet05 = {
    {
        {{0}, 0, 0},
        {{1.5f, -1.5f}, 8, 0},
        {{0.25f, -0.25f}, 13, 0},
        {{0.75f, -0.75f}, 18, 0},
        {{0.5f, -0.5f}, 23, 0},
    },
    { 8, 40 },
    {
        { g_unusedCurveSet05Keys00, { 5, 23 } },
        { g_unusedCurveSet05Keys01, { 5, 23 } },
        { g_unusedCurveSet05Keys02, { 5, 23 } },
        { g_unusedCurveSet05Keys03, { 5, 23 } },
        { g_unusedCurveSet05Keys04, { 8, 40 } },
        { g_unusedCurveSet05Keys05, { 5, 23 } },
        { g_unusedCurveSet05Keys06, { 5, 23 } },
        { g_unusedCurveSet05Keys07, { 5, 23 } },
        { g_unusedCurveSet05Keys08, { 5, 23 } },
        { g_unusedCurveSet05Keys09, { 7, 40 } },
        { g_unusedCurveSet05Keys10, { 5, 23 } },
        { g_unusedCurveSet05Keys11, { 5, 23 } },
        { g_unusedCurveSet05Keys12, { 5, 23 } },
        { g_unusedCurveSet05Keys13, { 5, 23 } },
        { g_unusedCurveSet05Keys14, { 7, 40 } },
        { g_unusedCurveSet05Keys15, { 5, 23 } },
        { g_unusedCurveSet05Keys16, { 5, 23 } },
        { g_unusedCurveSet05Keys17, { 5, 23 } },
        { g_unusedCurveSet05.selfCurve, { 5, 23 } },
    },
    g_unusedCurveSet05Keys18,
};

CurveKey g_unusedCurveSet06Keys00[8] = {
    {{0}, 0, 0},
    {{0}, 1, 0},
    {{1.0f}, 8, 0},
    {{0.18f}, 13, 0},
    {{0.53f}, 18, 0},
    {{0.33f}, 23, 0},
    {{0.33f}, 35, 1},
    {{-10.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys01[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys02[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys04[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys03[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys05[8] = {
    {{0}, 0, 0},
    {{-0.9f}, 1, 0},
    {{-7.3f}, 8, 0},
    {{-1.23f}, 13, 0},
    {{-3.65f}, 18, 0},
    {{-2.4f}, 23, 0},
    {{-2.4f}, 35, 1},
    {{-13.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys06[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys07[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys09[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys08[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys10[8] = {
    {{0}, 0, 0},
    {{-0.3f}, 1, 0},
    {{-1.7f}, 8, 0},
    {{-0.28f}, 13, 0},
    {{-0.8f}, 18, 0},
    {{-0.53f}, 23, 0},
    {{-0.53f}, 35, 1},
    {{-11.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys11[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys12[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys14[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys13[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys15[8] = {
    {{0}, 0, 0},
    {{-1.2f}, 1, 0},
    {{-1.0e1f}, 8, 0},
    {{-1.7f}, 13, 0},
    {{-5.0f}, 18, 0},
    {{-3.3f}, 23, 0},
    {{-3.3f}, 35, 1},
    {{-14.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys16[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys17[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys19[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys18[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys20[8] = {
    {{0}, 0, 0},
    {{0.3f}, 1, 0},
    {{3.8f}, 8, 0},
    {{0.64f}, 13, 0},
    {{1.92f}, 18, 0},
    {{1.25f}, 23, 0},
    {{1.25f}, 35, 1},
    {{-9.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys21[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys22[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys24[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys23[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys25[8] = {
    {{0}, 0, 0},
    {{-0.6f}, 1, 0},
    {{-4.5f}, 8, 0},
    {{-0.74f}, 13, 0},
    {{-2.18f}, 18, 0},
    {{-1.45f}, 23, 0},
    {{-1.45f}, 35, 1},
    {{-12.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys26[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys27[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys29[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys28[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys30[8] = {
    {{0}, 0, 0},
    {{0.6f}, 1, 0},
    {{6.3f}, 8, 0},
    {{1.04f}, 13, 0},
    {{3.1f}, 18, 0},
    {{2.05f}, 23, 0},
    {{2.05f}, 35, 1},
    {{9.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys31[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys32[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys34[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys33[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys35[8] = {
    {{0}, 0, 0},
    {{0.9f}, 1, 0},
    {{7.8f}, 8, 0},
    {{1.33f}, 13, 0},
    {{3.95f}, 18, 0},
    {{2.6f}, 23, 0},
    {{2.6f}, 35, 1},
    {{10.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys36[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys37[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys39[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys38[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys40[8] = {
    {{0}, 0, 0},
    {{1.2f}, 1, 0},
    {{1.0e1f}, 8, 0},
    {{1.7f}, 13, 0},
    {{5.0f}, 18, 0},
    {{3.3f}, 23, 0},
    {{3.3f}, 35, 1},
    {{11.2f}, 40, 0},
};

CurveKey g_unusedCurveSet06Keys41[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys42[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet06Keys43[5] = {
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
    } entries[44];
    CurveKey *p90;
} g_unusedCurveSet06 = {
    {
        {{0}, 0, 0},
        {{1.5f, -1.5f}, 8, 0},
        {{0.25f, -0.25f}, 13, 0},
        {{0.75f, -0.75f}, 18, 0},
        {{0.5f, -0.5f}, 23, 0},
    },
    { 8, 40 },
    {
        { g_unusedCurveSet06Keys00, { 5, 23 } },
        { g_unusedCurveSet06Keys01, { 5, 23 } },
        { g_unusedCurveSet06Keys02, { 5, 23 } },
        { g_unusedCurveSet06Keys03, { 5, 23 } },
        { g_unusedCurveSet06Keys04, { 8, 40 } },
        { g_unusedCurveSet06Keys05, { 5, 23 } },
        { g_unusedCurveSet06Keys06, { 5, 23 } },
        { g_unusedCurveSet06Keys07, { 5, 23 } },
        { g_unusedCurveSet06Keys08, { 5, 23 } },
        { g_unusedCurveSet06Keys09, { 8, 40 } },
        { g_unusedCurveSet06Keys10, { 5, 23 } },
        { g_unusedCurveSet06Keys11, { 5, 23 } },
        { g_unusedCurveSet06Keys12, { 5, 23 } },
        { g_unusedCurveSet06Keys13, { 5, 23 } },
        { g_unusedCurveSet06Keys14, { 8, 40 } },
        { g_unusedCurveSet06Keys15, { 5, 23 } },
        { g_unusedCurveSet06Keys16, { 5, 23 } },
        { g_unusedCurveSet06Keys17, { 5, 23 } },
        { g_unusedCurveSet06Keys18, { 5, 23 } },
        { g_unusedCurveSet06Keys19, { 8, 40 } },
        { g_unusedCurveSet06Keys20, { 5, 23 } },
        { g_unusedCurveSet06Keys21, { 5, 23 } },
        { g_unusedCurveSet06Keys22, { 5, 23 } },
        { g_unusedCurveSet06Keys23, { 5, 23 } },
        { g_unusedCurveSet06Keys24, { 8, 40 } },
        { g_unusedCurveSet06Keys25, { 5, 23 } },
        { g_unusedCurveSet06Keys26, { 5, 23 } },
        { g_unusedCurveSet06Keys27, { 5, 23 } },
        { g_unusedCurveSet06Keys28, { 5, 23 } },
        { g_unusedCurveSet06Keys29, { 8, 40 } },
        { g_unusedCurveSet06Keys30, { 5, 23 } },
        { g_unusedCurveSet06Keys31, { 5, 23 } },
        { g_unusedCurveSet06Keys32, { 5, 23 } },
        { g_unusedCurveSet06Keys33, { 5, 23 } },
        { g_unusedCurveSet06Keys34, { 8, 40 } },
        { g_unusedCurveSet06Keys35, { 5, 23 } },
        { g_unusedCurveSet06Keys36, { 5, 23 } },
        { g_unusedCurveSet06Keys37, { 5, 23 } },
        { g_unusedCurveSet06Keys38, { 5, 23 } },
        { g_unusedCurveSet06Keys39, { 8, 40 } },
        { g_unusedCurveSet06Keys40, { 5, 23 } },
        { g_unusedCurveSet06Keys41, { 5, 23 } },
        { g_unusedCurveSet06Keys42, { 5, 23 } },
        { g_unusedCurveSet06.selfCurve, { 5, 23 } },
    },
    g_unusedCurveSet06Keys43,
};

CurveKey g_unusedCurveSet07Keys00[8] = {
    {{0}, 0, 0},
    {{0.309f}, 1, 0},
    {{4.1f}, 8, 0},
    {{0.7f}, 13, 0},
    {{2.1f}, 18, 0},
    {{1.4f}, 23, 0},
    {{1.4f}, 35, 1},
    {{8.2f}, 40, 0},
};

CurveKey g_unusedCurveSet07Keys01[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys02[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys04[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys03[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys05[8] = {
    {{0}, 0, 0},
    {{-0.309f}, 1, 0},
    {{-4.1f}, 8, 0},
    {{-0.7f}, 13, 0},
    {{-2.1f}, 18, 0},
    {{-1.4f}, 23, 0},
    {{-1.4f}, 35, 1},
    {{-8.2f}, 40, 0},
};

CurveKey g_unusedCurveSet07Keys06[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys07[5] = {
    {{0}, 0, 0},
    {{1.5f, 1.5f}, 8, 0},
    {{0.25f, 0.25f}, 13, 0},
    {{0.75f, 0.75f}, 18, 0},
    {{0.5f, 0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys09[5] = {
    {{0}, 0, 0},
    {{-1.5f, -1.5f}, 8, 0},
    {{-0.25f, -0.25f}, 13, 0},
    {{-0.75f, -0.75f}, 18, 0},
    {{-0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys08[5] = {
    {{0}, 0, 0},
    {{1.5f, -1.5f}, 8, 0},
    {{0.25f, -0.25f}, 13, 0},
    {{0.75f, -0.75f}, 18, 0},
    {{0.5f, -0.5f}, 23, 0},
};

CurveKey g_unusedCurveSet07Keys10[7] = {
    {{0}, 0, 0},
    {{1.26f}, 8, 0},
    {{0.225f}, 13, 0},
    {{0.65f}, 18, 0},
    {{0.445f}, 23, 0},
    {{0.445f}, 35, 1},
    {{7.2f}, 40, 0},
};

CurveKey g_unusedCurveSet07Keys11[5] = {
    {{0}, 0, 0},
    {{-1.5f, 1.5f}, 8, 0},
    {{-0.25f, 0.25f}, 13, 0},
    {{-0.75f, 0.75f}, 18, 0},
    {{-0.5f, 0.5f}, 23, 0},
};
