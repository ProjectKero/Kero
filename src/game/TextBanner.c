#include <dolphin/types.h>
#include <string.h>

#include "doom/z_zone.h"
#include "game/PortHooks.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/TextBanner.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include "game/Quads.h"
#include "game/VertexFormats.h"
#include "game/TextureCacheEntry.h"
#include "game/GameSettings.h"

/* The curves of every banner animation: each glyph is a set of five
 * channels (position, then four corners) over its own key arrays. */

static CurveKey sObKeys00[7] = {
    {{-4.0f}},
    {{-4.0f}, 3},
    {{-0.5f}, 8},
    {{-0.4f}, 14, 1},
    {{-0.5f}, 18},
    {{-0.5f}, 48, 1},
    {{3.0f}, 53},
};

static CurveKey sObKeys01[7] = {
    {{-0.7f, 0.5f}},
    {{-0.75f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 8},
    {{-0.1f, 0.5f}, 14},
    {{-0.5f, 0.5f}, 18},
    {{-0.8f, 0.5f}, 21},
    {{-0.5f, 0.5f}, 25},
};

static CurveKey sObKeys02[8] = {
    {{0.28f, 0.5f}},
    {{0.24f, 0.5f}, 8},
    {{0.9f, 0.5f}, 14},
    {{0.5f, 0.5f}, 18},
    {{0.2f, 0.5f}, 21},
    {{0.5f, 0.5f}, 25},
    {{0.5f, 0.5f}, 38, 1},
    {{0.25f, 0.5f}, 43},
};

static CurveKey sObKeys03[4] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 38, 1},
    {{0.6f, -0.25f}, 43},
    {{0.6f, -0.5f}, 53},
};

static CurveKey sObKeys04[6] = {
    {{-0.53f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.25f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 43, 1},
    {{-0.25f, -0.5f}, 53},
};

static CurveKey sObKeys05[6] = {
    {{-3.0f}},
    {{0.5f}, 5},
    {{0.843f}, 8},
    {{0.5f}, 15},
    {{0.5f}, 43, 1},
    {{4.0f}, 48},
};

static CurveKey sObKeys06[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 6, 1},
    {{0, 0.5f}, 11},
    {{-0.5f, 0.5f}, 13},
    {{-0.5f, 0.5f}, 15},
    {{-0.6f, 0.5f}, 17},
    {{-0.5f, 0.5f}, 20},
};

static CurveKey sObKeys07[9] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5, 1},
    {{1.0f, 0.5f}, 11},
    {{0.5f, 0.5f}, 13},
    {{0.5f, 0.5f}, 15},
    {{0.4f, 0.5f}, 17},
    {{0.5f, 0.5f}, 20},
    {{0.5f, 0.5f}, 31, 1},
    {{0.17f, 0.5f}, 36},
};

static CurveKey sObKeys08[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.34f}, 8},
    {{0.5f, -0.5f}, 14},
    {{0.5f, -0.5f}, 34, 1},
    {{0.4f, -0.18f}, 36},
    {{0.4f, -0.18f}, 42},
    {{0.8f, -0.5f}, 45},
};

static CurveKey sObKeys09[3] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 41, 1},
    {{-0.15f, -0.5f}, 46},
};

static CurveChannel sObGlyph00[5] = {
    {7, 53, sObKeys00},
    {7, 25, sObKeys01},
    {8, 43, sObKeys02},
    {4, 53, sObKeys03},
    {6, 53, sObKeys04},
};

static CurveChannel sObGlyph01[5] = {
    {6, 48, sObKeys05},
    {7, 20, sObKeys06},
    {9, 36, sObKeys07},
    {8, 45, sObKeys08},
    {3, 46, sObKeys09},
};

static CurveKey sObEsKeys00[8] = {
    {{1.0f, -0.5f}},
    {{1.0f, -0.5f}, 5},
    {{1.0f, -0.34f}, 8},
    {{1.0f, -0.5f}, 14},
    {{1.0f, -0.5f}, 34, 1},
    {{0.9f, -0.18f}, 36},
    {{0.9f, -0.18f}, 42},
    {{1.3f, -0.5f}, 45},
};

static CurveKey sObEsKeys01[6] = {
    {{-3.5f, 0.5f}},
    {{0, 0.5f}, 5},
    {{0.34f, 0.5f, 0, 0, 0, -0.349f}, 8},
    {{0, 0.5f}, 15},
    {{0, 0.5f}, 43, 1},
    {{3.5f, 0.5f}, 48},
};

static CurveKey sObEsKeys02[3] = {
    {{-1.0f, -0.5f}},
    {{-1.0f, -0.5f}, 41, 1},
    {{-0.615f, -0.5f}, 46},
};

static CurveKey sObEsKeys03[9] = {
    {{1.0f, 0.5f}},
    {{1.0f, 0.5f}, 5, 1},
    {{1.5f, 0.5f}, 11},
    {{1.0f, 0.5f}, 13},
    {{1.0f, 0.5f}, 15},
    {{0.9f, 0.5f}, 17},
    {{1.0f, 0.5f}, 20},
    {{1.0f, 0.5f}, 31, 1},
    {{0.67f, 0.5f}, 36},
};

static CurveKey sObEsKeys04[7] = {
    {{-1.0f, 0.5f}},
    {{-1.0f, 0.5f}, 6, 1},
    {{-0.5f, 0.5f}, 11},
    {{-1.0f, 0.5f}, 13},
    {{-1.0f, 0.5f}, 15},
    {{-1.1f, 0.5f}, 17},
    {{-1.0f, 0.5f}, 20},
};

static CurveChannel sObEsGlyph00[5] = {
    {6, 48, sObEsKeys01},
    {7, 20, sObEsKeys04},
    {9, 36, sObEsKeys03},
    {8, 45, sObEsKeys00},
    {3, 46, sObEsKeys02},
};

static CurveKey sFrogInJpKeys00[8] = {
    {{0}},
    {{0.309f}, 1},
    {{4.5f}, 8},
    {{0.75f}, 13},
    {{2.25f}, 18},
    {{1.5f}, 23},
    {{1.5f}, 35, 1},
    {{8.2f}, 40},
};

static CurveKey sFrogInJpKeys01[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys02[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys03[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys04[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys05[8] = {
    {{0}},
    {{-0.309f}, 1},
    {{-4.5f}, 8},
    {{-0.75f}, 13},
    {{-2.25f}, 18},
    {{-1.5f}, 23},
    {{-1.5f}, 35, 1},
    {{-8.2f}, 40},
};

static CurveKey sFrogInJpKeys06[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys07[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys08[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys09[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys10[7] = {
    {{0}},
    {{1.5f}, 8},
    {{0.25f}, 13},
    {{0.75f}, 18},
    {{0.5f}, 23},
    {{0.5f}, 35, 1},
    {{7.2f}, 40},
};

static CurveKey sFrogInJpKeys11[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys12[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys13[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys14[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys15[8] = {
    {{0}},
    {{-0.514f}, 1},
    {{-7.5f}, 8},
    {{-1.25f}, 13},
    {{-3.75f}, 18},
    {{-2.5f}, 23},
    {{-2.5f}, 35, 1},
    {{-9.2f}, 40},
};

static CurveKey sFrogInJpKeys16[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys17[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys18[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys19[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys20[8] = {
    {{0}},
    {{0.514f}, 1},
    {{7.5f}, 8},
    {{1.25f}, 13},
    {{3.75f}, 18},
    {{2.5f}, 23},
    {{2.5f}, 35, 1},
    {{9.2f}, 40},
};

static CurveKey sFrogInJpKeys21[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys22[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys23[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys24[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys25[7] = {
    {{0}},
    {{-1.5f}, 8},
    {{-0.25f}, 13},
    {{-0.75f}, 18},
    {{-0.5f}, 23},
    {{-0.5f}, 35, 1},
    {{-7.2f, 0, 0.22f}, 40},
};

static CurveKey sFrogInJpKeys26[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys27[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInJpKeys28[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInJpKeys29[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveChannel sFrogInJpGlyph00[5] = {
    {8, 40, sFrogInJpKeys00},
    {5, 23, sFrogInJpKeys01},
    {5, 23, sFrogInJpKeys02},
    {5, 23, sFrogInJpKeys04},
    {5, 23, sFrogInJpKeys03},
};

static CurveChannel sFrogInJpGlyph01[5] = {
    {8, 40, sFrogInJpKeys05},
    {5, 23, sFrogInJpKeys06},
    {5, 23, sFrogInJpKeys07},
    {5, 23, sFrogInJpKeys09},
    {5, 23, sFrogInJpKeys08},
};

static CurveChannel sFrogInJpGlyph02[5] = {
    {7, 40, sFrogInJpKeys10},
    {5, 23, sFrogInJpKeys11},
    {5, 23, sFrogInJpKeys12},
    {5, 23, sFrogInJpKeys14},
    {5, 23, sFrogInJpKeys13},
};

static CurveChannel sFrogInJpGlyph03[5] = {
    {8, 40, sFrogInJpKeys15},
    {5, 23, sFrogInJpKeys16},
    {5, 23, sFrogInJpKeys17},
    {5, 23, sFrogInJpKeys19},
    {5, 23, sFrogInJpKeys18},
};

static CurveChannel sFrogInJpGlyph04[5] = {
    {8, 40, sFrogInJpKeys20},
    {5, 23, sFrogInJpKeys21},
    {5, 23, sFrogInJpKeys22},
    {5, 23, sFrogInJpKeys24},
    {5, 23, sFrogInJpKeys23},
};

static CurveChannel sFrogInJpGlyph05[5] = {
    {7, 40, sFrogInJpKeys25},
    {5, 23, sFrogInJpKeys26},
    {5, 23, sFrogInJpKeys27},
    {5, 23, sFrogInJpKeys29},
    {5, 23, sFrogInJpKeys28},
};

static CurveKey sFrogInEnKeys00[8] = {
    {{0}},
    {{0.32f}, 1},
    {{2.0f}, 8},
    {{0.36f}, 13},
    {{1.175f}, 18},
    {{0.7f}, 23},
    {{0.7f}, 35, 1},
    {{7.2f}, 40},
};

static CurveKey sFrogInEnKeys01[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys02[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys03[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys04[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys05[8] = {
    {{0}},
    {{-0.887f}, 1},
    {{-6.4f}, 8},
    {{-1.05f}, 13},
    {{-3.1f}, 18},
    {{-2.2f}, 23},
    {{-2.2f}, 35, 1},
    {{-9.2f}, 40},
};

static CurveKey sFrogInEnKeys06[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys07[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys08[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys09[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys10[8] = {
    {{0}},
    {{-0.065f}, 1},
    {{-0.4f}, 8},
    {{-0.05f}, 13},
    {{-0.1f}, 18},
    {{-0.2f}, 23},
    {{-0.2f}, 35, 1},
    {{-7.2f}, 40},
};

static CurveKey sFrogInEnKeys11[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys12[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys13[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys14[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys15[8] = {
    {{0}},
    {{-1.3f}, 1},
    {{-9.4f}, 8},
    {{-1.55f}, 13},
    {{-4.6f}, 18},
    {{-3.2f}, 23},
    {{-3.2f}, 35, 1},
    {{-10.2f}, 40},
};

static CurveKey sFrogInEnKeys16[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys17[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys18[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys19[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys20[8] = {
    {{0}},
    {{0.56f}, 1},
    {{3.8f}, 8},
    {{0.65f}, 13},
    {{1.9f}, 18},
    {{1.4f}, 23},
    {{1.4f}, 35, 1},
    {{8.183f}, 40},
};

static CurveKey sFrogInEnKeys21[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys22[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys23[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys24[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys25[8] = {
    {{0}},
    {{-0.477f}, 1},
    {{-3.4f}, 8},
    {{-0.55f}, 13},
    {{-1.6f}, 18},
    {{-1.2f}, 23},
    {{-1.2f}, 35, 1},
    {{-8.2f}, 40},
};

static CurveKey sFrogInEnKeys26[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys27[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys28[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys29[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys30[8] = {
    {{0}},
    {{0.89f}, 1},
    {{6.4f}, 8},
    {{1.05f}, 13},
    {{3.1f}, 18},
    {{2.2f}, 23},
    {{2.2f}, 35, 1},
    {{9.2f}, 40},
};

static CurveKey sFrogInEnKeys31[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys32[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys33[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys34[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys35[8] = {
    {{0}},
    {{1.3f}, 1},
    {{9.4f}, 8},
    {{1.55f}, 13},
    {{4.6f}, 18},
    {{3.2f}, 23},
    {{3.2f}, 35, 1},
    {{10.2f}, 40},
};

static CurveKey sFrogInEnKeys36[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys37[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEnKeys38[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEnKeys39[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveChannel sFrogInEnGlyph00[5] = {
    {8, 40, sFrogInEnKeys00},
    {5, 23, sFrogInEnKeys01},
    {5, 23, sFrogInEnKeys02},
    {5, 23, sFrogInEnKeys04},
    {5, 23, sFrogInEnKeys03},
};

static CurveChannel sFrogInEnGlyph01[5] = {
    {8, 40, sFrogInEnKeys05},
    {5, 23, sFrogInEnKeys06},
    {5, 23, sFrogInEnKeys07},
    {5, 23, sFrogInEnKeys09},
    {5, 23, sFrogInEnKeys08},
};

static CurveChannel sFrogInEnGlyph02[5] = {
    {8, 40, sFrogInEnKeys10},
    {5, 23, sFrogInEnKeys11},
    {5, 23, sFrogInEnKeys12},
    {5, 23, sFrogInEnKeys14},
    {5, 23, sFrogInEnKeys13},
};

static CurveChannel sFrogInEnGlyph03[5] = {
    {8, 40, sFrogInEnKeys15},
    {5, 23, sFrogInEnKeys16},
    {5, 23, sFrogInEnKeys17},
    {5, 23, sFrogInEnKeys19},
    {5, 23, sFrogInEnKeys18},
};

static CurveChannel sFrogInEnGlyph04[5] = {
    {8, 40, sFrogInEnKeys20},
    {5, 23, sFrogInEnKeys21},
    {5, 23, sFrogInEnKeys22},
    {5, 23, sFrogInEnKeys24},
    {5, 23, sFrogInEnKeys23},
};

static CurveChannel sFrogInEnGlyph05[5] = {
    {8, 40, sFrogInEnKeys25},
    {5, 23, sFrogInEnKeys26},
    {5, 23, sFrogInEnKeys27},
    {5, 23, sFrogInEnKeys29},
    {5, 23, sFrogInEnKeys28},
};

static CurveChannel sFrogInEnGlyph06[5] = {
    {8, 40, sFrogInEnKeys30},
    {5, 23, sFrogInEnKeys31},
    {5, 23, sFrogInEnKeys32},
    {5, 23, sFrogInEnKeys34},
    {5, 23, sFrogInEnKeys33},
};

static CurveChannel sFrogInEnGlyph07[5] = {
    {8, 40, sFrogInEnKeys35},
    {5, 23, sFrogInEnKeys36},
    {5, 23, sFrogInEnKeys37},
    {5, 23, sFrogInEnKeys39},
    {5, 23, sFrogInEnKeys38},
};

static CurveKey sFrogInEsKeys00[8] = {
    {{0}},
    {{0}, 1},
    {{0}, 8},
    {{0}, 13},
    {{0}, 18},
    {{0}, 23},
    {{0}, 35, 1},
    {{9.2f}, 40},
};

static CurveKey sFrogInEsKeys01[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys02[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys03[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys04[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys05[8] = {
    {{0}},
    {{-1.06f}, 1},
    {{-7.7f}, 8},
    {{-1.32f}, 13},
    {{-3.9f}, 18},
    {{-2.64f}, 23},
    {{-2.64f}, 35, 1},
    {{-11.2f}, 40},
};

static CurveKey sFrogInEsKeys06[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys07[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys08[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys09[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys10[8] = {
    {{0}},
    {{-0.3f}, 1},
    {{-2.2f}, 8},
    {{-0.39f}, 13},
    {{-1.18f}, 18},
    {{-0.835f}, 23},
    {{-0.835f}, 35, 1},
    {{-9.2f}, 40},
};

static CurveKey sFrogInEsKeys11[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys12[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys13[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys14[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys15[8] = {
    {{0}},
    {{-1.45f}, 1},
    {{-10.65f}, 8},
    {{-1.81f}, 13},
    {{-5.35f}, 18},
    {{-3.6f}, 23},
    {{-3.6f}, 35, 1},
    {{-12.2f}, 40},
};

static CurveKey sFrogInEsKeys16[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys17[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys18[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys19[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys20[8] = {
    {{0}},
    {{0.38f}, 1},
    {{2.8f}, 8},
    {{0.47f}, 13},
    {{1.38f}, 18},
    {{0.935f}, 23},
    {{0.935f}, 35, 1},
    {{10.2f}, 40},
};

static CurveKey sFrogInEsKeys21[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys22[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys23[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys24[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys25[8] = {
    {{0}},
    {{-0.69f}, 1},
    {{-4.9f}, 8},
    {{-0.86f}, 13},
    {{-2.54f}, 18},
    {{-1.76f}, 23},
    {{-1.76f}, 35, 1},
    {{-10.2f}, 40},
};

static CurveKey sFrogInEsKeys26[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys27[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys28[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys29[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys30[8] = {
    {{0}},
    {{0.74f}, 1},
    {{5.7f}, 8},
    {{0.92f}, 13},
    {{2.74f}, 18},
    {{1.84f}, 23},
    {{1.84f}, 35, 1},
    {{11.2f}, 40},
};

static CurveKey sFrogInEsKeys31[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys32[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys33[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys34[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys35[8] = {
    {{-4.5f}},
    {{-1.85f}, 1},
    {{-13.6f}, 8},
    {{-2.3f}, 13},
    {{-6.8f}, 18},
    {{-4.56f}, 23},
    {{-4.56f}, 35, 1},
    {{-13.2f}, 40},
};

static CurveKey sFrogInEsKeys36[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys37[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys38[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys39[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys40[8] = {
    {{3.5f}},
    {{1.08f}, 1},
    {{8.2f}, 8},
    {{1.35f}, 13},
    {{4.03f}, 18},
    {{2.69f}, 23},
    {{2.69f}, 35, 1},
    {{12.2f}, 40},
};

static CurveKey sFrogInEsKeys41[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys42[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys43[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys44[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys45[8] = {
    {{4.5f}},
    {{1.45f}, 1},
    {{10.9f}, 8},
    {{1.81f}, 13},
    {{5.38f}, 18},
    {{3.6f}, 23},
    {{3.6f}, 35, 1},
    {{13.2f}, 40},
};

static CurveKey sFrogInEsKeys46[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys47[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys48[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys49[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys50[8] = {
    {{5.5f}},
    {{1.85f}, 1},
    {{13.6f}, 8},
    {{2.3f}, 13},
    {{6.8f}, 18},
    {{4.56f}, 23},
    {{4.6f}, 35, 1},
    {{14.2f}, 40},
};

static CurveKey sFrogInEsKeys51[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys52[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInEsKeys53[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInEsKeys54[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveChannel sFrogInEsGlyph00[5] = {
    {8, 40, sFrogInEsKeys00},
    {5, 23, sFrogInEsKeys01},
    {5, 23, sFrogInEsKeys02},
    {5, 23, sFrogInEsKeys04},
    {5, 23, sFrogInEsKeys03},
};

static CurveChannel sFrogInEsGlyph01[5] = {
    {8, 40, sFrogInEsKeys05},
    {5, 23, sFrogInEsKeys06},
    {5, 23, sFrogInEsKeys07},
    {5, 23, sFrogInEsKeys09},
    {5, 23, sFrogInEsKeys08},
};

static CurveChannel sFrogInEsGlyph02[5] = {
    {8, 40, sFrogInEsKeys10},
    {5, 23, sFrogInEsKeys11},
    {5, 23, sFrogInEsKeys12},
    {5, 23, sFrogInEsKeys14},
    {5, 23, sFrogInEsKeys13},
};

static CurveChannel sFrogInEsGlyph03[5] = {
    {8, 40, sFrogInEsKeys15},
    {5, 23, sFrogInEsKeys16},
    {5, 23, sFrogInEsKeys17},
    {5, 23, sFrogInEsKeys19},
    {5, 23, sFrogInEsKeys18},
};

static CurveChannel sFrogInEsGlyph04[5] = {
    {8, 40, sFrogInEsKeys20},
    {5, 23, sFrogInEsKeys21},
    {5, 23, sFrogInEsKeys22},
    {5, 23, sFrogInEsKeys24},
    {5, 23, sFrogInEsKeys23},
};

static CurveChannel sFrogInEsGlyph05[5] = {
    {8, 40, sFrogInEsKeys25},
    {5, 23, sFrogInEsKeys26},
    {5, 23, sFrogInEsKeys27},
    {5, 23, sFrogInEsKeys29},
    {5, 23, sFrogInEsKeys28},
};

static CurveChannel sFrogInEsGlyph06[5] = {
    {8, 40, sFrogInEsKeys30},
    {5, 23, sFrogInEsKeys31},
    {5, 23, sFrogInEsKeys32},
    {5, 23, sFrogInEsKeys34},
    {5, 23, sFrogInEsKeys33},
};

static CurveChannel sFrogInEsGlyph07[5] = {
    {8, 40, sFrogInEsKeys35},
    {5, 23, sFrogInEsKeys36},
    {5, 23, sFrogInEsKeys37},
    {5, 23, sFrogInEsKeys39},
    {5, 23, sFrogInEsKeys38},
};

static CurveChannel sFrogInEsGlyph08[5] = {
    {8, 40, sFrogInEsKeys40},
    {5, 23, sFrogInEsKeys41},
    {5, 23, sFrogInEsKeys42},
    {5, 23, sFrogInEsKeys44},
    {5, 23, sFrogInEsKeys43},
};

static CurveChannel sFrogInEsGlyph09[5] = {
    {8, 40, sFrogInEsKeys45},
    {5, 23, sFrogInEsKeys46},
    {5, 23, sFrogInEsKeys47},
    {5, 23, sFrogInEsKeys49},
    {5, 23, sFrogInEsKeys48},
};

static CurveChannel sFrogInEsGlyph10[5] = {
    {8, 40, sFrogInEsKeys50},
    {5, 23, sFrogInEsKeys51},
    {5, 23, sFrogInEsKeys52},
    {5, 23, sFrogInEsKeys54},
    {5, 23, sFrogInEsKeys53},
};

static CurveKey sFrogInFrKeys00[8] = {
    {{0}},
    {{0.309f}, 1},
    {{4.1f}, 8},
    {{0.7f}, 13},
    {{2.1f}, 18},
    {{1.4f}, 23},
    {{1.4f}, 35, 1},
    {{8.2f}, 40},
};

static CurveKey sFrogInFrKeys01[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys02[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys03[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInFrKeys04[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInFrKeys05[8] = {
    {{0}},
    {{-0.309f}, 1},
    {{-4.1f}, 8},
    {{-0.7f}, 13},
    {{-2.1f}, 18},
    {{-1.4f}, 23},
    {{-1.4f}, 35, 1},
    {{-8.2f}, 40},
};

static CurveKey sFrogInFrKeys06[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys07[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys08[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInFrKeys09[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInFrKeys10[7] = {
    {{0}},
    {{1.36f}, 8},
    {{0.225f}, 13},
    {{0.7f}, 18},
    {{0.465f}, 23},
    {{0.465f}, 35, 1},
    {{7.2f}, 40},
};

static CurveKey sFrogInFrKeys11[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys12[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys13[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInFrKeys14[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInFrKeys15[7] = {
    {{0}},
    {{-1.5f}, 8},
    {{-0.25f}, 13},
    {{-0.75f}, 18},
    {{-0.5f}, 23},
    {{-0.5f}, 35, 1},
    {{-7.2f, 0, 0.22f}, 40},
};

static CurveKey sFrogInFrKeys16[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys17[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInFrKeys18[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInFrKeys19[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveChannel sFrogInFrGlyph00[5] = {
    {8, 40, sFrogInFrKeys00},
    {5, 23, sFrogInFrKeys01},
    {5, 23, sFrogInFrKeys02},
    {5, 23, sFrogInFrKeys04},
    {5, 23, sFrogInFrKeys03},
};

static CurveChannel sFrogInFrGlyph01[5] = {
    {8, 40, sFrogInFrKeys05},
    {5, 23, sFrogInFrKeys06},
    {5, 23, sFrogInFrKeys07},
    {5, 23, sFrogInFrKeys09},
    {5, 23, sFrogInFrKeys08},
};

static CurveChannel sFrogInFrGlyph02[5] = {
    {7, 40, sFrogInFrKeys10},
    {5, 23, sFrogInFrKeys11},
    {5, 23, sFrogInFrKeys12},
    {5, 23, sFrogInFrKeys14},
    {5, 23, sFrogInFrKeys13},
};

static CurveChannel sFrogInFrGlyph03[5] = {
    {7, 40, sFrogInFrKeys15},
    {5, 23, sFrogInFrKeys16},
    {5, 23, sFrogInFrKeys17},
    {5, 23, sFrogInFrKeys19},
    {5, 23, sFrogInFrKeys18},
};

static CurveKey sFrogInDeKeys00[8] = {
    {{0}},
    {{0}, 1},
    {{1.0f}, 8},
    {{0.18f}, 13},
    {{0.53f}, 18},
    {{0.33f}, 23},
    {{0.33f}, 35, 1},
    {{-10.2f}, 40},
};

static CurveKey sFrogInDeKeys01[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys02[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys03[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys04[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys05[8] = {
    {{0}},
    {{-0.9f}, 1},
    {{-7.3f}, 8},
    {{-1.23f}, 13},
    {{-3.65f}, 18},
    {{-2.4f}, 23},
    {{-2.4f}, 35, 1},
    {{-13.2f}, 40},
};

static CurveKey sFrogInDeKeys06[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys07[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys08[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys09[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys10[8] = {
    {{0}},
    {{-0.3f}, 1},
    {{-1.7f}, 8},
    {{-0.28f}, 13},
    {{-0.8f}, 18},
    {{-0.53f}, 23},
    {{-0.53f}, 35, 1},
    {{-11.2f}, 40},
};

static CurveKey sFrogInDeKeys11[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys12[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys13[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys14[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys15[8] = {
    {{0}},
    {{-1.2f}, 1},
    {{-10.0f}, 8},
    {{-1.7f}, 13},
    {{-5.0f}, 18},
    {{-3.3f}, 23},
    {{-3.3f}, 35, 1},
    {{-14.2f}, 40},
};

static CurveKey sFrogInDeKeys16[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys17[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys18[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys19[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys20[8] = {
    {{0}},
    {{0.3f}, 1},
    {{3.8f}, 8},
    {{0.64f}, 13},
    {{1.92f}, 18},
    {{1.25f}, 23},
    {{1.25f}, 35, 1},
    {{-9.2f}, 40},
};

static CurveKey sFrogInDeKeys21[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys22[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys23[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys24[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys25[8] = {
    {{0}},
    {{-0.6f}, 1},
    {{-4.5f}, 8},
    {{-0.74f}, 13},
    {{-2.18f}, 18},
    {{-1.45f}, 23},
    {{-1.45f}, 35, 1},
    {{-12.2f}, 40},
};

static CurveKey sFrogInDeKeys26[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys27[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys28[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys29[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys30[8] = {
    {{0}},
    {{0.6f}, 1},
    {{6.3f}, 8},
    {{1.04f}, 13},
    {{3.1f}, 18},
    {{2.05f}, 23},
    {{2.05f}, 35, 1},
    {{9.2f}, 40},
};

static CurveKey sFrogInDeKeys31[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys32[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys33[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys34[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys35[8] = {
    {{0}},
    {{0.9f}, 1},
    {{7.8f}, 8},
    {{1.33f}, 13},
    {{3.95f}, 18},
    {{2.6f}, 23},
    {{2.6f}, 35, 1},
    {{10.2f}, 40},
};

static CurveKey sFrogInDeKeys36[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys37[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys38[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys39[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys40[8] = {
    {{0}},
    {{1.2f}, 1},
    {{10.0f}, 8},
    {{1.7f}, 13},
    {{5.0f}, 18},
    {{3.3f}, 23},
    {{3.3f}, 35, 1},
    {{11.2f}, 40},
};

static CurveKey sFrogInDeKeys41[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys42[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInDeKeys43[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInDeKeys44[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveChannel sFrogInDeGlyph00[5] = {
    {8, 40, sFrogInDeKeys00},
    {5, 23, sFrogInDeKeys01},
    {5, 23, sFrogInDeKeys02},
    {5, 23, sFrogInDeKeys04},
    {5, 23, sFrogInDeKeys03},
};

static CurveChannel sFrogInDeGlyph01[5] = {
    {8, 40, sFrogInDeKeys05},
    {5, 23, sFrogInDeKeys06},
    {5, 23, sFrogInDeKeys07},
    {5, 23, sFrogInDeKeys09},
    {5, 23, sFrogInDeKeys08},
};

static CurveChannel sFrogInDeGlyph02[5] = {
    {8, 40, sFrogInDeKeys10},
    {5, 23, sFrogInDeKeys11},
    {5, 23, sFrogInDeKeys12},
    {5, 23, sFrogInDeKeys14},
    {5, 23, sFrogInDeKeys13},
};

static CurveChannel sFrogInDeGlyph03[5] = {
    {8, 40, sFrogInDeKeys15},
    {5, 23, sFrogInDeKeys16},
    {5, 23, sFrogInDeKeys17},
    {5, 23, sFrogInDeKeys19},
    {5, 23, sFrogInDeKeys18},
};

static CurveChannel sFrogInDeGlyph04[5] = {
    {8, 40, sFrogInDeKeys20},
    {5, 23, sFrogInDeKeys21},
    {5, 23, sFrogInDeKeys22},
    {5, 23, sFrogInDeKeys24},
    {5, 23, sFrogInDeKeys23},
};

static CurveChannel sFrogInDeGlyph05[5] = {
    {8, 40, sFrogInDeKeys25},
    {5, 23, sFrogInDeKeys26},
    {5, 23, sFrogInDeKeys27},
    {5, 23, sFrogInDeKeys29},
    {5, 23, sFrogInDeKeys28},
};

static CurveChannel sFrogInDeGlyph06[5] = {
    {8, 40, sFrogInDeKeys30},
    {5, 23, sFrogInDeKeys31},
    {5, 23, sFrogInDeKeys32},
    {5, 23, sFrogInDeKeys34},
    {5, 23, sFrogInDeKeys33},
};

static CurveChannel sFrogInDeGlyph07[5] = {
    {8, 40, sFrogInDeKeys35},
    {5, 23, sFrogInDeKeys36},
    {5, 23, sFrogInDeKeys37},
    {5, 23, sFrogInDeKeys39},
    {5, 23, sFrogInDeKeys38},
};

static CurveChannel sFrogInDeGlyph08[5] = {
    {8, 40, sFrogInDeKeys40},
    {5, 23, sFrogInDeKeys41},
    {5, 23, sFrogInDeKeys42},
    {5, 23, sFrogInDeKeys44},
    {5, 23, sFrogInDeKeys43},
};

static CurveKey sFrogInItKeys00[8] = {
    {{0}},
    {{0.309f}, 1},
    {{4.1f}, 8},
    {{0.7f}, 13},
    {{2.1f}, 18},
    {{1.4f}, 23},
    {{1.4f}, 35, 1},
    {{8.2f}, 40},
};

static CurveKey sFrogInItKeys01[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys02[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys03[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInItKeys04[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInItKeys05[8] = {
    {{0}},
    {{-0.309f}, 1},
    {{-4.1f}, 8},
    {{-0.7f}, 13},
    {{-2.1f}, 18},
    {{-1.4f}, 23},
    {{-1.4f}, 35, 1},
    {{-8.2f}, 40},
};

static CurveKey sFrogInItKeys06[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys07[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys08[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInItKeys09[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInItKeys10[7] = {
    {{0}},
    {{1.26f}, 8},
    {{0.225f}, 13},
    {{0.65f}, 18},
    {{0.445f}, 23},
    {{0.445f}, 35, 1},
    {{7.2f}, 40},
};

static CurveKey sFrogInItKeys11[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys12[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys13[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInItKeys14[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveKey sFrogInItKeys15[7] = {
    {{0}},
    {{-1.42f}, 8},
    {{-0.23f}, 13},
    {{-0.72f}, 18},
    {{-0.47f}, 23},
    {{-0.47f}, 35, 1},
    {{-7.2f, 0, 0.22f}, 40},
};

static CurveKey sFrogInItKeys16[5] = {
    {{0}},
    {{-1.5f, 1.5f}, 8},
    {{-0.25f, 0.25f}, 13},
    {{-0.75f, 0.75f}, 18},
    {{-0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys17[5] = {
    {{0}},
    {{1.5f, 1.5f}, 8},
    {{0.25f, 0.25f}, 13},
    {{0.75f, 0.75f}, 18},
    {{0.5f, 0.5f}, 23},
};

static CurveKey sFrogInItKeys18[5] = {
    {{0}},
    {{-1.5f, -1.5f}, 8},
    {{-0.25f, -0.25f}, 13},
    {{-0.75f, -0.75f}, 18},
    {{-0.5f, -0.5f}, 23},
};

static CurveKey sFrogInItKeys19[5] = {
    {{0}},
    {{1.5f, -1.5f}, 8},
    {{0.25f, -0.25f}, 13},
    {{0.75f, -0.75f}, 18},
    {{0.5f, -0.5f}, 23},
};

static CurveChannel sFrogInItGlyph00[5] = {
    {8, 40, sFrogInItKeys00},
    {5, 23, sFrogInItKeys01},
    {5, 23, sFrogInItKeys02},
    {5, 23, sFrogInItKeys04},
    {5, 23, sFrogInItKeys03},
};

static CurveChannel sFrogInItGlyph01[5] = {
    {8, 40, sFrogInItKeys05},
    {5, 23, sFrogInItKeys06},
    {5, 23, sFrogInItKeys07},
    {5, 23, sFrogInItKeys09},
    {5, 23, sFrogInItKeys08},
};

static CurveChannel sFrogInItGlyph02[5] = {
    {7, 40, sFrogInItKeys10},
    {5, 23, sFrogInItKeys11},
    {5, 23, sFrogInItKeys12},
    {5, 23, sFrogInItKeys14},
    {5, 23, sFrogInItKeys13},
};

static CurveChannel sFrogInItGlyph03[5] = {
    {7, 40, sFrogInItKeys15},
    {5, 23, sFrogInItKeys16},
    {5, 23, sFrogInItKeys17},
    {5, 23, sFrogInItKeys19},
    {5, 23, sFrogInItKeys18},
};

static CurveKey sFrogInOneJpKeys00[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{3.0f}, 18},
    {{1.45f}, 22, 1},
    {{1.5f}, 30},
    {{8.5f}, 35},
    {{1.5f}, 40, 1},
    {{1.5f}, 60, 1},
    {{5.0f, 4.0f}, 65},
};

static CurveKey sFrogInOneJpKeys01[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys02[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.4f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys03[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys04[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.4f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys05[10] = {
    {{0}},
    {{0}, 5},
    {{-1.0f}, 10},
    {{-1.0f}, 18, 1},
    {{-2.7f}, 22, 1},
    {{-2.5f}, 30},
    {{-7.5f}, 35},
    {{-2.5f}, 40, 1},
    {{-2.5f}, 60, 1},
    {{-5.853f, 5.94f}, 65},
};

static CurveKey sFrogInOneJpKeys06[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys07[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.433f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys08[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys09[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.433f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys10[10] = {
    {{0}},
    {{0}, 5},
    {{1.0f}, 10},
    {{1.0f}, 18, 1},
    {{-0.7f}, 22, 1},
    {{-0.5f}, 30},
    {{-1.5f}, 35},
    {{-0.5f}, 40, 1},
    {{-0.5f}, 60, 1},
    {{-1.045f, 8.57f}, 65},
};

static CurveKey sFrogInOneJpKeys11[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys12[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys13[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys14[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys15[10] = {
    {{0}},
    {{0}, 5},
    {{-2.0f}, 10},
    {{-2.0f}, 18, 1},
    {{-3.7f}, 22, 1},
    {{-3.5f}, 30},
    {{-10.5f}, 35},
    {{-3.5f}, 40, 1},
    {{-3.5f}, 60, 1},
    {{-7.545f, 4.1f}, 65},
};

static CurveKey sFrogInOneJpKeys16[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys17[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.5f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys18[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys19[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys20[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{5.0f}, 18},
    {{3.25f}, 22, 1},
    {{3.49f, 0, -0.0f}, 30},
    {{8.5f}, 35},
    {{3.49f, 0, -0.0f}, 40, 1},
    {{3.49f, 0, -0.0f}, 60, 1},
    {{6.439f, 6.16f}, 65},
};

static CurveKey sFrogInOneJpKeys21[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys22[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys23[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys24[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys25[10] = {
    {{0}},
    {{0}, 5},
    {{2.0f}, 10},
    {{2.0f}, 18, 1},
    {{0.15f}, 22, 1},
    {{0.5f}, 30},
    {{1.5f}, 35},
    {{0.5f}, 40, 1},
    {{0.5f}, 60, 1},
    {{1.211f, 8.51f}, 65},
};

static CurveKey sFrogInOneJpKeys26[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys27[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.2f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys28[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys29[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.2f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys30[10] = {
    {{0}},
    {{0}, 5},
    {{0}, 10},
    {{0}, 18, 1},
    {{-1.8f}, 22, 1},
    {{-1.5f}, 30},
    {{-4.5f}, 35},
    {{-1.5f}, 40, 1},
    {{-1.5f}, 60, 1},
    {{-3.669f, 7.49f}, 65},
};

static CurveKey sFrogInOneJpKeys31[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys32[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.55f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys33[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys34[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.55f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys35[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{4.0f}, 18},
    {{2.15f}, 22, 1},
    {{2.5f}, 30},
    {{5.5f}, 35},
    {{2.5f}, 40, 1},
    {{2.5f}, 60, 1},
    {{4.494f, 7.36f}, 65},
};

static CurveKey sFrogInOneJpKeys36[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys37[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys38[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneJpKeys39[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveChannel sFrogInOneJpGlyph00[5] = {
    {9, 65, sFrogInOneJpKeys00},
    {7, 40, sFrogInOneJpKeys01},
    {7, 40, sFrogInOneJpKeys02},
    {7, 40, sFrogInOneJpKeys04},
    {7, 40, sFrogInOneJpKeys03},
};

static CurveChannel sFrogInOneJpGlyph01[5] = {
    {10, 65, sFrogInOneJpKeys05},
    {8, 40, sFrogInOneJpKeys06},
    {8, 40, sFrogInOneJpKeys07},
    {8, 40, sFrogInOneJpKeys09},
    {8, 40, sFrogInOneJpKeys08},
};

static CurveChannel sFrogInOneJpGlyph02[5] = {
    {10, 65, sFrogInOneJpKeys10},
    {8, 40, sFrogInOneJpKeys11},
    {8, 40, sFrogInOneJpKeys12},
    {8, 40, sFrogInOneJpKeys14},
    {8, 40, sFrogInOneJpKeys13},
};

static CurveChannel sFrogInOneJpGlyph03[5] = {
    {10, 65, sFrogInOneJpKeys15},
    {8, 40, sFrogInOneJpKeys16},
    {8, 40, sFrogInOneJpKeys17},
    {8, 40, sFrogInOneJpKeys19},
    {8, 40, sFrogInOneJpKeys18},
};

static CurveChannel sFrogInOneJpGlyph04[5] = {
    {9, 65, sFrogInOneJpKeys20},
    {7, 40, sFrogInOneJpKeys21},
    {7, 40, sFrogInOneJpKeys22},
    {7, 40, sFrogInOneJpKeys24},
    {7, 40, sFrogInOneJpKeys23},
};

static CurveChannel sFrogInOneJpGlyph05[5] = {
    {10, 65, sFrogInOneJpKeys25},
    {8, 40, sFrogInOneJpKeys26},
    {8, 40, sFrogInOneJpKeys27},
    {8, 40, sFrogInOneJpKeys29},
    {8, 40, sFrogInOneJpKeys28},
};

static CurveChannel sFrogInOneJpGlyph06[5] = {
    {10, 65, sFrogInOneJpKeys30},
    {8, 40, sFrogInOneJpKeys31},
    {8, 40, sFrogInOneJpKeys32},
    {8, 40, sFrogInOneJpKeys34},
    {8, 40, sFrogInOneJpKeys33},
};

static CurveChannel sFrogInOneJpGlyph07[5] = {
    {9, 65, sFrogInOneJpKeys35},
    {7, 40, sFrogInOneJpKeys36},
    {7, 40, sFrogInOneJpKeys37},
    {7, 40, sFrogInOneJpKeys39},
    {7, 40, sFrogInOneJpKeys38},
};

static CurveKey sFrogInOneEnKeys00[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{5.5f}, 18},
    {{2.72f}, 22, 1},
    {{1.2f}, 30},
    {{3.6f}, 35},
    {{1.2f}, 40, 1},
    {{1.2f}, 60, 1},
    {{3.0f, 6.8f}, 65},
};

static CurveKey sFrogInOneEnKeys01[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys02[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.4f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys03[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys04[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.4f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys05[10] = {
    {{0}},
    {{0}, 5},
    {{-0.5f}, 10},
    {{-0.5f}, 18, 1},
    {{-3.4f}, 22, 1},
    {{-4.0f}, 30},
    {{-12.0f}, 35},
    {{-4.0f}, 40, 1},
    {{-4.0f}, 60, 1},
    {{-7.6f, 3.3f}, 65},
};

static CurveKey sFrogInOneEnKeys06[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys07[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.433f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys08[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys09[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.433f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys10[10] = {
    {{0}},
    {{0}, 5},
    {{1.5f}, 10},
    {{1.5f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-2.0f}, 30},
    {{-6.0f}, 35},
    {{-2.0f}, 40, 1},
    {{-2.0f}, 60, 1},
    {{-5.0f, 6.2f}, 65},
};

static CurveKey sFrogInOneEnKeys11[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys12[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys13[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys14[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys15[10] = {
    {{0}},
    {{0}, 5},
    {{-1.5f}, 10},
    {{-1.5f}, 18, 1},
    {{-4.4f}, 22, 1},
    {{-5.0f}, 30},
    {{-15.0f}, 35},
    {{-5.0f}, 40, 1},
    {{-5.0f}, 60, 1},
    {{-8.0f, 1.4f}, 65},
};

static CurveKey sFrogInOneEnKeys16[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys17[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.5f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys18[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys19[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys20[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{4.5f}, 18},
    {{1.66f}, 22, 1},
    {{0.38f}, 30},
    {{1.2f}, 35},
    {{0.38f}, 40, 1},
    {{0.38f}, 60, 1},
    {{1.0f, 7.0f}, 65},
};

static CurveKey sFrogInOneEnKeys21[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys22[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys23[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys24[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys25[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{2.5f}, 18, 1},
    {{-0.3f}, 22, 1},
    {{-1.1f}, 30},
    {{-3.0f}, 35},
    {{-1.1f}, 40, 1},
    {{-1.1f}, 60, 1},
    {{-3.0f, 6.8f}, 65},
};

static CurveKey sFrogInOneEnKeys26[8] = {
    {{-0.5f, 0.5f}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys27[8] = {
    {{0.5f, 0.5f}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.2f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys28[8] = {
    {{-0.5f, -0.5f}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys29[8] = {
    {{0.5f, -0.5f}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.2f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys30[10] = {
    {{0}},
    {{0}, 5},
    {{0.5f}, 10},
    {{0.5f}, 18, 1},
    {{-2.48f}, 22, 1},
    {{-3.0f}, 30},
    {{-9.0f}, 35},
    {{-3.0f}, 40, 1},
    {{-3.0f}, 60, 1},
    {{-6.8f, 5.2f}, 65},
};

static CurveKey sFrogInOneEnKeys31[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys32[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.55f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys33[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys34[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.55f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys35[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{3.5f}, 18},
    {{0.6f}, 22, 1},
    {{-0.45f}, 30},
    {{-1.2f}, 35},
    {{-0.45f}, 40, 1},
    {{-0.45f}, 60, 1},
    {{-1.0f, 7.0f}, 65},
};

static CurveKey sFrogInOneEnKeys36[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys37[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys38[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys39[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys40[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{6.5f}, 18},
    {{4.2f}, 22, 1},
    {{2.1f}, 30},
    {{6.3f}, 35},
    {{2.1f}, 40, 1},
    {{2.1f}, 60, 1},
    {{5.0f, 6.2f}, 65},
};

static CurveKey sFrogInOneEnKeys41[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys42[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys43[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys44[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys45[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{7.5f}, 18},
    {{5.2f}, 22, 1},
    {{3.08f}, 30},
    {{9.2f}, 35},
    {{3.08f}, 40, 1},
    {{3.08f}, 60, 1},
    {{6.8f, 5.2f}, 65},
};

static CurveKey sFrogInOneEnKeys46[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys47[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys48[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys49[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys50[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{8.5f}, 18},
    {{6.25f}, 22, 1},
    {{4.0f}, 30},
    {{12.0f}, 35},
    {{4.0f}, 40, 1},
    {{4.0f}, 60, 1},
    {{7.6f, 3.3f}, 65},
};

static CurveKey sFrogInOneEnKeys51[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys52[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys53[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys54[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys55[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{9.5f}, 18},
    {{7.25f}, 22, 1},
    {{5.0f}, 30},
    {{15.0f}, 35},
    {{5.0f}, 40, 1},
    {{5.0f}, 60, 1},
    {{8.0f, 1.4f}, 65},
};

static CurveKey sFrogInOneEnKeys56[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys57[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys58[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEnKeys59[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveChannel sFrogInOneEnGlyph00[5] = {
    {9, 65, sFrogInOneEnKeys00},
    {7, 40, sFrogInOneEnKeys01},
    {7, 40, sFrogInOneEnKeys02},
    {7, 40, sFrogInOneEnKeys04},
    {7, 40, sFrogInOneEnKeys03},
};

static CurveChannel sFrogInOneEnGlyph01[5] = {
    {10, 65, sFrogInOneEnKeys05},
    {8, 40, sFrogInOneEnKeys06},
    {8, 40, sFrogInOneEnKeys07},
    {8, 40, sFrogInOneEnKeys09},
    {8, 40, sFrogInOneEnKeys08},
};

static CurveChannel sFrogInOneEnGlyph02[5] = {
    {10, 65, sFrogInOneEnKeys10},
    {8, 40, sFrogInOneEnKeys11},
    {8, 40, sFrogInOneEnKeys12},
    {8, 40, sFrogInOneEnKeys14},
    {8, 40, sFrogInOneEnKeys13},
};

static CurveChannel sFrogInOneEnGlyph03[5] = {
    {10, 65, sFrogInOneEnKeys15},
    {8, 40, sFrogInOneEnKeys16},
    {8, 40, sFrogInOneEnKeys17},
    {8, 40, sFrogInOneEnKeys19},
    {8, 40, sFrogInOneEnKeys18},
};

static CurveChannel sFrogInOneEnGlyph04[5] = {
    {9, 65, sFrogInOneEnKeys20},
    {7, 40, sFrogInOneEnKeys21},
    {7, 40, sFrogInOneEnKeys22},
    {7, 40, sFrogInOneEnKeys24},
    {7, 40, sFrogInOneEnKeys23},
};

static CurveChannel sFrogInOneEnGlyph05[5] = {
    {9, 65, sFrogInOneEnKeys25},
    {8, 40, sFrogInOneEnKeys26},
    {8, 40, sFrogInOneEnKeys27},
    {8, 40, sFrogInOneEnKeys29},
    {8, 40, sFrogInOneEnKeys28},
};

static CurveChannel sFrogInOneEnGlyph06[5] = {
    {10, 65, sFrogInOneEnKeys30},
    {8, 40, sFrogInOneEnKeys31},
    {8, 40, sFrogInOneEnKeys32},
    {8, 40, sFrogInOneEnKeys34},
    {8, 40, sFrogInOneEnKeys33},
};

static CurveChannel sFrogInOneEnGlyph07[5] = {
    {9, 65, sFrogInOneEnKeys35},
    {7, 40, sFrogInOneEnKeys36},
    {7, 40, sFrogInOneEnKeys37},
    {7, 40, sFrogInOneEnKeys39},
    {7, 40, sFrogInOneEnKeys38},
};

static CurveChannel sFrogInOneEnGlyph08[5] = {
    {9, 65, sFrogInOneEnKeys40},
    {7, 40, sFrogInOneEnKeys41},
    {7, 40, sFrogInOneEnKeys42},
    {7, 40, sFrogInOneEnKeys44},
    {7, 40, sFrogInOneEnKeys43},
};

static CurveChannel sFrogInOneEnGlyph09[5] = {
    {9, 65, sFrogInOneEnKeys45},
    {7, 40, sFrogInOneEnKeys46},
    {7, 40, sFrogInOneEnKeys47},
    {7, 40, sFrogInOneEnKeys49},
    {7, 40, sFrogInOneEnKeys48},
};

static CurveChannel sFrogInOneEnGlyph10[5] = {
    {9, 65, sFrogInOneEnKeys50},
    {7, 40, sFrogInOneEnKeys51},
    {7, 40, sFrogInOneEnKeys52},
    {7, 40, sFrogInOneEnKeys54},
    {7, 40, sFrogInOneEnKeys53},
};

static CurveChannel sFrogInOneEnGlyph11[5] = {
    {9, 65, sFrogInOneEnKeys55},
    {7, 40, sFrogInOneEnKeys56},
    {7, 40, sFrogInOneEnKeys57},
    {7, 40, sFrogInOneEnKeys59},
    {7, 40, sFrogInOneEnKeys58},
};

static CurveKey sFrogInOneEsKeys00[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{4.85f}, 18},
    {{2.72f}, 22, 1},
    {{0.96f}, 30},
    {{2.9f}, 35},
    {{0.96f}, 40, 1},
    {{0.96f}, 60, 1},
    {{2.4f, 9.1f}, 65},
};

static CurveKey sFrogInOneEsKeys01[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys02[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.4f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys03[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys04[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.4f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys05[10] = {
    {{0}},
    {{0}, 5},
    {{-0.95f}, 10},
    {{-0.95f}, 18, 1},
    {{-3.4f}, 22, 1},
    {{-4.4f}, 30},
    {{-13.5f}, 35},
    {{-4.4f}, 40, 1},
    {{-4.4f}, 60, 1},
    {{-9.5f, 3.5f}, 65},
};

static CurveKey sFrogInOneEsKeys06[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys07[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.433f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys08[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys09[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.433f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys10[10] = {
    {{0}},
    {{0}, 5},
    {{0.95f}, 10},
    {{0.95f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-2.48f}, 30},
    {{-7.75f}, 35},
    {{-2.48f}, 40, 1},
    {{-2.48f}, 60, 1},
    {{-6.9f, 7.4f}, 65},
};

static CurveKey sFrogInOneEsKeys11[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys12[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys13[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys14[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys15[10] = {
    {{0}},
    {{0}, 5},
    {{-1.9f}, 10},
    {{-1.9f}, 18, 1},
    {{-4.4f}, 22, 1},
    {{-5.3f}, 30},
    {{-16.5f}, 35},
    {{-5.3f}, 40, 1},
    {{-5.3f}, 60, 1},
    {{-10.0f, 1.4f}, 65},
};

static CurveKey sFrogInOneEsKeys16[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys17[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.5f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys18[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys19[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys20[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{3.85f}, 18},
    {{1.66f}, 22, 1},
    {{0.08f}, 30},
    {{0.1f}, 35},
    {{0.08f}, 40, 1},
    {{0.08f}, 60, 1},
    {{0, 9.2f}, 65},
};

static CurveKey sFrogInOneEsKeys21[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys22[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys23[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys24[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys25[10] = {
    {{0}},
    {{0}, 5},
    {{1.85f}, 10},
    {{1.85f}, 18, 1},
    {{-0.3f}, 22, 1},
    {{-1.56f}, 30},
    {{-5.1f}, 35},
    {{-1.56f}, 40, 1},
    {{-1.56f}, 60, 1},
    {{-4.8f, 8.7f}, 65},
};

static CurveKey sFrogInOneEsKeys26[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys27[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.2f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys28[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys29[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.2f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys30[10] = {
    {{0}},
    {{0}, 5},
    {{0}, 10},
    {{0}, 18, 1},
    {{-2.48f}, 22, 1},
    {{-3.44f}, 30},
    {{-10.6f}, 35},
    {{-3.44f}, 40, 1},
    {{-3.44f}, 60, 1},
    {{-8.7f, 5.6f}, 65},
};

static CurveKey sFrogInOneEsKeys31[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys32[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.55f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys33[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys34[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.55f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys35[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{2.85f}, 18},
    {{0.6f}, 22, 1},
    {{-0.7f}, 30},
    {{-2.35f}, 35},
    {{-0.7f}, 40, 1},
    {{-0.7f}, 60, 1},
    {{-2.4f, 9.1f}, 65},
};

static CurveKey sFrogInOneEsKeys36[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys37[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys38[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys39[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys40[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{5.85f}, 18},
    {{4.2f}, 22, 1},
    {{1.74f}, 30},
    {{5.3f}, 35},
    {{1.74f}, 40, 1},
    {{1.74f}, 60, 1},
    {{4.8f, 8.7f}, 65},
};

static CurveKey sFrogInOneEsKeys41[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys42[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys43[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys44[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys45[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{6.85f}, 18},
    {{5.2f}, 22, 1},
    {{2.55f}, 30},
    {{7.9f}, 35},
    {{2.55f}, 40, 1},
    {{2.55f}, 60, 1},
    {{6.9f, 7.4f}, 65},
};

static CurveKey sFrogInOneEsKeys46[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys47[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys48[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys49[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys50[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{7.85f}, 18},
    {{6.25f}, 22, 1},
    {{3.45f}, 30},
    {{10.7f}, 35},
    {{3.45f}, 40, 1},
    {{3.45f}, 60, 1},
    {{8.7f, 5.6f}, 65},
};

static CurveKey sFrogInOneEsKeys51[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys52[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys53[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys54[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys55[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{8.85f}, 18},
    {{7.25f}, 22, 1},
    {{4.4f}, 30},
    {{13.5f}, 35},
    {{4.4f}, 40, 1},
    {{4.4f}, 60, 1},
    {{9.5f, 3.5f}, 65},
};

static CurveKey sFrogInOneEsKeys56[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys57[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys58[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys59[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys60[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{9.8f}, 18},
    {{8.25f}, 22, 1},
    {{5.3f}, 30},
    {{16.5f}, 35},
    {{5.3f}, 40, 1},
    {{5.3f}, 60, 1},
    {{10.0f, 1.4f}, 65},
};

static CurveKey sFrogInOneEsKeys61[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys62[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys63[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneEsKeys64[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveChannel sFrogInOneEsGlyph00[5] = {
    {9, 65, sFrogInOneEsKeys00},
    {7, 40, sFrogInOneEsKeys01},
    {7, 40, sFrogInOneEsKeys02},
    {7, 40, sFrogInOneEsKeys04},
    {7, 40, sFrogInOneEsKeys03},
};

static CurveChannel sFrogInOneEsGlyph01[5] = {
    {10, 65, sFrogInOneEsKeys05},
    {8, 40, sFrogInOneEsKeys06},
    {8, 40, sFrogInOneEsKeys07},
    {8, 40, sFrogInOneEsKeys09},
    {8, 40, sFrogInOneEsKeys08},
};

static CurveChannel sFrogInOneEsGlyph02[5] = {
    {10, 65, sFrogInOneEsKeys10},
    {8, 40, sFrogInOneEsKeys11},
    {8, 40, sFrogInOneEsKeys12},
    {8, 40, sFrogInOneEsKeys14},
    {8, 40, sFrogInOneEsKeys13},
};

static CurveChannel sFrogInOneEsGlyph03[5] = {
    {10, 65, sFrogInOneEsKeys15},
    {8, 40, sFrogInOneEsKeys16},
    {8, 40, sFrogInOneEsKeys17},
    {8, 40, sFrogInOneEsKeys19},
    {8, 40, sFrogInOneEsKeys18},
};

static CurveChannel sFrogInOneEsGlyph04[5] = {
    {9, 65, sFrogInOneEsKeys20},
    {7, 40, sFrogInOneEsKeys21},
    {7, 40, sFrogInOneEsKeys22},
    {7, 40, sFrogInOneEsKeys24},
    {7, 40, sFrogInOneEsKeys23},
};

static CurveChannel sFrogInOneEsGlyph05[5] = {
    {10, 65, sFrogInOneEsKeys25},
    {8, 40, sFrogInOneEsKeys26},
    {8, 40, sFrogInOneEsKeys27},
    {8, 40, sFrogInOneEsKeys29},
    {8, 40, sFrogInOneEsKeys28},
};

static CurveChannel sFrogInOneEsGlyph06[5] = {
    {10, 65, sFrogInOneEsKeys30},
    {8, 40, sFrogInOneEsKeys31},
    {8, 40, sFrogInOneEsKeys32},
    {8, 40, sFrogInOneEsKeys34},
    {8, 40, sFrogInOneEsKeys33},
};

static CurveChannel sFrogInOneEsGlyph07[5] = {
    {9, 65, sFrogInOneEsKeys35},
    {7, 40, sFrogInOneEsKeys36},
    {7, 40, sFrogInOneEsKeys37},
    {7, 40, sFrogInOneEsKeys39},
    {7, 40, sFrogInOneEsKeys38},
};

static CurveChannel sFrogInOneEsGlyph08[5] = {
    {9, 65, sFrogInOneEsKeys40},
    {7, 40, sFrogInOneEsKeys41},
    {7, 40, sFrogInOneEsKeys42},
    {7, 40, sFrogInOneEsKeys44},
    {7, 40, sFrogInOneEsKeys43},
};

static CurveChannel sFrogInOneEsGlyph09[5] = {
    {9, 65, sFrogInOneEsKeys45},
    {7, 40, sFrogInOneEsKeys46},
    {7, 40, sFrogInOneEsKeys47},
    {7, 40, sFrogInOneEsKeys49},
    {7, 40, sFrogInOneEsKeys48},
};

static CurveChannel sFrogInOneEsGlyph10[5] = {
    {9, 65, sFrogInOneEsKeys50},
    {7, 40, sFrogInOneEsKeys51},
    {7, 40, sFrogInOneEsKeys52},
    {7, 40, sFrogInOneEsKeys54},
    {7, 40, sFrogInOneEsKeys53},
};

static CurveChannel sFrogInOneEsGlyph11[5] = {
    {9, 65, sFrogInOneEsKeys55},
    {7, 40, sFrogInOneEsKeys56},
    {7, 40, sFrogInOneEsKeys57},
    {7, 40, sFrogInOneEsKeys59},
    {7, 40, sFrogInOneEsKeys58},
};

static CurveChannel sFrogInOneEsGlyph12[5] = {
    {9, 65, sFrogInOneEsKeys60},
    {7, 40, sFrogInOneEsKeys61},
    {7, 40, sFrogInOneEsKeys62},
    {7, 40, sFrogInOneEsKeys64},
    {7, 40, sFrogInOneEsKeys63},
};

static CurveKey sFrogInOneFrKeys00[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{5.5f}, 18},
    {{2.72f}, 22, 1},
    {{1.95f}, 30},
    {{5.3f}, 35},
    {{1.95f}, 40, 1},
    {{1.95f}, 60, 1},
    {{4.0f, 6.7f}, 65},
};

static CurveKey sFrogInOneFrKeys01[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys02[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.4f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys03[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys04[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.4f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys05[10] = {
    {{0}},
    {{0}, 5},
    {{-0.5f}, 10},
    {{-0.5f}, 18, 1},
    {{-3.4f}, 22, 1},
    {{-3.4f}, 30},
    {{-10.5f}, 35},
    {{-3.4f}, 40, 1},
    {{-3.4f}, 60, 1},
    {{-7.3f, 4.0f}, 65},
};

static CurveKey sFrogInOneFrKeys06[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys07[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.433f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys08[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys09[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.433f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys10[10] = {
    {{0}},
    {{0}, 5},
    {{1.4f}, 10},
    {{1.5f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-1.45f}, 30},
    {{-4.5f}, 35},
    {{-1.45f}, 40, 1},
    {{-1.45f}, 60, 1},
    {{-4.0f, 6.7f}, 65},
};

static CurveKey sFrogInOneFrKeys11[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys12[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys13[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys14[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys15[10] = {
    {{0}},
    {{0}, 5},
    {{-1.4f}, 10},
    {{-1.5f}, 18, 1},
    {{-4.4f}, 22, 1},
    {{-4.35f}, 30},
    {{-13.2f}, 35},
    {{-4.35f}, 40, 1},
    {{-4.35f}, 60, 1},
    {{-8.0f, 2.0f}, 65},
};

static CurveKey sFrogInOneFrKeys16[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys17[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.5f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys18[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys19[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys20[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{4.5f}, 18},
    {{1.66f}, 22, 1},
    {{1.1f}, 30},
    {{2.9f}, 35},
    {{1.1f}, 40, 1},
    {{1.1f}, 60, 1},
    {{2.0f, 7.0f}, 65},
};

static CurveKey sFrogInOneFrKeys21[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys22[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys23[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys24[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys25[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{2.5f}, 18, 1},
    {{-0.3f}, 22, 1},
    {{-0.68f}, 30},
    {{-2.3f}, 35},
    {{-0.68f}, 40, 1},
    {{-0.68f}, 60, 1},
    {{-2.0f, 7.0f}, 65},
};

static CurveKey sFrogInOneFrKeys26[8] = {
    {{-0.5f, 0.5f}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys27[8] = {
    {{0.5f, 0.5f}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.2f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys28[8] = {
    {{-0.5f, -0.5f}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys29[8] = {
    {{0.5f, -0.5f}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.2f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys30[10] = {
    {{0}},
    {{0}, 5},
    {{0.45f}, 10},
    {{0.5f}, 18, 1},
    {{-2.48f}, 22, 1},
    {{-2.4f}, 30},
    {{-7.5f}, 35},
    {{-2.4f}, 40, 1},
    {{-2.4f}, 60, 1},
    {{-6.0f, 5.6f}, 65},
};

static CurveKey sFrogInOneFrKeys31[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys32[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.55f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys33[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys34[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.55f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys35[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{3.5f}, 18},
    {{0.6f}, 22, 1},
    {{0.2f}, 30},
    {{0.1f}, 35},
    {{0.2f}, 40, 1},
    {{0.2f}, 60, 1},
    {{0, 7.2f}, 65},
};

static CurveKey sFrogInOneFrKeys36[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys37[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys38[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys39[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys40[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{6.5f}, 18},
    {{4.2f}, 22, 1},
    {{2.85f}, 30},
    {{7.8f}, 35},
    {{2.85f}, 40, 1},
    {{2.85f}, 60, 1},
    {{6.0f, 5.6f}, 65},
};

static CurveKey sFrogInOneFrKeys41[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys42[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys43[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys44[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys45[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{7.5f}, 18},
    {{5.2f}, 22, 1},
    {{3.7f}, 30},
    {{10.4f}, 35},
    {{3.7f}, 40, 1},
    {{3.7f}, 60, 1},
    {{7.3f, 4.0f}, 65},
};

static CurveKey sFrogInOneFrKeys46[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys47[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys48[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys49[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys50[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{8.5f}, 18},
    {{6.25f}, 22, 1},
    {{4.65f}, 30},
    {{13.4f}, 35},
    {{4.65f}, 40, 1},
    {{4.65f}, 60, 1},
    {{8.0f, 2.0f}, 65},
};

static CurveKey sFrogInOneFrKeys51[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys52[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys53[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneFrKeys54[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveChannel sFrogInOneFrGlyph00[5] = {
    {9, 65, sFrogInOneFrKeys00},
    {7, 40, sFrogInOneFrKeys01},
    {7, 40, sFrogInOneFrKeys02},
    {7, 40, sFrogInOneFrKeys04},
    {7, 40, sFrogInOneFrKeys03},
};

static CurveChannel sFrogInOneFrGlyph01[5] = {
    {10, 65, sFrogInOneFrKeys05},
    {8, 40, sFrogInOneFrKeys06},
    {8, 40, sFrogInOneFrKeys07},
    {8, 40, sFrogInOneFrKeys09},
    {8, 40, sFrogInOneFrKeys08},
};

static CurveChannel sFrogInOneFrGlyph02[5] = {
    {10, 65, sFrogInOneFrKeys10},
    {8, 40, sFrogInOneFrKeys11},
    {8, 40, sFrogInOneFrKeys12},
    {8, 40, sFrogInOneFrKeys14},
    {8, 40, sFrogInOneFrKeys13},
};

static CurveChannel sFrogInOneFrGlyph03[5] = {
    {10, 65, sFrogInOneFrKeys15},
    {8, 40, sFrogInOneFrKeys16},
    {8, 40, sFrogInOneFrKeys17},
    {8, 40, sFrogInOneFrKeys19},
    {8, 40, sFrogInOneFrKeys18},
};

static CurveChannel sFrogInOneFrGlyph04[5] = {
    {9, 65, sFrogInOneFrKeys20},
    {7, 40, sFrogInOneFrKeys21},
    {7, 40, sFrogInOneFrKeys22},
    {7, 40, sFrogInOneFrKeys24},
    {7, 40, sFrogInOneFrKeys23},
};

static CurveChannel sFrogInOneFrGlyph05[5] = {
    {9, 65, sFrogInOneFrKeys25},
    {8, 40, sFrogInOneFrKeys26},
    {8, 40, sFrogInOneFrKeys27},
    {8, 40, sFrogInOneFrKeys29},
    {8, 40, sFrogInOneFrKeys28},
};

static CurveChannel sFrogInOneFrGlyph06[5] = {
    {10, 65, sFrogInOneFrKeys30},
    {8, 40, sFrogInOneFrKeys31},
    {8, 40, sFrogInOneFrKeys32},
    {8, 40, sFrogInOneFrKeys34},
    {8, 40, sFrogInOneFrKeys33},
};

static CurveChannel sFrogInOneFrGlyph07[5] = {
    {9, 65, sFrogInOneFrKeys35},
    {7, 40, sFrogInOneFrKeys36},
    {7, 40, sFrogInOneFrKeys37},
    {7, 40, sFrogInOneFrKeys39},
    {7, 40, sFrogInOneFrKeys38},
};

static CurveChannel sFrogInOneFrGlyph08[5] = {
    {9, 65, sFrogInOneFrKeys40},
    {7, 40, sFrogInOneFrKeys41},
    {7, 40, sFrogInOneFrKeys42},
    {7, 40, sFrogInOneFrKeys44},
    {7, 40, sFrogInOneFrKeys43},
};

static CurveChannel sFrogInOneFrGlyph09[5] = {
    {9, 65, sFrogInOneFrKeys45},
    {7, 40, sFrogInOneFrKeys46},
    {7, 40, sFrogInOneFrKeys47},
    {7, 40, sFrogInOneFrKeys49},
    {7, 40, sFrogInOneFrKeys48},
};

static CurveChannel sFrogInOneFrGlyph10[5] = {
    {9, 65, sFrogInOneFrKeys50},
    {7, 40, sFrogInOneFrKeys51},
    {7, 40, sFrogInOneFrKeys52},
    {7, 40, sFrogInOneFrKeys54},
    {7, 40, sFrogInOneFrKeys53},
};

static CurveKey sFrogInOneDeKeys00[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{4.5f}, 18},
    {{2.72f}, 22, 1},
    {{-0.3f}, 30},
    {{-0.92f}, 35},
    {{-0.3f}, 40, 1},
    {{-0.3f}, 60, 1},
    {{-1.1f, 9.5f}, 65},
};

static CurveKey sFrogInOneDeKeys01[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys02[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.4f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys03[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys04[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.4f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys05[10] = {
    {{0}},
    {{0}, 5},
    {{-1.5f}, 10},
    {{-1.5f}, 18, 1},
    {{-3.4f}, 22, 1},
    {{-4.5f}, 30},
    {{-13.9f}, 35},
    {{-4.5f}, 40, 1},
    {{-4.5f}, 60, 1},
    {{-9.6f, 2.8f}, 65},
};

static CurveKey sFrogInOneDeKeys06[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys07[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.433f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys08[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys09[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.433f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys10[10] = {
    {{0}},
    {{0}, 5},
    {{0.5f}, 10},
    {{0.5f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-3.0f}, 30},
    {{-9.3f}, 35},
    {{-3.0f}, 40, 1},
    {{-3.0f}, 60, 1},
    {{-8.0f, 6.2f}, 65},
};

static CurveKey sFrogInOneDeKeys11[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys12[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys13[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys14[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys15[10] = {
    {{0}},
    {{0}, 5},
    {{-2.5f}, 10},
    {{-2.5f}, 18, 1},
    {{-4.4f}, 22, 1},
    {{-5.25f}, 30},
    {{-16.0f}, 35},
    {{-5.25f}, 40, 1},
    {{-5.25f}, 60, 1},
    {{-10.0f, 1.0f}, 65},
};

static CurveKey sFrogInOneDeKeys16[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys17[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.5f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys18[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys19[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys20[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{3.5f}, 18},
    {{1.66f}, 22, 1},
    {{-0.8f}, 30},
    {{-2.6f}, 35},
    {{-0.8f}, 40, 1},
    {{-0.8f}, 60, 1},
    {{-3.0f, 9.3f}, 65},
};

static CurveKey sFrogInOneDeKeys21[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys22[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys23[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys24[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys25[10] = {
    {{0}},
    {{0}, 5},
    {{1.5f}, 10},
    {{1.5f}, 18, 1},
    {{-0.3f}, 22, 1},
    {{-2.3f}, 30},
    {{-7.1f}, 35},
    {{-2.3f}, 40, 1},
    {{-2.3f}, 60, 1},
    {{-6.6f, 7.7f}, 65},
};

static CurveKey sFrogInOneDeKeys26[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys27[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.2f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys28[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys29[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.2f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys30[10] = {
    {{0}},
    {{0}, 5},
    {{-0.5f}, 10},
    {{-0.5f}, 18, 1},
    {{-2.48f}, 22, 1},
    {{-3.75f}, 30},
    {{-11.6f}, 35},
    {{-3.75f}, 40, 1},
    {{-3.75f}, 60, 1},
    {{-9.0f, 4.5f}, 65},
};

static CurveKey sFrogInOneDeKeys31[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys32[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.55f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys33[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys34[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.55f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys35[10] = {
    {{0}},
    {{0}, 5},
    {{2.5f}, 10},
    {{2.5f}, 18, 1},
    {{0.6f}, 22, 1},
    {{-1.5f}, 30},
    {{-4.75f}, 35},
    {{-1.5f}, 40, 1},
    {{-1.5f}, 60, 1},
    {{-4.7f, 8.8f}, 65},
};

static CurveKey sFrogInOneDeKeys36[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys37[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys38[9] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys39[9] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys40[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{5.5f}, 18},
    {{4.2f}, 22, 1},
    {{0.3f}, 30},
    {{0.9f}, 35},
    {{0.3f}, 40, 1},
    {{0.3f}, 60, 1},
    {{1.1f, 9.5f}, 65},
};

static CurveKey sFrogInOneDeKeys41[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys42[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys43[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys44[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys45[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{6.5f}, 18},
    {{5.2f}, 22, 1},
    {{1.0f}, 30},
    {{3.0f}, 35},
    {{1.0f}, 40, 1},
    {{1.0f}, 60, 1},
    {{3.0f, 9.3f}, 65},
};

static CurveKey sFrogInOneDeKeys46[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys47[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys48[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys49[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys50[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{7.5f}, 18},
    {{6.25f}, 22, 1},
    {{1.7f}, 30},
    {{5.1f}, 35},
    {{1.7f}, 40, 1},
    {{1.7f}, 60, 1},
    {{4.7f, 8.8f}, 65},
};

static CurveKey sFrogInOneDeKeys51[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys52[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys53[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys54[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys55[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{8.5f}, 18},
    {{8.25f}, 22, 1},
    {{2.26f}, 30},
    {{6.95f}, 35},
    {{2.26f}, 40, 1},
    {{2.26f}, 60, 1},
    {{6.6f, 7.7f}, 65},
};

static CurveKey sFrogInOneDeKeys56[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys57[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys58[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys59[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys60[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{9.5f}, 18},
    {{7.25f}, 22, 1},
    {{2.87f}, 30},
    {{8.8f}, 35},
    {{2.87f}, 40, 1},
    {{2.87f}, 60, 1},
    {{8.0f, 6.2f}, 65},
};

static CurveKey sFrogInOneDeKeys61[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys62[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys63[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys64[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys65[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{10.5f}, 18},
    {{9.25f}, 22, 1},
    {{3.6f}, 30},
    {{11.1f}, 35},
    {{3.6f}, 40, 1},
    {{3.6f}, 60, 1},
    {{9.0f, 4.5f}, 65},
};

static CurveKey sFrogInOneDeKeys66[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys67[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys68[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys69[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys70[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{11.5f}, 18},
    {{10.25f}, 22, 1},
    {{4.35f}, 30},
    {{13.4f}, 35},
    {{4.35f}, 40, 1},
    {{4.35f}, 60, 1},
    {{9.6f, 2.8f}, 65},
};

static CurveKey sFrogInOneDeKeys71[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys72[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys73[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys74[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys75[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{12.5f}, 18},
    {{11.25f}, 22, 1},
    {{5.25f}, 30},
    {{16.0f}, 35},
    {{5.25f}, 40, 1},
    {{5.25f}, 60, 1},
    {{10.0f, 1.0f}, 65},
};

static CurveKey sFrogInOneDeKeys76[8] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.4f, 0.5f}, 30},
    {{-1.2f, 1.5f}, 35},
    {{-0.4f, 0.5f}, 40},
    {{-0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys77[8] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.4f, 0.5f}, 30},
    {{1.2f, 1.5f}, 35},
    {{0.4f, 0.5f}, 40},
    {{0.4f, 0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys78[8] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.4f, -0.5f}, 30},
    {{-1.2f, -1.5f}, 35},
    {{-0.4f, -0.5f}, 40},
    {{-0.4f, -0.5f}, 60, 1},
};

static CurveKey sFrogInOneDeKeys79[8] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.4f, -0.5f}, 30},
    {{1.2f, -1.5f}, 35},
    {{0.4f, -0.5f}, 40},
    {{0.4f, -0.5f}, 60, 1},
};

static CurveChannel sFrogInOneDeGlyph00[5] = {
    {9, 65, sFrogInOneDeKeys00},
    {8, 60, sFrogInOneDeKeys01},
    {8, 60, sFrogInOneDeKeys02},
    {8, 60, sFrogInOneDeKeys04},
    {8, 60, sFrogInOneDeKeys03},
};

static CurveChannel sFrogInOneDeGlyph01[5] = {
    {10, 65, sFrogInOneDeKeys05},
    {9, 60, sFrogInOneDeKeys06},
    {9, 60, sFrogInOneDeKeys07},
    {9, 60, sFrogInOneDeKeys09},
    {9, 60, sFrogInOneDeKeys08},
};

static CurveChannel sFrogInOneDeGlyph02[5] = {
    {10, 65, sFrogInOneDeKeys10},
    {9, 60, sFrogInOneDeKeys11},
    {9, 60, sFrogInOneDeKeys12},
    {9, 60, sFrogInOneDeKeys14},
    {9, 60, sFrogInOneDeKeys13},
};

static CurveChannel sFrogInOneDeGlyph03[5] = {
    {10, 65, sFrogInOneDeKeys15},
    {9, 60, sFrogInOneDeKeys16},
    {9, 60, sFrogInOneDeKeys17},
    {9, 60, sFrogInOneDeKeys19},
    {9, 60, sFrogInOneDeKeys18},
};

static CurveChannel sFrogInOneDeGlyph04[5] = {
    {9, 65, sFrogInOneDeKeys20},
    {8, 60, sFrogInOneDeKeys21},
    {8, 60, sFrogInOneDeKeys22},
    {8, 60, sFrogInOneDeKeys24},
    {8, 60, sFrogInOneDeKeys23},
};

static CurveChannel sFrogInOneDeGlyph05[5] = {
    {10, 65, sFrogInOneDeKeys25},
    {9, 60, sFrogInOneDeKeys26},
    {9, 60, sFrogInOneDeKeys27},
    {9, 60, sFrogInOneDeKeys29},
    {9, 60, sFrogInOneDeKeys28},
};

static CurveChannel sFrogInOneDeGlyph06[5] = {
    {10, 65, sFrogInOneDeKeys30},
    {9, 60, sFrogInOneDeKeys31},
    {9, 60, sFrogInOneDeKeys32},
    {9, 60, sFrogInOneDeKeys34},
    {9, 60, sFrogInOneDeKeys33},
};

static CurveChannel sFrogInOneDeGlyph07[5] = {
    {10, 65, sFrogInOneDeKeys35},
    {9, 60, sFrogInOneDeKeys36},
    {9, 60, sFrogInOneDeKeys37},
    {9, 60, sFrogInOneDeKeys39},
    {9, 60, sFrogInOneDeKeys38},
};

static CurveChannel sFrogInOneDeGlyph08[5] = {
    {9, 65, sFrogInOneDeKeys40},
    {8, 60, sFrogInOneDeKeys41},
    {8, 60, sFrogInOneDeKeys42},
    {8, 60, sFrogInOneDeKeys44},
    {8, 60, sFrogInOneDeKeys43},
};

static CurveChannel sFrogInOneDeGlyph09[5] = {
    {9, 65, sFrogInOneDeKeys45},
    {8, 60, sFrogInOneDeKeys46},
    {8, 60, sFrogInOneDeKeys47},
    {8, 60, sFrogInOneDeKeys49},
    {8, 60, sFrogInOneDeKeys48},
};

static CurveChannel sFrogInOneDeGlyph10[5] = {
    {9, 65, sFrogInOneDeKeys50},
    {8, 60, sFrogInOneDeKeys51},
    {8, 60, sFrogInOneDeKeys52},
    {8, 60, sFrogInOneDeKeys54},
    {8, 60, sFrogInOneDeKeys53},
};

static CurveChannel sFrogInOneDeGlyph11[5] = {
    {9, 65, sFrogInOneDeKeys55},
    {8, 60, sFrogInOneDeKeys56},
    {8, 60, sFrogInOneDeKeys57},
    {8, 60, sFrogInOneDeKeys59},
    {8, 60, sFrogInOneDeKeys58},
};

static CurveChannel sFrogInOneDeGlyph12[5] = {
    {9, 65, sFrogInOneDeKeys60},
    {8, 60, sFrogInOneDeKeys61},
    {8, 60, sFrogInOneDeKeys62},
    {8, 60, sFrogInOneDeKeys64},
    {8, 60, sFrogInOneDeKeys63},
};

static CurveChannel sFrogInOneDeGlyph13[5] = {
    {9, 65, sFrogInOneDeKeys65},
    {8, 60, sFrogInOneDeKeys66},
    {8, 60, sFrogInOneDeKeys67},
    {8, 60, sFrogInOneDeKeys69},
    {8, 60, sFrogInOneDeKeys68},
};

static CurveChannel sFrogInOneDeGlyph14[5] = {
    {9, 65, sFrogInOneDeKeys70},
    {8, 60, sFrogInOneDeKeys71},
    {8, 60, sFrogInOneDeKeys72},
    {8, 60, sFrogInOneDeKeys74},
    {8, 60, sFrogInOneDeKeys73},
};

static CurveChannel sFrogInOneDeGlyph15[5] = {
    {9, 65, sFrogInOneDeKeys75},
    {8, 60, sFrogInOneDeKeys76},
    {8, 60, sFrogInOneDeKeys77},
    {8, 60, sFrogInOneDeKeys79},
    {8, 60, sFrogInOneDeKeys78},
};

static CurveKey sFrogInOneItKeys00[10] = {
    {{0}},
    {{0}, 5},
    {{-0.465f}, 10},
    {{-0.465f}, 18, 1},
    {{-3.24f}, 22, 1},
    {{-3.54f}, 30},
    {{-11.2f}, 35},
    {{-3.54f}, 40, 1},
    {{-3.54f}, 60, 1},
    {{-7.6f, 3.3f}, 65},
};

static CurveKey sFrogInOneItKeys01[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys02[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.433f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys03[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys04[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.433f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys05[10] = {
    {{0}},
    {{0}, 5},
    {{1.4f}, 10},
    {{1.4f}, 18, 1},
    {{-1.32f}, 22, 1},
    {{-1.74f}, 30},
    {{-5.6f}, 35},
    {{-1.74f}, 40, 1},
    {{-1.74f}, 60, 1},
    {{-5.0f, 6.2f}, 65},
};

static CurveKey sFrogInOneItKeys06[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys07[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys08[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys09[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys10[10] = {
    {{0}},
    {{0}, 5},
    {{-1.4f}, 10},
    {{-1.4f}, 18, 1},
    {{-4.16f}, 22, 1},
    {{-4.42f}, 30},
    {{-13.9f}, 35},
    {{-4.42f}, 40, 1},
    {{-4.42f}, 60, 1},
    {{-8.0f, 1.4f}, 65},
};

static CurveKey sFrogInOneItKeys11[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys12[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.5f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys13[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys14[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys15[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{4.5f}, 18},
    {{1.66f}, 22, 1},
    {{0.38f}, 30},
    {{1.2f}, 35},
    {{0.38f}, 40, 1},
    {{0.38f}, 60, 1},
    {{1.0f, 7.0f}, 65},
};

static CurveKey sFrogInOneItKeys16[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys17[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys18[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys19[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys20[10] = {
    {{0}},
    {{0}, 5},
    {{0.46f}, 10},
    {{0.46f}, 18, 1},
    {{-2.4f}, 22, 1},
    {{-2.66f}, 30},
    {{-8.5f}, 35},
    {{-2.66f}, 40, 1},
    {{-2.66f}, 60, 1},
    {{-6.8f, 5.2f}, 65},
};

static CurveKey sFrogInOneItKeys21[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, 0.5f}, 10},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys22[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, 0.5f}, 10},
    {{0.5f, 0.5f}, 18},
    {{0.55f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys23[8] = {
    {{0}},
    {{0}, 5},
    {{-0.5f, -0.5f}, 10},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys24[8] = {
    {{0}},
    {{0}, 5},
    {{0.5f, -0.5f}, 10},
    {{0.5f, -0.5f}, 18},
    {{0.55f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys25[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{3.5f}, 18},
    {{0.6f}, 22, 1},
    {{-0.3f}, 30},
    {{-0.98f}, 35},
    {{-0.3f}, 40, 1},
    {{-0.3f}, 60, 1},
    {{-1.0f, 7.0f}, 65},
};

static CurveKey sFrogInOneItKeys26[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys27[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys28[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys29[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys30[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{6.5f}, 18},
    {{4.2f}, 22, 1},
    {{2.0f}, 30},
    {{6.3f}, 35},
    {{2.0f}, 40, 1},
    {{2.0f}, 60, 1},
    {{5.0f, 6.2f}, 65},
};

static CurveKey sFrogInOneItKeys31[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys32[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys33[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys34[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys35[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{7.5f}, 18},
    {{5.2f}, 22, 1},
    {{2.9f}, 30},
    {{9.0f}, 35},
    {{2.9f}, 40, 1},
    {{2.9f}, 60, 1},
    {{6.8f, 5.2f}, 65},
};

static CurveKey sFrogInOneItKeys36[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys37[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys38[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys39[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys40[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{8.5f}, 18},
    {{6.25f}, 22, 1},
    {{3.82f}, 30},
    {{11.8f}, 35},
    {{3.82f}, 40, 1},
    {{3.82f}, 60, 1},
    {{7.6f, 3.3f}, 65},
};

static CurveKey sFrogInOneItKeys41[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys42[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys43[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys44[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys45[9] = {
    {{17.0f}},
    {{17.0f}, 10},
    {{9.5f}, 18},
    {{7.25f}, 22, 1},
    {{4.75f}, 30},
    {{14.5f}, 35},
    {{4.75f}, 40, 1},
    {{4.75f}, 60, 1},
    {{8.0f, 1.4f}, 65},
};

static CurveKey sFrogInOneItKeys46[7] = {
    {{-0.5f, 0.5f}},
    {{-0.5f, 0.5f}, 5},
    {{-0.5f, 0.5f}, 18},
    {{-0.5f, 0.5f}, 22},
    {{-0.5f, 0.5f}, 30},
    {{-1.5f, 1.5f}, 35},
    {{-0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys47[7] = {
    {{0.5f, 0.5f}},
    {{0.5f, 0.5f}, 5},
    {{0.5f, 0.5f}, 18},
    {{0.3f, 0.5f}, 22},
    {{0.5f, 0.5f}, 30},
    {{1.5f, 1.5f}, 35},
    {{0.5f, 0.5f}, 40},
};

static CurveKey sFrogInOneItKeys48[7] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 5},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 22},
    {{-0.5f, -0.5f}, 30},
    {{-1.5f, -1.5f}, 35},
    {{-0.5f, -0.5f}, 40},
};

static CurveKey sFrogInOneItKeys49[7] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 5},
    {{0.5f, -0.5f}, 18},
    {{0.3f, -0.5f}, 22},
    {{0.5f, -0.5f}, 30},
    {{1.5f, -1.5f}, 35},
    {{0.5f, -0.5f}, 40},
};

static CurveChannel sFrogInOneItGlyph00[5] = {
    {10, 65, sFrogInOneItKeys00},
    {8, 40, sFrogInOneItKeys01},
    {8, 40, sFrogInOneItKeys02},
    {8, 40, sFrogInOneItKeys04},
    {8, 40, sFrogInOneItKeys03},
};

static CurveChannel sFrogInOneItGlyph01[5] = {
    {10, 65, sFrogInOneItKeys05},
    {8, 40, sFrogInOneItKeys06},
    {8, 40, sFrogInOneItKeys07},
    {8, 40, sFrogInOneItKeys09},
    {8, 40, sFrogInOneItKeys08},
};

static CurveChannel sFrogInOneItGlyph02[5] = {
    {10, 65, sFrogInOneItKeys10},
    {8, 40, sFrogInOneItKeys11},
    {8, 40, sFrogInOneItKeys12},
    {8, 40, sFrogInOneItKeys14},
    {8, 40, sFrogInOneItKeys13},
};

static CurveChannel sFrogInOneItGlyph03[5] = {
    {9, 65, sFrogInOneItKeys15},
    {7, 40, sFrogInOneItKeys16},
    {7, 40, sFrogInOneItKeys17},
    {7, 40, sFrogInOneItKeys19},
    {7, 40, sFrogInOneItKeys18},
};

static CurveChannel sFrogInOneItGlyph04[5] = {
    {10, 65, sFrogInOneItKeys20},
    {8, 40, sFrogInOneItKeys21},
    {8, 40, sFrogInOneItKeys22},
    {8, 40, sFrogInOneItKeys24},
    {8, 40, sFrogInOneItKeys23},
};

static CurveChannel sFrogInOneItGlyph05[5] = {
    {9, 65, sFrogInOneItKeys25},
    {7, 40, sFrogInOneItKeys26},
    {7, 40, sFrogInOneItKeys27},
    {7, 40, sFrogInOneItKeys29},
    {7, 40, sFrogInOneItKeys28},
};

static CurveChannel sFrogInOneItGlyph06[5] = {
    {9, 65, sFrogInOneItKeys30},
    {7, 40, sFrogInOneItKeys31},
    {7, 40, sFrogInOneItKeys32},
    {7, 40, sFrogInOneItKeys34},
    {7, 40, sFrogInOneItKeys33},
};

static CurveChannel sFrogInOneItGlyph07[5] = {
    {9, 65, sFrogInOneItKeys35},
    {7, 40, sFrogInOneItKeys36},
    {7, 40, sFrogInOneItKeys37},
    {7, 40, sFrogInOneItKeys39},
    {7, 40, sFrogInOneItKeys38},
};

static CurveChannel sFrogInOneItGlyph08[5] = {
    {9, 65, sFrogInOneItKeys40},
    {7, 40, sFrogInOneItKeys41},
    {7, 40, sFrogInOneItKeys42},
    {7, 40, sFrogInOneItKeys44},
    {7, 40, sFrogInOneItKeys43},
};

static CurveChannel sFrogInOneItGlyph09[5] = {
    {9, 65, sFrogInOneItKeys45},
    {7, 40, sFrogInOneItKeys46},
    {7, 40, sFrogInOneItKeys47},
    {7, 40, sFrogInOneItKeys49},
    {7, 40, sFrogInOneItKeys48},
};

static CurveKey sGiveUpJpKeys00[11] = {
    {{-2.0f, 5.4f}},
    {{-1.7f, 4.397f}, 6},
    {{-2.3f, 3.387f}, 12},
    {{-1.7f, 2.388f}, 18},
    {{-2.3f, 1.419f}, 24},
    {{-1.7f, 0.534f}, 30},
    {{-2.0f}, 36},
    {{-2.0f}, 42, 1},
    {{-1.8f}, 47},
    {{-10.0f}, 51},
    {{-2.0f}, 55},
};

static CurveKey sGiveUpJpKeys01[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys02[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys03[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys04[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys05[11] = {
    {{-1.0f, 5.4f}},
    {{-0.7f, 4.397f}, 6},
    {{-1.3f, 3.387f}, 12},
    {{-0.7f, 2.388f}, 18},
    {{-1.3f, 1.419f}, 24},
    {{-0.7f, 0.534f}, 30},
    {{-1.0f}, 36},
    {{-1.0f}, 42, 1},
    {{-0.9f}, 47},
    {{-5.0f}, 51},
    {{-1.0f}, 55},
};

static CurveKey sGiveUpJpKeys06[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys07[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys08[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys09[6] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys10[11] = {
    {{0, 5.4f}},
    {{0.3f, 4.397f}, 6},
    {{-0.3f, 3.387f}, 12},
    {{0.3f, 2.388f}, 18},
    {{-0.3f, 1.419f}, 24},
    {{0.3f, 0.534f}, 30},
    {{0}, 36},
    {{0}, 42, 1},
    {{0}, 47},
    {{0}, 51},
    {{0}, 55},
};

static CurveKey sGiveUpJpKeys11[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys12[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f, 0, 0.004f, 0.004f, 0.004f}, 47},
    {{2.5f, 2.5f, 0, 0.004f, 0.004f, 0.004f}, 51},
    {{0.504f, 0.504f, 0.004f, 0.004f, 0.004f, 0.004f}, 55},
};

static CurveKey sGiveUpJpKeys13[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys14[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys15[11] = {
    {{1.0f, 5.4f}},
    {{1.3f, 4.397f}, 6},
    {{0.7f, 3.387f}, 12},
    {{1.3f, 2.388f}, 18},
    {{0.7f, 1.419f}, 24},
    {{1.3f, 0.534f}, 30},
    {{1.0f}, 36},
    {{1.0f}, 42, 1},
    {{0.9f}, 47},
    {{5.0f}, 51},
    {{1.0f}, 55},
};

static CurveKey sGiveUpJpKeys16[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys17[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys18[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys19[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys20[11] = {
    {{2.0f, 5.4f}},
    {{2.3f, 4.397f}, 6},
    {{1.7f, 3.387f}, 12},
    {{2.3f, 2.388f}, 18},
    {{1.7f, 1.419f}, 24},
    {{2.3f, 0.534f}, 30},
    {{2.0f}, 36},
    {{2.0f}, 42, 1},
    {{1.8f}, 47},
    {{10.0f}, 51},
    {{2.0f}, 55},
};

static CurveKey sGiveUpJpKeys21[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys22[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpJpKeys23[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpJpKeys24[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveChannel sGiveUpJpGlyph00[5] = {
    {11, 55, sGiveUpJpKeys00},
    {12, 55, sGiveUpJpKeys01},
    {12, 55, sGiveUpJpKeys02},
    {12, 55, sGiveUpJpKeys04},
    {12, 55, sGiveUpJpKeys03},
};

static CurveChannel sGiveUpJpGlyph01[5] = {
    {11, 55, sGiveUpJpKeys05},
    {12, 55, sGiveUpJpKeys06},
    {12, 55, sGiveUpJpKeys07},
    {6, 55, sGiveUpJpKeys09},
    {12, 55, sGiveUpJpKeys08},
};

static CurveChannel sGiveUpJpGlyph02[5] = {
    {11, 55, sGiveUpJpKeys10},
    {12, 55, sGiveUpJpKeys11},
    {12, 55, sGiveUpJpKeys12},
    {12, 55, sGiveUpJpKeys14},
    {12, 55, sGiveUpJpKeys13},
};

static CurveChannel sGiveUpJpGlyph03[5] = {
    {11, 55, sGiveUpJpKeys15},
    {12, 55, sGiveUpJpKeys16},
    {12, 55, sGiveUpJpKeys17},
    {12, 55, sGiveUpJpKeys19},
    {12, 55, sGiveUpJpKeys18},
};

static CurveChannel sGiveUpJpGlyph04[5] = {
    {11, 55, sGiveUpJpKeys20},
    {12, 55, sGiveUpJpKeys21},
    {12, 55, sGiveUpJpKeys22},
    {12, 55, sGiveUpJpKeys24},
    {12, 55, sGiveUpJpKeys23},
};

static CurveKey sGiveUpEnKeys00[11] = {
    {{-2.35f, 5.4f}},
    {{-2.05f, 4.397f}, 6},
    {{-2.65f, 3.387f}, 12},
    {{-2.05f, 2.388f}, 18},
    {{-2.65f, 1.419f}, 24},
    {{-2.05f, 0.534f}, 30},
    {{-2.35f}, 36},
    {{-2.35f}, 42, 1},
    {{-2.1f}, 47},
    {{-12.35f}, 51},
    {{-2.35f}, 55},
};

static CurveKey sGiveUpEnKeys01[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys02[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys03[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys04[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys05[11] = {
    {{-1.606f, 5.4f}},
    {{-1.306f, 4.397f}, 6},
    {{-1.906f, 3.387f}, 12},
    {{-1.306f, 2.388f}, 18},
    {{-1.906f, 1.419f}, 24},
    {{-1.306f, 0.534f}, 30},
    {{-1.606f}, 36},
    {{-1.606f}, 42, 1},
    {{-1.456f}, 47},
    {{-7.606f}, 51},
    {{-1.606f}, 55},
};

static CurveKey sGiveUpEnKeys06[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys07[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys08[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys09[6] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys10[11] = {
    {{-0.863f, 5.4f}},
    {{-0.563f, 4.397f}, 6},
    {{-1.163f, 3.387f}, 12},
    {{-0.563f, 2.388f}, 18},
    {{-1.163f, 1.419f}, 24},
    {{-0.563f, 0.534f}, 30},
    {{-0.863f}, 36},
    {{-0.863f}, 42, 1},
    {{-0.813f}, 47},
    {{-2.863f}, 51},
    {{-0.863f}, 55},
};

static CurveKey sGiveUpEnKeys11[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys12[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f, 0, 0.004f, 0.004f, 0.004f}, 47},
    {{2.5f, 2.5f, 0, 0.004f, 0.004f, 0.004f}, 51},
    {{0.504f, 0.504f, 0.004f, 0.004f, 0.004f, 0.004f}, 55},
};

static CurveKey sGiveUpEnKeys13[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys14[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys15[11] = {
    {{0.042f, 5.4f}},
    {{0.342f, 4.397f}, 6},
    {{-0.258f, 3.387f}, 12},
    {{0.342f, 2.388f}, 18},
    {{-0.258f, 1.419f}, 24},
    {{0.342f, 0.534f}, 30},
    {{0.042f}, 36},
    {{0.042f}, 42, 1},
    {{-0.008f}, 47},
    {{2.042f}, 51},
    {{0.042f}, 55},
};

static CurveKey sGiveUpEnKeys16[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys17[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys18[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys19[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys20[11] = {
    {{1.455f, 5.4f}},
    {{1.755f, 4.397f}, 6},
    {{1.155f, 3.387f}, 12},
    {{1.755f, 2.388f}, 18},
    {{1.155f, 1.419f}, 24},
    {{1.755f, 0.534f}, 30},
    {{1.455f}, 36},
    {{1.455f}, 42, 1},
    {{1.305f}, 47},
    {{7.455f}, 51},
    {{1.455f}, 55},
};

static CurveKey sGiveUpEnKeys21[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys22[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys23[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys24[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys25[11] = {
    {{2.35f, 5.4f}},
    {{2.65f, 4.397f}, 6},
    {{2.05f, 3.387f}, 12},
    {{2.65f, 2.388f}, 18},
    {{2.05f, 1.419f}, 24},
    {{2.65f, 0.534f}, 30},
    {{2.35f}, 36},
    {{2.35f}, 42, 1},
    {{2.1f}, 47},
    {{12.35f}, 51},
    {{2.35f}, 55},
};

static CurveKey sGiveUpEnKeys26[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys27[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEnKeys28[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEnKeys29[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveChannel sGiveUpEnGlyph00[5] = {
    {11, 55, sGiveUpEnKeys00},
    {12, 55, sGiveUpEnKeys01},
    {12, 55, sGiveUpEnKeys02},
    {12, 55, sGiveUpEnKeys04},
    {12, 55, sGiveUpEnKeys03},
};

static CurveChannel sGiveUpEnGlyph01[5] = {
    {11, 55, sGiveUpEnKeys05},
    {12, 55, sGiveUpEnKeys06},
    {12, 55, sGiveUpEnKeys07},
    {6, 55, sGiveUpEnKeys09},
    {12, 55, sGiveUpEnKeys08},
};

static CurveChannel sGiveUpEnGlyph02[5] = {
    {11, 55, sGiveUpEnKeys10},
    {12, 55, sGiveUpEnKeys11},
    {12, 55, sGiveUpEnKeys12},
    {12, 55, sGiveUpEnKeys14},
    {12, 55, sGiveUpEnKeys13},
};

static CurveChannel sGiveUpEnGlyph03[5] = {
    {11, 55, sGiveUpEnKeys15},
    {12, 55, sGiveUpEnKeys16},
    {12, 55, sGiveUpEnKeys17},
    {12, 55, sGiveUpEnKeys19},
    {12, 55, sGiveUpEnKeys18},
};

static CurveChannel sGiveUpEnGlyph04[5] = {
    {11, 55, sGiveUpEnKeys20},
    {12, 55, sGiveUpEnKeys21},
    {12, 55, sGiveUpEnKeys22},
    {12, 55, sGiveUpEnKeys24},
    {12, 55, sGiveUpEnKeys23},
};

static CurveChannel sGiveUpEnGlyph05[5] = {
    {11, 55, sGiveUpEnKeys25},
    {12, 55, sGiveUpEnKeys26},
    {12, 55, sGiveUpEnKeys27},
    {12, 55, sGiveUpEnKeys29},
    {12, 55, sGiveUpEnKeys28},
};

static CurveKey sGiveUpEsKeys00[11] = {
    {{-2.8f, 5.4f}},
    {{-2.5f, 4.397f}, 6},
    {{-3.1f, 3.387f}, 12},
    {{-2.5f, 2.388f}, 18},
    {{-3.1f, 1.419f}, 24},
    {{-2.5f, 0.534f}, 30},
    {{-2.8f}, 36},
    {{-2.8f}, 42, 1},
    {{-2.4f}, 47},
    {{-13.8f}, 51},
    {{-2.8f}, 55},
};

static CurveKey sGiveUpEsKeys01[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys02[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys03[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys04[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys05[11] = {
    {{-1.94f, 5.4f}},
    {{-1.64f, 4.397f}, 6},
    {{-2.24f, 3.387f}, 12},
    {{-1.64f, 2.388f}, 18},
    {{-2.24f, 1.419f}, 24},
    {{-1.64f, 0.534f}, 30},
    {{-1.94f}, 36},
    {{-1.94f}, 42, 1},
    {{-1.65f}, 47},
    {{-9.5f}, 51},
    {{-1.94f}, 55},
};

static CurveKey sGiveUpEsKeys06[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys07[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys08[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys09[6] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys10[11] = {
    {{-1.06f, 5.4f}},
    {{-0.76f, 4.397f}, 6},
    {{-1.36f, 3.387f}, 12},
    {{-0.76f, 2.388f}, 18},
    {{-1.36f, 1.419f}, 24},
    {{-0.76f, 0.534f}, 30},
    {{-1.06f}, 36},
    {{-1.06f}, 42, 1},
    {{-0.9f}, 47},
    {{-4.9f}, 51},
    {{-1.06f}, 55},
};

static CurveKey sGiveUpEsKeys11[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys12[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f, 0, 0.004f, 0.004f, 0.004f}, 47},
    {{2.5f, 2.5f, 0, 0.004f, 0.004f, 0.004f}, 51},
    {{0.504f, 0.504f, 0.004f, 0.004f, 0.004f, 0.004f}, 55},
};

static CurveKey sGiveUpEsKeys13[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys14[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys15[11] = {
    {{-0.16f, 5.4f}},
    {{0.14f, 4.397f}, 6},
    {{-0.46f, 3.387f}, 12},
    {{0.14f, 2.388f}, 18},
    {{-0.46f, 1.419f}, 24},
    {{0.14f, 0.534f}, 30},
    {{-0.16f}, 36},
    {{-0.16f}, 42, 1},
    {{-0.1f}, 47},
    {{-0.5f}, 51},
    {{-0.16f}, 55},
};

static CurveKey sGiveUpEsKeys16[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys17[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys18[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys19[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys20[11] = {
    {{0.52f, 5.4f}},
    {{0.82f, 4.397f}, 6},
    {{0.22f, 3.387f}, 12},
    {{0.82f, 2.388f}, 18},
    {{0.22f, 1.419f}, 24},
    {{0.82f, 0.534f}, 30},
    {{0.52f}, 36},
    {{0.52f}, 42, 1},
    {{0.45f}, 47},
    {{2.7f}, 51},
    {{0.52f}, 55},
};

static CurveKey sGiveUpEsKeys21[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys22[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys23[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys24[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys25[11] = {
    {{1.18f, 5.4f}},
    {{1.48f, 4.397f}, 6},
    {{0.88f, 3.387f}, 12},
    {{1.48f, 2.388f}, 18},
    {{0.88f, 1.419f}, 24},
    {{1.48f, 0.534f}, 30},
    {{1.18f}, 36},
    {{1.18f}, 42, 1},
    {{1.0f}, 47},
    {{6.0f}, 51},
    {{1.18f}, 55},
};

static CurveKey sGiveUpEsKeys26[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys27[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys28[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys29[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys30[11] = {
    {{2.04f, 5.4f}},
    {{2.34f, 4.397f}, 6},
    {{1.74f, 3.387f}, 12},
    {{2.34f, 2.388f}, 18},
    {{1.74f, 1.419f}, 24},
    {{2.34f, 0.534f}, 30},
    {{2.04f}, 36},
    {{2.04f}, 42, 1},
    {{1.75f}, 47},
    {{10.0f}, 51},
    {{2.04f}, 55},
};

static CurveKey sGiveUpEsKeys31[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys32[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys33[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys34[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys35[11] = {
    {{2.8f, 5.4f}},
    {{3.1f, 4.397f}, 6},
    {{2.5f, 3.387f}, 12},
    {{3.1f, 2.388f}, 18},
    {{2.5f, 1.419f}, 24},
    {{3.1f, 0.534f}, 30},
    {{2.8f}, 36},
    {{2.8f}, 42, 1},
    {{2.4f}, 47},
    {{13.8f}, 51},
    {{2.8f}, 55},
};

static CurveKey sGiveUpEsKeys36[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys37[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpEsKeys38[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpEsKeys39[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveChannel sGiveUpEsGlyph00[5] = {
    {11, 55, sGiveUpEsKeys00},
    {12, 55, sGiveUpEsKeys01},
    {12, 55, sGiveUpEsKeys02},
    {12, 55, sGiveUpEsKeys04},
    {12, 55, sGiveUpEsKeys03},
};

static CurveChannel sGiveUpEsGlyph01[5] = {
    {11, 55, sGiveUpEsKeys05},
    {12, 55, sGiveUpEsKeys06},
    {12, 55, sGiveUpEsKeys07},
    {6, 55, sGiveUpEsKeys09},
    {12, 55, sGiveUpEsKeys08},
};

static CurveChannel sGiveUpEsGlyph02[5] = {
    {11, 55, sGiveUpEsKeys10},
    {12, 55, sGiveUpEsKeys11},
    {12, 55, sGiveUpEsKeys12},
    {12, 55, sGiveUpEsKeys14},
    {12, 55, sGiveUpEsKeys13},
};

static CurveChannel sGiveUpEsGlyph03[5] = {
    {11, 55, sGiveUpEsKeys15},
    {12, 55, sGiveUpEsKeys16},
    {12, 55, sGiveUpEsKeys17},
    {12, 55, sGiveUpEsKeys19},
    {12, 55, sGiveUpEsKeys18},
};

static CurveChannel sGiveUpEsGlyph04[5] = {
    {11, 55, sGiveUpEsKeys20},
    {12, 55, sGiveUpEsKeys21},
    {12, 55, sGiveUpEsKeys22},
    {12, 55, sGiveUpEsKeys24},
    {12, 55, sGiveUpEsKeys23},
};

static CurveChannel sGiveUpEsGlyph05[5] = {
    {11, 55, sGiveUpEsKeys25},
    {12, 55, sGiveUpEsKeys26},
    {12, 55, sGiveUpEsKeys27},
    {12, 55, sGiveUpEsKeys29},
    {12, 55, sGiveUpEsKeys28},
};

static CurveChannel sGiveUpEsGlyph06[5] = {
    {11, 55, sGiveUpEsKeys30},
    {12, 55, sGiveUpEsKeys31},
    {12, 55, sGiveUpEsKeys32},
    {12, 55, sGiveUpEsKeys34},
    {12, 55, sGiveUpEsKeys33},
};

static CurveChannel sGiveUpEsGlyph07[5] = {
    {11, 55, sGiveUpEsKeys35},
    {12, 55, sGiveUpEsKeys36},
    {12, 55, sGiveUpEsKeys37},
    {12, 55, sGiveUpEsKeys39},
    {12, 55, sGiveUpEsKeys38},
};

static CurveKey sGiveUpFrKeys00[11] = {
    {{-4.0f, 5.4f}},
    {{-3.7f, 4.397f}, 6},
    {{-4.3f, 3.387f}, 12},
    {{-3.7f, 2.388f}, 18},
    {{-4.3f, 1.419f}, 24},
    {{-3.7f, 0.534f}, 30},
    {{-4.0f}, 36},
    {{-4.0f}, 42, 1},
    {{-3.6f}, 47},
    {{-20.0f}, 51},
    {{-4.0f}, 55},
};

static CurveKey sGiveUpFrKeys01[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys02[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys03[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys04[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys05[11] = {
    {{-3.18f, 5.4f}},
    {{-2.88f, 4.397f}, 6},
    {{-3.48f, 3.387f}, 12},
    {{-2.88f, 2.388f}, 18},
    {{-3.48f, 1.419f}, 24},
    {{-2.85f, 0.534f}, 30},
    {{-3.18f}, 36},
    {{-3.18f}, 42, 1},
    {{-2.84f}, 47},
    {{-15.8f}, 51},
    {{-3.18f}, 55},
};

static CurveKey sGiveUpFrKeys06[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys07[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys08[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys09[6] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys10[11] = {
    {{-2.3f, 5.4f}},
    {{-2.0f, 4.397f}, 6},
    {{-2.6f, 3.387f}, 12},
    {{-2.0f, 2.388f}, 18},
    {{-2.6f, 1.419f}, 24},
    {{-2.0f, 0.534f}, 30},
    {{-2.3f}, 36},
    {{-2.3f}, 42, 1},
    {{-2.0f}, 47},
    {{-11.4f}, 51},
    {{-2.3f}, 55},
};

static CurveKey sGiveUpFrKeys11[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys12[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f, 0, 0.004f, 0.004f, 0.004f}, 47},
    {{2.5f, 2.5f, 0, 0.004f, 0.004f, 0.004f}, 51},
    {{0.504f, 0.504f, 0.004f, 0.004f, 0.004f, 0.004f}, 55},
};

static CurveKey sGiveUpFrKeys13[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys14[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys15[11] = {
    {{-1.36f, 5.4f}},
    {{-1.06f, 4.397f}, 6},
    {{-1.66f, 3.387f}, 12},
    {{-1.06f, 2.388f}, 18},
    {{-1.66f, 1.419f}, 24},
    {{-1.06f, 0.534f}, 30},
    {{-1.36f}, 36},
    {{-1.36f}, 42, 1},
    {{-1.15f}, 47},
    {{-6.8f}, 51},
    {{-1.36f}, 55},
};

static CurveKey sGiveUpFrKeys16[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys17[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys18[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys19[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys20[11] = {
    {{-0.45f, 5.4f}},
    {{-0.15f, 4.397f}, 6},
    {{-0.75f, 3.387f}, 12},
    {{-0.15f, 2.388f}, 18},
    {{-0.75f, 1.419f}, 24},
    {{-0.15f, 0.534f}, 30},
    {{-0.45f}, 36},
    {{-0.45f}, 42, 1},
    {{-0.31f}, 47},
    {{-2.2f}, 51},
    {{-0.45f}, 55},
};

static CurveKey sGiveUpFrKeys21[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys22[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys23[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys24[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys25[11] = {
    {{0.51f, 5.4f}},
    {{0.81f, 4.397f}, 6},
    {{0.21f, 3.387f}, 12},
    {{0.81f, 2.388f}, 18},
    {{0.21f, 1.419f}, 24},
    {{0.81f, 0.534f}, 30},
    {{0.51f}, 36},
    {{0.51f}, 42, 1},
    {{0.56f}, 47},
    {{2.6f}, 51},
    {{0.51f}, 55},
};

static CurveKey sGiveUpFrKeys26[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys27[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys28[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys29[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys30[11] = {
    {{1.42f, 5.4f}},
    {{1.72f, 4.397f}, 6},
    {{1.12f, 3.387f}, 12},
    {{1.72f, 2.388f}, 18},
    {{1.12f, 1.419f}, 24},
    {{1.72f, 0.534f}, 30},
    {{1.42f}, 36},
    {{1.42f}, 42, 1},
    {{1.35f}, 47},
    {{7.2f}, 51},
    {{1.42f}, 55},
};

static CurveKey sGiveUpFrKeys31[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys32[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys33[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys34[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys35[11] = {
    {{2.32f, 5.4f}},
    {{2.62f, 4.397f}, 6},
    {{2.02f, 3.387f}, 12},
    {{2.62f, 2.388f}, 18},
    {{2.02f, 1.419f}, 24},
    {{2.62f, 0.534f}, 30},
    {{2.32f}, 36},
    {{2.32f}, 42, 1},
    {{2.15f}, 47},
    {{11.8f}, 51},
    {{2.32f}, 55},
};

static CurveKey sGiveUpFrKeys36[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys37[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys38[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys39[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys40[11] = {
    {{3.15f, 5.4f}},
    {{3.45f, 4.397f}, 6},
    {{2.85f, 3.387f}, 12},
    {{3.45f, 2.388f}, 18},
    {{2.85f, 1.419f}, 24},
    {{3.45f, 0.534f}, 30},
    {{3.15f}, 36},
    {{3.15f}, 42, 1},
    {{2.85f}, 47},
    {{15.7f}, 51},
    {{3.15f}, 55},
};

static CurveKey sGiveUpFrKeys41[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys42[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys43[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys44[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys45[11] = {
    {{4.0f, 5.4f}},
    {{4.3f, 4.397f}, 6},
    {{3.7f, 3.387f}, 12},
    {{4.3f, 2.388f}, 18},
    {{3.7f, 1.419f}, 24},
    {{4.3f, 0.534f}, 30},
    {{4.0f}, 36},
    {{4.0f}, 42, 1},
    {{3.6f}, 47},
    {{20.0f}, 51},
    {{4.0f}, 55},
};

static CurveKey sGiveUpFrKeys46[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys47[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpFrKeys48[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpFrKeys49[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveChannel sGiveUpFrGlyph00[5] = {
    {11, 55, sGiveUpFrKeys00},
    {12, 55, sGiveUpFrKeys01},
    {12, 55, sGiveUpFrKeys02},
    {12, 55, sGiveUpFrKeys04},
    {12, 55, sGiveUpFrKeys03},
};

static CurveChannel sGiveUpFrGlyph01[5] = {
    {11, 55, sGiveUpFrKeys05},
    {12, 55, sGiveUpFrKeys06},
    {12, 55, sGiveUpFrKeys07},
    {6, 55, sGiveUpFrKeys09},
    {12, 55, sGiveUpFrKeys08},
};

static CurveChannel sGiveUpFrGlyph02[5] = {
    {11, 55, sGiveUpFrKeys10},
    {12, 55, sGiveUpFrKeys11},
    {12, 55, sGiveUpFrKeys12},
    {12, 55, sGiveUpFrKeys14},
    {12, 55, sGiveUpFrKeys13},
};

static CurveChannel sGiveUpFrGlyph03[5] = {
    {11, 55, sGiveUpFrKeys15},
    {12, 55, sGiveUpFrKeys16},
    {12, 55, sGiveUpFrKeys17},
    {12, 55, sGiveUpFrKeys19},
    {12, 55, sGiveUpFrKeys18},
};

static CurveChannel sGiveUpFrGlyph04[5] = {
    {11, 55, sGiveUpFrKeys20},
    {12, 55, sGiveUpFrKeys21},
    {12, 55, sGiveUpFrKeys22},
    {12, 55, sGiveUpFrKeys24},
    {12, 55, sGiveUpFrKeys23},
};

static CurveChannel sGiveUpFrGlyph05[5] = {
    {11, 55, sGiveUpFrKeys25},
    {12, 55, sGiveUpFrKeys26},
    {12, 55, sGiveUpFrKeys27},
    {12, 55, sGiveUpFrKeys29},
    {12, 55, sGiveUpFrKeys28},
};

static CurveChannel sGiveUpFrGlyph06[5] = {
    {11, 55, sGiveUpFrKeys30},
    {12, 55, sGiveUpFrKeys31},
    {12, 55, sGiveUpFrKeys32},
    {12, 55, sGiveUpFrKeys34},
    {12, 55, sGiveUpFrKeys33},
};

static CurveChannel sGiveUpFrGlyph07[5] = {
    {11, 55, sGiveUpFrKeys35},
    {12, 55, sGiveUpFrKeys36},
    {12, 55, sGiveUpFrKeys37},
    {12, 55, sGiveUpFrKeys39},
    {12, 55, sGiveUpFrKeys38},
};

static CurveChannel sGiveUpFrGlyph08[5] = {
    {11, 55, sGiveUpFrKeys40},
    {12, 55, sGiveUpFrKeys41},
    {12, 55, sGiveUpFrKeys42},
    {12, 55, sGiveUpFrKeys44},
    {12, 55, sGiveUpFrKeys43},
};

static CurveChannel sGiveUpFrGlyph09[5] = {
    {11, 55, sGiveUpFrKeys45},
    {12, 55, sGiveUpFrKeys46},
    {12, 55, sGiveUpFrKeys47},
    {12, 55, sGiveUpFrKeys49},
    {12, 55, sGiveUpFrKeys48},
};

static CurveKey sGiveUpDeKeys00[11] = {
    {{-3.0f, 5.4f}},
    {{-2.7f, 4.397f}, 6},
    {{-3.3f, 3.387f}, 12},
    {{-2.7f, 2.388f}, 18},
    {{-3.3f, 1.419f}, 24},
    {{-2.7f, 0.534f}, 30},
    {{-3.0f}, 36},
    {{-3.0f}, 42, 1},
    {{-2.8f}, 47},
    {{-15.2f}, 51},
    {{-3.0f}, 55},
};

static CurveKey sGiveUpDeKeys01[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys02[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys03[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys04[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys05[11] = {
    {{-2.07f, 5.4f}},
    {{-1.77f, 4.397f}, 6},
    {{-2.37f, 3.387f}, 12},
    {{-1.77f, 2.388f}, 18},
    {{-2.37f, 1.419f}, 24},
    {{-1.75f, 0.534f}, 30},
    {{-2.07f}, 36},
    {{-2.07f}, 42, 1},
    {{-1.95f}, 47},
    {{-10.5f}, 51},
    {{-2.07f}, 55},
};

static CurveKey sGiveUpDeKeys06[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys07[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys08[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys09[6] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys10[11] = {
    {{-1.23f, 5.4f}},
    {{-0.93f, 4.397f}, 6},
    {{-1.53f, 3.387f}, 12},
    {{-0.93f, 2.388f}, 18},
    {{-1.53f, 1.419f}, 24},
    {{-0.93f, 0.534f}, 30},
    {{-1.23f}, 36},
    {{-1.23f}, 42, 1},
    {{-1.18f}, 47},
    {{-6.3f}, 51},
    {{-1.23f}, 55},
};

static CurveKey sGiveUpDeKeys11[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys12[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f, 0, 0.004f, 0.004f, 0.004f}, 47},
    {{2.5f, 2.5f, 0, 0.004f, 0.004f, 0.004f}, 51},
    {{0.504f, 0.504f, 0.004f, 0.004f, 0.004f, 0.004f}, 55},
};

static CurveKey sGiveUpDeKeys13[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys14[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys15[11] = {
    {{-0.39f, 5.4f}},
    {{-0.09f, 4.397f}, 6},
    {{-0.69f, 3.387f}, 12},
    {{-0.09f, 2.388f}, 18},
    {{-0.69f, 1.419f}, 24},
    {{-0.09f, 0.534f}, 30},
    {{-0.39f}, 36},
    {{-0.39f}, 42, 1},
    {{-0.39f}, 47},
    {{-2.1f}, 51},
    {{-0.39f}, 55},
};

static CurveKey sGiveUpDeKeys16[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys17[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys18[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys19[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys20[11] = {
    {{0.47f, 5.4f}},
    {{0.77f, 4.397f}, 6},
    {{0.17f, 3.387f}, 12},
    {{0.77f, 2.388f}, 18},
    {{0.17f, 1.419f}, 24},
    {{0.77f, 0.534f}, 30},
    {{0.47f}, 36},
    {{0.47f}, 42, 1},
    {{0.42f}, 47},
    {{2.3f}, 51},
    {{0.47f}, 55},
};

static CurveKey sGiveUpDeKeys21[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys22[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys23[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys24[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys25[11] = {
    {{1.28f, 5.4f}},
    {{1.58f, 4.397f}, 6},
    {{0.98f, 3.387f}, 12},
    {{1.58f, 2.388f}, 18},
    {{0.98f, 1.419f}, 24},
    {{1.58f, 0.534f}, 30},
    {{1.28f}, 36},
    {{1.28f}, 42, 1},
    {{1.2f}, 47},
    {{6.4f}, 51},
    {{1.28f}, 55},
};

static CurveKey sGiveUpDeKeys26[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys27[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys28[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys29[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys30[11] = {
    {{2.12f, 5.4f}},
    {{2.42f, 4.397f}, 6},
    {{1.82f, 3.387f}, 12},
    {{2.42f, 2.388f}, 18},
    {{1.82f, 1.419f}, 24},
    {{2.42f, 0.534f}, 30},
    {{2.12f}, 36},
    {{2.12f}, 42, 1},
    {{1.98f}, 47},
    {{10.6f}, 51},
    {{2.12f}, 55},
};

static CurveKey sGiveUpDeKeys31[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys32[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys33[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys34[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys35[11] = {
    {{3.0f, 5.4f}},
    {{3.3f, 4.397f}, 6},
    {{2.7f, 3.387f}, 12},
    {{3.3f, 2.388f}, 18},
    {{2.7f, 1.419f}, 24},
    {{3.3f, 0.534f}, 30},
    {{3.0f}, 36},
    {{3.0f}, 42, 1},
    {{2.8f}, 47},
    {{15.2f}, 51},
    {{3.0f}, 55},
};

static CurveKey sGiveUpDeKeys36[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys37[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpDeKeys38[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpDeKeys39[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveChannel sGiveUpDeGlyph00[5] = {
    {11, 55, sGiveUpDeKeys00},
    {12, 55, sGiveUpDeKeys01},
    {12, 55, sGiveUpDeKeys02},
    {12, 55, sGiveUpDeKeys04},
    {12, 55, sGiveUpDeKeys03},
};

static CurveChannel sGiveUpDeGlyph01[5] = {
    {11, 55, sGiveUpDeKeys05},
    {12, 55, sGiveUpDeKeys06},
    {12, 55, sGiveUpDeKeys07},
    {6, 55, sGiveUpDeKeys09},
    {12, 55, sGiveUpDeKeys08},
};

static CurveChannel sGiveUpDeGlyph02[5] = {
    {11, 55, sGiveUpDeKeys10},
    {12, 55, sGiveUpDeKeys11},
    {12, 55, sGiveUpDeKeys12},
    {12, 55, sGiveUpDeKeys14},
    {12, 55, sGiveUpDeKeys13},
};

static CurveChannel sGiveUpDeGlyph03[5] = {
    {11, 55, sGiveUpDeKeys15},
    {12, 55, sGiveUpDeKeys16},
    {12, 55, sGiveUpDeKeys17},
    {12, 55, sGiveUpDeKeys19},
    {12, 55, sGiveUpDeKeys18},
};

static CurveChannel sGiveUpDeGlyph04[5] = {
    {11, 55, sGiveUpDeKeys20},
    {12, 55, sGiveUpDeKeys21},
    {12, 55, sGiveUpDeKeys22},
    {12, 55, sGiveUpDeKeys24},
    {12, 55, sGiveUpDeKeys23},
};

static CurveChannel sGiveUpDeGlyph05[5] = {
    {11, 55, sGiveUpDeKeys25},
    {12, 55, sGiveUpDeKeys26},
    {12, 55, sGiveUpDeKeys27},
    {12, 55, sGiveUpDeKeys29},
    {12, 55, sGiveUpDeKeys28},
};

static CurveChannel sGiveUpDeGlyph06[5] = {
    {11, 55, sGiveUpDeKeys30},
    {12, 55, sGiveUpDeKeys31},
    {12, 55, sGiveUpDeKeys32},
    {12, 55, sGiveUpDeKeys34},
    {12, 55, sGiveUpDeKeys33},
};

static CurveChannel sGiveUpDeGlyph07[5] = {
    {11, 55, sGiveUpDeKeys35},
    {12, 55, sGiveUpDeKeys36},
    {12, 55, sGiveUpDeKeys37},
    {12, 55, sGiveUpDeKeys39},
    {12, 55, sGiveUpDeKeys38},
};

static CurveKey sGiveUpItKeys00[11] = {
    {{-2.6f, 5.4f}},
    {{-2.3f, 4.397f}, 6},
    {{-2.9f, 3.387f}, 12},
    {{-2.3f, 2.388f}, 18},
    {{-2.9f, 1.419f}, 24},
    {{-2.3f, 0.534f}, 30},
    {{-2.6f}, 36},
    {{-2.6f}, 42, 1},
    {{-2.4f}, 47},
    {{-12.8f}, 51},
    {{-2.6f}, 55},
};

static CurveKey sGiveUpItKeys01[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys02[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys03[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys04[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys05[11] = {
    {{-1.94f, 5.4f}},
    {{-1.64f, 4.397f}, 6},
    {{-2.24f, 3.387f}, 12},
    {{-1.64f, 2.388f}, 18},
    {{-2.24f, 1.419f}, 24},
    {{-1.64f, 0.534f}, 30},
    {{-1.94f}, 36},
    {{-1.94f}, 42, 1},
    {{-1.78f}, 47},
    {{-9.52f}, 51},
    {{-1.94f}, 55},
};

static CurveKey sGiveUpItKeys06[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys07[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys08[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys09[6] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys10[11] = {
    {{-1.295f, 5.4f}},
    {{-0.995f, 4.397f}, 6},
    {{-1.595f, 3.387f}, 12},
    {{-0.995f, 2.388f}, 18},
    {{-1.595f, 1.419f}, 24},
    {{-0.995f, 0.534f}, 30},
    {{-1.295f}, 36},
    {{-1.295f}, 42, 1},
    {{-1.18f}, 47},
    {{-6.36f}, 51},
    {{-1.295f}, 55},
};

static CurveKey sGiveUpItKeys11[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys12[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f, 0, 0.004f, 0.004f, 0.004f}, 47},
    {{2.5f, 2.5f, 0, 0.004f, 0.004f, 0.004f}, 51},
    {{0.504f, 0.504f, 0.004f, 0.004f, 0.004f, 0.004f}, 55},
};

static CurveKey sGiveUpItKeys13[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys14[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys15[11] = {
    {{-0.42f, 5.4f}},
    {{-0.12f, 4.397f}, 6},
    {{-0.72f, 3.387f}, 12},
    {{-0.12f, 2.388f}, 18},
    {{-0.72f, 1.419f}, 24},
    {{-0.12f, 0.534f}, 30},
    {{-0.42f}, 36},
    {{-0.42f}, 42, 1},
    {{-0.38f}, 47},
    {{-2.0f}, 51},
    {{-0.42f}, 55},
};

static CurveKey sGiveUpItKeys16[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys17[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys18[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys19[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys20[11] = {
    {{0.436f, 5.4f}},
    {{0.736f, 4.397f}, 6},
    {{0.136f, 3.387f}, 12},
    {{0.736f, 2.388f}, 18},
    {{0.136f, 1.419f}, 24},
    {{0.736f, 0.534f}, 30},
    {{0.436f}, 36},
    {{0.436f}, 42, 1},
    {{0.406f}, 47},
    {{2.3f}, 51},
    {{0.436f}, 55},
};

static CurveKey sGiveUpItKeys21[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys22[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys23[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys24[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys25[11] = {
    {{1.3f, 5.4f}},
    {{1.6f, 4.397f}, 6},
    {{1.0f, 3.387f}, 12},
    {{1.6f, 2.388f}, 18},
    {{1.0f, 1.419f}, 24},
    {{1.6f, 0.534f}, 30},
    {{1.3f}, 36},
    {{1.3f}, 42, 1},
    {{1.2f}, 47},
    {{6.64f}, 51},
    {{1.3f}, 55},
};

static CurveKey sGiveUpItKeys26[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys27[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys28[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys29[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys30[11] = {
    {{1.93f, 5.4f}},
    {{2.23f, 4.397f}, 6},
    {{1.63f, 3.387f}, 12},
    {{2.23f, 2.388f}, 18},
    {{1.63f, 1.419f}, 24},
    {{2.23f, 0.534f}, 30},
    {{1.93f}, 36},
    {{1.93f}, 42, 1},
    {{1.78f}, 47},
    {{9.4f}, 51},
    {{1.93f}, 55},
};

static CurveKey sGiveUpItKeys31[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys32[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys33[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys34[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys35[11] = {
    {{2.6f, 5.4f}},
    {{2.9f, 4.397f}, 6},
    {{2.3f, 3.387f}, 12},
    {{2.9f, 2.388f}, 18},
    {{2.3f, 1.419f}, 24},
    {{2.9f, 0.534f}, 30},
    {{2.6f}, 36},
    {{2.6f}, 42, 1},
    {{2.4f}, 47},
    {{12.8f}, 51},
    {{2.6f}, 55},
};

static CurveKey sGiveUpItKeys36[12] = {
    {{-0.5f, 0.5f}},
    {{-0.6f, 0.6f}, 6},
    {{-0.4f, 0.6f}, 12},
    {{-0.6f, 0.6f}, 18},
    {{-0.4f, 0.6f}, 24},
    {{-0.6f, 0.6f}, 30},
    {{-0.4f, 0.6f}, 36},
    {{-0.5f, 0.5f}, 39},
    {{-0.5f, 0.5f}, 42},
    {{-0.45f, 0.45f}, 47},
    {{-2.5f, 2.5f}, 51},
    {{-0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys37[12] = {
    {{0.5f, 0.5f}},
    {{0.4f, 0.6f}, 6},
    {{0.6f, 0.6f}, 12},
    {{0.4f, 0.6f}, 18},
    {{0.6f, 0.6f}, 24},
    {{0.4f, 0.6f}, 30},
    {{0.6f, 0.6f}, 36},
    {{0.5f, 0.5f}, 39},
    {{0.5f, 0.5f}, 42},
    {{0.45f, 0.45f}, 47},
    {{2.5f, 2.5f}, 51},
    {{0.5f, 0.5f}, 55},
};

static CurveKey sGiveUpItKeys38[12] = {
    {{-0.5f, -0.5f}},
    {{-0.5f, -0.5f}, 6},
    {{-0.5f, -0.5f}, 12},
    {{-0.5f, -0.5f}, 18},
    {{-0.5f, -0.5f}, 24},
    {{-0.5f, -0.5f}, 30},
    {{-0.5f, -0.5f}, 36},
    {{-0.5f, -0.5f}, 39},
    {{-0.5f, -0.5f}, 42},
    {{-0.45f, -0.45f}, 47},
    {{-2.5f, -2.5f}, 51},
    {{-0.5f, -0.5f}, 55},
};

static CurveKey sGiveUpItKeys39[12] = {
    {{0.5f, -0.5f}},
    {{0.5f, -0.5f}, 6},
    {{0.5f, -0.5f}, 12},
    {{0.5f, -0.5f}, 18},
    {{0.5f, -0.5f}, 24},
    {{0.5f, -0.5f}, 30},
    {{0.5f, -0.5f}, 36},
    {{0.5f, -0.5f}, 39},
    {{0.5f, -0.5f}, 42},
    {{0.45f, -0.45f}, 47},
    {{2.5f, -2.5f}, 51},
    {{0.5f, -0.5f}, 55},
};

static CurveChannel sGiveUpItGlyph00[5] = {
    {11, 55, sGiveUpItKeys00},
    {12, 55, sGiveUpItKeys01},
    {12, 55, sGiveUpItKeys02},
    {12, 55, sGiveUpItKeys04},
    {12, 55, sGiveUpItKeys03},
};

static CurveChannel sGiveUpItGlyph01[5] = {
    {11, 55, sGiveUpItKeys05},
    {12, 55, sGiveUpItKeys06},
    {12, 55, sGiveUpItKeys07},
    {6, 55, sGiveUpItKeys09},
    {12, 55, sGiveUpItKeys08},
};

static CurveChannel sGiveUpItGlyph02[5] = {
    {11, 55, sGiveUpItKeys10},
    {12, 55, sGiveUpItKeys11},
    {12, 55, sGiveUpItKeys12},
    {12, 55, sGiveUpItKeys14},
    {12, 55, sGiveUpItKeys13},
};

static CurveChannel sGiveUpItGlyph03[5] = {
    {11, 55, sGiveUpItKeys15},
    {12, 55, sGiveUpItKeys16},
    {12, 55, sGiveUpItKeys17},
    {12, 55, sGiveUpItKeys19},
    {12, 55, sGiveUpItKeys18},
};

static CurveChannel sGiveUpItGlyph04[5] = {
    {11, 55, sGiveUpItKeys20},
    {12, 55, sGiveUpItKeys21},
    {12, 55, sGiveUpItKeys22},
    {12, 55, sGiveUpItKeys24},
    {12, 55, sGiveUpItKeys23},
};

static CurveChannel sGiveUpItGlyph05[5] = {
    {11, 55, sGiveUpItKeys25},
    {12, 55, sGiveUpItKeys26},
    {12, 55, sGiveUpItKeys27},
    {12, 55, sGiveUpItKeys29},
    {12, 55, sGiveUpItKeys28},
};

static CurveChannel sGiveUpItGlyph06[5] = {
    {11, 55, sGiveUpItKeys30},
    {12, 55, sGiveUpItKeys31},
    {12, 55, sGiveUpItKeys32},
    {12, 55, sGiveUpItKeys34},
    {12, 55, sGiveUpItKeys33},
};

static CurveChannel sGiveUpItGlyph07[5] = {
    {11, 55, sGiveUpItKeys35},
    {12, 55, sGiveUpItKeys36},
    {12, 55, sGiveUpItKeys37},
    {12, 55, sGiveUpItKeys39},
    {12, 55, sGiveUpItKeys38},
};

static CurveKey sCourse1JpKeys00[7] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 22, 3},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.8f, 0.4f}, 39, 3},
    {{-1.6f, 1.2f}, 69},
};

static CurveKey sCourse1JpKeys01[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys02[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys03[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys04[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys05[7] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 22, 3},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.4f, 0.4f}, 39, 3},
    {{-1.3f, 1.2f}, 69},
};

static CurveKey sCourse1JpKeys06[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys07[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys08[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys09[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys10[7] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 22, 3},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{0, 0.4f}, 39, 3},
    {{-1.0f, 1.2f}, 69},
};

static CurveKey sCourse1JpKeys11[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys12[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys13[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys14[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys15[7] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 16},
    {{-0.6f, 0.4f}, 22, 3},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.4f, 0.4f}, 39, 3},
    {{-0.7f, 1.2f}, 69},
};

static CurveKey sCourse1JpKeys16[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys17[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys18[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys19[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys20[7] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 22, 3},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.8f, 0.4f}, 39, 3},
    {{-0.4f, 1.2f}, 69},
};

static CurveKey sCourse1JpKeys21[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys22[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse1JpKeys23[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse1JpKeys24[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveChannel sCourse1JpGlyph00[5] = {
    {7, 69, sCourse1JpKeys00},
    {6, 69, sCourse1JpKeys01},
    {5, 69, sCourse1JpKeys02},
    {5, 69, sCourse1JpKeys04},
    {6, 69, sCourse1JpKeys03},
};

static CurveChannel sCourse1JpGlyph01[5] = {
    {7, 69, sCourse1JpKeys05},
    {4, 69, sCourse1JpKeys06},
    {5, 69, sCourse1JpKeys07},
    {5, 69, sCourse1JpKeys09},
    {4, 69, sCourse1JpKeys08},
};

static CurveChannel sCourse1JpGlyph02[5] = {
    {7, 69, sCourse1JpKeys10},
    {4, 69, sCourse1JpKeys11},
    {5, 69, sCourse1JpKeys12},
    {5, 69, sCourse1JpKeys14},
    {4, 49, sCourse1JpKeys13},
};

static CurveChannel sCourse1JpGlyph03[5] = {
    {7, 69, sCourse1JpKeys15},
    {4, 69, sCourse1JpKeys16},
    {5, 69, sCourse1JpKeys17},
    {5, 69, sCourse1JpKeys19},
    {4, 49, sCourse1JpKeys18},
};

static CurveChannel sCourse1JpGlyph04[5] = {
    {7, 69, sCourse1JpKeys20},
    {4, 69, sCourse1JpKeys21},
    {5, 69, sCourse1JpKeys22},
    {5, 69, sCourse1JpKeys24},
    {4, 49, sCourse1JpKeys23},
};

static CurveKey sCourse1Keys00[8] = {
    {{3.7f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.28f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-1.25f, 0.4f}, 39, 1},
    {{-1.25f, 0.4f}, 50, 1},
    {{-1.37f, 1.2f}, 70},
};

static CurveKey sCourse1Keys01[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys02[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys03[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys04[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.54f, 0.4f}, 39, 1},
    {{-1.54f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse1Keys06[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys07[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys08[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys09[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys10[8] = {
    {{4.0f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-0.97f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.95f, 0.4f}, 39, 1},
    {{-0.95f, 0.4f}, 50, 1},
    {{-1.14f, 1.2f}, 70},
};

static CurveKey sCourse1Keys11[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys12[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys13[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys14[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys15[8] = {
    {{4.4f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 23, 1},
    {{-0.57f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.56f, 0.4f}, 39, 1},
    {{-0.56f, 0.4f}, 50, 1},
    {{-0.838f, 1.2f}, 70},
};

static CurveKey sCourse1Keys16[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 15},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys17[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys18[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 15},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys19[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys20[8] = {
    {{4.76f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 23, 1},
    {{-0.18f, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{-0.18f, 0.4f}, 39, 1},
    {{-0.18f, 0.4f}, 50, 1},
    {{-0.55f, 1.2f}, 70},
};

static CurveKey sCourse1Keys21[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys22[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys23[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys24[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys25[8] = {
    {{5.12f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.6f, 0.4f}, 23, 1},
    {{0.18f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.182f, 0.4f}, 39, 1},
    {{0.182f, 0.4f}, 50, 1},
    {{-0.29f, 1.2f}, 70},
};

static CurveKey sCourse1Keys26[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 17},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys27[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys28[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 17},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys29[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys30[8] = {
    {{5.5f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 23, 1},
    {{0.55f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.55f, 0.4f}, 39, 1},
    {{0.55f, 0.4f}, 50, 1},
    {{-0.003f, 1.2f}, 70},
};

static CurveKey sCourse1Keys31[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 18},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys32[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys33[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys34[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys35[8] = {
    {{5.88f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{-0.2f, 0.4f}, 23, 1},
    {{0.94f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.935f, 0.4f}, 39, 1},
    {{0.935f, 0.4f}, 50, 1},
    {{0.3f, 1.2f}, 70},
};

static CurveKey sCourse1Keys36[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys37[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys38[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys39[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys40[8] = {
    {{6.19f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 23, 1},
    {{1.24f, 0.4f}, 28},
    {{1.36f, 0.4f}, 33},
    {{1.22f, 0.4f}, 39, 1},
    {{1.22f, 0.4f}, 50, 1},
    {{0.53f, 1.2f}, 70},
};

static CurveKey sCourse1Keys41[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys42[8] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 21},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.2f}, 33},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys43[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys44[8] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 21},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.2f}, 33},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys45[7] = {
    {{6.54f, 0.4f}},
    {{0.2f, 0.4f}, 21},
    {{0.2f, 0.4f}, 23, 1},
    {{1.6f, 0.4f}, 28},
    {{1.54f, 0.4f}, 39, 1},
    {{1.54f, 0.4f}, 50, 1},
    {{0.78f, 1.2f}, 70},
};

static CurveKey sCourse1Keys46[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys47[8] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 20},
    {{0.14f, 0.2f}, 22},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse1Keys48[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse1Keys49[8] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 20},
    {{0.14f, -0.2f}, 22},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourse1Glyph00[5] = {
    {8, 70, sCourse1Keys00},
    {8, 70, sCourse1Keys01},
    {7, 70, sCourse1Keys02},
    {7, 70, sCourse1Keys04},
    {8, 70, sCourse1Keys03},
};

static CurveChannel sCourse1Glyph01[5] = {
    {8, 70, sCourse1Keys05},
    {8, 70, sCourse1Keys06},
    {7, 70, sCourse1Keys07},
    {7, 70, sCourse1Keys09},
    {8, 70, sCourse1Keys08},
};

static CurveChannel sCourse1Glyph02[5] = {
    {8, 70, sCourse1Keys10},
    {8, 70, sCourse1Keys11},
    {7, 70, sCourse1Keys12},
    {7, 70, sCourse1Keys14},
    {8, 70, sCourse1Keys13},
};

static CurveChannel sCourse1Glyph03[5] = {
    {8, 70, sCourse1Keys15},
    {7, 70, sCourse1Keys16},
    {7, 70, sCourse1Keys17},
    {7, 70, sCourse1Keys19},
    {8, 70, sCourse1Keys18},
};

static CurveChannel sCourse1Glyph04[5] = {
    {8, 70, sCourse1Keys20},
    {6, 70, sCourse1Keys21},
    {7, 70, sCourse1Keys22},
    {7, 70, sCourse1Keys24},
    {6, 70, sCourse1Keys23},
};

static CurveChannel sCourse1Glyph05[5] = {
    {8, 70, sCourse1Keys25},
    {7, 70, sCourse1Keys26},
    {7, 70, sCourse1Keys27},
    {7, 70, sCourse1Keys29},
    {7, 70, sCourse1Keys28},
};

static CurveChannel sCourse1Glyph06[5] = {
    {8, 70, sCourse1Keys30},
    {7, 70, sCourse1Keys31},
    {7, 70, sCourse1Keys32},
    {7, 70, sCourse1Keys34},
    {7, 70, sCourse1Keys33},
};

static CurveChannel sCourse1Glyph07[5] = {
    {8, 70, sCourse1Keys35},
    {7, 70, sCourse1Keys36},
    {7, 70, sCourse1Keys37},
    {7, 70, sCourse1Keys39},
    {7, 70, sCourse1Keys38},
};

static CurveChannel sCourse1Glyph08[5] = {
    {8, 70, sCourse1Keys40},
    {7, 70, sCourse1Keys41},
    {8, 70, sCourse1Keys42},
    {8, 70, sCourse1Keys44},
    {7, 70, sCourse1Keys43},
};

static CurveChannel sCourse1Glyph09[5] = {
    {7, 70, sCourse1Keys45},
    {7, 70, sCourse1Keys46},
    {8, 70, sCourse1Keys47},
    {8, 70, sCourse1Keys49},
    {7, 70, sCourse1Keys48},
};

static CurveKey sCourseLabelEnItKeys00[4] = {
    {{-4.0f, -0.4f}},
    {{0, -0.4f}, 20},
    {{-0.26f, -0.4f}, 30, 3},
    {{0.69f, -1.2f}, 69},
};

static CurveKey sCourseLabelEnItKeys01[1] = {
    {{-0.15f, 0.15f}},
};

static CurveKey sCourseLabelEnItKeys02[1] = {
    {{0.15f, 0.15f}},
};

static CurveKey sCourseLabelEnItKeys03[1] = {
    {{-0.15f, -0.15f}},
};

static CurveKey sCourseLabelEnItKeys04[1] = {
    {{0.15f, -0.15f}},
};

static CurveKey sCourseLabelEnItKeys05[4] = {
    {{-3.7f, -0.4f}},
    {{0.23f, -0.4f}, 18},
    {{0.005f, -0.4f}, 30, 3},
    {{0.955f, -1.2f}, 69},
};

static CurveKey sCourseLabelEnItKeys06[1] = {
    {{-0.15f, 0.15f}},
};

static CurveKey sCourseLabelEnItKeys07[1] = {
    {{0.15f, 0.15f}},
};

static CurveKey sCourseLabelEnItKeys08[1] = {
    {{-0.15f, -0.15f}},
};

static CurveKey sCourseLabelEnItKeys09[1] = {
    {{0.15f, -0.15f}},
};

static CurveKey sCourseLabelEnItKeys10[4] = {
    {{-3.4f, -0.4f}},
    {{0.3f, -0.4f}, 16},
    {{0.25f, -0.4f}, 30, 3},
    {{1.2f, -1.2f}, 69},
};

static CurveKey sCourseLabelEnItKeys11[3] = {
    {{-0.15f, 0.15f}},
    {{-0.05f, 0.15f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys12[3] = {
    {{0.15f, 0.15f}},
    {{0.3f, 0.2f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys13[3] = {
    {{-0.15f, -0.15f}},
    {{-0.05f, -0.15f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys14[3] = {
    {{0.15f, -0.15f}},
    {{0.3f, -0.2f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys15[4] = {
    {{-3.1f, -0.4f}},
    {{0.45f, -0.4f}, 14},
    {{0.55f, -0.4f}, 30, 3},
    {{1.5f, -1.2f}, 69},
};

static CurveKey sCourseLabelEnItKeys16[3] = {
    {{-0.15f, 0.15f}},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys17[3] = {
    {{0.15f, 0.15f}},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys18[3] = {
    {{-0.15f, -0.15f}},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys19[3] = {
    {{0.15f, -0.15f}},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnItKeys20[4] = {
    {{-4.3f, -0.4f}},
    {{-0.3f, -0.4f}, 22},
    {{-0.55f, -0.4f}, 30, 3},
    {{0.4f, -1.2f}, 69},
};

static CurveKey sCourseLabelEnItKeys21[1] = {
    {{-0.15f, 0.15f}},
};

static CurveKey sCourseLabelEnItKeys22[1] = {
    {{0.15f, 0.15f}},
};

static CurveKey sCourseLabelEnItKeys23[1] = {
    {{-0.15f, -0.15f}},
};

static CurveKey sCourseLabelEnItKeys24[1] = {
    {{0.15f, -0.15f}},
};

static CurveChannel sCourseLabelEnItGlyph00[5] = {
    {4, 69, sCourseLabelEnItKeys00},
    {1, 0, sCourseLabelEnItKeys01},
    {1, 0, sCourseLabelEnItKeys02},
    {1, 0, sCourseLabelEnItKeys04},
    {1, 0, sCourseLabelEnItKeys03},
};

static CurveChannel sCourseLabelEnItGlyph01[5] = {
    {4, 69, sCourseLabelEnItKeys05},
    {1, 0, sCourseLabelEnItKeys06},
    {1, 0, sCourseLabelEnItKeys07},
    {1, 0, sCourseLabelEnItKeys09},
    {1, 0, sCourseLabelEnItKeys08},
};

static CurveChannel sCourseLabelEnItGlyph02[5] = {
    {4, 69, sCourseLabelEnItKeys10},
    {3, 30, sCourseLabelEnItKeys11},
    {3, 30, sCourseLabelEnItKeys12},
    {3, 30, sCourseLabelEnItKeys14},
    {3, 30, sCourseLabelEnItKeys13},
};

static CurveChannel sCourseLabelEnItGlyph03[5] = {
    {4, 69, sCourseLabelEnItKeys15},
    {3, 30, sCourseLabelEnItKeys16},
    {3, 30, sCourseLabelEnItKeys17},
    {3, 30, sCourseLabelEnItKeys19},
    {3, 30, sCourseLabelEnItKeys18},
};

static CurveChannel sCourseLabelEnItGlyph04[5] = {
    {4, 69, sCourseLabelEnItKeys20},
    {1, 0, sCourseLabelEnItKeys21},
    {1, 0, sCourseLabelEnItKeys22},
    {1, 0, sCourseLabelEnItKeys24},
    {1, 0, sCourseLabelEnItKeys23},
};

static CurveKey sCourseLabelEnVsKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0.31f, -0.4f}, 20},
    {{0, -0.4f}, 30, 1},
    {{0, -0.4f}, 50, 1},
    {{0.73f, -1.2f}, 70},
};

static CurveKey sCourseLabelEnVsKeys01[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys02[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys03[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys04[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.46f, -0.4f}, 18},
    {{0.22f, -0.4f}, 30, 1},
    {{0.22f, -0.4f}, 50, 1},
    {{0.95f, -1.2f}, 70},
};

static CurveKey sCourseLabelEnVsKeys06[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys07[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys08[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys09[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.61f, -0.4f}, 16},
    {{0.46f, -0.4f}, 30, 1},
    {{0.46f, -0.4f}, 50, 1},
    {{1.2f, -1.2f}, 70},
};

static CurveKey sCourseLabelEnVsKeys11[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 24},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys12[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 24},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys13[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 24},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys14[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 24},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.76f, -0.4f}, 14},
    {{0.76f, -0.4f}, 30, 1},
    {{0.76f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelEnVsKeys16[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys17[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys18[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys19[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEnVsKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{0.09f, -0.4f}, 22},
    {{-0.25f, -0.4f}, 30, 1},
    {{-0.25f, -0.4f}, 50, 1},
    {{0.48f, -1.2f}, 70},
};

static CurveKey sCourseLabelEnVsKeys21[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys22[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys23[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys24[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys25[5] = {
    {{-4.6f, -0.4f}},
    {{-0.16f, -0.4f}, 24},
    {{-0.48f, -0.4f}, 30, 1},
    {{-0.48f, -0.4f}, 50, 1},
    {{0.24f, -1.2f}, 70},
};

static CurveKey sCourseLabelEnVsKeys26[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys27[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys28[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys29[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys30[5] = {
    {{-4.9f, -0.4f}},
    {{-0.47f, -0.4f}, 26},
    {{-0.76f, -0.4f}, 30, 1},
    {{-0.76f, -0.4f}, 50, 1},
    {{-0.04f, -1.2f}, 70},
};

static CurveKey sCourseLabelEnVsKeys31[4] = {
    {{-0.16f, 0.16f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 3},
};

static CurveKey sCourseLabelEnVsKeys32[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys33[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEnVsKeys34[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveChannel sCourseLabelEnVsGlyph00[5] = {
    {5, 70, sCourseLabelEnVsKeys00},
    {3, 2, sCourseLabelEnVsKeys01},
    {3, 2, sCourseLabelEnVsKeys02},
    {3, 2, sCourseLabelEnVsKeys04},
    {3, 2, sCourseLabelEnVsKeys03},
};

static CurveChannel sCourseLabelEnVsGlyph01[5] = {
    {5, 70, sCourseLabelEnVsKeys05},
    {3, 2, sCourseLabelEnVsKeys06},
    {3, 2, sCourseLabelEnVsKeys07},
    {3, 2, sCourseLabelEnVsKeys09},
    {3, 2, sCourseLabelEnVsKeys08},
};

static CurveChannel sCourseLabelEnVsGlyph02[5] = {
    {5, 70, sCourseLabelEnVsKeys10},
    {4, 30, sCourseLabelEnVsKeys11},
    {4, 30, sCourseLabelEnVsKeys12},
    {4, 30, sCourseLabelEnVsKeys14},
    {4, 30, sCourseLabelEnVsKeys13},
};

static CurveChannel sCourseLabelEnVsGlyph03[5] = {
    {5, 70, sCourseLabelEnVsKeys15},
    {4, 30, sCourseLabelEnVsKeys16},
    {4, 30, sCourseLabelEnVsKeys17},
    {4, 30, sCourseLabelEnVsKeys19},
    {4, 30, sCourseLabelEnVsKeys18},
};

static CurveChannel sCourseLabelEnVsGlyph04[5] = {
    {5, 70, sCourseLabelEnVsKeys20},
    {3, 2, sCourseLabelEnVsKeys21},
    {3, 2, sCourseLabelEnVsKeys22},
    {3, 2, sCourseLabelEnVsKeys24},
    {3, 2, sCourseLabelEnVsKeys23},
};

static CurveChannel sCourseLabelEnVsGlyph05[5] = {
    {5, 70, sCourseLabelEnVsKeys25},
    {3, 2, sCourseLabelEnVsKeys26},
    {3, 2, sCourseLabelEnVsKeys27},
    {3, 2, sCourseLabelEnVsKeys29},
    {3, 2, sCourseLabelEnVsKeys28},
};

static CurveChannel sCourseLabelEnVsGlyph06[5] = {
    {5, 70, sCourseLabelEnVsKeys30},
    {4, 3, sCourseLabelEnVsKeys31},
    {3, 2, sCourseLabelEnVsKeys32},
    {3, 2, sCourseLabelEnVsKeys34},
    {3, 2, sCourseLabelEnVsKeys33},
};

static CurveKey sCourse2JpKeys00[4] = {
    {{-4.0f, -0.4f}},
    {{0, -0.4f}, 20},
    {{-0.45f, -0.4f}, 30, 3},
    {{0.65f, -1.2f}, 69},
};

static CurveKey sCourse2JpKeys01[1] = {
    {{-0.15f, 0.15f}},
};

static CurveKey sCourse2JpKeys02[1] = {
    {{0.15f, 0.15f}},
};

static CurveKey sCourse2JpKeys03[1] = {
    {{-0.15f, -0.15f}},
};

static CurveKey sCourse2JpKeys04[1] = {
    {{0.15f, -0.15f}},
};

static CurveKey sCourse2JpKeys05[4] = {
    {{-3.7f, -0.4f}},
    {{0.15f, -0.4f}, 18},
    {{-0.15f, -0.4f}, 30, 3},
    {{0.95f, -1.2f}, 69},
};

static CurveKey sCourse2JpKeys06[1] = {
    {{-0.15f, 0.15f}},
};

static CurveKey sCourse2JpKeys07[1] = {
    {{0.15f, 0.15f}},
};

static CurveKey sCourse2JpKeys08[1] = {
    {{-0.15f, -0.15f}},
};

static CurveKey sCourse2JpKeys09[1] = {
    {{0.15f, -0.15f}},
};

static CurveKey sCourse2JpKeys10[4] = {
    {{-3.4f, -0.4f}},
    {{0.3f, -0.4f}, 16},
    {{0.15f, -0.4f}, 30, 3},
    {{1.2f, -1.2f}, 69},
};

static CurveKey sCourse2JpKeys11[3] = {
    {{-0.15f, 0.15f}},
    {{-0.05f, 0.15f}, 24},
    {{-0.15f, 0.15f}, 32},
};

static CurveKey sCourse2JpKeys12[3] = {
    {{0.15f, 0.15f}},
    {{0.3f, 0.2f}, 24},
    {{0.15f, 0.15f}, 32},
};

static CurveKey sCourse2JpKeys13[3] = {
    {{-0.15f, -0.15f}},
    {{-0.05f, -0.15f}, 24},
    {{-0.15f, -0.15f}, 32},
};

static CurveKey sCourse2JpKeys14[3] = {
    {{0.15f, -0.15f}},
    {{0.3f, -0.2f}, 24},
    {{0.15f, -0.15f}, 32},
};

static CurveKey sCourse2JpKeys15[4] = {
    {{-3.1f, -0.4f}},
    {{0.45f, -0.4f}, 14},
    {{0.45f, -0.4f}, 30, 3},
    {{1.5f, -1.2f}, 69},
};

static CurveKey sCourse2JpKeys16[3] = {
    {{-0.15f, 0.15f}},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourse2JpKeys17[3] = {
    {{0.15f, 0.15f}},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourse2JpKeys18[3] = {
    {{-0.15f, -0.15f}},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourse2JpKeys19[3] = {
    {{0.15f, -0.15f}},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourse2JpKeys20[7] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 22, 3},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.8f, 0.4f}, 39, 3},
    {{-1.6f, 1.2f}, 69},
};

static CurveKey sCourse2JpKeys21[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys22[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys23[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys24[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys25[7] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 22, 3},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.4f, 0.4f}, 39, 3},
    {{-1.3f, 1.2f}, 69},
};

static CurveKey sCourse2JpKeys26[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys27[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys28[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys29[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys30[7] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 22, 3},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{0, 0.4f}, 39, 3},
    {{-1.0f, 1.2f}, 69},
};

static CurveKey sCourse2JpKeys31[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys32[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys33[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys34[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys35[7] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 16},
    {{-0.6f, 0.4f}, 22, 3},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.4f, 0.4f}, 39, 3},
    {{-0.7f, 1.2f}, 69},
};

static CurveKey sCourse2JpKeys36[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys37[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys38[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys39[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys40[7] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 22, 3},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.8f, 0.4f}, 39, 3},
    {{-0.4f, 1.2f}, 69},
};

static CurveKey sCourse2JpKeys41[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys42[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse2JpKeys43[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse2JpKeys44[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveChannel sCourse2JpGlyph00[5] = {
    {4, 69, sCourse2JpKeys00},
    {1, 0, sCourse2JpKeys01},
    {1, 0, sCourse2JpKeys02},
    {1, 0, sCourse2JpKeys04},
    {1, 0, sCourse2JpKeys03},
};

static CurveChannel sCourse2JpGlyph01[5] = {
    {4, 69, sCourse2JpKeys05},
    {1, 0, sCourse2JpKeys06},
    {1, 0, sCourse2JpKeys07},
    {1, 0, sCourse2JpKeys09},
    {1, 0, sCourse2JpKeys08},
};

static CurveChannel sCourse2JpGlyph02[5] = {
    {4, 69, sCourse2JpKeys10},
    {3, 32, sCourse2JpKeys11},
    {3, 32, sCourse2JpKeys12},
    {3, 32, sCourse2JpKeys14},
    {3, 32, sCourse2JpKeys13},
};

static CurveChannel sCourse2JpGlyph03[5] = {
    {4, 69, sCourse2JpKeys15},
    {3, 30, sCourse2JpKeys16},
    {3, 30, sCourse2JpKeys17},
    {3, 30, sCourse2JpKeys19},
    {3, 30, sCourse2JpKeys18},
};

static CurveChannel sCourse2JpGlyph04[5] = {
    {7, 69, sCourse2JpKeys20},
    {6, 69, sCourse2JpKeys21},
    {5, 69, sCourse2JpKeys22},
    {5, 69, sCourse2JpKeys24},
    {6, 69, sCourse2JpKeys23},
};

static CurveChannel sCourse2JpGlyph05[5] = {
    {7, 69, sCourse2JpKeys25},
    {4, 69, sCourse2JpKeys26},
    {5, 69, sCourse2JpKeys27},
    {5, 69, sCourse2JpKeys29},
    {4, 69, sCourse2JpKeys28},
};

static CurveChannel sCourse2JpGlyph06[5] = {
    {7, 69, sCourse2JpKeys30},
    {4, 69, sCourse2JpKeys31},
    {5, 69, sCourse2JpKeys32},
    {5, 69, sCourse2JpKeys34},
    {4, 69, sCourse2JpKeys33},
};

static CurveChannel sCourse2JpGlyph07[5] = {
    {7, 69, sCourse2JpKeys35},
    {4, 69, sCourse2JpKeys36},
    {5, 69, sCourse2JpKeys37},
    {5, 69, sCourse2JpKeys39},
    {4, 69, sCourse2JpKeys38},
};

static CurveChannel sCourse2JpGlyph08[5] = {
    {7, 69, sCourse2JpKeys40},
    {4, 69, sCourse2JpKeys41},
    {5, 69, sCourse2JpKeys42},
    {5, 69, sCourse2JpKeys44},
    {4, 69, sCourse2JpKeys43},
};

static CurveKey sCourse2EnDeKeys00[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.48f, 0.4f}, 39, 1},
    {{-1.48f, 0.4f}, 50, 1},
    {{-1.41f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys01[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys03[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.72f, 0.4f}, 39, 1},
    {{-1.72f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys06[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys07[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys08[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys09[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys10[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.21f, 0.4f}, 39, 1},
    {{-1.21f, 0.4f}, 50, 1},
    {{-1.2f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys11[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys12[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys13[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys14[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys15[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-0.94f, 0.4f}, 39, 1},
    {{-0.94f, 0.4f}, 50, 1},
    {{-0.99f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys16[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys17[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys18[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys19[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys20[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.685f, 0.4f}, 39, 1},
    {{-0.685f, 0.4f}, 50, 1},
    {{-0.78f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys22[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys24[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys25[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.47f, 0.4f}, 39, 1},
    {{-0.47f, 0.4f}, 50, 1},
    {{-0.59f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys27[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys29[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys30[7] = {
    {{5.1f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{0.02f, 0.4f}, 28},
    {{0.63f, 0.4f}, 33},
    {{-0.15f, 0.4f}, 39, 1},
    {{-0.15f, 0.4f}, 50, 1},
    {{-0.34f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys32[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys34[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys35[7] = {
    {{5.38f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{0.27f, 0.4f}, 28},
    {{0.85f, 0.4f}, 33},
    {{0.12f, 0.4f}, 39, 1},
    {{0.12f, 0.4f}, 50, 1},
    {{-0.13f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys37[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys39[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys40[7] = {
    {{5.64f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0.55f, 0.4f}, 28},
    {{1.1f, 0.4f}, 33},
    {{0.385f, 0.4f}, 39, 1},
    {{0.385f, 0.4f}, 50, 1},
    {{0.08f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys41[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys42[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys43[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys44[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys45[7] = {
    {{5.9f, 0.4f}},
    {{0.3f, 0.4f}, 21},
    {{0.82f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.64f, 0.4f}, 39, 1},
    {{0.64f, 0.4f}, 50, 1},
    {{0.285f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys46[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys47[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys48[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys49[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys50[7] = {
    {{6.15f, 0.4f}},
    {{0.7f, 0.4f}, 22},
    {{1.07f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{0.885f, 0.4f}, 39, 1},
    {{0.885f, 0.4f}, 50, 1},
    {{0.48f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys51[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys52[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys53[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys54[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys55[7] = {
    {{6.42f, 0.4f}},
    {{1.1f, 0.4f}, 23},
    {{1.26f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.15f, 0.4f}, 39, 1},
    {{1.15f, 0.4f}, 50, 1},
    {{0.69f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys56[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys57[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys58[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys59[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys60[7] = {
    {{6.7f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.46f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.44f, 0.4f}, 39, 1},
    {{1.44f, 0.4f}, 50, 1},
    {{0.905f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys62[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys64[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys65[6] = {
    {{6.98f, 0.4f}},
    {{1.6f, 0.4f}, 25},
    {{1.6f, 0.4f}, 28},
    {{1.72f, 0.4f}, 39, 1},
    {{1.72f, 0.4f}, 50, 1},
    {{1.12f, 1.2f}, 70},
};

static CurveKey sCourse2EnDeKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys67[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EnDeKeys69[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse2EnDeGlyph00[5] = {
    {8, 70, sCourse2EnDeKeys00},
    {8, 70, sCourse2EnDeKeys01},
    {7, 70, sCourse2EnDeKeys02},
    {7, 70, sCourse2EnDeKeys04},
    {8, 70, sCourse2EnDeKeys03},
};

static CurveChannel sCourse2EnDeGlyph01[5] = {
    {8, 70, sCourse2EnDeKeys05},
    {8, 70, sCourse2EnDeKeys06},
    {7, 70, sCourse2EnDeKeys07},
    {7, 70, sCourse2EnDeKeys09},
    {8, 70, sCourse2EnDeKeys08},
};

static CurveChannel sCourse2EnDeGlyph02[5] = {
    {8, 70, sCourse2EnDeKeys10},
    {8, 70, sCourse2EnDeKeys11},
    {7, 70, sCourse2EnDeKeys12},
    {7, 70, sCourse2EnDeKeys14},
    {8, 70, sCourse2EnDeKeys13},
};

static CurveChannel sCourse2EnDeGlyph03[5] = {
    {7, 70, sCourse2EnDeKeys15},
    {7, 70, sCourse2EnDeKeys16},
    {7, 70, sCourse2EnDeKeys17},
    {7, 70, sCourse2EnDeKeys19},
    {7, 70, sCourse2EnDeKeys18},
};

static CurveChannel sCourse2EnDeGlyph04[5] = {
    {7, 70, sCourse2EnDeKeys20},
    {6, 70, sCourse2EnDeKeys21},
    {7, 70, sCourse2EnDeKeys22},
    {7, 70, sCourse2EnDeKeys24},
    {6, 70, sCourse2EnDeKeys23},
};

static CurveChannel sCourse2EnDeGlyph05[5] = {
    {7, 70, sCourse2EnDeKeys25},
    {6, 70, sCourse2EnDeKeys26},
    {7, 70, sCourse2EnDeKeys27},
    {7, 70, sCourse2EnDeKeys29},
    {6, 70, sCourse2EnDeKeys28},
};

static CurveChannel sCourse2EnDeGlyph06[5] = {
    {7, 70, sCourse2EnDeKeys30},
    {6, 70, sCourse2EnDeKeys31},
    {7, 70, sCourse2EnDeKeys32},
    {7, 70, sCourse2EnDeKeys34},
    {6, 70, sCourse2EnDeKeys33},
};

static CurveChannel sCourse2EnDeGlyph07[5] = {
    {7, 70, sCourse2EnDeKeys35},
    {6, 70, sCourse2EnDeKeys36},
    {7, 70, sCourse2EnDeKeys37},
    {7, 70, sCourse2EnDeKeys39},
    {6, 70, sCourse2EnDeKeys38},
};

static CurveChannel sCourse2EnDeGlyph08[5] = {
    {7, 70, sCourse2EnDeKeys40},
    {6, 70, sCourse2EnDeKeys41},
    {8, 70, sCourse2EnDeKeys42},
    {8, 70, sCourse2EnDeKeys44},
    {6, 70, sCourse2EnDeKeys43},
};

static CurveChannel sCourse2EnDeGlyph09[5] = {
    {7, 70, sCourse2EnDeKeys45},
    {6, 70, sCourse2EnDeKeys46},
    {6, 70, sCourse2EnDeKeys47},
    {6, 70, sCourse2EnDeKeys49},
    {6, 70, sCourse2EnDeKeys48},
};

static CurveChannel sCourse2EnDeGlyph10[5] = {
    {7, 70, sCourse2EnDeKeys50},
    {6, 70, sCourse2EnDeKeys51},
    {6, 70, sCourse2EnDeKeys52},
    {6, 70, sCourse2EnDeKeys54},
    {6, 70, sCourse2EnDeKeys53},
};

static CurveChannel sCourse2EnDeGlyph11[5] = {
    {7, 70, sCourse2EnDeKeys55},
    {6, 70, sCourse2EnDeKeys56},
    {6, 70, sCourse2EnDeKeys57},
    {6, 70, sCourse2EnDeKeys59},
    {6, 70, sCourse2EnDeKeys58},
};

static CurveChannel sCourse2EnDeGlyph12[5] = {
    {7, 70, sCourse2EnDeKeys60},
    {6, 70, sCourse2EnDeKeys61},
    {6, 70, sCourse2EnDeKeys62},
    {6, 70, sCourse2EnDeKeys64},
    {6, 70, sCourse2EnDeKeys63},
};

static CurveChannel sCourse2EnDeGlyph13[5] = {
    {6, 70, sCourse2EnDeKeys65},
    {6, 70, sCourse2EnDeKeys66},
    {6, 70, sCourse2EnDeKeys67},
    {6, 70, sCourse2EnDeKeys69},
    {6, 70, sCourse2EnDeKeys68},
};

static CurveKey sCourse2EsKeys00[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.56f, 0.4f}, 39, 1},
    {{-1.56f, 0.4f}, 50, 1},
    {{-1.41f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys01[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys03[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.8f, 0.4f}, 39, 1},
    {{-1.8f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys06[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys07[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys08[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys09[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys10[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.29f, 0.4f}, 39, 1},
    {{-1.29f, 0.4f}, 50, 1},
    {{-1.2f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys11[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys12[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys13[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys14[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys15[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-1.015f, 0.4f}, 39, 1},
    {{-1.015f, 0.4f}, 50, 1},
    {{-0.99f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys16[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys17[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys18[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys19[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys20[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.77f, 0.4f}, 39, 1},
    {{-0.77f, 0.4f}, 50, 1},
    {{-0.78f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys22[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys24[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys25[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.555f, 0.4f}, 39, 1},
    {{-0.555f, 0.4f}, 50, 1},
    {{-0.6f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys27[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys29[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys30[7] = {
    {{4.9f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.07f, 0.4f}, 28},
    {{0.54f, 0.4f}, 33},
    {{-0.33f, 0.4f}, 39, 1},
    {{-0.33f, 0.4f}, 50, 1},
    {{-0.415f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys32[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys34[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys35[7] = {
    {{5.32f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{0.27f, 0.4f}, 28},
    {{0.85f, 0.4f}, 33},
    {{0.01f, 0.4f}, 39, 1},
    {{0.01f, 0.4f}, 50, 1},
    {{-0.15f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys37[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys39[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys40[7] = {
    {{5.59f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0.55f, 0.4f}, 28},
    {{1.1f, 0.4f}, 33},
    {{0.28f, 0.4f}, 39, 1},
    {{0.28f, 0.4f}, 50, 1},
    {{0.055f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys41[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys42[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys43[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys44[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys45[7] = {
    {{5.83f, 0.4f}},
    {{0.3f, 0.4f}, 21},
    {{0.82f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.535f, 0.4f}, 39, 1},
    {{0.535f, 0.4f}, 50, 1},
    {{0.25f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys46[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys47[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys48[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys49[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys50[7] = {
    {{6.07f, 0.4f}},
    {{0.7f, 0.4f}, 22},
    {{1.07f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{0.78f, 0.4f}, 39, 1},
    {{0.78f, 0.4f}, 50, 1},
    {{0.44f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys51[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys52[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys53[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys54[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys55[7] = {
    {{6.28f, 0.4f}},
    {{1.1f, 0.4f}, 23},
    {{1.26f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.0f, 0.4f}, 39, 1},
    {{1.0f, 0.4f}, 50, 1},
    {{0.61f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys56[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys57[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys58[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys59[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys60[7] = {
    {{6.53f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.46f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.25f, 0.4f}, 39, 1},
    {{1.25f, 0.4f}, 50, 1},
    {{0.8f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys62[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys64[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys65[7] = {
    {{6.78f, 0.4f}},
    {{1.6f, 0.4f}, 25},
    {{1.7f, 0.4f}, 28},
    {{1.8f, 0.4f}, 33},
    {{1.525f, 0.4f}, 39, 1},
    {{1.525f, 0.4f}, 50, 1},
    {{1.01f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys67[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys69[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys70[6] = {
    {{7.04f, 0.4f}},
    {{1.8f, 0.4f}, 26},
    {{1.94f, 0.4f}, 28},
    {{1.8f, 0.4f}, 39, 1},
    {{1.8f, 0.4f}, 50, 1},
    {{1.22f, 1.2f}, 70},
};

static CurveKey sCourse2EsKeys71[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys72[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2EsKeys73[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2EsKeys74[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse2EsGlyph00[5] = {
    {8, 70, sCourse2EsKeys00},
    {8, 70, sCourse2EsKeys01},
    {7, 70, sCourse2EsKeys02},
    {7, 70, sCourse2EsKeys04},
    {8, 70, sCourse2EsKeys03},
};

static CurveChannel sCourse2EsGlyph01[5] = {
    {8, 70, sCourse2EsKeys05},
    {8, 70, sCourse2EsKeys06},
    {7, 70, sCourse2EsKeys07},
    {7, 70, sCourse2EsKeys09},
    {8, 70, sCourse2EsKeys08},
};

static CurveChannel sCourse2EsGlyph02[5] = {
    {8, 70, sCourse2EsKeys10},
    {8, 70, sCourse2EsKeys11},
    {7, 70, sCourse2EsKeys12},
    {7, 70, sCourse2EsKeys14},
    {8, 70, sCourse2EsKeys13},
};

static CurveChannel sCourse2EsGlyph03[5] = {
    {7, 70, sCourse2EsKeys15},
    {7, 70, sCourse2EsKeys16},
    {7, 70, sCourse2EsKeys17},
    {7, 70, sCourse2EsKeys19},
    {7, 70, sCourse2EsKeys18},
};

static CurveChannel sCourse2EsGlyph04[5] = {
    {7, 70, sCourse2EsKeys20},
    {6, 70, sCourse2EsKeys21},
    {7, 70, sCourse2EsKeys22},
    {7, 70, sCourse2EsKeys24},
    {6, 70, sCourse2EsKeys23},
};

static CurveChannel sCourse2EsGlyph05[5] = {
    {7, 70, sCourse2EsKeys25},
    {6, 70, sCourse2EsKeys26},
    {7, 70, sCourse2EsKeys27},
    {7, 70, sCourse2EsKeys29},
    {6, 70, sCourse2EsKeys28},
};

static CurveChannel sCourse2EsGlyph06[5] = {
    {7, 70, sCourse2EsKeys30},
    {6, 70, sCourse2EsKeys31},
    {7, 70, sCourse2EsKeys32},
    {7, 70, sCourse2EsKeys34},
    {6, 70, sCourse2EsKeys33},
};

static CurveChannel sCourse2EsGlyph07[5] = {
    {7, 70, sCourse2EsKeys35},
    {6, 70, sCourse2EsKeys36},
    {7, 70, sCourse2EsKeys37},
    {7, 70, sCourse2EsKeys39},
    {6, 70, sCourse2EsKeys38},
};

static CurveChannel sCourse2EsGlyph08[5] = {
    {7, 70, sCourse2EsKeys40},
    {6, 70, sCourse2EsKeys41},
    {8, 70, sCourse2EsKeys42},
    {8, 70, sCourse2EsKeys44},
    {6, 70, sCourse2EsKeys43},
};

static CurveChannel sCourse2EsGlyph09[5] = {
    {7, 70, sCourse2EsKeys45},
    {6, 70, sCourse2EsKeys46},
    {6, 70, sCourse2EsKeys47},
    {6, 70, sCourse2EsKeys49},
    {6, 70, sCourse2EsKeys48},
};

static CurveChannel sCourse2EsGlyph10[5] = {
    {7, 70, sCourse2EsKeys50},
    {6, 70, sCourse2EsKeys51},
    {6, 70, sCourse2EsKeys52},
    {6, 70, sCourse2EsKeys54},
    {6, 70, sCourse2EsKeys53},
};

static CurveChannel sCourse2EsGlyph11[5] = {
    {7, 70, sCourse2EsKeys55},
    {6, 70, sCourse2EsKeys56},
    {6, 70, sCourse2EsKeys57},
    {6, 70, sCourse2EsKeys59},
    {6, 70, sCourse2EsKeys58},
};

static CurveChannel sCourse2EsGlyph12[5] = {
    {7, 70, sCourse2EsKeys60},
    {6, 70, sCourse2EsKeys61},
    {6, 70, sCourse2EsKeys62},
    {6, 70, sCourse2EsKeys64},
    {6, 70, sCourse2EsKeys63},
};

static CurveChannel sCourse2EsGlyph13[5] = {
    {7, 70, sCourse2EsKeys65},
    {6, 70, sCourse2EsKeys66},
    {6, 70, sCourse2EsKeys67},
    {6, 70, sCourse2EsKeys69},
    {6, 70, sCourse2EsKeys68},
};

static CurveChannel sCourse2EsGlyph14[5] = {
    {6, 70, sCourse2EsKeys70},
    {6, 70, sCourse2EsKeys71},
    {6, 70, sCourse2EsKeys72},
    {6, 70, sCourse2EsKeys74},
    {6, 70, sCourse2EsKeys73},
};

static CurveKey sCourseLabelEsVsKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0.31f, -0.4f}, 20},
    {{0.11f, -0.4f}, 30, 1},
    {{0.11f, -0.4f}, 50, 1},
    {{0.66f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys01[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys02[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys03[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys04[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.46f, -0.4f}, 18},
    {{0.35f, -0.4f}, 30, 1},
    {{0.35f, -0.4f}, 50, 1},
    {{0.91f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys06[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys07[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys08[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys09[2] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
};

static CurveKey sCourseLabelEsVsKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.61f, -0.4f}, 16},
    {{0.64f, -0.4f}, 30, 1},
    {{0.64f, -0.4f}, 50, 1},
    {{1.2f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys11[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 24},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys12[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 24},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys13[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 24},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys14[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 24},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.76f, -0.4f}, 14},
    {{0.94f, -0.4f}, 30, 1},
    {{0.94f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys16[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys17[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys18[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys19[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsVsKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{0.09f, -0.4f}, 22},
    {{-0.155f, -0.4f}, 30, 1},
    {{-0.155f, -0.4f}, 50, 1},
    {{0.395f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys21[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys22[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys23[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys24[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys25[5] = {
    {{-4.6f, -0.4f}},
    {{-0.16f, -0.4f}, 24},
    {{-0.405f, -0.4f}, 30, 1},
    {{-0.405f, -0.4f}, 50, 1},
    {{0.14f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys26[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys27[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys28[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys29[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys30[5] = {
    {{-4.9f, -0.4f}},
    {{-0.47f, -0.4f}, 26},
    {{-0.65f, -0.4f}, 30, 1},
    {{-0.65f, -0.4f}, 50, 1},
    {{-0.11f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys31[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 3},
};

static CurveKey sCourseLabelEsVsKeys32[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys33[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys34[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys35[5] = {
    {{-5.2f, -0.4f}},
    {{-0.76f, -0.4f}, 28},
    {{-0.94f, -0.4f}, 30, 1},
    {{-0.94f, -0.4f}, 50, 1},
    {{-0.4f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsVsKeys36[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 3},
};

static CurveKey sCourseLabelEsVsKeys37[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys38[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelEsVsKeys39[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveChannel sCourseLabelEsVsGlyph00[5] = {
    {5, 70, sCourseLabelEsVsKeys00},
    {3, 2, sCourseLabelEsVsKeys01},
    {3, 2, sCourseLabelEsVsKeys02},
    {3, 2, sCourseLabelEsVsKeys04},
    {3, 2, sCourseLabelEsVsKeys03},
};

static CurveChannel sCourseLabelEsVsGlyph01[5] = {
    {5, 70, sCourseLabelEsVsKeys05},
    {3, 2, sCourseLabelEsVsKeys06},
    {3, 2, sCourseLabelEsVsKeys07},
    {2, 2, sCourseLabelEsVsKeys09},
    {3, 1, sCourseLabelEsVsKeys08},
};

static CurveChannel sCourseLabelEsVsGlyph02[5] = {
    {5, 70, sCourseLabelEsVsKeys10},
    {4, 30, sCourseLabelEsVsKeys11},
    {4, 30, sCourseLabelEsVsKeys12},
    {4, 30, sCourseLabelEsVsKeys14},
    {4, 30, sCourseLabelEsVsKeys13},
};

static CurveChannel sCourseLabelEsVsGlyph03[5] = {
    {5, 70, sCourseLabelEsVsKeys15},
    {4, 30, sCourseLabelEsVsKeys16},
    {4, 30, sCourseLabelEsVsKeys17},
    {4, 30, sCourseLabelEsVsKeys19},
    {4, 30, sCourseLabelEsVsKeys18},
};

static CurveChannel sCourseLabelEsVsGlyph04[5] = {
    {5, 70, sCourseLabelEsVsKeys20},
    {3, 2, sCourseLabelEsVsKeys21},
    {3, 2, sCourseLabelEsVsKeys22},
    {3, 2, sCourseLabelEsVsKeys24},
    {3, 2, sCourseLabelEsVsKeys23},
};

static CurveChannel sCourseLabelEsVsGlyph05[5] = {
    {5, 70, sCourseLabelEsVsKeys25},
    {3, 2, sCourseLabelEsVsKeys26},
    {3, 2, sCourseLabelEsVsKeys27},
    {3, 2, sCourseLabelEsVsKeys29},
    {3, 2, sCourseLabelEsVsKeys28},
};

static CurveChannel sCourseLabelEsVsGlyph06[5] = {
    {5, 70, sCourseLabelEsVsKeys30},
    {4, 3, sCourseLabelEsVsKeys31},
    {3, 2, sCourseLabelEsVsKeys32},
    {3, 2, sCourseLabelEsVsKeys34},
    {3, 2, sCourseLabelEsVsKeys33},
};

static CurveChannel sCourseLabelEsVsGlyph07[5] = {
    {5, 70, sCourseLabelEsVsKeys35},
    {4, 3, sCourseLabelEsVsKeys36},
    {3, 2, sCourseLabelEsVsKeys37},
    {3, 2, sCourseLabelEsVsKeys39},
    {3, 2, sCourseLabelEsVsKeys38},
};

static CurveKey sCourseLabelEsKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0, -0.4f}, 20},
    {{-0.27f, -0.4f}, 30, 1},
    {{-0.27f, -0.4f}, 50, 1},
    {{0.67f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsKeys01[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys02[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys03[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys04[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.23f, -0.4f}, 18},
    {{0.005f, -0.4f}, 30, 1},
    {{0.005f, -0.4f}, 50, 1},
    {{0.95f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsKeys06[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys07[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys08[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys09[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.3f, -0.4f}, 16},
    {{0.26f, -0.4f}, 30, 1},
    {{0.26f, -0.4f}, 50, 1},
    {{1.205f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsKeys11[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys12[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys13[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys14[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.45f, -0.4f}, 14},
    {{0.56f, -0.4f}, 30, 1},
    {{0.56f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsKeys16[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys17[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys18[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys19[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelEsKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{-0.3f, -0.4f}, 22},
    {{-0.56f, -0.4f}, 30, 1},
    {{-0.56f, -0.4f}, 50, 1},
    {{0.38f, -1.2f}, 70},
};

static CurveKey sCourseLabelEsKeys21[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys22[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys23[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 90},
};

static CurveKey sCourseLabelEsKeys24[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 90},
};

static CurveChannel sCourseLabelEsGlyph00[5] = {
    {5, 70, sCourseLabelEsKeys00},
    {4, 90, sCourseLabelEsKeys01},
    {4, 90, sCourseLabelEsKeys02},
    {4, 90, sCourseLabelEsKeys04},
    {4, 90, sCourseLabelEsKeys03},
};

static CurveChannel sCourseLabelEsGlyph01[5] = {
    {5, 70, sCourseLabelEsKeys05},
    {4, 90, sCourseLabelEsKeys06},
    {4, 90, sCourseLabelEsKeys07},
    {4, 90, sCourseLabelEsKeys09},
    {4, 90, sCourseLabelEsKeys08},
};

static CurveChannel sCourseLabelEsGlyph02[5] = {
    {5, 70, sCourseLabelEsKeys10},
    {4, 30, sCourseLabelEsKeys11},
    {4, 30, sCourseLabelEsKeys12},
    {4, 30, sCourseLabelEsKeys14},
    {4, 30, sCourseLabelEsKeys13},
};

static CurveChannel sCourseLabelEsGlyph03[5] = {
    {5, 70, sCourseLabelEsKeys15},
    {4, 30, sCourseLabelEsKeys16},
    {4, 30, sCourseLabelEsKeys17},
    {4, 30, sCourseLabelEsKeys19},
    {4, 30, sCourseLabelEsKeys18},
};

static CurveChannel sCourseLabelEsGlyph04[5] = {
    {5, 70, sCourseLabelEsKeys20},
    {4, 90, sCourseLabelEsKeys21},
    {4, 90, sCourseLabelEsKeys22},
    {4, 90, sCourseLabelEsKeys24},
    {4, 90, sCourseLabelEsKeys23},
};

static CurveKey sCourse2FrKeys00[8] = {
    {{3.8f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.2f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-1.26f, 0.4f}, 39, 1},
    {{-1.26f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys01[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys02[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys03[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys04[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys05[8] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.89f, 0.4f}, 39, 1},
    {{-0.89f, 0.4f}, 50, 1},
    {{-1.32f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys06[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys07[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys08[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys09[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys10[8] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 23, 1},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.535f, 0.4f}, 39, 1},
    {{-0.535f, 0.4f}, 50, 1},
    {{-1.05f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys11[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 15},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys12[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys13[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 15},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys14[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys15[8] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 23, 1},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{-0.19f, 0.4f}, 39, 1},
    {{-0.19f, 0.4f}, 50, 1},
    {{-0.78f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys16[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys17[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys18[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys19[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys20[8] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.6f, 0.4f}, 23, 1},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.135f, 0.4f}, 39, 1},
    {{0.135f, 0.4f}, 50, 1},
    {{-0.53f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys21[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 17},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys22[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys23[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 17},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys24[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys25[8] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 23, 1},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.49f, 0.4f}, 39, 1},
    {{0.49f, 0.4f}, 50, 1},
    {{-0.25f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys26[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 18},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys27[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys28[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys29[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys30[8] = {
    {{6.2f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{-0.2f, 0.4f}, 23, 1},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.88f, 0.4f}, 39, 1},
    {{0.88f, 0.4f}, 50, 1},
    {{0.05f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys31[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys32[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys33[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys34[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys35[7] = {
    {{6.6f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 23, 1},
    {{1.6f, 0.4f}, 28},
    {{1.26f, 0.4f}, 39, 1},
    {{1.26f, 0.4f}, 50, 1},
    {{0.345f, 1.2f}, 70},
};

static CurveKey sCourse2FrKeys36[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys37[8] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse2FrKeys38[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse2FrKeys39[8] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourse2FrGlyph00[5] = {
    {8, 70, sCourse2FrKeys00},
    {8, 70, sCourse2FrKeys01},
    {7, 70, sCourse2FrKeys02},
    {7, 70, sCourse2FrKeys04},
    {8, 70, sCourse2FrKeys03},
};

static CurveChannel sCourse2FrGlyph01[5] = {
    {8, 70, sCourse2FrKeys05},
    {8, 70, sCourse2FrKeys06},
    {7, 70, sCourse2FrKeys07},
    {7, 70, sCourse2FrKeys09},
    {8, 70, sCourse2FrKeys08},
};

static CurveChannel sCourse2FrGlyph02[5] = {
    {8, 70, sCourse2FrKeys10},
    {7, 70, sCourse2FrKeys11},
    {7, 70, sCourse2FrKeys12},
    {7, 70, sCourse2FrKeys14},
    {8, 70, sCourse2FrKeys13},
};

static CurveChannel sCourse2FrGlyph03[5] = {
    {8, 70, sCourse2FrKeys15},
    {6, 70, sCourse2FrKeys16},
    {7, 70, sCourse2FrKeys17},
    {7, 70, sCourse2FrKeys19},
    {6, 70, sCourse2FrKeys18},
};

static CurveChannel sCourse2FrGlyph04[5] = {
    {8, 70, sCourse2FrKeys20},
    {7, 70, sCourse2FrKeys21},
    {7, 70, sCourse2FrKeys22},
    {7, 70, sCourse2FrKeys24},
    {7, 70, sCourse2FrKeys23},
};

static CurveChannel sCourse2FrGlyph05[5] = {
    {8, 70, sCourse2FrKeys25},
    {7, 70, sCourse2FrKeys26},
    {7, 70, sCourse2FrKeys27},
    {7, 70, sCourse2FrKeys29},
    {7, 70, sCourse2FrKeys28},
};

static CurveChannel sCourse2FrGlyph06[5] = {
    {8, 70, sCourse2FrKeys30},
    {7, 70, sCourse2FrKeys31},
    {7, 70, sCourse2FrKeys32},
    {7, 70, sCourse2FrKeys34},
    {7, 70, sCourse2FrKeys33},
};

static CurveChannel sCourse2FrGlyph07[5] = {
    {7, 70, sCourse2FrKeys35},
    {7, 70, sCourse2FrKeys36},
    {8, 70, sCourse2FrKeys37},
    {8, 70, sCourse2FrKeys39},
    {7, 70, sCourse2FrKeys38},
};

static CurveKey sCourseLabelFrKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0, -0.4f}, 20},
    {{-0.3f, -0.4f}, 30, 1},
    {{-0.3f, -0.4f}, 50, 1},
    {{0.64f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrKeys01[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys02[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys03[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys04[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.23f, -0.4f}, 18},
    {{-0.025f, -0.4f}, 30, 1},
    {{-0.025f, -0.4f}, 50, 1},
    {{0.917f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrKeys06[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys07[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys08[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys09[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.3f, -0.4f}, 16},
    {{0.26f, -0.4f}, 30, 1},
    {{0.26f, -0.4f}, 50, 1},
    {{1.205f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrKeys11[6] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys12[6] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys13[6] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys14[6] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.45f, -0.4f}, 14},
    {{0.56f, -0.4f}, 30, 1},
    {{0.56f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrKeys16[6] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys17[6] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys18[6] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys19[6] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{-0.3f, -0.4f}, 22},
    {{-0.56f, -0.4f}, 30, 1},
    {{-0.56f, -0.4f}, 50, 1},
    {{0.38f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrKeys21[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys22[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys23[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelFrKeys24[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveChannel sCourseLabelFrGlyph00[5] = {
    {5, 70, sCourseLabelFrKeys00},
    {3, 2, sCourseLabelFrKeys01},
    {3, 2, sCourseLabelFrKeys02},
    {3, 2, sCourseLabelFrKeys04},
    {3, 2, sCourseLabelFrKeys03},
};

static CurveChannel sCourseLabelFrGlyph01[5] = {
    {5, 70, sCourseLabelFrKeys05},
    {3, 2, sCourseLabelFrKeys06},
    {3, 2, sCourseLabelFrKeys07},
    {3, 2, sCourseLabelFrKeys09},
    {3, 2, sCourseLabelFrKeys08},
};

static CurveChannel sCourseLabelFrGlyph02[5] = {
    {5, 70, sCourseLabelFrKeys10},
    {6, 30, sCourseLabelFrKeys11},
    {6, 30, sCourseLabelFrKeys12},
    {6, 30, sCourseLabelFrKeys14},
    {6, 30, sCourseLabelFrKeys13},
};

static CurveChannel sCourseLabelFrGlyph03[5] = {
    {5, 70, sCourseLabelFrKeys15},
    {6, 30, sCourseLabelFrKeys16},
    {6, 30, sCourseLabelFrKeys17},
    {6, 30, sCourseLabelFrKeys19},
    {6, 30, sCourseLabelFrKeys18},
};

static CurveChannel sCourseLabelFrGlyph04[5] = {
    {5, 70, sCourseLabelFrKeys20},
    {3, 2, sCourseLabelFrKeys21},
    {3, 2, sCourseLabelFrKeys22},
    {3, 2, sCourseLabelFrKeys24},
    {3, 3, sCourseLabelFrKeys23},
};

static CurveKey sCourseLabelFrVsKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0.31f, -0.4f}, 20},
    {{0.18f, -0.4f}, 30, 1},
    {{0.18f, -0.4f}, 50, 1},
    {{0.73f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys01[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys02[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys03[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys04[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.46f, -0.4f}, 18},
    {{0.4f, -0.4f}, 30, 1},
    {{0.4f, -0.4f}, 50, 1},
    {{0.96f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys06[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys07[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys08[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys09[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.61f, -0.4f}, 16},
    {{0.64f, -0.4f}, 30, 1},
    {{0.64f, -0.4f}, 50, 1},
    {{1.2f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys11[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 24},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys12[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 24},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys13[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 24},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys14[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 24},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.76f, -0.4f}, 14},
    {{0.94f, -0.4f}, 30, 1},
    {{0.94f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys16[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys17[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys18[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys19[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelFrVsKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{0.09f, -0.4f}, 22},
    {{0, -0.4f}, 30, 1},
    {{0, -0.4f}, 50, 1},
    {{0.56f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys21[3] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrVsKeys22[3] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
};

static CurveKey sCourseLabelFrVsKeys23[3] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelFrVsKeys24[3] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
};

static CurveKey sCourseLabelFrVsKeys25[5] = {
    {{-4.6f, -0.4f}},
    {{-0.16f, -0.4f}, 24},
    {{-0.22f, -0.4f}, 30, 1},
    {{-0.22f, -0.4f}, 50, 1},
    {{0.34f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys26[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys27[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys28[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys29[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys30[5] = {
    {{-4.9f, -0.4f}},
    {{-0.47f, -0.4f}, 26},
    {{-0.45f, -0.4f}, 30, 1},
    {{-0.45f, -0.4f}, 50, 1},
    {{0.12f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys31[5] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 3},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys32[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys33[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys34[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys35[5] = {
    {{-5.2f, -0.4f}},
    {{-0.76f, -0.4f}, 28},
    {{-0.68f, -0.4f}, 30, 1},
    {{-0.68f, -0.4f}, 50, 1},
    {{-0.12f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys36[5] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 3},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys37[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys38[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys39[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys40[4] = {
    {{-5.5f, -0.4f}},
    {{-0.96f, -0.4f}, 30, 1},
    {{-0.96f, -0.4f}, 50, 1},
    {{-0.4f, -1.2f}, 70},
};

static CurveKey sCourseLabelFrVsKeys41[5] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 3},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys42[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys43[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelFrVsKeys44[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourseLabelFrVsGlyph00[5] = {
    {5, 70, sCourseLabelFrVsKeys00},
    {4, 70, sCourseLabelFrVsKeys01},
    {4, 70, sCourseLabelFrVsKeys02},
    {4, 70, sCourseLabelFrVsKeys04},
    {4, 70, sCourseLabelFrVsKeys03},
};

static CurveChannel sCourseLabelFrVsGlyph01[5] = {
    {5, 70, sCourseLabelFrVsKeys05},
    {4, 70, sCourseLabelFrVsKeys06},
    {4, 70, sCourseLabelFrVsKeys07},
    {4, 70, sCourseLabelFrVsKeys09},
    {4, 70, sCourseLabelFrVsKeys08},
};

static CurveChannel sCourseLabelFrVsGlyph02[5] = {
    {5, 70, sCourseLabelFrVsKeys10},
    {4, 30, sCourseLabelFrVsKeys11},
    {4, 30, sCourseLabelFrVsKeys12},
    {4, 30, sCourseLabelFrVsKeys14},
    {4, 30, sCourseLabelFrVsKeys13},
};

static CurveChannel sCourseLabelFrVsGlyph03[5] = {
    {5, 70, sCourseLabelFrVsKeys15},
    {4, 30, sCourseLabelFrVsKeys16},
    {4, 30, sCourseLabelFrVsKeys17},
    {4, 30, sCourseLabelFrVsKeys19},
    {4, 30, sCourseLabelFrVsKeys18},
};

static CurveChannel sCourseLabelFrVsGlyph04[5] = {
    {5, 70, sCourseLabelFrVsKeys20},
    {3, 2, sCourseLabelFrVsKeys21},
    {3, 2, sCourseLabelFrVsKeys22},
    {3, 2, sCourseLabelFrVsKeys24},
    {3, 2, sCourseLabelFrVsKeys23},
};

static CurveChannel sCourseLabelFrVsGlyph05[5] = {
    {5, 70, sCourseLabelFrVsKeys25},
    {4, 70, sCourseLabelFrVsKeys26},
    {4, 70, sCourseLabelFrVsKeys27},
    {4, 70, sCourseLabelFrVsKeys29},
    {4, 70, sCourseLabelFrVsKeys28},
};

static CurveChannel sCourseLabelFrVsGlyph06[5] = {
    {5, 70, sCourseLabelFrVsKeys30},
    {5, 70, sCourseLabelFrVsKeys31},
    {4, 70, sCourseLabelFrVsKeys32},
    {4, 70, sCourseLabelFrVsKeys34},
    {4, 70, sCourseLabelFrVsKeys33},
};

static CurveChannel sCourseLabelFrVsGlyph07[5] = {
    {5, 70, sCourseLabelFrVsKeys35},
    {5, 70, sCourseLabelFrVsKeys36},
    {4, 70, sCourseLabelFrVsKeys37},
    {4, 70, sCourseLabelFrVsKeys39},
    {4, 70, sCourseLabelFrVsKeys38},
};

static CurveChannel sCourseLabelFrVsGlyph08[5] = {
    {4, 70, sCourseLabelFrVsKeys40},
    {5, 70, sCourseLabelFrVsKeys41},
    {4, 70, sCourseLabelFrVsKeys42},
    {4, 70, sCourseLabelFrVsKeys44},
    {4, 70, sCourseLabelFrVsKeys43},
};

static CurveKey sCourseLabelDeVsKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0.31f, -0.4f}, 20},
    {{-0.065f, -0.4f}, 30, 1},
    {{-0.065f, -0.4f}, 50, 1},
    {{0.675f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeVsKeys01[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys02[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys03[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys04[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.46f, -0.4f}, 18},
    {{0.21f, -0.4f}, 30, 1},
    {{0.21f, -0.4f}, 50, 1},
    {{0.95f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeVsKeys06[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys07[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys08[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys09[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.61f, -0.4f}, 16},
    {{0.46f, -0.4f}, 30, 1},
    {{0.46f, -0.4f}, 50, 1},
    {{1.2f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeVsKeys11[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 24},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys12[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 24},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys13[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 24},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys14[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 24},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.76f, -0.4f}, 14},
    {{0.76f, -0.4f}, 30, 1},
    {{0.76f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeVsKeys16[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys17[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys18[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys19[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeVsKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{0.09f, -0.4f}, 22},
    {{-0.36f, -0.4f}, 30, 1},
    {{-0.36f, -0.4f}, 50, 1},
    {{0.38f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeVsKeys21[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys22[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys23[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys24[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys25[5] = {
    {{-4.6f, -0.4f}},
    {{-0.16f, -0.4f}, 24},
    {{-0.62f, -0.4f}, 30, 1},
    {{-0.62f, -0.4f}, 50, 1},
    {{0.12f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeVsKeys26[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys27[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys28[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeVsKeys29[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourseLabelDeVsGlyph00[5] = {
    {5, 70, sCourseLabelDeVsKeys00},
    {4, 70, sCourseLabelDeVsKeys01},
    {4, 70, sCourseLabelDeVsKeys02},
    {4, 70, sCourseLabelDeVsKeys04},
    {4, 70, sCourseLabelDeVsKeys03},
};

static CurveChannel sCourseLabelDeVsGlyph01[5] = {
    {5, 70, sCourseLabelDeVsKeys05},
    {4, 70, sCourseLabelDeVsKeys06},
    {4, 70, sCourseLabelDeVsKeys07},
    {4, 70, sCourseLabelDeVsKeys09},
    {4, 70, sCourseLabelDeVsKeys08},
};

static CurveChannel sCourseLabelDeVsGlyph02[5] = {
    {5, 70, sCourseLabelDeVsKeys10},
    {4, 30, sCourseLabelDeVsKeys11},
    {4, 30, sCourseLabelDeVsKeys12},
    {4, 30, sCourseLabelDeVsKeys14},
    {4, 30, sCourseLabelDeVsKeys13},
};

static CurveChannel sCourseLabelDeVsGlyph03[5] = {
    {5, 70, sCourseLabelDeVsKeys15},
    {4, 30, sCourseLabelDeVsKeys16},
    {4, 30, sCourseLabelDeVsKeys17},
    {4, 30, sCourseLabelDeVsKeys19},
    {4, 30, sCourseLabelDeVsKeys18},
};

static CurveChannel sCourseLabelDeVsGlyph04[5] = {
    {5, 70, sCourseLabelDeVsKeys20},
    {4, 70, sCourseLabelDeVsKeys21},
    {4, 70, sCourseLabelDeVsKeys22},
    {4, 70, sCourseLabelDeVsKeys24},
    {4, 70, sCourseLabelDeVsKeys23},
};

static CurveChannel sCourseLabelDeVsGlyph05[5] = {
    {5, 70, sCourseLabelDeVsKeys25},
    {4, 70, sCourseLabelDeVsKeys26},
    {4, 70, sCourseLabelDeVsKeys27},
    {4, 70, sCourseLabelDeVsKeys29},
    {4, 70, sCourseLabelDeVsKeys28},
};

static CurveKey sCourseLabelDeKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0, -0.4f}, 20},
    {{-0.285f, -0.4f}, 30, 1},
    {{-0.285f, -0.4f}, 50, 1},
    {{0.66f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeKeys01[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys02[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys03[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys04[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.23f, -0.4f}, 18},
    {{0.005f, -0.4f}, 30, 1},
    {{0.005f, -0.4f}, 50, 1},
    {{0.95f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeKeys06[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys07[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys08[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys09[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.3f, -0.4f}, 16},
    {{0.26f, -0.4f}, 30, 1},
    {{0.265f, -0.4f}, 50, 1},
    {{1.205f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeKeys11[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys12[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys13[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys14[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.45f, -0.4f}, 14},
    {{0.56f, -0.4f}, 30, 1},
    {{0.56f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeKeys16[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys17[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys18[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys19[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelDeKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{-0.3f, -0.4f}, 22},
    {{-0.55f, -0.4f}, 30, 1},
    {{-0.55f, -0.4f}, 50, 1},
    {{0.395f, -1.2f}, 70},
};

static CurveKey sCourseLabelDeKeys21[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys22[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys23[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelDeKeys24[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourseLabelDeGlyph00[5] = {
    {5, 70, sCourseLabelDeKeys00},
    {4, 70, sCourseLabelDeKeys01},
    {4, 70, sCourseLabelDeKeys02},
    {4, 70, sCourseLabelDeKeys04},
    {4, 70, sCourseLabelDeKeys03},
};

static CurveChannel sCourseLabelDeGlyph01[5] = {
    {5, 70, sCourseLabelDeKeys05},
    {4, 70, sCourseLabelDeKeys06},
    {4, 70, sCourseLabelDeKeys07},
    {4, 70, sCourseLabelDeKeys09},
    {4, 70, sCourseLabelDeKeys08},
};

static CurveChannel sCourseLabelDeGlyph02[5] = {
    {5, 70, sCourseLabelDeKeys10},
    {4, 30, sCourseLabelDeKeys11},
    {4, 30, sCourseLabelDeKeys12},
    {4, 30, sCourseLabelDeKeys14},
    {4, 30, sCourseLabelDeKeys13},
};

static CurveChannel sCourseLabelDeGlyph03[5] = {
    {5, 70, sCourseLabelDeKeys15},
    {4, 30, sCourseLabelDeKeys16},
    {4, 30, sCourseLabelDeKeys17},
    {4, 30, sCourseLabelDeKeys19},
    {4, 30, sCourseLabelDeKeys18},
};

static CurveChannel sCourseLabelDeGlyph04[5] = {
    {5, 70, sCourseLabelDeKeys20},
    {4, 70, sCourseLabelDeKeys21},
    {4, 70, sCourseLabelDeKeys22},
    {4, 70, sCourseLabelDeKeys24},
    {4, 70, sCourseLabelDeKeys23},
};

static CurveKey sCourse2ItKeys00[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.59f, 0.4f}, 39, 1},
    {{-1.59f, 0.4f}, 50, 1},
    {{-1.44f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys01[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys03[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.8f, 0.4f}, 39, 1},
    {{-1.8f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys06[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys07[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys08[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys09[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys10[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.37f, 0.4f}, 39, 1},
    {{-1.37f, 0.4f}, 50, 1},
    {{-1.27f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys11[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys12[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys13[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys14[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys15[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-1.095f, 0.4f}, 39, 1},
    {{-1.095f, 0.4f}, 50, 1},
    {{-1.06f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys16[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys17[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys18[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys19[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys20[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.84f, 0.4f}, 39, 1},
    {{-0.84f, 0.4f}, 50, 1},
    {{-0.855f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys22[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys24[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys25[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.62f, 0.4f}, 39, 1},
    {{-0.62f, 0.4f}, 50, 1},
    {{-0.675f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys27[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys29[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys30[7] = {
    {{4.9f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.07f, 0.4f}, 28},
    {{0.54f, 0.4f}, 33},
    {{-0.39f, 0.4f}, 39, 1},
    {{-0.39f, 0.4f}, 50, 1},
    {{-0.5f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys32[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys34[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys35[7] = {
    {{5.32f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{0.27f, 0.4f}, 28},
    {{0.85f, 0.4f}, 33},
    {{0.01f, 0.4f}, 39, 1},
    {{0.01f, 0.4f}, 50, 1},
    {{-0.19f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys37[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys39[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys40[7] = {
    {{5.59f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0.55f, 0.4f}, 28},
    {{1.1f, 0.4f}, 33},
    {{0.28f, 0.4f}, 39, 1},
    {{0.28f, 0.4f}, 50, 1},
    {{0.02f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys41[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys42[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys43[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys44[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys45[7] = {
    {{5.83f, 0.4f}},
    {{0.3f, 0.4f}, 21},
    {{0.82f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.535f, 0.4f}, 39, 1},
    {{0.535f, 0.4f}, 50, 1},
    {{0.215f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys46[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys47[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys48[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys49[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys50[7] = {
    {{6.07f, 0.4f}},
    {{0.7f, 0.4f}, 22},
    {{1.07f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{0.78f, 0.4f}, 39, 1},
    {{0.78f, 0.4f}, 50, 1},
    {{0.405f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys51[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys52[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys53[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys54[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys55[7] = {
    {{6.28f, 0.4f}},
    {{1.1f, 0.4f}, 23},
    {{1.26f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.0f, 0.4f}, 39, 1},
    {{1.0f, 0.4f}, 50, 1},
    {{0.585f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys56[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys57[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys58[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys59[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys60[7] = {
    {{6.53f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.46f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.25f, 0.4f}, 39, 1},
    {{1.25f, 0.4f}, 50, 1},
    {{0.775f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys62[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys64[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys65[7] = {
    {{6.78f, 0.4f}},
    {{1.6f, 0.4f}, 25},
    {{1.7f, 0.4f}, 28},
    {{1.8f, 0.4f}, 33},
    {{1.525f, 0.4f}, 39, 1},
    {{1.525f, 0.4f}, 50, 1},
    {{0.985f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys67[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys69[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys70[6] = {
    {{7.04f, 0.4f}},
    {{1.8f, 0.4f}, 26},
    {{1.94f, 0.4f}, 28},
    {{1.8f, 0.4f}, 39, 1},
    {{1.8f, 0.4f}, 50, 1},
    {{1.195f, 1.2f}, 70},
};

static CurveKey sCourse2ItKeys71[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys72[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse2ItKeys73[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse2ItKeys74[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse2ItGlyph00[5] = {
    {8, 70, sCourse2ItKeys00},
    {8, 70, sCourse2ItKeys01},
    {7, 70, sCourse2ItKeys02},
    {7, 70, sCourse2ItKeys04},
    {8, 70, sCourse2ItKeys03},
};

static CurveChannel sCourse2ItGlyph01[5] = {
    {8, 70, sCourse2ItKeys05},
    {8, 70, sCourse2ItKeys06},
    {7, 70, sCourse2ItKeys07},
    {7, 70, sCourse2ItKeys09},
    {8, 70, sCourse2ItKeys08},
};

static CurveChannel sCourse2ItGlyph02[5] = {
    {8, 70, sCourse2ItKeys10},
    {8, 70, sCourse2ItKeys11},
    {7, 70, sCourse2ItKeys12},
    {7, 70, sCourse2ItKeys14},
    {8, 70, sCourse2ItKeys13},
};

static CurveChannel sCourse2ItGlyph03[5] = {
    {7, 70, sCourse2ItKeys15},
    {7, 70, sCourse2ItKeys16},
    {7, 70, sCourse2ItKeys17},
    {7, 70, sCourse2ItKeys19},
    {7, 70, sCourse2ItKeys18},
};

static CurveChannel sCourse2ItGlyph04[5] = {
    {7, 70, sCourse2ItKeys20},
    {6, 70, sCourse2ItKeys21},
    {7, 70, sCourse2ItKeys22},
    {7, 70, sCourse2ItKeys24},
    {6, 70, sCourse2ItKeys23},
};

static CurveChannel sCourse2ItGlyph05[5] = {
    {7, 70, sCourse2ItKeys25},
    {6, 70, sCourse2ItKeys26},
    {7, 70, sCourse2ItKeys27},
    {7, 70, sCourse2ItKeys29},
    {6, 70, sCourse2ItKeys28},
};

static CurveChannel sCourse2ItGlyph06[5] = {
    {7, 70, sCourse2ItKeys30},
    {6, 70, sCourse2ItKeys31},
    {7, 70, sCourse2ItKeys32},
    {7, 70, sCourse2ItKeys34},
    {6, 70, sCourse2ItKeys33},
};

static CurveChannel sCourse2ItGlyph07[5] = {
    {7, 70, sCourse2ItKeys35},
    {6, 70, sCourse2ItKeys36},
    {7, 70, sCourse2ItKeys37},
    {7, 70, sCourse2ItKeys39},
    {6, 70, sCourse2ItKeys38},
};

static CurveChannel sCourse2ItGlyph08[5] = {
    {7, 70, sCourse2ItKeys40},
    {6, 70, sCourse2ItKeys41},
    {8, 70, sCourse2ItKeys42},
    {8, 70, sCourse2ItKeys44},
    {6, 70, sCourse2ItKeys43},
};

static CurveChannel sCourse2ItGlyph09[5] = {
    {7, 70, sCourse2ItKeys45},
    {6, 70, sCourse2ItKeys46},
    {6, 70, sCourse2ItKeys47},
    {6, 70, sCourse2ItKeys49},
    {6, 70, sCourse2ItKeys48},
};

static CurveChannel sCourse2ItGlyph10[5] = {
    {7, 70, sCourse2ItKeys50},
    {6, 70, sCourse2ItKeys51},
    {6, 70, sCourse2ItKeys52},
    {6, 70, sCourse2ItKeys54},
    {6, 70, sCourse2ItKeys53},
};

static CurveChannel sCourse2ItGlyph11[5] = {
    {7, 70, sCourse2ItKeys55},
    {6, 70, sCourse2ItKeys56},
    {6, 70, sCourse2ItKeys57},
    {6, 70, sCourse2ItKeys59},
    {6, 70, sCourse2ItKeys58},
};

static CurveChannel sCourse2ItGlyph12[5] = {
    {7, 70, sCourse2ItKeys60},
    {6, 70, sCourse2ItKeys61},
    {6, 70, sCourse2ItKeys62},
    {6, 70, sCourse2ItKeys64},
    {6, 70, sCourse2ItKeys63},
};

static CurveChannel sCourse2ItGlyph13[5] = {
    {7, 70, sCourse2ItKeys65},
    {6, 70, sCourse2ItKeys66},
    {6, 70, sCourse2ItKeys67},
    {6, 70, sCourse2ItKeys69},
    {6, 70, sCourse2ItKeys68},
};

static CurveChannel sCourse2ItGlyph14[5] = {
    {6, 70, sCourse2ItKeys70},
    {6, 70, sCourse2ItKeys71},
    {6, 70, sCourse2ItKeys72},
    {6, 70, sCourse2ItKeys74},
    {6, 70, sCourse2ItKeys73},
};

static CurveKey sCourseLabelItVsKeys00[5] = {
    {{-4.0f, -0.4f}},
    {{0.31f, -0.4f}, 20},
    {{-0.04f, -0.4f}, 30, 1},
    {{-0.04f, -0.4f}, 50, 1},
    {{0.7f, -1.2f}, 70},
};

static CurveKey sCourseLabelItVsKeys01[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys02[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys03[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys04[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys05[5] = {
    {{-3.7f, -0.4f}},
    {{0.46f, -0.4f}, 18},
    {{0.21f, -0.4f}, 30, 1},
    {{0.21f, -0.4f}, 50, 1},
    {{0.95f, -1.2f}, 70},
};

static CurveKey sCourseLabelItVsKeys06[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys07[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys08[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys09[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys10[5] = {
    {{-3.4f, -0.4f}},
    {{0.61f, -0.4f}, 16},
    {{0.46f, -0.4f}, 30, 1},
    {{0.46f, -0.4f}, 50, 1},
    {{1.2f, -1.2f}, 70},
};

static CurveKey sCourseLabelItVsKeys11[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{-0.05f, 0.15f}, 24},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys12[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.2f}, 24},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys13[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{-0.05f, -0.15f}, 24},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys14[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.2f}, 24},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys15[5] = {
    {{-3.1f, -0.4f}},
    {{0.76f, -0.4f}, 14},
    {{0.76f, -0.4f}, 30, 1},
    {{0.76f, -0.4f}, 50, 1},
    {{1.5f, -1.2f}, 70},
};

static CurveKey sCourseLabelItVsKeys16[4] = {
    {{-0.15f, 0.15f}},
    {{-0.15f, 0.15f}, 14},
    {{0.05f, 0.2f}, 22},
    {{-0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys17[4] = {
    {{0.15f, 0.15f}},
    {{0.15f, 0.15f}, 14},
    {{0.3f, 0.3f}, 22},
    {{0.15f, 0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys18[4] = {
    {{-0.15f, -0.15f}},
    {{-0.15f, -0.15f}, 14},
    {{0.05f, -0.2f}, 22},
    {{-0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys19[4] = {
    {{0.15f, -0.15f}},
    {{0.15f, -0.15f}, 14},
    {{0.3f, -0.3f}, 22},
    {{0.15f, -0.15f}, 30},
};

static CurveKey sCourseLabelItVsKeys20[5] = {
    {{-4.3f, -0.4f}},
    {{0.09f, -0.4f}, 22},
    {{-0.31f, -0.4f}, 30, 1},
    {{-0.31f, -0.4f}, 50, 1},
    {{0.43f, -1.2f}, 70},
};

static CurveKey sCourseLabelItVsKeys21[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys22[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys23[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys24[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys25[5] = {
    {{-4.6f, -0.4f}},
    {{-0.16f, -0.4f}, 24},
    {{-0.59f, -0.4f}, 30, 1},
    {{-0.59f, -0.4f}, 50, 1},
    {{0.15f, -1.2f}, 70},
};

static CurveKey sCourseLabelItVsKeys26[4] = {
    {{-0.15f, 0.15f}},
    {{-0.16f, 0.16f}, 1},
    {{-0.15f, 0.15f}, 2},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys27[4] = {
    {{0.15f, 0.15f}},
    {{0.16f, 0.16f}, 1},
    {{0.15f, 0.15f}, 2},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys28[4] = {
    {{-0.15f, -0.15f}},
    {{-0.16f, -0.16f}, 1},
    {{-0.15f, -0.15f}, 2},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourseLabelItVsKeys29[4] = {
    {{0.15f, -0.15f}},
    {{0.16f, -0.16f}, 1},
    {{0.15f, -0.15f}, 2},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourseLabelItVsGlyph00[5] = {
    {5, 70, sCourseLabelItVsKeys00},
    {4, 70, sCourseLabelItVsKeys01},
    {4, 70, sCourseLabelItVsKeys02},
    {4, 70, sCourseLabelItVsKeys04},
    {4, 70, sCourseLabelItVsKeys03},
};

static CurveChannel sCourseLabelItVsGlyph01[5] = {
    {5, 70, sCourseLabelItVsKeys05},
    {4, 70, sCourseLabelItVsKeys06},
    {4, 70, sCourseLabelItVsKeys07},
    {4, 70, sCourseLabelItVsKeys09},
    {4, 70, sCourseLabelItVsKeys08},
};

static CurveChannel sCourseLabelItVsGlyph02[5] = {
    {5, 70, sCourseLabelItVsKeys10},
    {4, 30, sCourseLabelItVsKeys11},
    {4, 30, sCourseLabelItVsKeys12},
    {4, 30, sCourseLabelItVsKeys14},
    {4, 30, sCourseLabelItVsKeys13},
};

static CurveChannel sCourseLabelItVsGlyph03[5] = {
    {5, 70, sCourseLabelItVsKeys15},
    {4, 30, sCourseLabelItVsKeys16},
    {4, 30, sCourseLabelItVsKeys17},
    {4, 30, sCourseLabelItVsKeys19},
    {4, 30, sCourseLabelItVsKeys18},
};

static CurveChannel sCourseLabelItVsGlyph04[5] = {
    {5, 70, sCourseLabelItVsKeys20},
    {4, 70, sCourseLabelItVsKeys21},
    {4, 70, sCourseLabelItVsKeys22},
    {4, 70, sCourseLabelItVsKeys24},
    {4, 70, sCourseLabelItVsKeys23},
};

static CurveChannel sCourseLabelItVsGlyph05[5] = {
    {5, 70, sCourseLabelItVsKeys25},
    {4, 70, sCourseLabelItVsKeys26},
    {4, 70, sCourseLabelItVsKeys27},
    {4, 70, sCourseLabelItVsKeys29},
    {4, 70, sCourseLabelItVsKeys28},
};

static CurveKey sCourse4JpKeys00[7] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 22, 3},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-1.0f, 0.4f}, 39, 3},
    {{-1.6f, 1.2f}, 69},
};

static CurveKey sCourse4JpKeys01[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys02[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys03[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys04[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys05[7] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 22, 3},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.6f, 0.4f}, 39, 3},
    {{-1.3f, 1.2f}, 69},
};

static CurveKey sCourse4JpKeys06[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys07[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys08[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys09[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys10[7] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 22, 3},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{-0.2f, 0.4f}, 39, 3},
    {{-1.0f, 1.2f}, 69},
};

static CurveKey sCourse4JpKeys11[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys12[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys13[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys14[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys15[7] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 16},
    {{-0.6f, 0.4f}, 22, 3},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.2f, 0.4f}, 39, 3},
    {{-0.7f, 1.2f}, 69},
};

static CurveKey sCourse4JpKeys16[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys17[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys18[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys19[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys20[7] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 22, 3},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.6f, 0.4f}, 39, 3},
    {{-0.4f, 1.2f}, 69},
};

static CurveKey sCourse4JpKeys21[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys22[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys23[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys24[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys25[7] = {
    {{6.2f, 0.4f}},
    {{-0.2f, 0.4f}, 18},
    {{-0.2f, 0.4f}, 22, 3},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{1.0f, 0.4f}, 39, 3},
    {{-0.1f, 1.2f}, 69},
};

static CurveKey sCourse4JpKeys26[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys27[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse4JpKeys28[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse4JpKeys29[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveChannel sCourse4JpGlyph00[5] = {
    {7, 69, sCourse4JpKeys00},
    {6, 69, sCourse4JpKeys01},
    {5, 69, sCourse4JpKeys02},
    {5, 69, sCourse4JpKeys04},
    {6, 49, sCourse4JpKeys03},
};

static CurveChannel sCourse4JpGlyph01[5] = {
    {7, 69, sCourse4JpKeys05},
    {4, 69, sCourse4JpKeys06},
    {5, 69, sCourse4JpKeys07},
    {5, 69, sCourse4JpKeys09},
    {4, 49, sCourse4JpKeys08},
};

static CurveChannel sCourse4JpGlyph02[5] = {
    {7, 69, sCourse4JpKeys10},
    {4, 69, sCourse4JpKeys11},
    {5, 69, sCourse4JpKeys12},
    {5, 69, sCourse4JpKeys14},
    {4, 49, sCourse4JpKeys13},
};

static CurveChannel sCourse4JpGlyph03[5] = {
    {7, 69, sCourse4JpKeys15},
    {4, 69, sCourse4JpKeys16},
    {5, 69, sCourse4JpKeys17},
    {5, 69, sCourse4JpKeys19},
    {4, 49, sCourse4JpKeys18},
};

static CurveChannel sCourse4JpGlyph04[5] = {
    {7, 69, sCourse4JpKeys20},
    {4, 69, sCourse4JpKeys21},
    {5, 69, sCourse4JpKeys22},
    {5, 69, sCourse4JpKeys24},
    {4, 49, sCourse4JpKeys23},
};

static CurveChannel sCourse4JpGlyph05[5] = {
    {7, 69, sCourse4JpKeys25},
    {4, 69, sCourse4JpKeys26},
    {5, 69, sCourse4JpKeys27},
    {5, 69, sCourse4JpKeys29},
    {4, 49, sCourse4JpKeys28},
};

static CurveKey sCourse4EnDeKeys00[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.48f, 0.4f}, 39, 1},
    {{-1.48f, 0.4f}, 50, 1},
    {{-1.41f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys01[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys03[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.72f, 0.4f}, 39, 1},
    {{-1.72f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys06[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys07[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys08[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys09[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys10[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.21f, 0.4f}, 39, 1},
    {{-1.21f, 0.4f}, 50, 1},
    {{-1.2f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys11[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys12[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys13[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys14[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys15[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-0.94f, 0.4f}, 39, 1},
    {{-0.94f, 0.4f}, 50, 1},
    {{-0.99f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys16[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys17[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys18[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys19[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys20[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.685f, 0.4f}, 39, 1},
    {{-0.685f, 0.4f}, 50, 1},
    {{-0.78f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys22[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys24[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys25[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.47f, 0.4f}, 39, 1},
    {{-0.47f, 0.4f}, 50, 1},
    {{-0.59f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys27[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys29[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys30[7] = {
    {{5.1f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{0.02f, 0.4f}, 28},
    {{0.63f, 0.4f}, 33},
    {{-0.15f, 0.4f}, 39, 1},
    {{-0.15f, 0.4f}, 50, 1},
    {{-0.34f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys32[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys34[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys35[7] = {
    {{5.36f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{0.27f, 0.4f}, 28},
    {{0.85f, 0.4f}, 33},
    {{0.1f, 0.4f}, 39, 1},
    {{0.1f, 0.4f}, 50, 1},
    {{-0.15f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys37[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys39[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys40[7] = {
    {{5.64f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0.55f, 0.4f}, 28},
    {{1.1f, 0.4f}, 33},
    {{0.37f, 0.4f}, 39, 1},
    {{0.37f, 0.4f}, 50, 1},
    {{0.07f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys41[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys42[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys43[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys44[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys45[7] = {
    {{5.92f, 0.4f}},
    {{0.3f, 0.4f}, 21},
    {{0.82f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.63f, 0.4f}, 39, 1},
    {{0.63f, 0.4f}, 50, 1},
    {{0.27f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys46[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys47[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys48[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys49[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys50[7] = {
    {{6.16f, 0.4f}},
    {{0.7f, 0.4f}, 22},
    {{1.07f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{0.87f, 0.4f}, 39, 1},
    {{0.87f, 0.4f}, 50, 1},
    {{0.46f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys51[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys52[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys53[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys54[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys55[7] = {
    {{6.34f, 0.4f}},
    {{1.1f, 0.4f}, 23},
    {{1.26f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.04f, 0.4f}, 39, 1},
    {{1.04f, 0.4f}, 50, 1},
    {{0.6f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys56[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys57[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys58[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys59[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys60[7] = {
    {{6.56f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.46f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.24f, 0.4f}, 39, 1},
    {{1.24f, 0.4f}, 50, 1},
    {{0.76f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys62[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys64[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys65[7] = {
    {{6.8f, 0.4f}},
    {{1.6f, 0.4f}, 25},
    {{1.7f, 0.4f}, 28},
    {{1.8f, 0.4f}, 33},
    {{1.48f, 0.4f}, 39, 1},
    {{1.48f, 0.4f}, 50, 1},
    {{0.94f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys67[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys69[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys70[6] = {
    {{7.04f, 0.4f}},
    {{1.8f, 0.4f}, 26},
    {{1.94f, 0.4f}, 28},
    {{1.72f, 0.4f}, 39, 1},
    {{1.72f, 0.4f}, 50, 1},
    {{1.12f, 1.2f}, 70},
};

static CurveKey sCourse4EnDeKeys71[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys72[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys73[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EnDeKeys74[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse4EnDeGlyph00[5] = {
    {8, 70, sCourse4EnDeKeys00},
    {8, 70, sCourse4EnDeKeys01},
    {7, 70, sCourse4EnDeKeys02},
    {7, 70, sCourse4EnDeKeys04},
    {8, 70, sCourse4EnDeKeys03},
};

static CurveChannel sCourse4EnDeGlyph01[5] = {
    {8, 70, sCourse4EnDeKeys05},
    {8, 70, sCourse4EnDeKeys06},
    {7, 70, sCourse4EnDeKeys07},
    {7, 70, sCourse4EnDeKeys09},
    {8, 70, sCourse4EnDeKeys08},
};

static CurveChannel sCourse4EnDeGlyph02[5] = {
    {8, 70, sCourse4EnDeKeys10},
    {8, 70, sCourse4EnDeKeys11},
    {7, 70, sCourse4EnDeKeys12},
    {7, 70, sCourse4EnDeKeys14},
    {8, 70, sCourse4EnDeKeys13},
};

static CurveChannel sCourse4EnDeGlyph03[5] = {
    {7, 70, sCourse4EnDeKeys15},
    {7, 70, sCourse4EnDeKeys16},
    {7, 70, sCourse4EnDeKeys17},
    {7, 70, sCourse4EnDeKeys19},
    {7, 70, sCourse4EnDeKeys18},
};

static CurveChannel sCourse4EnDeGlyph04[5] = {
    {7, 70, sCourse4EnDeKeys20},
    {6, 70, sCourse4EnDeKeys21},
    {7, 70, sCourse4EnDeKeys22},
    {7, 70, sCourse4EnDeKeys24},
    {6, 70, sCourse4EnDeKeys23},
};

static CurveChannel sCourse4EnDeGlyph05[5] = {
    {7, 70, sCourse4EnDeKeys25},
    {6, 70, sCourse4EnDeKeys26},
    {7, 70, sCourse4EnDeKeys27},
    {7, 70, sCourse4EnDeKeys29},
    {6, 70, sCourse4EnDeKeys28},
};

static CurveChannel sCourse4EnDeGlyph06[5] = {
    {7, 70, sCourse4EnDeKeys30},
    {6, 70, sCourse4EnDeKeys31},
    {7, 70, sCourse4EnDeKeys32},
    {7, 70, sCourse4EnDeKeys34},
    {6, 70, sCourse4EnDeKeys33},
};

static CurveChannel sCourse4EnDeGlyph07[5] = {
    {7, 70, sCourse4EnDeKeys35},
    {6, 70, sCourse4EnDeKeys36},
    {7, 70, sCourse4EnDeKeys37},
    {7, 70, sCourse4EnDeKeys39},
    {6, 70, sCourse4EnDeKeys38},
};

static CurveChannel sCourse4EnDeGlyph08[5] = {
    {7, 70, sCourse4EnDeKeys40},
    {6, 70, sCourse4EnDeKeys41},
    {8, 70, sCourse4EnDeKeys42},
    {8, 70, sCourse4EnDeKeys44},
    {6, 70, sCourse4EnDeKeys43},
};

static CurveChannel sCourse4EnDeGlyph09[5] = {
    {7, 70, sCourse4EnDeKeys45},
    {6, 70, sCourse4EnDeKeys46},
    {6, 70, sCourse4EnDeKeys47},
    {6, 70, sCourse4EnDeKeys49},
    {6, 70, sCourse4EnDeKeys48},
};

static CurveChannel sCourse4EnDeGlyph10[5] = {
    {7, 70, sCourse4EnDeKeys50},
    {6, 70, sCourse4EnDeKeys51},
    {6, 70, sCourse4EnDeKeys52},
    {6, 70, sCourse4EnDeKeys54},
    {6, 70, sCourse4EnDeKeys53},
};

static CurveChannel sCourse4EnDeGlyph11[5] = {
    {7, 70, sCourse4EnDeKeys55},
    {6, 70, sCourse4EnDeKeys56},
    {6, 70, sCourse4EnDeKeys57},
    {6, 70, sCourse4EnDeKeys59},
    {6, 70, sCourse4EnDeKeys58},
};

static CurveChannel sCourse4EnDeGlyph12[5] = {
    {7, 70, sCourse4EnDeKeys60},
    {6, 70, sCourse4EnDeKeys61},
    {6, 70, sCourse4EnDeKeys62},
    {6, 70, sCourse4EnDeKeys64},
    {6, 70, sCourse4EnDeKeys63},
};

static CurveChannel sCourse4EnDeGlyph13[5] = {
    {7, 70, sCourse4EnDeKeys65},
    {6, 70, sCourse4EnDeKeys66},
    {6, 70, sCourse4EnDeKeys67},
    {6, 70, sCourse4EnDeKeys69},
    {6, 70, sCourse4EnDeKeys68},
};

static CurveChannel sCourse4EnDeGlyph14[5] = {
    {6, 70, sCourse4EnDeKeys70},
    {6, 70, sCourse4EnDeKeys71},
    {6, 70, sCourse4EnDeKeys72},
    {6, 70, sCourse4EnDeKeys74},
    {6, 70, sCourse4EnDeKeys73},
};

static CurveKey sCourse4EsKeys00[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.58f, 0.4f}, 39, 1},
    {{-1.58f, 0.4f}, 50, 1},
    {{-1.43f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys01[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys03[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.82f, 0.4f}, 39, 1},
    {{-1.82f, 0.4f}, 50, 1},
    {{-1.62f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys06[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys07[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys08[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys09[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys10[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.31f, 0.4f}, 39, 1},
    {{-1.31f, 0.4f}, 50, 1},
    {{-1.22f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys11[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys12[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys13[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys14[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys15[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-1.035f, 0.4f}, 39, 1},
    {{-1.035f, 0.4f}, 50, 1},
    {{-1.01f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys16[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys17[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys18[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys19[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys20[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.79f, 0.4f}, 39, 1},
    {{-0.79f, 0.4f}, 50, 1},
    {{-0.81f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys22[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys24[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys25[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.575f, 0.4f}, 39, 1},
    {{-0.575f, 0.4f}, 50, 1},
    {{-0.63f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys27[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys29[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys30[7] = {
    {{4.9f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.07f, 0.4f}, 28},
    {{0.54f, 0.4f}, 33},
    {{-0.35f, 0.4f}, 39, 1},
    {{-0.35f, 0.4f}, 50, 1},
    {{-0.445f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys32[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys34[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys35[7] = {
    {{5.22f, 0.4f}},
    {{0, 0.4f}, 18},
    {{0.27f, 0.4f}, 28},
    {{0.795f, 0.4f}, 33},
    {{-0.02f, 0.4f}, 39, 1},
    {{-0.02f, 0.4f}, 50, 1},
    {{-0.18f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys37[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys39[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys40[7] = {
    {{5.74f, 0.4f}},
    {{0.4f, 0.4f}, 20},
    {{0.8f, 0.4f}, 28},
    {{1.14f, 0.4f}, 33},
    {{0.495f, 0.4f}, 39, 1},
    {{0.495f, 0.4f}, 50, 1},
    {{0.22f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys41[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys42[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys43[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys44[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys45[7] = {
    {{6.0f, 0.4f}},
    {{0.6f, 0.4f}, 21},
    {{1.0f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.76f, 0.4f}, 39, 1},
    {{0.76f, 0.4f}, 50, 1},
    {{0.42f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys46[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys47[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys48[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys49[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys50[7] = {
    {{6.24f, 0.4f}},
    {{0.8f, 0.4f}, 22},
    {{1.2f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{1.0f, 0.4f}, 39, 1},
    {{1.0f, 0.4f}, 50, 1},
    {{0.6f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys51[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys52[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys53[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys54[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys55[7] = {
    {{6.42f, 0.4f}},
    {{1.0f, 0.4f}, 23},
    {{1.4f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.17f, 0.4f}, 39, 1},
    {{1.17f, 0.4f}, 50, 1},
    {{0.73f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys56[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys57[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys58[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys59[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys60[7] = {
    {{6.64f, 0.4f}},
    {{1.2f, 0.4f}, 24},
    {{1.6f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.36f, 0.4f}, 39, 1},
    {{1.36f, 0.4f}, 50, 1},
    {{0.88f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys62[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys64[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys65[7] = {
    {{6.86f, 0.4f}},
    {{1.4f, 0.4f}, 25},
    {{1.8f, 0.4f}, 28},
    {{1.8f, 0.4f}, 33},
    {{1.59f, 0.4f}, 39, 1},
    {{1.59f, 0.4f}, 50, 1},
    {{1.06f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys67[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys69[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys70[7] = {
    {{7.08f, 0.4f}},
    {{1.6f, 0.4f}, 26},
    {{1.8f, 0.4f}, 27},
    {{1.94f, 0.4f}, 28},
    {{1.82f, 0.4f}, 39, 1},
    {{1.82f, 0.4f}, 50, 1},
    {{1.24f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys71[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys72[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys73[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys74[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys75[7] = {
    {{5.46f, 0.4f}},
    {{0.2f, 0.4f}, 19},
    {{0.55f, 0.4f}, 28},
    {{0.94f, 0.4f}, 33},
    {{0.225f, 0.4f}, 39, 1},
    {{0.225f, 0.4f}, 50, 1},
    {{0.01f, 1.2f}, 70},
};

static CurveKey sCourse4EsKeys76[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys77[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse4EsKeys78[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse4EsKeys79[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse4EsGlyph00[5] = {
    {8, 70, sCourse4EsKeys00},
    {8, 70, sCourse4EsKeys01},
    {7, 70, sCourse4EsKeys02},
    {7, 70, sCourse4EsKeys04},
    {8, 70, sCourse4EsKeys03},
};

static CurveChannel sCourse4EsGlyph01[5] = {
    {8, 70, sCourse4EsKeys05},
    {8, 70, sCourse4EsKeys06},
    {7, 70, sCourse4EsKeys07},
    {7, 70, sCourse4EsKeys09},
    {8, 70, sCourse4EsKeys08},
};

static CurveChannel sCourse4EsGlyph02[5] = {
    {8, 70, sCourse4EsKeys10},
    {8, 70, sCourse4EsKeys11},
    {7, 70, sCourse4EsKeys12},
    {7, 70, sCourse4EsKeys14},
    {8, 70, sCourse4EsKeys13},
};

static CurveChannel sCourse4EsGlyph03[5] = {
    {7, 70, sCourse4EsKeys15},
    {7, 70, sCourse4EsKeys16},
    {7, 70, sCourse4EsKeys17},
    {7, 70, sCourse4EsKeys19},
    {7, 70, sCourse4EsKeys18},
};

static CurveChannel sCourse4EsGlyph04[5] = {
    {7, 70, sCourse4EsKeys20},
    {6, 70, sCourse4EsKeys21},
    {7, 70, sCourse4EsKeys22},
    {7, 70, sCourse4EsKeys24},
    {6, 70, sCourse4EsKeys23},
};

static CurveChannel sCourse4EsGlyph05[5] = {
    {7, 70, sCourse4EsKeys25},
    {6, 70, sCourse4EsKeys26},
    {7, 70, sCourse4EsKeys27},
    {7, 70, sCourse4EsKeys29},
    {6, 70, sCourse4EsKeys28},
};

static CurveChannel sCourse4EsGlyph06[5] = {
    {7, 70, sCourse4EsKeys30},
    {6, 70, sCourse4EsKeys31},
    {7, 70, sCourse4EsKeys32},
    {7, 70, sCourse4EsKeys34},
    {6, 70, sCourse4EsKeys33},
};

static CurveChannel sCourse4EsGlyph07[5] = {
    {7, 70, sCourse4EsKeys35},
    {6, 70, sCourse4EsKeys36},
    {7, 70, sCourse4EsKeys37},
    {7, 70, sCourse4EsKeys39},
    {6, 70, sCourse4EsKeys38},
};

static CurveChannel sCourse4EsGlyph08[5] = {
    {7, 70, sCourse4EsKeys40},
    {6, 70, sCourse4EsKeys41},
    {8, 70, sCourse4EsKeys42},
    {8, 70, sCourse4EsKeys44},
    {6, 70, sCourse4EsKeys43},
};

static CurveChannel sCourse4EsGlyph09[5] = {
    {7, 70, sCourse4EsKeys45},
    {6, 70, sCourse4EsKeys46},
    {6, 70, sCourse4EsKeys47},
    {6, 70, sCourse4EsKeys49},
    {6, 70, sCourse4EsKeys48},
};

static CurveChannel sCourse4EsGlyph10[5] = {
    {7, 70, sCourse4EsKeys50},
    {6, 70, sCourse4EsKeys51},
    {6, 70, sCourse4EsKeys52},
    {6, 70, sCourse4EsKeys54},
    {6, 70, sCourse4EsKeys53},
};

static CurveChannel sCourse4EsGlyph11[5] = {
    {7, 70, sCourse4EsKeys55},
    {6, 70, sCourse4EsKeys56},
    {6, 70, sCourse4EsKeys57},
    {6, 70, sCourse4EsKeys59},
    {6, 70, sCourse4EsKeys58},
};

static CurveChannel sCourse4EsGlyph12[5] = {
    {7, 70, sCourse4EsKeys60},
    {6, 70, sCourse4EsKeys61},
    {6, 70, sCourse4EsKeys62},
    {6, 70, sCourse4EsKeys64},
    {6, 70, sCourse4EsKeys63},
};

static CurveChannel sCourse4EsGlyph13[5] = {
    {7, 70, sCourse4EsKeys65},
    {6, 70, sCourse4EsKeys66},
    {6, 70, sCourse4EsKeys67},
    {6, 70, sCourse4EsKeys69},
    {6, 70, sCourse4EsKeys68},
};

static CurveChannel sCourse4EsGlyph14[5] = {
    {7, 70, sCourse4EsKeys70},
    {6, 70, sCourse4EsKeys71},
    {6, 70, sCourse4EsKeys72},
    {6, 70, sCourse4EsKeys74},
    {6, 70, sCourse4EsKeys73},
};

static CurveChannel sCourse4EsGlyph15[5] = {
    {7, 70, sCourse4EsKeys75},
    {6, 70, sCourse4EsKeys76},
    {7, 70, sCourse4EsKeys77},
    {7, 70, sCourse4EsKeys79},
    {6, 70, sCourse4EsKeys78},
};

static CurveKey sCourse4FrKeys00[8] = {
    {{3.8f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.2f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-0.94f, 0.4f}, 39, 1},
    {{-0.94f, 0.4f}, 50, 1},
    {{-1.33f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys01[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys02[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys03[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys04[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.3f, 0.4f}, 39, 1},
    {{-1.3f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys06[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys07[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys08[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys09[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys10[8] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.555f, 0.4f}, 39, 1},
    {{-0.555f, 0.4f}, 50, 1},
    {{-1.04f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys11[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys12[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys13[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys14[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys15[8] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 23, 1},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.2f, 0.4f}, 39, 1},
    {{-0.2f, 0.4f}, 50, 1},
    {{-0.757f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys16[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 15},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys17[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys18[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 15},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys19[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys20[8] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 23, 1},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.4f}, 39, 1},
    {{0.14f, 0.4f}, 50, 1},
    {{-0.5f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys21[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys22[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys23[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys24[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys25[8] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.6f, 0.4f}, 23, 1},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.375f, 0.4f}, 39, 1},
    {{0.375f, 0.4f}, 50, 1},
    {{-0.32f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys26[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 17},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys27[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys28[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 17},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys29[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys30[8] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 23, 1},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.655f, 0.4f}, 39, 1},
    {{0.655f, 0.4f}, 50, 1},
    {{-0.1f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys31[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 18},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys32[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys33[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys34[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys35[8] = {
    {{6.2f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{-0.2f, 0.4f}, 23, 1},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.975f, 0.4f}, 39, 1},
    {{0.975f, 0.4f}, 50, 1},
    {{0.14f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys36[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys37[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys38[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys39[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys40[7] = {
    {{6.6f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 23, 1},
    {{1.6f, 0.4f}, 28},
    {{1.3f, 0.4f}, 39, 1},
    {{1.3f, 0.4f}, 50, 1},
    {{0.39f, 1.2f}, 70},
};

static CurveKey sCourse4FrKeys41[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys42[8] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse4FrKeys43[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse4FrKeys44[8] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourse4FrGlyph00[5] = {
    {8, 70, sCourse4FrKeys00},
    {8, 70, sCourse4FrKeys01},
    {7, 70, sCourse4FrKeys02},
    {7, 70, sCourse4FrKeys04},
    {8, 70, sCourse4FrKeys03},
};

static CurveChannel sCourse4FrGlyph01[5] = {
    {8, 70, sCourse4FrKeys05},
    {8, 70, sCourse4FrKeys06},
    {7, 70, sCourse4FrKeys07},
    {7, 70, sCourse4FrKeys09},
    {8, 70, sCourse4FrKeys08},
};

static CurveChannel sCourse4FrGlyph02[5] = {
    {8, 70, sCourse4FrKeys10},
    {8, 70, sCourse4FrKeys11},
    {7, 70, sCourse4FrKeys12},
    {7, 70, sCourse4FrKeys14},
    {8, 70, sCourse4FrKeys13},
};

static CurveChannel sCourse4FrGlyph03[5] = {
    {8, 70, sCourse4FrKeys15},
    {7, 70, sCourse4FrKeys16},
    {7, 70, sCourse4FrKeys17},
    {7, 70, sCourse4FrKeys19},
    {8, 70, sCourse4FrKeys18},
};

static CurveChannel sCourse4FrGlyph04[5] = {
    {8, 70, sCourse4FrKeys20},
    {6, 70, sCourse4FrKeys21},
    {7, 70, sCourse4FrKeys22},
    {7, 70, sCourse4FrKeys24},
    {6, 70, sCourse4FrKeys23},
};

static CurveChannel sCourse4FrGlyph05[5] = {
    {8, 70, sCourse4FrKeys25},
    {7, 70, sCourse4FrKeys26},
    {7, 70, sCourse4FrKeys27},
    {7, 70, sCourse4FrKeys29},
    {7, 70, sCourse4FrKeys28},
};

static CurveChannel sCourse4FrGlyph06[5] = {
    {8, 70, sCourse4FrKeys30},
    {7, 70, sCourse4FrKeys31},
    {7, 70, sCourse4FrKeys32},
    {7, 70, sCourse4FrKeys34},
    {7, 70, sCourse4FrKeys33},
};

static CurveChannel sCourse4FrGlyph07[5] = {
    {8, 70, sCourse4FrKeys35},
    {7, 70, sCourse4FrKeys36},
    {7, 70, sCourse4FrKeys37},
    {7, 70, sCourse4FrKeys39},
    {7, 70, sCourse4FrKeys38},
};

static CurveChannel sCourse4FrGlyph08[5] = {
    {7, 70, sCourse4FrKeys40},
    {7, 70, sCourse4FrKeys41},
    {8, 70, sCourse4FrKeys42},
    {8, 70, sCourse4FrKeys44},
    {7, 70, sCourse4FrKeys43},
};

static CurveKey sCourse4ItKeys00[7] = {
    {{3.56f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 22, 3},
    {{-1.45f, 0.4f}, 28},
    {{-0.755f, 0.4f}, 33},
    {{-1.68f, 0.4f}, 39, 3},
    {{-1.48f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys01[6] = {
    {{-0.11f, 0.2f}},
    {{-0.3f, 0.4f}, 20},
    {{-0.11f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys02[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.3f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys03[6] = {
    {{-0.11f, -0.2f}},
    {{-0.3f, -0.4f}, 20},
    {{-0.11f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys04[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.3f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys05[7] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 22, 3},
    {{-1.6f, 0.4f}, 28},
    {{-0.9f, 0.4f}, 33},
    {{-1.84f, 0.4f}, 39, 3},
    {{-1.62f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys06[6] = {
    {{-0.11f, 0.2f}},
    {{-0.6f, 0.6f}, 20},
    {{-0.11f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys07[5] = {
    {{0.11f, 0.2f}},
    {{0, 0.4f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys08[6] = {
    {{-0.11f, -0.2f}},
    {{-0.6f, -0.6f}, 20},
    {{-0.11f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys09[5] = {
    {{0.11f, -0.2f}},
    {{0, -0.4f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys10[7] = {
    {{3.75f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 22, 3},
    {{-1.26f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.5f, 0.4f}, 39, 3},
    {{-1.31f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys11[6] = {
    {{-0.11f, 0.2f}},
    {{-0.2f, 0.3f}, 20},
    {{-0.11f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys12[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys13[6] = {
    {{-0.11f, -0.2f}},
    {{-0.2f, -0.3f}, 20},
    {{-0.11f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys14[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys15[6] = {
    {{3.97f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.046f, 0.4f}, 28},
    {{-0.37f, 0.4f}, 33},
    {{-1.28f, 0.4f}, 39, 3},
    {{-1.11f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys16[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys17[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys18[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys19[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys20[6] = {
    {{4.19f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.82f, 0.4f}, 28},
    {{-0.16f, 0.4f}, 33},
    {{-1.07f, 0.4f}, 39, 3},
    {{-0.92f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys21[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys22[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys23[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys24[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys25[6] = {
    {{4.37f, 0.4f}},
    {{-0.6f, 0.4f}, 16},
    {{-0.63f, 0.4f}, 28},
    {{0.02f, 0.4f}, 33},
    {{-0.886f, 0.4f}, 39, 3},
    {{-0.755f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys26[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys27[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys28[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys29[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys30[6] = {
    {{4.55f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.45f, 0.4f}, 28},
    {{0.19f, 0.4f}, 33},
    {{-0.7f, 0.4f}, 39, 3},
    {{-0.59f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys31[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys32[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys33[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys34[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys35[6] = {
    {{4.87f, 0.4f}},
    {{0, 0.4f}, 18},
    {{-0.13f, 0.4f}, 28},
    {{0.5f, 0.4f}, 33},
    {{-0.38f, 0.4f}, 39, 3},
    {{-0.32f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys36[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys37[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys38[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys39[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys40[6] = {
    {{5.27f, 0.4f}},
    {{0.4f, 0.4f}, 20},
    {{0.26f, 0.4f}, 28},
    {{0.86f, 0.4f}, 33},
    {{0.015f, 0.4f}, 39, 3},
    {{0.03f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys41[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys42[6] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys43[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys44[6] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys45[6] = {
    {{5.48f, 0.4f}},
    {{0.6f, 0.4f}, 20},
    {{0.46f, 0.4f}, 28},
    {{1.03f, 0.4f}, 33},
    {{0.22f, 0.4f}, 39, 3},
    {{0.22f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys46[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys47[4] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys48[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys49[4] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys50[6] = {
    {{5.71f, 0.4f}},
    {{0.8f, 0.4f}, 22},
    {{0.69f, 0.4f}, 28},
    {{1.23f, 0.4f}, 33},
    {{0.455f, 0.4f}, 39, 3},
    {{0.43f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys51[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys52[4] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys53[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys54[4] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys55[6] = {
    {{5.94f, 0.4f}},
    {{1.0f, 0.4f}, 22},
    {{0.91f, 0.4f}, 28},
    {{1.39f, 0.4f}, 33},
    {{0.69f, 0.4f}, 39, 3},
    {{0.63f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys56[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys57[4] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys58[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys59[4] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys60[6] = {
    {{6.09f, 0.4f}},
    {{1.2f, 0.4f}, 24},
    {{1.06f, 0.4f}, 28},
    {{1.5f, 0.4f}, 33},
    {{0.85f, 0.4f}, 39, 3},
    {{0.77f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys61[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys62[4] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys63[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys64[4] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys65[6] = {
    {{6.27f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.25f, 0.4f}, 28},
    {{1.6f, 0.4f}, 33},
    {{1.04f, 0.4f}, 39, 3},
    {{0.93f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys66[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys67[4] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 33},
    {{0.12f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys68[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys69[4] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 33},
    {{0.12f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys70[6] = {
    {{6.49f, 0.4f}},
    {{1.6f, 0.4f}, 26},
    {{1.46f, 0.4f}, 28},
    {{1.68f, 0.4f}, 33},
    {{1.27f, 0.4f}, 39, 3},
    {{1.13f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys71[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys72[3] = {
    {{0.11f, 0.2f}},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys73[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys74[3] = {
    {{0.11f, -0.2f}},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys75[6] = {
    {{5.08f, 0.4f}},
    {{0.2f, 0.4f}, 18},
    {{0.08f, 0.4f}, 28},
    {{0.69f, 0.4f}, 33},
    {{-0.165f, 0.4f}, 39, 3},
    {{-0.13f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys76[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys77[5] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.11f, 0.2f}, 28},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys78[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys79[5] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.11f, -0.2f}, 28},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys80[6] = {
    {{6.71f, 0.4f}},
    {{1.69f, 0.4f}, 26},
    {{1.66f, 0.4f}, 28},
    {{1.76f, 0.4f}, 33},
    {{1.48f, 0.4f}, 39, 3},
    {{1.32f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys81[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys82[4] = {
    {{0.11f, 0.2f}},
    {{0.1f, 0.2f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys83[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys84[4] = {
    {{0.11f, -0.2f}},
    {{0.1f, -0.2f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys85[6] = {
    {{6.85f, 0.4f}},
    {{1.795f, 0.4f}, 28},
    {{1.78f, 0.4f}, 28},
    {{1.76f, 0.4f}, 33},
    {{1.64f, 0.4f}, 39, 3},
    {{1.46f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys86[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys87[4] = {
    {{0.11f, 0.2f}},
    {{0.25f, 0.2f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys88[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys89[4] = {
    {{0.11f, -0.2f}},
    {{0.25f, -0.2f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys90[6] = {
    {{7.03f, 0.4f}},
    {{1.97f, 0.4f}, 28},
    {{1.955f, 0.4f}, 28},
    {{1.9f, 0.4f}, 33},
    {{1.82f, 0.4f}, 39, 3},
    {{1.62f, 1.2f}, 69},
};

static CurveKey sCourse4ItKeys91[4] = {
    {{-0.11f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.11f, 0.2f}, 39, 3},
    {{-0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys92[4] = {
    {{0.11f, 0.2f}},
    {{0.25f, 0.3f}, 33},
    {{0.11f, 0.2f}, 39, 3},
    {{0.1f, 0.15f}, 69},
};

static CurveKey sCourse4ItKeys93[4] = {
    {{-0.11f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.11f, -0.2f}, 39, 3},
    {{-0.1f, -0.15f}, 69},
};

static CurveKey sCourse4ItKeys94[4] = {
    {{0.11f, -0.2f}},
    {{0.25f, -0.3f}, 33},
    {{0.11f, -0.2f}, 39, 3},
    {{0.1f, -0.15f}, 69},
};

static CurveChannel sCourse4ItGlyph00[5] = {
    {7, 69, sCourse4ItKeys00},
    {6, 69, sCourse4ItKeys01},
    {5, 69, sCourse4ItKeys02},
    {5, 69, sCourse4ItKeys04},
    {6, 69, sCourse4ItKeys03},
};

static CurveChannel sCourse4ItGlyph01[5] = {
    {7, 69, sCourse4ItKeys05},
    {6, 69, sCourse4ItKeys06},
    {5, 69, sCourse4ItKeys07},
    {5, 69, sCourse4ItKeys09},
    {6, 69, sCourse4ItKeys08},
};

static CurveChannel sCourse4ItGlyph02[5] = {
    {7, 69, sCourse4ItKeys10},
    {6, 69, sCourse4ItKeys11},
    {5, 69, sCourse4ItKeys12},
    {5, 69, sCourse4ItKeys14},
    {6, 69, sCourse4ItKeys13},
};

static CurveChannel sCourse4ItGlyph03[5] = {
    {6, 69, sCourse4ItKeys15},
    {4, 69, sCourse4ItKeys16},
    {5, 69, sCourse4ItKeys17},
    {5, 69, sCourse4ItKeys19},
    {4, 69, sCourse4ItKeys18},
};

static CurveChannel sCourse4ItGlyph04[5] = {
    {6, 69, sCourse4ItKeys20},
    {4, 69, sCourse4ItKeys21},
    {5, 69, sCourse4ItKeys22},
    {5, 69, sCourse4ItKeys24},
    {4, 69, sCourse4ItKeys23},
};

static CurveChannel sCourse4ItGlyph05[5] = {
    {6, 69, sCourse4ItKeys25},
    {4, 69, sCourse4ItKeys26},
    {5, 69, sCourse4ItKeys27},
    {5, 69, sCourse4ItKeys29},
    {4, 69, sCourse4ItKeys28},
};

static CurveChannel sCourse4ItGlyph06[5] = {
    {6, 69, sCourse4ItKeys30},
    {4, 69, sCourse4ItKeys31},
    {5, 69, sCourse4ItKeys32},
    {5, 69, sCourse4ItKeys34},
    {4, 69, sCourse4ItKeys33},
};

static CurveChannel sCourse4ItGlyph07[5] = {
    {6, 69, sCourse4ItKeys35},
    {4, 69, sCourse4ItKeys36},
    {5, 69, sCourse4ItKeys37},
    {5, 69, sCourse4ItKeys39},
    {4, 69, sCourse4ItKeys38},
};

static CurveChannel sCourse4ItGlyph08[5] = {
    {6, 69, sCourse4ItKeys40},
    {4, 69, sCourse4ItKeys41},
    {6, 69, sCourse4ItKeys42},
    {6, 69, sCourse4ItKeys44},
    {4, 69, sCourse4ItKeys43},
};

static CurveChannel sCourse4ItGlyph09[5] = {
    {6, 69, sCourse4ItKeys45},
    {4, 69, sCourse4ItKeys46},
    {4, 69, sCourse4ItKeys47},
    {4, 69, sCourse4ItKeys49},
    {4, 69, sCourse4ItKeys48},
};

static CurveChannel sCourse4ItGlyph10[5] = {
    {6, 69, sCourse4ItKeys50},
    {4, 69, sCourse4ItKeys51},
    {4, 69, sCourse4ItKeys52},
    {4, 69, sCourse4ItKeys54},
    {4, 69, sCourse4ItKeys53},
};

static CurveChannel sCourse4ItGlyph11[5] = {
    {6, 69, sCourse4ItKeys55},
    {4, 69, sCourse4ItKeys56},
    {4, 69, sCourse4ItKeys57},
    {4, 69, sCourse4ItKeys59},
    {4, 69, sCourse4ItKeys58},
};

static CurveChannel sCourse4ItGlyph12[5] = {
    {6, 69, sCourse4ItKeys60},
    {4, 69, sCourse4ItKeys61},
    {4, 69, sCourse4ItKeys62},
    {4, 69, sCourse4ItKeys64},
    {4, 69, sCourse4ItKeys63},
};

static CurveChannel sCourse4ItGlyph13[5] = {
    {6, 69, sCourse4ItKeys65},
    {4, 69, sCourse4ItKeys66},
    {4, 69, sCourse4ItKeys67},
    {4, 69, sCourse4ItKeys69},
    {4, 69, sCourse4ItKeys68},
};

static CurveChannel sCourse4ItGlyph14[5] = {
    {6, 69, sCourse4ItKeys70},
    {4, 69, sCourse4ItKeys71},
    {3, 69, sCourse4ItKeys72},
    {3, 69, sCourse4ItKeys74},
    {4, 69, sCourse4ItKeys73},
};

static CurveChannel sCourse4ItGlyph15[5] = {
    {6, 69, sCourse4ItKeys75},
    {4, 69, sCourse4ItKeys76},
    {5, 69, sCourse4ItKeys77},
    {5, 69, sCourse4ItKeys79},
    {4, 69, sCourse4ItKeys78},
};

static CurveChannel sCourse4ItGlyph16[5] = {
    {6, 69, sCourse4ItKeys80},
    {4, 69, sCourse4ItKeys81},
    {4, 69, sCourse4ItKeys82},
    {4, 69, sCourse4ItKeys84},
    {4, 69, sCourse4ItKeys83},
};

static CurveChannel sCourse4ItGlyph17[5] = {
    {6, 69, sCourse4ItKeys85},
    {4, 69, sCourse4ItKeys86},
    {4, 69, sCourse4ItKeys87},
    {4, 69, sCourse4ItKeys89},
    {4, 69, sCourse4ItKeys88},
};

static CurveChannel sCourse4ItGlyph18[5] = {
    {6, 69, sCourse4ItKeys90},
    {4, 69, sCourse4ItKeys91},
    {4, 69, sCourse4ItKeys92},
    {4, 69, sCourse4ItKeys94},
    {4, 69, sCourse4ItKeys93},
};

static CurveKey sCourse3JpKeys00[7] = {
    {{3.8f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 22, 3},
    {{-1.2f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-1.4f, 0.4f}, 39, 3},
    {{-1.6f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys01[6] = {
    {{-0.2f, 0.2f}},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys02[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys03[6] = {
    {{-0.2f, -0.2f}},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys04[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys05[7] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 22, 3},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-1.0f, 0.4f}, 39, 3},
    {{-1.3f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys06[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys07[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys08[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys09[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys10[7] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 22, 3},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.6f, 0.4f}, 39, 3},
    {{-1.0f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys11[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys12[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys13[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys14[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys15[7] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 22, 3},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{-0.2f, 0.4f}, 39, 3},
    {{-0.7f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys16[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys17[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys18[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys19[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys20[7] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 16},
    {{-0.6f, 0.4f}, 22, 3},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.2f, 0.4f}, 39, 3},
    {{-0.4f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys21[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys22[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys23[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys24[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys25[7] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 22, 3},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.6f, 0.4f}, 39, 3},
    {{-0.1f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys26[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys27[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys28[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys29[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys30[7] = {
    {{6.2f, 0.4f}},
    {{-0.2f, 0.4f}, 18},
    {{-0.2f, 0.4f}, 22, 3},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{1.0f, 0.4f}, 39, 3},
    {{0.2f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys31[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys32[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys33[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys34[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys35[6] = {
    {{6.6f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 22, 3},
    {{1.6f, 0.4f}, 28},
    {{1.4f, 0.4f}, 39, 3},
    {{0.5f, 1.2f}, 69},
};

static CurveKey sCourse3JpKeys36[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys37[6] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse3JpKeys38[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse3JpKeys39[6] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveChannel sCourse3JpGlyph00[5] = {
    {7, 69, sCourse3JpKeys00},
    {6, 69, sCourse3JpKeys01},
    {5, 69, sCourse3JpKeys02},
    {5, 69, sCourse3JpKeys04},
    {6, 49, sCourse3JpKeys03},
};

static CurveChannel sCourse3JpGlyph01[5] = {
    {7, 69, sCourse3JpKeys05},
    {6, 69, sCourse3JpKeys06},
    {5, 69, sCourse3JpKeys07},
    {5, 69, sCourse3JpKeys09},
    {6, 49, sCourse3JpKeys08},
};

static CurveChannel sCourse3JpGlyph02[5] = {
    {7, 69, sCourse3JpKeys10},
    {4, 69, sCourse3JpKeys11},
    {5, 69, sCourse3JpKeys12},
    {5, 69, sCourse3JpKeys14},
    {4, 49, sCourse3JpKeys13},
};

static CurveChannel sCourse3JpGlyph03[5] = {
    {7, 69, sCourse3JpKeys15},
    {4, 69, sCourse3JpKeys16},
    {5, 69, sCourse3JpKeys17},
    {5, 69, sCourse3JpKeys19},
    {4, 49, sCourse3JpKeys18},
};

static CurveChannel sCourse3JpGlyph04[5] = {
    {7, 69, sCourse3JpKeys20},
    {4, 69, sCourse3JpKeys21},
    {5, 69, sCourse3JpKeys22},
    {5, 69, sCourse3JpKeys24},
    {4, 49, sCourse3JpKeys23},
};

static CurveChannel sCourse3JpGlyph05[5] = {
    {7, 69, sCourse3JpKeys25},
    {4, 69, sCourse3JpKeys26},
    {5, 69, sCourse3JpKeys27},
    {5, 69, sCourse3JpKeys29},
    {4, 49, sCourse3JpKeys28},
};

static CurveChannel sCourse3JpGlyph06[5] = {
    {7, 69, sCourse3JpKeys30},
    {4, 69, sCourse3JpKeys31},
    {5, 69, sCourse3JpKeys32},
    {5, 69, sCourse3JpKeys34},
    {4, 49, sCourse3JpKeys33},
};

static CurveChannel sCourse3JpGlyph07[5] = {
    {6, 69, sCourse3JpKeys35},
    {4, 69, sCourse3JpKeys36},
    {6, 69, sCourse3JpKeys37},
    {6, 69, sCourse3JpKeys39},
    {4, 49, sCourse3JpKeys38},
};

static CurveKey sCourse3EnDeKeys00[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.48f, 0.4f}, 39, 1},
    {{-1.48f, 0.4f}, 50, 1},
    {{-1.41f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys01[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys03[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.72f, 0.4f}, 39, 1},
    {{-1.72f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys06[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys07[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys08[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys09[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys10[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.21f, 0.4f}, 39, 1},
    {{-1.21f, 0.4f}, 50, 1},
    {{-1.2f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys11[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys12[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys13[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys14[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys15[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-0.94f, 0.4f}, 39, 1},
    {{-0.94f, 0.4f}, 50, 1},
    {{-0.99f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys16[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys17[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys18[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys19[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys20[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.685f, 0.4f}, 39, 1},
    {{-0.685f, 0.4f}, 50, 1},
    {{-0.78f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys22[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys24[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys25[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.47f, 0.4f}, 39, 1},
    {{-0.47f, 0.4f}, 50, 1},
    {{-0.59f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys27[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys29[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys30[7] = {
    {{5.1f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{0.02f, 0.4f}, 28},
    {{0.63f, 0.4f}, 33},
    {{-0.15f, 0.4f}, 39, 1},
    {{-0.15f, 0.4f}, 50, 1},
    {{-0.34f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys32[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys34[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys35[7] = {
    {{5.34f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{0.27f, 0.4f}, 28},
    {{0.85f, 0.4f}, 33},
    {{0.09f, 0.4f}, 39, 1},
    {{0.09f, 0.4f}, 50, 1},
    {{-0.15f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys37[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys39[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys40[7] = {
    {{5.6f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0.55f, 0.4f}, 28},
    {{1.1f, 0.4f}, 33},
    {{0.35f, 0.4f}, 39, 1},
    {{0.35f, 0.4f}, 50, 1},
    {{0.055f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys41[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys42[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys43[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys44[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys45[7] = {
    {{5.88f, 0.4f}},
    {{0.3f, 0.4f}, 21},
    {{0.82f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.615f, 0.4f}, 39, 1},
    {{0.615f, 0.4f}, 50, 1},
    {{0.265f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys46[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys47[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys48[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys49[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys50[7] = {
    {{6.15f, 0.4f}},
    {{0.7f, 0.4f}, 22},
    {{1.07f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{0.885f, 0.4f}, 39, 1},
    {{0.885f, 0.4f}, 50, 1},
    {{0.48f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys51[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys52[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys53[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys54[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys55[7] = {
    {{6.41f, 0.4f}},
    {{1.1f, 0.4f}, 23},
    {{1.26f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.15f, 0.4f}, 39, 1},
    {{1.15f, 0.4f}, 50, 1},
    {{0.69f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys56[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys57[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys58[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys59[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys60[7] = {
    {{6.69f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.46f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.44f, 0.4f}, 39, 1},
    {{1.44f, 0.4f}, 50, 1},
    {{0.905f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys62[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys64[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys65[6] = {
    {{6.97f, 0.4f}},
    {{1.6f, 0.4f}, 25},
    {{1.6f, 0.4f}, 28},
    {{1.72f, 0.4f}, 39, 1},
    {{1.72f, 0.4f}, 50, 1},
    {{1.12f, 1.2f}, 70},
};

static CurveKey sCourse3EnDeKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys67[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EnDeKeys69[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse3EnDeGlyph00[5] = {
    {8, 70, sCourse3EnDeKeys00},
    {8, 70, sCourse3EnDeKeys01},
    {7, 70, sCourse3EnDeKeys02},
    {7, 70, sCourse3EnDeKeys04},
    {8, 70, sCourse3EnDeKeys03},
};

static CurveChannel sCourse3EnDeGlyph01[5] = {
    {8, 70, sCourse3EnDeKeys05},
    {8, 70, sCourse3EnDeKeys06},
    {7, 70, sCourse3EnDeKeys07},
    {7, 70, sCourse3EnDeKeys09},
    {8, 70, sCourse3EnDeKeys08},
};

static CurveChannel sCourse3EnDeGlyph02[5] = {
    {8, 70, sCourse3EnDeKeys10},
    {8, 70, sCourse3EnDeKeys11},
    {7, 70, sCourse3EnDeKeys12},
    {7, 70, sCourse3EnDeKeys14},
    {8, 70, sCourse3EnDeKeys13},
};

static CurveChannel sCourse3EnDeGlyph03[5] = {
    {7, 70, sCourse3EnDeKeys15},
    {7, 70, sCourse3EnDeKeys16},
    {7, 70, sCourse3EnDeKeys17},
    {7, 70, sCourse3EnDeKeys19},
    {7, 70, sCourse3EnDeKeys18},
};

static CurveChannel sCourse3EnDeGlyph04[5] = {
    {7, 70, sCourse3EnDeKeys20},
    {6, 70, sCourse3EnDeKeys21},
    {7, 70, sCourse3EnDeKeys22},
    {7, 70, sCourse3EnDeKeys24},
    {6, 70, sCourse3EnDeKeys23},
};

static CurveChannel sCourse3EnDeGlyph05[5] = {
    {7, 70, sCourse3EnDeKeys25},
    {6, 70, sCourse3EnDeKeys26},
    {7, 70, sCourse3EnDeKeys27},
    {7, 70, sCourse3EnDeKeys29},
    {6, 70, sCourse3EnDeKeys28},
};

static CurveChannel sCourse3EnDeGlyph06[5] = {
    {7, 70, sCourse3EnDeKeys30},
    {6, 70, sCourse3EnDeKeys31},
    {7, 70, sCourse3EnDeKeys32},
    {7, 70, sCourse3EnDeKeys34},
    {6, 70, sCourse3EnDeKeys33},
};

static CurveChannel sCourse3EnDeGlyph07[5] = {
    {7, 70, sCourse3EnDeKeys35},
    {6, 70, sCourse3EnDeKeys36},
    {7, 70, sCourse3EnDeKeys37},
    {7, 70, sCourse3EnDeKeys39},
    {6, 70, sCourse3EnDeKeys38},
};

static CurveChannel sCourse3EnDeGlyph08[5] = {
    {7, 70, sCourse3EnDeKeys40},
    {6, 70, sCourse3EnDeKeys41},
    {8, 70, sCourse3EnDeKeys42},
    {8, 70, sCourse3EnDeKeys44},
    {6, 70, sCourse3EnDeKeys43},
};

static CurveChannel sCourse3EnDeGlyph09[5] = {
    {7, 70, sCourse3EnDeKeys45},
    {6, 70, sCourse3EnDeKeys46},
    {6, 70, sCourse3EnDeKeys47},
    {6, 70, sCourse3EnDeKeys49},
    {6, 70, sCourse3EnDeKeys48},
};

static CurveChannel sCourse3EnDeGlyph10[5] = {
    {7, 70, sCourse3EnDeKeys50},
    {6, 70, sCourse3EnDeKeys51},
    {6, 70, sCourse3EnDeKeys52},
    {6, 70, sCourse3EnDeKeys54},
    {6, 70, sCourse3EnDeKeys53},
};

static CurveChannel sCourse3EnDeGlyph11[5] = {
    {7, 70, sCourse3EnDeKeys55},
    {6, 70, sCourse3EnDeKeys56},
    {6, 70, sCourse3EnDeKeys57},
    {6, 70, sCourse3EnDeKeys59},
    {6, 70, sCourse3EnDeKeys58},
};

static CurveChannel sCourse3EnDeGlyph12[5] = {
    {7, 70, sCourse3EnDeKeys60},
    {6, 70, sCourse3EnDeKeys61},
    {6, 70, sCourse3EnDeKeys62},
    {6, 70, sCourse3EnDeKeys64},
    {6, 70, sCourse3EnDeKeys63},
};

static CurveChannel sCourse3EnDeGlyph13[5] = {
    {6, 70, sCourse3EnDeKeys65},
    {6, 70, sCourse3EnDeKeys66},
    {6, 70, sCourse3EnDeKeys67},
    {6, 70, sCourse3EnDeKeys69},
    {6, 70, sCourse3EnDeKeys68},
};

static CurveKey sCourse3EsKeys00[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.56f, 0.4f}, 39, 1},
    {{-1.56f, 0.4f}, 50, 1},
    {{-1.41f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys01[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys03[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.8f, 0.4f}, 39, 1},
    {{-1.8f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys06[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys07[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys08[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys09[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys10[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.29f, 0.4f}, 39, 1},
    {{-1.29f, 0.4f}, 50, 1},
    {{-1.2f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys11[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys12[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys13[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys14[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys15[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-1.015f, 0.4f}, 39, 1},
    {{-1.015f, 0.4f}, 50, 1},
    {{-0.99f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys16[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys17[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys18[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys19[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys20[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.77f, 0.4f}, 39, 1},
    {{-0.77f, 0.4f}, 50, 1},
    {{-0.78f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys22[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys24[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys25[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.555f, 0.4f}, 39, 1},
    {{-0.555f, 0.4f}, 50, 1},
    {{-0.6f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys27[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys29[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys30[7] = {
    {{4.9f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.07f, 0.4f}, 28},
    {{0.54f, 0.4f}, 33},
    {{-0.33f, 0.4f}, 39, 1},
    {{-0.33f, 0.4f}, 50, 1},
    {{-0.415f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys32[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys34[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys35[7] = {
    {{5.32f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{0.27f, 0.4f}, 28},
    {{0.85f, 0.4f}, 33},
    {{0.01f, 0.4f}, 39, 1},
    {{0.01f, 0.4f}, 50, 1},
    {{-0.15f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys37[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys39[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys40[7] = {
    {{5.55f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0.55f, 0.4f}, 28},
    {{1.1f, 0.4f}, 33},
    {{0.24f, 0.4f}, 39, 1},
    {{0.24f, 0.4f}, 50, 1},
    {{0.03f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys41[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys42[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys43[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys44[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys45[7] = {
    {{5.8f, 0.4f}},
    {{0.3f, 0.4f}, 21},
    {{0.82f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.49f, 0.4f}, 39, 1},
    {{0.49f, 0.4f}, 50, 1},
    {{0.22f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys46[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys47[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys48[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys49[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys50[7] = {
    {{6.04f, 0.4f}},
    {{0.7f, 0.4f}, 22},
    {{1.07f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{0.745f, 0.4f}, 39, 1},
    {{0.745f, 0.4f}, 50, 1},
    {{0.42f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys51[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys52[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys53[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys54[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys55[7] = {
    {{6.275f, 0.4f}},
    {{1.1f, 0.4f}, 23},
    {{1.26f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.0f, 0.4f}, 39, 1},
    {{1.0f, 0.4f}, 50, 1},
    {{0.61f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys56[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys57[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys58[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys59[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys60[7] = {
    {{6.53f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.46f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.25f, 0.4f}, 39, 1},
    {{1.25f, 0.4f}, 50, 1},
    {{0.8f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys62[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys64[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys65[7] = {
    {{6.78f, 0.4f}},
    {{1.6f, 0.4f}, 25},
    {{1.7f, 0.4f}, 28},
    {{1.8f, 0.4f}, 33},
    {{1.525f, 0.4f}, 39, 1},
    {{1.525f, 0.4f}, 50, 1},
    {{1.01f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys67[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys69[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys70[6] = {
    {{7.04f, 0.4f}},
    {{1.8f, 0.4f}, 26},
    {{1.94f, 0.4f}, 28},
    {{1.8f, 0.4f}, 39, 1},
    {{1.8f, 0.4f}, 50, 1},
    {{1.22f, 1.2f}, 70},
};

static CurveKey sCourse3EsKeys71[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys72[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3EsKeys73[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3EsKeys74[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse3EsGlyph00[5] = {
    {8, 70, sCourse3EsKeys00},
    {8, 70, sCourse3EsKeys01},
    {7, 70, sCourse3EsKeys02},
    {7, 70, sCourse3EsKeys04},
    {8, 70, sCourse3EsKeys03},
};

static CurveChannel sCourse3EsGlyph01[5] = {
    {8, 70, sCourse3EsKeys05},
    {8, 70, sCourse3EsKeys06},
    {7, 70, sCourse3EsKeys07},
    {7, 70, sCourse3EsKeys09},
    {8, 70, sCourse3EsKeys08},
};

static CurveChannel sCourse3EsGlyph02[5] = {
    {8, 70, sCourse3EsKeys10},
    {8, 70, sCourse3EsKeys11},
    {7, 70, sCourse3EsKeys12},
    {7, 70, sCourse3EsKeys14},
    {8, 70, sCourse3EsKeys13},
};

static CurveChannel sCourse3EsGlyph03[5] = {
    {7, 70, sCourse3EsKeys15},
    {7, 70, sCourse3EsKeys16},
    {7, 70, sCourse3EsKeys17},
    {7, 70, sCourse3EsKeys19},
    {7, 70, sCourse3EsKeys18},
};

static CurveChannel sCourse3EsGlyph04[5] = {
    {7, 70, sCourse3EsKeys20},
    {6, 70, sCourse3EsKeys21},
    {7, 70, sCourse3EsKeys22},
    {7, 70, sCourse3EsKeys24},
    {6, 70, sCourse3EsKeys23},
};

static CurveChannel sCourse3EsGlyph05[5] = {
    {7, 70, sCourse3EsKeys25},
    {6, 70, sCourse3EsKeys26},
    {7, 70, sCourse3EsKeys27},
    {7, 70, sCourse3EsKeys29},
    {6, 70, sCourse3EsKeys28},
};

static CurveChannel sCourse3EsGlyph06[5] = {
    {7, 70, sCourse3EsKeys30},
    {6, 70, sCourse3EsKeys31},
    {7, 70, sCourse3EsKeys32},
    {7, 70, sCourse3EsKeys34},
    {6, 70, sCourse3EsKeys33},
};

static CurveChannel sCourse3EsGlyph07[5] = {
    {7, 70, sCourse3EsKeys35},
    {6, 70, sCourse3EsKeys36},
    {7, 70, sCourse3EsKeys37},
    {7, 70, sCourse3EsKeys39},
    {6, 70, sCourse3EsKeys38},
};

static CurveChannel sCourse3EsGlyph08[5] = {
    {7, 70, sCourse3EsKeys40},
    {6, 70, sCourse3EsKeys41},
    {8, 70, sCourse3EsKeys42},
    {8, 70, sCourse3EsKeys44},
    {6, 70, sCourse3EsKeys43},
};

static CurveChannel sCourse3EsGlyph09[5] = {
    {7, 70, sCourse3EsKeys45},
    {6, 70, sCourse3EsKeys46},
    {6, 70, sCourse3EsKeys47},
    {6, 70, sCourse3EsKeys49},
    {6, 70, sCourse3EsKeys48},
};

static CurveChannel sCourse3EsGlyph10[5] = {
    {7, 70, sCourse3EsKeys50},
    {6, 70, sCourse3EsKeys51},
    {6, 70, sCourse3EsKeys52},
    {6, 70, sCourse3EsKeys54},
    {6, 70, sCourse3EsKeys53},
};

static CurveChannel sCourse3EsGlyph11[5] = {
    {7, 70, sCourse3EsKeys55},
    {6, 70, sCourse3EsKeys56},
    {6, 70, sCourse3EsKeys57},
    {6, 70, sCourse3EsKeys59},
    {6, 70, sCourse3EsKeys58},
};

static CurveChannel sCourse3EsGlyph12[5] = {
    {7, 70, sCourse3EsKeys60},
    {6, 70, sCourse3EsKeys61},
    {6, 70, sCourse3EsKeys62},
    {6, 70, sCourse3EsKeys64},
    {6, 70, sCourse3EsKeys63},
};

static CurveChannel sCourse3EsGlyph13[5] = {
    {7, 70, sCourse3EsKeys65},
    {6, 70, sCourse3EsKeys66},
    {6, 70, sCourse3EsKeys67},
    {6, 70, sCourse3EsKeys69},
    {6, 70, sCourse3EsKeys68},
};

static CurveChannel sCourse3EsGlyph14[5] = {
    {6, 70, sCourse3EsKeys70},
    {6, 70, sCourse3EsKeys71},
    {6, 70, sCourse3EsKeys72},
    {6, 70, sCourse3EsKeys74},
    {6, 70, sCourse3EsKeys73},
};

static CurveKey sCourse3FrKeys00[8] = {
    {{3.8f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.2f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-1.26f, 0.4f}, 39, 1},
    {{-1.26f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys01[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys02[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys03[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys04[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys05[8] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.94f, 0.4f}, 39, 1},
    {{-0.94f, 0.4f}, 50, 1},
    {{-1.36f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys06[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys07[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys08[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys09[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys10[8] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 23, 1},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.59f, 0.4f}, 39, 1},
    {{-0.59f, 0.4f}, 50, 1},
    {{-1.1f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys11[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 15},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys12[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys13[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 15},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys14[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys15[8] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 23, 1},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{-0.225f, 0.4f}, 39, 1},
    {{-0.225f, 0.4f}, 50, 1},
    {{-0.825f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys16[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys17[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys18[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys19[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys20[8] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.6f, 0.4f}, 23, 1},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.14f, 0.4f}, 39, 1},
    {{0.14f, 0.4f}, 50, 1},
    {{-0.55f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys21[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 17},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys22[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys23[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 17},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys24[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys25[8] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 23, 1},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.5f, 0.4f}, 39, 1},
    {{0.5f, 0.4f}, 50, 1},
    {{-0.28f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys26[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 18},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys27[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys28[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys29[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys30[8] = {
    {{6.2f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{-0.2f, 0.4f}, 23, 1},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.88f, 0.4f}, 39, 1},
    {{0.88f, 0.4f}, 50, 1},
    {{0.01f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys31[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys32[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys33[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys34[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys35[7] = {
    {{6.6f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 23, 1},
    {{1.6f, 0.4f}, 28},
    {{1.26f, 0.4f}, 39, 1},
    {{1.26f, 0.4f}, 50, 1},
    {{0.3f, 1.2f}, 70},
};

static CurveKey sCourse3FrKeys36[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys37[8] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse3FrKeys38[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse3FrKeys39[8] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourse3FrGlyph00[5] = {
    {8, 70, sCourse3FrKeys00},
    {8, 70, sCourse3FrKeys01},
    {7, 70, sCourse3FrKeys02},
    {7, 70, sCourse3FrKeys04},
    {8, 70, sCourse3FrKeys03},
};

static CurveChannel sCourse3FrGlyph01[5] = {
    {8, 70, sCourse3FrKeys05},
    {8, 70, sCourse3FrKeys06},
    {7, 70, sCourse3FrKeys07},
    {7, 70, sCourse3FrKeys09},
    {8, 70, sCourse3FrKeys08},
};

static CurveChannel sCourse3FrGlyph02[5] = {
    {8, 70, sCourse3FrKeys10},
    {7, 70, sCourse3FrKeys11},
    {7, 70, sCourse3FrKeys12},
    {7, 70, sCourse3FrKeys14},
    {8, 70, sCourse3FrKeys13},
};

static CurveChannel sCourse3FrGlyph03[5] = {
    {8, 70, sCourse3FrKeys15},
    {6, 70, sCourse3FrKeys16},
    {7, 70, sCourse3FrKeys17},
    {7, 70, sCourse3FrKeys19},
    {6, 70, sCourse3FrKeys18},
};

static CurveChannel sCourse3FrGlyph04[5] = {
    {8, 70, sCourse3FrKeys20},
    {7, 70, sCourse3FrKeys21},
    {7, 70, sCourse3FrKeys22},
    {7, 70, sCourse3FrKeys24},
    {7, 70, sCourse3FrKeys23},
};

static CurveChannel sCourse3FrGlyph05[5] = {
    {8, 70, sCourse3FrKeys25},
    {7, 70, sCourse3FrKeys26},
    {7, 70, sCourse3FrKeys27},
    {7, 70, sCourse3FrKeys29},
    {7, 70, sCourse3FrKeys28},
};

static CurveChannel sCourse3FrGlyph06[5] = {
    {8, 70, sCourse3FrKeys30},
    {7, 70, sCourse3FrKeys31},
    {7, 70, sCourse3FrKeys32},
    {7, 70, sCourse3FrKeys34},
    {7, 70, sCourse3FrKeys33},
};

static CurveChannel sCourse3FrGlyph07[5] = {
    {7, 70, sCourse3FrKeys35},
    {7, 70, sCourse3FrKeys36},
    {8, 70, sCourse3FrKeys37},
    {8, 70, sCourse3FrKeys39},
    {7, 70, sCourse3FrKeys38},
};

static CurveKey sCourse3ItKeys00[7] = {
    {{5.32f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{0.27f, 0.4f}, 28},
    {{0.85f, 0.4f}, 33},
    {{0.01f, 0.4f}, 39, 1},
    {{0.01f, 0.4f}, 50, 1},
    {{-0.19f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys01[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys02[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys03[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys04[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys05[7] = {
    {{5.55f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0.55f, 0.4f}, 28},
    {{1.1f, 0.4f}, 33},
    {{0.24f, 0.4f}, 39, 1},
    {{0.24f, 0.4f}, 50, 1},
    {{-0.01f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys06[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys07[8] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys08[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys09[8] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys10[7] = {
    {{5.8f, 0.4f}},
    {{0.3f, 0.4f}, 21},
    {{0.82f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.49f, 0.4f}, 39, 1},
    {{0.49f, 0.4f}, 50, 1},
    {{0.18f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys11[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys12[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys13[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys14[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys15[7] = {
    {{6.04f, 0.4f}},
    {{0.7f, 0.4f}, 22},
    {{1.07f, 0.4f}, 28},
    {{1.46f, 0.4f}, 33},
    {{0.745f, 0.4f}, 39, 1},
    {{0.745f, 0.4f}, 50, 1},
    {{0.38f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys16[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys17[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys18[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys19[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys20[7] = {
    {{6.275f, 0.4f}},
    {{1.1f, 0.4f}, 23},
    {{1.26f, 0.4f}, 28},
    {{1.58f, 0.4f}, 33},
    {{1.0f, 0.4f}, 39, 1},
    {{1.0f, 0.4f}, 50, 1},
    {{0.57f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys21[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys22[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys23[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys24[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys25[7] = {
    {{6.53f, 0.4f}},
    {{1.4f, 0.4f}, 24},
    {{1.46f, 0.4f}, 28},
    {{1.7f, 0.4f}, 33},
    {{1.25f, 0.4f}, 39, 1},
    {{1.25f, 0.4f}, 50, 1},
    {{0.76f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys26[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys27[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys28[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys29[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys30[7] = {
    {{6.78f, 0.4f}},
    {{1.6f, 0.4f}, 25},
    {{1.7f, 0.4f}, 28},
    {{1.8f, 0.4f}, 33},
    {{1.525f, 0.4f}, 39, 1},
    {{1.525f, 0.4f}, 50, 1},
    {{0.97f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys31[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys32[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.1f, 0.2f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys33[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys34[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.1f, -0.2f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys35[6] = {
    {{7.04f, 0.4f}},
    {{1.8f, 0.4f}, 26},
    {{1.94f, 0.4f}, 28},
    {{1.8f, 0.4f}, 39, 1},
    {{1.8f, 0.4f}, 50, 1},
    {{1.18f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys36[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys37[6] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys38[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys39[6] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys40[8] = {
    {{3.65f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28},
    {{-0.58f, 0.4f}, 33},
    {{-1.59f, 0.4f}, 39, 1},
    {{-1.59f, 0.4f}, 50, 1},
    {{-1.44f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys41[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys42[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys43[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys44[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys45[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.8f, 0.4f}, 39, 1},
    {{-1.8f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys46[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys47[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys48[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys49[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys50[8] = {
    {{3.92f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28},
    {{-0.34f, 0.4f}, 33},
    {{-1.37f, 0.4f}, 39, 1},
    {{-1.37f, 0.4f}, 50, 1},
    {{-1.27f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys51[8] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys52[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys53[8] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys54[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys55[7] = {
    {{4.18f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-0.8f, 0.4f}, 28},
    {{-0.1f, 0.4f}, 33},
    {{-1.095f, 0.4f}, 39, 1},
    {{-1.095f, 0.4f}, 50, 1},
    {{-1.06f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys56[7] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 15},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys57[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys58[7] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 15},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys59[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys60[7] = {
    {{4.44f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.54f, 0.4f}, 28},
    {{0.12f, 0.4f}, 33},
    {{-0.84f, 0.4f}, 39, 1},
    {{-0.84f, 0.4f}, 50, 1},
    {{-0.855f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys61[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys62[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys63[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys64[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys65[7] = {
    {{4.68f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.32f, 0.4f}, 28},
    {{0.32f, 0.4f}, 33},
    {{-0.62f, 0.4f}, 39, 1},
    {{-0.62f, 0.4f}, 50, 1},
    {{-0.675f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys66[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys67[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys68[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys69[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys70[7] = {
    {{4.9f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.07f, 0.4f}, 28},
    {{0.54f, 0.4f}, 33},
    {{-0.39f, 0.4f}, 39, 1},
    {{-0.39f, 0.4f}, 50, 1},
    {{-0.5f, 1.2f}, 70},
};

static CurveKey sCourse3ItKeys71[6] = {
    {{-0.14f, 0.2f}},
    {{-0.14f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys72[7] = {
    {{0.14f, 0.2f}},
    {{0.14f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.14f, 0.2f}, 28},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70},
};

static CurveKey sCourse3ItKeys73[6] = {
    {{-0.14f, -0.2f}},
    {{-0.14f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70},
};

static CurveKey sCourse3ItKeys74[7] = {
    {{0.14f, -0.2f}},
    {{0.14f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.14f, -0.2f}, 28},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70},
};

static CurveChannel sCourse3ItGlyph00[5] = {
    {7, 70, sCourse3ItKeys00},
    {6, 70, sCourse3ItKeys01},
    {7, 70, sCourse3ItKeys02},
    {7, 70, sCourse3ItKeys04},
    {6, 70, sCourse3ItKeys03},
};

static CurveChannel sCourse3ItGlyph01[5] = {
    {7, 70, sCourse3ItKeys05},
    {6, 70, sCourse3ItKeys06},
    {8, 70, sCourse3ItKeys07},
    {8, 70, sCourse3ItKeys09},
    {6, 70, sCourse3ItKeys08},
};

static CurveChannel sCourse3ItGlyph02[5] = {
    {7, 70, sCourse3ItKeys10},
    {6, 70, sCourse3ItKeys11},
    {6, 70, sCourse3ItKeys12},
    {6, 70, sCourse3ItKeys14},
    {6, 70, sCourse3ItKeys13},
};

static CurveChannel sCourse3ItGlyph03[5] = {
    {7, 70, sCourse3ItKeys15},
    {6, 70, sCourse3ItKeys16},
    {6, 70, sCourse3ItKeys17},
    {6, 70, sCourse3ItKeys19},
    {6, 70, sCourse3ItKeys18},
};

static CurveChannel sCourse3ItGlyph04[5] = {
    {7, 70, sCourse3ItKeys20},
    {6, 70, sCourse3ItKeys21},
    {6, 70, sCourse3ItKeys22},
    {6, 70, sCourse3ItKeys24},
    {6, 70, sCourse3ItKeys23},
};

static CurveChannel sCourse3ItGlyph05[5] = {
    {7, 70, sCourse3ItKeys25},
    {6, 70, sCourse3ItKeys26},
    {6, 70, sCourse3ItKeys27},
    {6, 70, sCourse3ItKeys29},
    {6, 70, sCourse3ItKeys28},
};

static CurveChannel sCourse3ItGlyph06[5] = {
    {7, 70, sCourse3ItKeys30},
    {6, 70, sCourse3ItKeys31},
    {6, 70, sCourse3ItKeys32},
    {6, 70, sCourse3ItKeys34},
    {6, 70, sCourse3ItKeys33},
};

static CurveChannel sCourse3ItGlyph07[5] = {
    {6, 70, sCourse3ItKeys35},
    {6, 70, sCourse3ItKeys36},
    {6, 70, sCourse3ItKeys37},
    {6, 70, sCourse3ItKeys39},
    {6, 70, sCourse3ItKeys38},
};

static CurveChannel sCourse3ItGlyph08[5] = {
    {8, 70, sCourse3ItKeys40},
    {8, 70, sCourse3ItKeys41},
    {7, 70, sCourse3ItKeys42},
    {7, 70, sCourse3ItKeys44},
    {8, 70, sCourse3ItKeys43},
};

static CurveChannel sCourse3ItGlyph09[5] = {
    {8, 70, sCourse3ItKeys45},
    {8, 70, sCourse3ItKeys46},
    {7, 70, sCourse3ItKeys47},
    {7, 70, sCourse3ItKeys49},
    {8, 70, sCourse3ItKeys48},
};

static CurveChannel sCourse3ItGlyph10[5] = {
    {8, 70, sCourse3ItKeys50},
    {8, 70, sCourse3ItKeys51},
    {7, 70, sCourse3ItKeys52},
    {7, 70, sCourse3ItKeys54},
    {8, 70, sCourse3ItKeys53},
};

static CurveChannel sCourse3ItGlyph11[5] = {
    {7, 70, sCourse3ItKeys55},
    {7, 70, sCourse3ItKeys56},
    {7, 70, sCourse3ItKeys57},
    {7, 70, sCourse3ItKeys59},
    {7, 70, sCourse3ItKeys58},
};

static CurveChannel sCourse3ItGlyph12[5] = {
    {7, 70, sCourse3ItKeys60},
    {6, 70, sCourse3ItKeys61},
    {7, 70, sCourse3ItKeys62},
    {7, 70, sCourse3ItKeys64},
    {6, 70, sCourse3ItKeys63},
};

static CurveChannel sCourse3ItGlyph13[5] = {
    {7, 70, sCourse3ItKeys65},
    {6, 70, sCourse3ItKeys66},
    {7, 70, sCourse3ItKeys67},
    {7, 70, sCourse3ItKeys69},
    {6, 70, sCourse3ItKeys68},
};

static CurveChannel sCourse3ItGlyph14[5] = {
    {7, 70, sCourse3ItKeys70},
    {6, 70, sCourse3ItKeys71},
    {7, 70, sCourse3ItKeys72},
    {7, 70, sCourse3ItKeys74},
    {6, 70, sCourse3ItKeys73},
};

static CurveKey sCourse5JpKeys00[7] = {
    {{3.8f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 22, 3},
    {{-1.2f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-1.2f, 0.4f}, 39, 3},
    {{-1.33f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys01[6] = {
    {{-0.2f, 0.2f}},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys02[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys03[6] = {
    {{-0.2f, -0.2f}},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys04[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys05[7] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 22, 3},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.6f, 0.4f}, 39, 3},
    {{-1.6f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys06[6] = {
    {{-0.2f, 0.2f}},
    {{-0.6f, 0.6f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys07[5] = {
    {{0.2f, 0.2f}},
    {{0, 0.4f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys08[6] = {
    {{-0.2f, -0.2f}},
    {{-0.6f, -0.6f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys09[5] = {
    {{0.2f, -0.2f}},
    {{0, -0.4f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys10[7] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 22, 3},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.8f, 0.4f}, 39, 3},
    {{-1.04f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys11[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys12[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys13[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys14[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys15[7] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 22, 3},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.4f, 0.4f}, 39, 3},
    {{-0.7573f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys16[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys17[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys18[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys19[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys20[7] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 22, 3},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{0, 0.4f}, 39, 3},
    {{-0.460643f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys21[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys22[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys23[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys24[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys25[7] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 16},
    {{-0.6f, 0.4f}, 22, 3},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.4f, 0.4f}, 39, 3},
    {{-0.175734f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys26[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys27[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys28[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys29[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys30[7] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 22, 3},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.8f, 0.4f}, 39, 3},
    {{0.131791f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys31[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys32[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys33[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys34[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys35[7] = {
    {{6.2f, 0.4f}},
    {{-0.2f, 0.4f}, 18},
    {{-0.2f, 0.4f}, 22, 3},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{1.2f, 0.4f}, 39, 3},
    {{0.43987f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys36[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys37[5] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys38[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys39[5] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys40[6] = {
    {{6.6f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 22, 3},
    {{1.6f, 0.4f}, 28},
    {{1.6f, 0.4f}, 39, 3},
    {{0.759258f, 1.2f}, 69},
};

static CurveKey sCourse5JpKeys41[4] = {
    {{-0.2f, 0.2f}},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 3},
    {{-0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys42[6] = {
    {{0.2f, 0.2f}},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 3},
    {{0.15f, 0.15f}, 69},
};

static CurveKey sCourse5JpKeys43[4] = {
    {{-0.2f, -0.2f}},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 3},
    {{-0.15f, -0.15f}, 69},
};

static CurveKey sCourse5JpKeys44[6] = {
    {{0.2f, -0.2f}},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 3},
    {{0.15f, -0.15f}, 69},
};

static CurveChannel sCourse5JpGlyph00[5] = {
    {7, 69, sCourse5JpKeys05},
    {6, 69, sCourse5JpKeys06},
    {5, 69, sCourse5JpKeys07},
    {5, 69, sCourse5JpKeys09},
    {6, 69, sCourse5JpKeys08},
};

static CurveChannel sCourse5JpGlyph01[5] = {
    {7, 69, sCourse5JpKeys00},
    {6, 69, sCourse5JpKeys01},
    {5, 69, sCourse5JpKeys02},
    {5, 69, sCourse5JpKeys04},
    {6, 69, sCourse5JpKeys03},
};

static CurveChannel sCourse5JpGlyph02[5] = {
    {7, 69, sCourse5JpKeys10},
    {6, 69, sCourse5JpKeys11},
    {5, 69, sCourse5JpKeys12},
    {5, 69, sCourse5JpKeys14},
    {6, 69, sCourse5JpKeys13},
};

static CurveChannel sCourse5JpGlyph03[5] = {
    {7, 69, sCourse5JpKeys15},
    {4, 69, sCourse5JpKeys16},
    {5, 69, sCourse5JpKeys17},
    {5, 69, sCourse5JpKeys19},
    {4, 69, sCourse5JpKeys18},
};

static CurveChannel sCourse5JpGlyph04[5] = {
    {7, 69, sCourse5JpKeys20},
    {4, 69, sCourse5JpKeys21},
    {5, 69, sCourse5JpKeys22},
    {5, 69, sCourse5JpKeys24},
    {4, 69, sCourse5JpKeys23},
};

static CurveChannel sCourse5JpGlyph05[5] = {
    {7, 69, sCourse5JpKeys25},
    {4, 69, sCourse5JpKeys26},
    {5, 69, sCourse5JpKeys27},
    {5, 69, sCourse5JpKeys29},
    {4, 69, sCourse5JpKeys28},
};

static CurveChannel sCourse5JpGlyph06[5] = {
    {7, 69, sCourse5JpKeys30},
    {4, 69, sCourse5JpKeys31},
    {5, 69, sCourse5JpKeys32},
    {5, 69, sCourse5JpKeys34},
    {4, 69, sCourse5JpKeys33},
};

static CurveChannel sCourse5JpGlyph07[5] = {
    {7, 69, sCourse5JpKeys35},
    {4, 69, sCourse5JpKeys36},
    {5, 69, sCourse5JpKeys37},
    {5, 69, sCourse5JpKeys39},
    {4, 69, sCourse5JpKeys38},
};

static CurveChannel sCourse5JpGlyph08[5] = {
    {6, 69, sCourse5JpKeys40},
    {4, 69, sCourse5JpKeys41},
    {6, 69, sCourse5JpKeys42},
    {6, 69, sCourse5JpKeys44},
    {4, 69, sCourse5JpKeys43},
};

static CurveKey sCourse5Keys00[8] = {
    {{3.8f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.2f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-1.14f, 0.4f}, 39, 1},
    {{-1.14f, 0.4f}, 50, 1},
    {{-1.3f, 1.2f}, 70},
};

static CurveKey sCourse5Keys01[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys02[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys03[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys04[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys05[8] = {
    {{3.4f, 0.4f}},
    {{-1.6f, 0.4f}, 12},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28},
    {{-0.8f, 0.4f}, 33},
    {{-1.54f, 0.4f}, 39, 1},
    {{-1.54f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse5Keys06[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 12},
    {{-0.6f, 0.6f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys07[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 12},
    {{0, 0.4f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys08[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 12},
    {{-0.6f, -0.6f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys09[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 12},
    {{0, -0.4f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys10[8] = {
    {{4.18f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-0.77f, 0.4f}, 39, 1},
    {{-0.77f, 0.4f}, 50, 1},
    {{-1.01f, 1.2f}, 70},
};

static CurveKey sCourse5Keys11[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys12[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys13[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys14[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys15[8] = {
    {{4.54f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 23, 1},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.4f, 0.4f}, 39, 1},
    {{-0.4f, 0.4f}, 50, 1},
    {{-0.72f, 1.2f}, 70},
};

static CurveKey sCourse5Keys16[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 15},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys17[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys18[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 15},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys19[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys20[8] = {
    {{4.94f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 23, 1},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{0, 0.4f}, 39, 1},
    {{0, 0.4f}, 50, 1},
    {{-0.4f, 1.2f}, 70},
};

static CurveKey sCourse5Keys21[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys22[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys23[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys24[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys25[8] = {
    {{5.32f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.6f, 0.4f}, 23, 1},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.36f, 0.4f}, 39, 1},
    {{0.36f, 0.4f}, 50, 1},
    {{-0.12f, 1.2f}, 70},
};

static CurveKey sCourse5Keys26[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 17},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys27[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys28[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 17},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys29[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys30[8] = {
    {{5.7f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 23, 1},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.74f, 0.4f}, 39, 1},
    {{0.74f, 0.4f}, 50, 1},
    {{0.16f, 1.2f}, 70},
};

static CurveKey sCourse5Keys31[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 18},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys32[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys33[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys34[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys35[8] = {
    {{6.1f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{-0.2f, 0.4f}, 23, 1},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{1.14f, 0.4f}, 39, 1},
    {{1.14f, 0.4f}, 50, 1},
    {{0.46f, 1.2f}, 70},
};

static CurveKey sCourse5Keys36[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys37[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys38[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys39[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys40[7] = {
    {{6.48f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 23, 1},
    {{1.6f, 0.4f}, 28},
    {{1.54f, 0.4f}, 39, 1},
    {{1.54f, 0.4f}, 50, 1},
    {{0.76f, 1.2f}, 70},
};

static CurveKey sCourse5Keys41[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys42[8] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5Keys43[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5Keys44[8] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourse5Glyph00[5] = {
    {8, 70, sCourse5Keys00},
    {8, 70, sCourse5Keys01},
    {7, 70, sCourse5Keys02},
    {7, 70, sCourse5Keys04},
    {8, 70, sCourse5Keys03},
};

static CurveChannel sCourse5Glyph01[5] = {
    {8, 70, sCourse5Keys05},
    {8, 70, sCourse5Keys06},
    {7, 70, sCourse5Keys07},
    {7, 70, sCourse5Keys09},
    {8, 70, sCourse5Keys08},
};

static CurveChannel sCourse5Glyph02[5] = {
    {8, 70, sCourse5Keys10},
    {8, 70, sCourse5Keys11},
    {7, 70, sCourse5Keys12},
    {7, 70, sCourse5Keys14},
    {8, 70, sCourse5Keys13},
};

static CurveChannel sCourse5Glyph03[5] = {
    {8, 70, sCourse5Keys15},
    {7, 70, sCourse5Keys16},
    {7, 70, sCourse5Keys17},
    {7, 70, sCourse5Keys19},
    {8, 70, sCourse5Keys18},
};

static CurveChannel sCourse5Glyph04[5] = {
    {8, 70, sCourse5Keys20},
    {6, 70, sCourse5Keys21},
    {7, 70, sCourse5Keys22},
    {7, 70, sCourse5Keys24},
    {6, 70, sCourse5Keys23},
};

static CurveChannel sCourse5Glyph05[5] = {
    {8, 70, sCourse5Keys25},
    {7, 70, sCourse5Keys26},
    {7, 70, sCourse5Keys27},
    {7, 70, sCourse5Keys29},
    {7, 70, sCourse5Keys28},
};

static CurveChannel sCourse5Glyph06[5] = {
    {8, 70, sCourse5Keys30},
    {7, 70, sCourse5Keys31},
    {7, 70, sCourse5Keys32},
    {7, 70, sCourse5Keys34},
    {7, 70, sCourse5Keys33},
};

static CurveChannel sCourse5Glyph07[5] = {
    {8, 70, sCourse5Keys35},
    {7, 70, sCourse5Keys36},
    {7, 70, sCourse5Keys37},
    {7, 70, sCourse5Keys39},
    {7, 70, sCourse5Keys38},
};

static CurveChannel sCourse5Glyph08[5] = {
    {7, 70, sCourse5Keys40},
    {7, 70, sCourse5Keys41},
    {8, 70, sCourse5Keys42},
    {8, 70, sCourse5Keys44},
    {7, 70, sCourse5Keys43},
};

static CurveKey sCourse5ItKeys00[8] = {
    {{3.8f, 0.4f}},
    {{-1.4f, 0.4f}, 13},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.2f, 0.4f}, 28},
    {{-0.5f, 0.4f}, 33},
    {{-1.3f, 0.4f}, 39, 1},
    {{-1.3f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys01[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 13},
    {{-0.3f, 0.4f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys02[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 13},
    {{0.1f, 0.3f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys03[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 13},
    {{-0.3f, -0.4f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys04[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 13},
    {{0.1f, -0.3f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys05[8] = {
    {{4.2f, 0.4f}},
    {{-1.2f, 0.4f}, 14},
    {{-1.2f, 0.4f}, 23, 1},
    {{-0.8f, 0.4f}, 28},
    {{-0.2f, 0.4f}, 33},
    {{-1.03f, 0.4f}, 39, 1},
    {{-1.03f, 0.4f}, 50, 1},
    {{-1.39f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys06[8] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 14},
    {{-0.2f, 0.3f}, 20},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys07[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 14},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys08[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 14},
    {{-0.2f, -0.3f}, 20},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys09[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 14},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys10[8] = {
    {{4.6f, 0.4f}},
    {{-1.0f, 0.4f}, 15},
    {{-1.0f, 0.4f}, 23, 1},
    {{-0.4f, 0.4f}, 28},
    {{0.1f, 0.4f}, 33},
    {{-0.66f, 0.4f}, 39, 1},
    {{-0.66f, 0.4f}, 50, 1},
    {{-1.105f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys11[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 15},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys12[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 15},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys13[8] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 15},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys14[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 15},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys15[8] = {
    {{5.0f, 0.4f}},
    {{-0.8f, 0.4f}, 16},
    {{-0.8f, 0.4f}, 23, 1},
    {{0, 0.4f}, 28},
    {{0.4f, 0.4f}, 33},
    {{-0.26f, 0.4f}, 39, 1},
    {{-0.263f, 0.4f}, 50, 1},
    {{-0.79f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys16[6] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys17[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 16},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys18[6] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys19[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 16},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys20[8] = {
    {{5.4f, 0.4f}},
    {{-0.6f, 0.4f}, 17},
    {{-0.6f, 0.4f}, 23, 1},
    {{0.4f, 0.4f}, 28},
    {{0.7f, 0.4f}, 33},
    {{0.11f, 0.4f}, 39, 1},
    {{0.11f, 0.4f}, 50, 1},
    {{-0.51f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys21[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 17},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys22[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 17},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys23[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 17},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys24[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 17},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys25[8] = {
    {{5.8f, 0.4f}},
    {{-0.4f, 0.4f}, 18},
    {{-0.4f, 0.4f}, 23, 1},
    {{0.8f, 0.4f}, 28},
    {{1.0f, 0.4f}, 33},
    {{0.47f, 0.4f}, 39, 1},
    {{0.47f, 0.4f}, 50, 1},
    {{-0.235f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys26[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 18},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys27[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 18},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys28[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 18},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys29[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 18},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys30[8] = {
    {{6.2f, 0.4f}},
    {{-0.2f, 0.4f}, 19},
    {{-0.2f, 0.4f}, 23, 1},
    {{1.2f, 0.4f}, 28},
    {{1.3f, 0.4f}, 33},
    {{0.865f, 0.4f}, 39, 1},
    {{0.865f, 0.4f}, 50, 1},
    {{0.06f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys31[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys32[7] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys33[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys34[7] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys35[7] = {
    {{6.6f, 0.4f}},
    {{0, 0.4f}, 20},
    {{0, 0.4f}, 23, 1},
    {{1.6f, 0.4f}, 28},
    {{1.25f, 0.4f}, 39, 1},
    {{1.25f, 0.4f}, 50, 1},
    {{0.35f, 1.2f}, 70},
};

static CurveKey sCourse5ItKeys36[7] = {
    {{-0.2f, 0.2f}},
    {{-0.2f, 0.2f}, 19},
    {{-0.2f, 0.2f}, 28},
    {{-0.1f, 0.2f}, 33},
    {{-0.2f, 0.2f}, 39, 1},
    {{-0.2f, 0.2f}, 50, 1},
    {{-0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys37[8] = {
    {{0.2f, 0.2f}},
    {{0.2f, 0.2f}, 19},
    {{0.1f, 0.2f}, 20},
    {{0.2f, 0.2f}, 28},
    {{0.25f, 0.3f}, 33},
    {{0.2f, 0.2f}, 39, 1},
    {{0.2f, 0.2f}, 50, 1},
    {{0.15f, 0.15f}, 70},
};

static CurveKey sCourse5ItKeys38[7] = {
    {{-0.2f, -0.2f}},
    {{-0.2f, -0.2f}, 19},
    {{-0.2f, -0.2f}, 28},
    {{-0.1f, -0.2f}, 33},
    {{-0.2f, -0.2f}, 39, 1},
    {{-0.2f, -0.2f}, 50, 1},
    {{-0.15f, -0.15f}, 70},
};

static CurveKey sCourse5ItKeys39[8] = {
    {{0.2f, -0.2f}},
    {{0.2f, -0.2f}, 19},
    {{0.1f, -0.2f}, 20},
    {{0.2f, -0.2f}, 28},
    {{0.25f, -0.3f}, 33},
    {{0.2f, -0.2f}, 39, 1},
    {{0.2f, -0.2f}, 50, 1},
    {{0.15f, -0.15f}, 70},
};

static CurveChannel sCourse5ItGlyph00[5] = {
    {8, 70, sCourse5ItKeys00},
    {8, 70, sCourse5ItKeys01},
    {7, 70, sCourse5ItKeys02},
    {7, 70, sCourse5ItKeys04},
    {8, 70, sCourse5ItKeys03},
};

static CurveChannel sCourse5ItGlyph01[5] = {
    {8, 70, sCourse5ItKeys05},
    {8, 70, sCourse5ItKeys06},
    {7, 70, sCourse5ItKeys07},
    {7, 70, sCourse5ItKeys09},
    {8, 70, sCourse5ItKeys08},
};

static CurveChannel sCourse5ItGlyph02[5] = {
    {8, 70, sCourse5ItKeys10},
    {7, 70, sCourse5ItKeys11},
    {7, 70, sCourse5ItKeys12},
    {7, 70, sCourse5ItKeys14},
    {8, 70, sCourse5ItKeys13},
};

static CurveChannel sCourse5ItGlyph03[5] = {
    {8, 70, sCourse5ItKeys15},
    {6, 70, sCourse5ItKeys16},
    {7, 70, sCourse5ItKeys17},
    {7, 70, sCourse5ItKeys19},
    {6, 70, sCourse5ItKeys18},
};

static CurveChannel sCourse5ItGlyph04[5] = {
    {8, 70, sCourse5ItKeys20},
    {7, 70, sCourse5ItKeys21},
    {7, 70, sCourse5ItKeys22},
    {7, 70, sCourse5ItKeys24},
    {7, 70, sCourse5ItKeys23},
};

static CurveChannel sCourse5ItGlyph05[5] = {
    {8, 70, sCourse5ItKeys25},
    {7, 70, sCourse5ItKeys26},
    {7, 70, sCourse5ItKeys27},
    {7, 70, sCourse5ItKeys29},
    {7, 70, sCourse5ItKeys28},
};

static CurveChannel sCourse5ItGlyph06[5] = {
    {8, 70, sCourse5ItKeys30},
    {7, 70, sCourse5ItKeys31},
    {7, 70, sCourse5ItKeys32},
    {7, 70, sCourse5ItKeys34},
    {7, 70, sCourse5ItKeys33},
};

static CurveChannel sCourse5ItGlyph07[5] = {
    {7, 70, sCourse5ItKeys35},
    {7, 70, sCourse5ItKeys36},
    {8, 70, sCourse5ItKeys37},
    {8, 70, sCourse5ItKeys39},
    {7, 70, sCourse5ItKeys38},
};

static CurveKey sResultsPlace15Keys00[4] = {
    {{0, 3.0f}},
    {{0}, 5},
    {{0, -0.2f}, 8},
    {{0}, 13},
};

static CurveKey sResultsPlace15Keys01[4] = {
    {{-1.0f, 0.5f}},
    {{-1.0f, 0.1f}, 8},
    {{-1.5f, 1.5f}, 13},
    {{-1.0f, 0.5f}, 16},
};

static CurveKey sResultsPlace15Keys02[4] = {
    {{1.0f, 0.5f}},
    {{1.0f, 0.1f}, 8},
    {{1.5f, 1.5f}, 13},
    {{1.0f, 0.5f}, 16},
};

static CurveKey sResultsPlace15Keys03[1] = {
    {{-1.0f, -0.5f}},
};

static CurveKey sResultsPlace15Keys04[1] = {
    {{1.0f, -0.5f}},
};

static CurveChannel sResultsPlace15Glyph00[5] = {
    {4, 13, sResultsPlace15Keys00},
    {4, 16, sResultsPlace15Keys01},
    {4, 16, sResultsPlace15Keys02},
    {1, 0, sResultsPlace15Keys04},
    {1, 0, sResultsPlace15Keys03},
};

static CurveKey sResultsPlace16Keys00[4] = {
    {{0, 3.0f}},
    {{0}, 5},
    {{0, -0.4f}, 8},
    {{0}, 13},
};

static CurveKey sResultsPlace16Keys01[4] = {
    {{-1.0f, 0.5f}},
    {{-1.0f}, 8},
    {{-1.0f, 0.8f}, 13},
    {{-1.0f, 0.5f}, 16},
};

static CurveKey sResultsPlace16Keys02[4] = {
    {{1.0f, 0.5f}},
    {{1.0f}, 8},
    {{1.0f, 0.8f}, 13},
    {{1.0f, 0.5f}, 16},
};

static CurveKey sResultsPlace16Keys03[3] = {
    {{-1.0f, -0.5f}},
    {{-1.2f, -0.5f}, 8},
    {{-1.0f, -0.5f}, 11},
};

static CurveKey sResultsPlace16Keys04[3] = {
    {{1.0f, -0.5f}},
    {{1.2f, -0.5f}, 8},
    {{1.0f, -0.5f}, 11},
};

static CurveChannel sResultsPlace16Glyph00[5] = {
    {4, 13, sResultsPlace16Keys00},
    {4, 16, sResultsPlace16Keys01},
    {4, 16, sResultsPlace16Keys02},
    {3, 11, sResultsPlace16Keys04},
    {3, 11, sResultsPlace16Keys03},
};

static CurveKey sResultsPlaceKeys00[5] = {
    {{0, 3.0f}},
    {{0}, 5},
    {{0, -0.2f}, 8},
    {{0, 0.2f}, 11},
    {{0}, 15},
};

static CurveKey sResultsPlaceKeys01[4] = {
    {{-1.0f, 0.5f}},
    {{-1.0f}, 8},
    {{-2.0f, 1.0f}, 12},
    {{-1.0f, 0.5f}, 18},
};

static CurveKey sResultsPlaceKeys02[4] = {
    {{1.0f, 0.5f}},
    {{1.0f}, 8},
    {{2.0f, 1.0f}, 12},
    {{1.0f, 0.5f}, 18},
};

static CurveKey sResultsPlaceKeys03[3] = {
    {{-1.0f, -0.5f}},
    {{-1.5f, -0.5f}, 8},
    {{-1.0f, -0.5f}, 11},
};

static CurveKey sResultsPlaceKeys04[3] = {
    {{1.0f, -0.5f}},
    {{1.5f, -0.5f}, 8},
    {{1.0f, -0.5f}, 11},
};

static CurveChannel sResultsPlaceGlyph00[5] = {
    {5, 15, sResultsPlaceKeys00},
    {4, 18, sResultsPlaceKeys01},
    {4, 18, sResultsPlaceKeys02},
    {3, 11, sResultsPlaceKeys04},
    {3, 11, sResultsPlaceKeys03},
};

static CurveKey sResultsPlaceUnusedKeys00[1] = {
    {{0, -0.4f, -0.01f}},
};

static CurveKey sResultsPlaceUnusedKeys01[6] = {
    {{0}, 0, 1},
    {{0}, 5, 1},
    {{-0.768f, 0.691f}, 8},
    {{-0.288f, 0.259f}, 11},
    {{-0.384f, 0.346f}, 15},
    {{-0.32f, 0.288f}, 20},
};

static CurveKey sResultsPlaceUnusedKeys02[6] = {
    {{0}, 0, 1},
    {{0}, 5, 1},
    {{0.768f, 0.691f}, 8},
    {{0.288f, 0.259f}, 11},
    {{0.384f, 0.346f}, 15},
    {{0.32f, 0.288f}, 20},
};

static CurveKey sResultsPlaceUnusedKeys03[6] = {
    {{0}, 0, 1},
    {{0}, 5, 1},
    {{-0.768f, -0.691f}, 8},
    {{-0.288f, -0.259f}, 11},
    {{-0.384f, -0.346f}, 15},
    {{-0.32f, -0.288f}, 20},
};

static CurveKey sResultsPlaceUnusedKeys04[6] = {
    {{0}, 0, 1},
    {{0}, 5, 1},
    {{0.768f, -0.691f}, 8},
    {{0.288f, -0.259f}, 11},
    {{0.384f, -0.346f}, 15},
    {{0.32f, -0.288f}, 20},
};

static CurveChannel sResultsPlaceUnusedGlyph00[5] = {
    {1, 20, sResultsPlaceUnusedKeys00},
    {6, 20, sResultsPlaceUnusedKeys01},
    {6, 20, sResultsPlaceUnusedKeys02},
    {6, 20, sResultsPlaceUnusedKeys04},
    {6, 20, sResultsPlaceUnusedKeys03},
};

static CurveKey sPlanet3TitleJpKeys00[1] = {
    {{-0.7f, 0.6f}},
};

static CurveKey sPlanet3TitleJpKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleJpKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleJpKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleJpKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleJpKeys05[1] = {
    {{-0.42f, 0.6f}},
};

static CurveKey sPlanet3TitleJpKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleJpKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleJpKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleJpKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleJpKeys10[1] = {
    {{-0.14f, 0.6f}},
};

static CurveKey sPlanet3TitleJpKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleJpKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleJpKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleJpKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleJpKeys15[1] = {
    {{0.14f, 0.6f}},
};

static CurveKey sPlanet3TitleJpKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleJpKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleJpKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleJpKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleJpKeys20[1] = {
    {{0.42f, 0.6f}},
};

static CurveKey sPlanet3TitleJpKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleJpKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleJpKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleJpKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleJpKeys25[1] = {
    {{0.7f, 0.6f}},
};

static CurveKey sPlanet3TitleJpKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleJpKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleJpKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleJpKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveChannel sPlanet3TitleJpGlyph00[5] = {
    {1, 0, sPlanet3TitleJpKeys00},
    {4, 19, sPlanet3TitleJpKeys01},
    {4, 19, sPlanet3TitleJpKeys02},
    {4, 19, sPlanet3TitleJpKeys04},
    {4, 19, sPlanet3TitleJpKeys03},
};

static CurveChannel sPlanet3TitleJpGlyph01[5] = {
    {1, 0, sPlanet3TitleJpKeys05},
    {4, 23, sPlanet3TitleJpKeys06},
    {4, 23, sPlanet3TitleJpKeys07},
    {4, 23, sPlanet3TitleJpKeys09},
    {4, 23, sPlanet3TitleJpKeys08},
};

static CurveChannel sPlanet3TitleJpGlyph02[5] = {
    {1, 0, sPlanet3TitleJpKeys10},
    {4, 27, sPlanet3TitleJpKeys11},
    {4, 27, sPlanet3TitleJpKeys12},
    {4, 27, sPlanet3TitleJpKeys14},
    {4, 27, sPlanet3TitleJpKeys13},
};

static CurveChannel sPlanet3TitleJpGlyph03[5] = {
    {1, 0, sPlanet3TitleJpKeys15},
    {4, 31, sPlanet3TitleJpKeys16},
    {4, 31, sPlanet3TitleJpKeys17},
    {4, 31, sPlanet3TitleJpKeys19},
    {4, 31, sPlanet3TitleJpKeys18},
};

static CurveChannel sPlanet3TitleJpGlyph04[5] = {
    {1, 0, sPlanet3TitleJpKeys20},
    {4, 35, sPlanet3TitleJpKeys21},
    {4, 35, sPlanet3TitleJpKeys22},
    {4, 35, sPlanet3TitleJpKeys24},
    {4, 35, sPlanet3TitleJpKeys23},
};

static CurveChannel sPlanet3TitleJpGlyph05[5] = {
    {1, 0, sPlanet3TitleJpKeys25},
    {4, 39, sPlanet3TitleJpKeys26},
    {4, 39, sPlanet3TitleJpKeys27},
    {4, 39, sPlanet3TitleJpKeys29},
    {4, 39, sPlanet3TitleJpKeys28},
};

static CurveKey sPlanet2TitleJpKeys00[1] = {
    {{-0.98f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleJpKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleJpKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleJpKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleJpKeys05[1] = {
    {{-0.7f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleJpKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleJpKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleJpKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleJpKeys10[1] = {
    {{-0.42f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleJpKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleJpKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleJpKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleJpKeys15[1] = {
    {{-0.14f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleJpKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleJpKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleJpKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleJpKeys20[1] = {
    {{0.14f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleJpKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleJpKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleJpKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleJpKeys25[1] = {
    {{0.42f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleJpKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleJpKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleJpKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleJpKeys30[1] = {
    {{0.7f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleJpKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleJpKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleJpKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleJpKeys35[1] = {
    {{0.98f, 0.6f}},
};

static CurveKey sPlanet2TitleJpKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleJpKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleJpKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleJpKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveChannel sPlanet2TitleJpGlyph00[5] = {
    {1, 0, sPlanet2TitleJpKeys00},
    {4, 19, sPlanet2TitleJpKeys01},
    {4, 19, sPlanet2TitleJpKeys02},
    {4, 19, sPlanet2TitleJpKeys04},
    {4, 19, sPlanet2TitleJpKeys03},
};

static CurveChannel sPlanet2TitleJpGlyph01[5] = {
    {1, 0, sPlanet2TitleJpKeys05},
    {4, 23, sPlanet2TitleJpKeys06},
    {4, 23, sPlanet2TitleJpKeys07},
    {4, 23, sPlanet2TitleJpKeys09},
    {4, 23, sPlanet2TitleJpKeys08},
};

static CurveChannel sPlanet2TitleJpGlyph02[5] = {
    {1, 0, sPlanet2TitleJpKeys10},
    {4, 27, sPlanet2TitleJpKeys11},
    {4, 27, sPlanet2TitleJpKeys12},
    {4, 27, sPlanet2TitleJpKeys14},
    {4, 27, sPlanet2TitleJpKeys13},
};

static CurveChannel sPlanet2TitleJpGlyph03[5] = {
    {1, 0, sPlanet2TitleJpKeys15},
    {4, 31, sPlanet2TitleJpKeys16},
    {4, 31, sPlanet2TitleJpKeys17},
    {4, 31, sPlanet2TitleJpKeys19},
    {4, 31, sPlanet2TitleJpKeys18},
};

static CurveChannel sPlanet2TitleJpGlyph04[5] = {
    {1, 0, sPlanet2TitleJpKeys20},
    {4, 35, sPlanet2TitleJpKeys21},
    {4, 35, sPlanet2TitleJpKeys22},
    {4, 35, sPlanet2TitleJpKeys24},
    {4, 35, sPlanet2TitleJpKeys23},
};

static CurveChannel sPlanet2TitleJpGlyph05[5] = {
    {1, 0, sPlanet2TitleJpKeys25},
    {4, 39, sPlanet2TitleJpKeys26},
    {4, 39, sPlanet2TitleJpKeys27},
    {4, 39, sPlanet2TitleJpKeys29},
    {4, 39, sPlanet2TitleJpKeys28},
};

static CurveChannel sPlanet2TitleJpGlyph06[5] = {
    {1, 0, sPlanet2TitleJpKeys30},
    {4, 43, sPlanet2TitleJpKeys31},
    {4, 43, sPlanet2TitleJpKeys32},
    {4, 43, sPlanet2TitleJpKeys34},
    {4, 43, sPlanet2TitleJpKeys33},
};

static CurveChannel sPlanet2TitleJpGlyph07[5] = {
    {1, 0, sPlanet2TitleJpKeys35},
    {4, 47, sPlanet2TitleJpKeys36},
    {4, 47, sPlanet2TitleJpKeys37},
    {4, 47, sPlanet2TitleJpKeys39},
    {4, 47, sPlanet2TitleJpKeys38},
};

static CurveKey sPlanet4TitleJpKeys00[1] = {
    {{-1.12f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleJpKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleJpKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleJpKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleJpKeys05[1] = {
    {{-0.84f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleJpKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleJpKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleJpKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleJpKeys10[1] = {
    {{-0.56f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleJpKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleJpKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleJpKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleJpKeys15[1] = {
    {{-0.28f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleJpKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleJpKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleJpKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleJpKeys20[1] = {
    {{0, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleJpKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleJpKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleJpKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleJpKeys25[1] = {
    {{0.28f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleJpKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleJpKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleJpKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleJpKeys30[1] = {
    {{0.56f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleJpKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleJpKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleJpKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleJpKeys35[1] = {
    {{0.84f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleJpKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleJpKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleJpKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleJpKeys40[1] = {
    {{1.12f, 0.6f}},
};

static CurveKey sPlanet4TitleJpKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, 0.4f}, 49},
    {{-0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet4TitleJpKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, 0.4f}, 49},
    {{0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet4TitleJpKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, -0.4f}, 49},
    {{-0.14f, -0.14f}, 51, 1},
};

static CurveKey sPlanet4TitleJpKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, -0.4f}, 49},
    {{0.14f, -0.14f}, 51, 1},
};

static CurveChannel sPlanet4TitleJpGlyph00[5] = {
    {1, 0, sPlanet4TitleJpKeys00},
    {4, 19, sPlanet4TitleJpKeys01},
    {4, 19, sPlanet4TitleJpKeys02},
    {4, 19, sPlanet4TitleJpKeys04},
    {4, 19, sPlanet4TitleJpKeys03},
};

static CurveChannel sPlanet4TitleJpGlyph01[5] = {
    {1, 0, sPlanet4TitleJpKeys05},
    {4, 23, sPlanet4TitleJpKeys06},
    {4, 23, sPlanet4TitleJpKeys07},
    {4, 23, sPlanet4TitleJpKeys09},
    {4, 23, sPlanet4TitleJpKeys08},
};

static CurveChannel sPlanet4TitleJpGlyph02[5] = {
    {1, 0, sPlanet4TitleJpKeys10},
    {4, 27, sPlanet4TitleJpKeys11},
    {4, 27, sPlanet4TitleJpKeys12},
    {4, 27, sPlanet4TitleJpKeys14},
    {4, 27, sPlanet4TitleJpKeys13},
};

static CurveChannel sPlanet4TitleJpGlyph03[5] = {
    {1, 0, sPlanet4TitleJpKeys15},
    {4, 31, sPlanet4TitleJpKeys16},
    {4, 31, sPlanet4TitleJpKeys17},
    {4, 31, sPlanet4TitleJpKeys19},
    {4, 31, sPlanet4TitleJpKeys18},
};

static CurveChannel sPlanet4TitleJpGlyph04[5] = {
    {1, 0, sPlanet4TitleJpKeys20},
    {4, 35, sPlanet4TitleJpKeys21},
    {4, 35, sPlanet4TitleJpKeys22},
    {4, 35, sPlanet4TitleJpKeys24},
    {4, 35, sPlanet4TitleJpKeys23},
};

static CurveChannel sPlanet4TitleJpGlyph05[5] = {
    {1, 0, sPlanet4TitleJpKeys25},
    {4, 39, sPlanet4TitleJpKeys26},
    {4, 39, sPlanet4TitleJpKeys27},
    {4, 39, sPlanet4TitleJpKeys29},
    {4, 39, sPlanet4TitleJpKeys28},
};

static CurveChannel sPlanet4TitleJpGlyph06[5] = {
    {1, 0, sPlanet4TitleJpKeys30},
    {4, 43, sPlanet4TitleJpKeys31},
    {4, 43, sPlanet4TitleJpKeys32},
    {4, 43, sPlanet4TitleJpKeys34},
    {4, 43, sPlanet4TitleJpKeys33},
};

static CurveChannel sPlanet4TitleJpGlyph07[5] = {
    {1, 0, sPlanet4TitleJpKeys35},
    {4, 47, sPlanet4TitleJpKeys36},
    {4, 47, sPlanet4TitleJpKeys37},
    {4, 47, sPlanet4TitleJpKeys39},
    {4, 47, sPlanet4TitleJpKeys38},
};

static CurveChannel sPlanet4TitleJpGlyph08[5] = {
    {1, 0, sPlanet4TitleJpKeys40},
    {4, 51, sPlanet4TitleJpKeys41},
    {4, 51, sPlanet4TitleJpKeys42},
    {4, 51, sPlanet4TitleJpKeys44},
    {4, 51, sPlanet4TitleJpKeys43},
};

static CurveKey sPlanet1TitleJpKeys00[1] = {
    {{-0.56f, 0.6f}},
};

static CurveKey sPlanet1TitleJpKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleJpKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleJpKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleJpKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleJpKeys05[1] = {
    {{-0.28f, 0.6f}},
};

static CurveKey sPlanet1TitleJpKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleJpKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleJpKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleJpKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleJpKeys10[1] = {
    {{0, 0.6f}},
};

static CurveKey sPlanet1TitleJpKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleJpKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleJpKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleJpKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleJpKeys15[1] = {
    {{0.28f, 0.6f}},
};

static CurveKey sPlanet1TitleJpKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleJpKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleJpKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleJpKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleJpKeys20[1] = {
    {{0.56f, 0.6f}},
};

static CurveKey sPlanet1TitleJpKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleJpKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleJpKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleJpKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveChannel sPlanet1TitleJpGlyph00[5] = {
    {1, 0, sPlanet1TitleJpKeys00},
    {4, 19, sPlanet1TitleJpKeys01},
    {4, 19, sPlanet1TitleJpKeys02},
    {4, 19, sPlanet1TitleJpKeys04},
    {4, 19, sPlanet1TitleJpKeys03},
};

static CurveChannel sPlanet1TitleJpGlyph01[5] = {
    {1, 0, sPlanet1TitleJpKeys05},
    {4, 23, sPlanet1TitleJpKeys06},
    {4, 23, sPlanet1TitleJpKeys07},
    {4, 23, sPlanet1TitleJpKeys09},
    {4, 23, sPlanet1TitleJpKeys08},
};

static CurveChannel sPlanet1TitleJpGlyph02[5] = {
    {1, 0, sPlanet1TitleJpKeys10},
    {4, 27, sPlanet1TitleJpKeys11},
    {4, 27, sPlanet1TitleJpKeys12},
    {4, 27, sPlanet1TitleJpKeys14},
    {4, 27, sPlanet1TitleJpKeys13},
};

static CurveChannel sPlanet1TitleJpGlyph03[5] = {
    {1, 0, sPlanet1TitleJpKeys15},
    {4, 31, sPlanet1TitleJpKeys16},
    {4, 31, sPlanet1TitleJpKeys17},
    {4, 31, sPlanet1TitleJpKeys19},
    {4, 31, sPlanet1TitleJpKeys18},
};

static CurveChannel sPlanet1TitleJpGlyph04[5] = {
    {1, 0, sPlanet1TitleJpKeys20},
    {4, 35, sPlanet1TitleJpKeys21},
    {4, 35, sPlanet1TitleJpKeys22},
    {4, 35, sPlanet1TitleJpKeys24},
    {4, 35, sPlanet1TitleJpKeys23},
};

static CurveKey sPlanet0TitleJpKeys00[1] = {
    {{-0.56f, 0.6f}},
};

static CurveKey sPlanet0TitleJpKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleJpKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleJpKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleJpKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleJpKeys05[1] = {
    {{-0.28f, 0.6f}},
};

static CurveKey sPlanet0TitleJpKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleJpKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleJpKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleJpKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleJpKeys10[1] = {
    {{0, 0.6f}},
};

static CurveKey sPlanet0TitleJpKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleJpKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleJpKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleJpKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleJpKeys15[1] = {
    {{0.28f, 0.6f}},
};

static CurveKey sPlanet0TitleJpKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleJpKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleJpKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleJpKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleJpKeys20[1] = {
    {{0.56f, 0.6f}},
};

static CurveKey sPlanet0TitleJpKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet0TitleJpKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet0TitleJpKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet0TitleJpKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveChannel sPlanet0TitleJpGlyph00[5] = {
    {1, 0, sPlanet0TitleJpKeys00},
    {4, 19, sPlanet0TitleJpKeys01},
    {4, 19, sPlanet0TitleJpKeys02},
    {4, 19, sPlanet0TitleJpKeys04},
    {4, 19, sPlanet0TitleJpKeys03},
};

static CurveChannel sPlanet0TitleJpGlyph01[5] = {
    {1, 0, sPlanet0TitleJpKeys05},
    {4, 23, sPlanet0TitleJpKeys06},
    {4, 23, sPlanet0TitleJpKeys07},
    {4, 23, sPlanet0TitleJpKeys09},
    {4, 23, sPlanet0TitleJpKeys08},
};

static CurveChannel sPlanet0TitleJpGlyph02[5] = {
    {1, 0, sPlanet0TitleJpKeys10},
    {4, 27, sPlanet0TitleJpKeys11},
    {4, 27, sPlanet0TitleJpKeys12},
    {4, 27, sPlanet0TitleJpKeys14},
    {4, 27, sPlanet0TitleJpKeys13},
};

static CurveChannel sPlanet0TitleJpGlyph03[5] = {
    {1, 0, sPlanet0TitleJpKeys15},
    {4, 31, sPlanet0TitleJpKeys16},
    {4, 31, sPlanet0TitleJpKeys17},
    {4, 31, sPlanet0TitleJpKeys19},
    {4, 31, sPlanet0TitleJpKeys18},
};

static CurveChannel sPlanet0TitleJpGlyph04[5] = {
    {1, 0, sPlanet0TitleJpKeys20},
    {4, 35, sPlanet0TitleJpKeys21},
    {4, 35, sPlanet0TitleJpKeys22},
    {4, 35, sPlanet0TitleJpKeys24},
    {4, 35, sPlanet0TitleJpKeys23},
};

static CurveKey sPlanet0TitleKeys00[1] = {
    {{-1.0f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet0TitleKeys05[1] = {
    {{-0.81f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet0TitleKeys10[1] = {
    {{-0.615f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet0TitleKeys15[1] = {
    {{-0.358f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet0TitleKeys20[1] = {
    {{-0.115f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet0TitleKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet0TitleKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet0TitleKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet0TitleKeys25[1] = {
    {{0.115f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet0TitleKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet0TitleKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet0TitleKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet0TitleKeys30[1] = {
    {{0.355f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet0TitleKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet0TitleKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet0TitleKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet0TitleKeys35[1] = {
    {{0.6f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet0TitleKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet0TitleKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet0TitleKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet0TitleKeys40[1] = {
    {{0.79f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, 0.4f}, 49},
    {{-0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet0TitleKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, 0.4f}, 49},
    {{0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet0TitleKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, -0.4f}, 49},
    {{-0.14f, -0.14f}, 51, 1},
};

static CurveKey sPlanet0TitleKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, -0.4f}, 49},
    {{0.14f, -0.14f}, 51, 1},
};

static CurveKey sPlanet0TitleKeys45[1] = {
    {{1.0f, 0.6f}},
};

static CurveKey sPlanet0TitleKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{-0.4f, 0.4f}, 54},
    {{-0.14f, 0.14f}, 56, 1},
};

static CurveKey sPlanet0TitleKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{0.4f, 0.4f}, 54},
    {{0.14f, 0.14f}, 56, 1},
};

static CurveKey sPlanet0TitleKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{-0.4f, -0.4f}, 54},
    {{-0.14f, -0.14f}, 56, 1},
};

static CurveKey sPlanet0TitleKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{0.4f, -0.4f}, 54},
    {{0.14f, -0.14f}, 56, 1},
};

static CurveChannel sPlanet0TitleGlyph00[5] = {
    {1, 0, sPlanet0TitleKeys00},
    {4, 19, sPlanet0TitleKeys01},
    {4, 19, sPlanet0TitleKeys02},
    {4, 19, sPlanet0TitleKeys04},
    {4, 19, sPlanet0TitleKeys03},
};

static CurveChannel sPlanet0TitleGlyph01[5] = {
    {1, 0, sPlanet0TitleKeys05},
    {4, 23, sPlanet0TitleKeys06},
    {4, 23, sPlanet0TitleKeys07},
    {4, 23, sPlanet0TitleKeys09},
    {4, 23, sPlanet0TitleKeys08},
};

static CurveChannel sPlanet0TitleGlyph02[5] = {
    {1, 0, sPlanet0TitleKeys10},
    {4, 27, sPlanet0TitleKeys11},
    {4, 27, sPlanet0TitleKeys12},
    {4, 27, sPlanet0TitleKeys14},
    {4, 27, sPlanet0TitleKeys13},
};

static CurveChannel sPlanet0TitleGlyph03[5] = {
    {1, 0, sPlanet0TitleKeys15},
    {4, 31, sPlanet0TitleKeys16},
    {4, 31, sPlanet0TitleKeys17},
    {4, 31, sPlanet0TitleKeys19},
    {4, 31, sPlanet0TitleKeys18},
};

static CurveChannel sPlanet0TitleGlyph04[5] = {
    {1, 0, sPlanet0TitleKeys20},
    {4, 35, sPlanet0TitleKeys21},
    {4, 35, sPlanet0TitleKeys22},
    {4, 35, sPlanet0TitleKeys24},
    {4, 35, sPlanet0TitleKeys23},
};

static CurveChannel sPlanet0TitleGlyph05[5] = {
    {1, 0, sPlanet0TitleKeys25},
    {4, 39, sPlanet0TitleKeys26},
    {4, 39, sPlanet0TitleKeys27},
    {4, 39, sPlanet0TitleKeys29},
    {4, 39, sPlanet0TitleKeys28},
};

static CurveChannel sPlanet0TitleGlyph06[5] = {
    {1, 0, sPlanet0TitleKeys30},
    {4, 43, sPlanet0TitleKeys31},
    {4, 43, sPlanet0TitleKeys32},
    {4, 43, sPlanet0TitleKeys34},
    {4, 43, sPlanet0TitleKeys33},
};

static CurveChannel sPlanet0TitleGlyph07[5] = {
    {1, 0, sPlanet0TitleKeys35},
    {4, 47, sPlanet0TitleKeys36},
    {4, 47, sPlanet0TitleKeys37},
    {4, 47, sPlanet0TitleKeys39},
    {4, 47, sPlanet0TitleKeys38},
};

static CurveChannel sPlanet0TitleGlyph08[5] = {
    {1, 0, sPlanet0TitleKeys40},
    {4, 51, sPlanet0TitleKeys41},
    {4, 51, sPlanet0TitleKeys42},
    {4, 51, sPlanet0TitleKeys44},
    {4, 51, sPlanet0TitleKeys43},
};

static CurveChannel sPlanet0TitleGlyph09[5] = {
    {1, 0, sPlanet0TitleKeys45},
    {4, 56, sPlanet0TitleKeys46},
    {4, 56, sPlanet0TitleKeys47},
    {4, 56, sPlanet0TitleKeys49},
    {4, 56, sPlanet0TitleKeys48},
};

static CurveKey sPlanet1TitleEnDeKeys00[1] = {
    {{-0.865f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25},
    {{-0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleEnDeKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25},
    {{0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleEnDeKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25},
    {{-0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleEnDeKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25},
    {{0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleEnDeKeys05[1] = {
    {{-0.665f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29},
    {{-0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEnDeKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29},
    {{0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEnDeKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29},
    {{-0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEnDeKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29},
    {{0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEnDeKeys10[1] = {
    {{-0.475f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33},
    {{-0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEnDeKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33},
    {{0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEnDeKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33},
    {{-0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEnDeKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33},
    {{0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEnDeKeys15[1] = {
    {{-0.31f, 0.6f, -0.02f}},
};

static CurveKey sPlanet1TitleEnDeKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37},
    {{-0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEnDeKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37},
    {{0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEnDeKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37},
    {{-0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEnDeKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37},
    {{0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEnDeKeys20[1] = {
    {{-0.055f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41},
    {{-0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEnDeKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41},
    {{0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEnDeKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41},
    {{-0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEnDeKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41},
    {{0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEnDeKeys25[1] = {
    {{0.135f, 0.6f, -0.01f}},
};

static CurveKey sPlanet1TitleEnDeKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45},
    {{-0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEnDeKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45},
    {{0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEnDeKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45},
    {{-0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEnDeKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45},
    {{0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEnDeKeys30[1] = {
    {{0.315f, 0.6f, -0.015f}},
};

static CurveKey sPlanet1TitleEnDeKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49},
    {{-0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEnDeKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49},
    {{0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEnDeKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49},
    {{-0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEnDeKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49},
    {{0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEnDeKeys35[1] = {
    {{0.5f, 0.6f, -0.03f}},
};

static CurveKey sPlanet1TitleEnDeKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53},
    {{-0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEnDeKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53},
    {{0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEnDeKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53},
    {{-0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEnDeKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53},
    {{0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEnDeKeys40[1] = {
    {{0.665f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57},
    {{-0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEnDeKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57},
    {{0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEnDeKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57},
    {{-0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEnDeKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57},
    {{0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEnDeKeys45[1] = {
    {{0.85f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61},
    {{-0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEnDeKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61},
    {{0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEnDeKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61},
    {{-0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEnDeKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61},
    {{0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEnDeKeys50[1] = {
    {{-1.24f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17},
    {{-0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEnDeKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17},
    {{0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEnDeKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17},
    {{-0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEnDeKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17},
    {{0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEnDeKeys55[1] = {
    {{1.045f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65},
    {{-0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEnDeKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65},
    {{0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEnDeKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65},
    {{-0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEnDeKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65},
    {{0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEnDeKeys60[1] = {
    {{1.24f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69},
    {{-0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEnDeKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69},
    {{0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEnDeKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69},
    {{-0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEnDeKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69},
    {{0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEnDeKeys65[1] = {
    {{-1.06f, 0.6f}},
};

static CurveKey sPlanet1TitleEnDeKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21},
    {{-0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleEnDeKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21},
    {{0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleEnDeKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21},
    {{-0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleEnDeKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21},
    {{0.11f, -0.14f}, 23, 1},
};

static CurveChannel sPlanet1TitleEnDeGlyph00[5] = {
    {1, 0, sPlanet1TitleEnDeKeys00},
    {4, 27, sPlanet1TitleEnDeKeys01},
    {4, 27, sPlanet1TitleEnDeKeys02},
    {4, 27, sPlanet1TitleEnDeKeys04},
    {4, 27, sPlanet1TitleEnDeKeys03},
};

static CurveChannel sPlanet1TitleEnDeGlyph01[5] = {
    {1, 0, sPlanet1TitleEnDeKeys05},
    {4, 31, sPlanet1TitleEnDeKeys06},
    {4, 31, sPlanet1TitleEnDeKeys07},
    {4, 31, sPlanet1TitleEnDeKeys09},
    {4, 31, sPlanet1TitleEnDeKeys08},
};

static CurveChannel sPlanet1TitleEnDeGlyph02[5] = {
    {1, 0, sPlanet1TitleEnDeKeys10},
    {4, 35, sPlanet1TitleEnDeKeys11},
    {4, 35, sPlanet1TitleEnDeKeys12},
    {4, 35, sPlanet1TitleEnDeKeys14},
    {4, 35, sPlanet1TitleEnDeKeys13},
};

static CurveChannel sPlanet1TitleEnDeGlyph03[5] = {
    {1, 0, sPlanet1TitleEnDeKeys15},
    {4, 39, sPlanet1TitleEnDeKeys16},
    {4, 39, sPlanet1TitleEnDeKeys17},
    {4, 39, sPlanet1TitleEnDeKeys19},
    {4, 39, sPlanet1TitleEnDeKeys18},
};

static CurveChannel sPlanet1TitleEnDeGlyph04[5] = {
    {1, 0, sPlanet1TitleEnDeKeys20},
    {4, 43, sPlanet1TitleEnDeKeys21},
    {4, 43, sPlanet1TitleEnDeKeys22},
    {4, 43, sPlanet1TitleEnDeKeys24},
    {4, 43, sPlanet1TitleEnDeKeys23},
};

static CurveChannel sPlanet1TitleEnDeGlyph05[5] = {
    {1, 0, sPlanet1TitleEnDeKeys25},
    {4, 47, sPlanet1TitleEnDeKeys26},
    {4, 47, sPlanet1TitleEnDeKeys27},
    {4, 47, sPlanet1TitleEnDeKeys29},
    {4, 47, sPlanet1TitleEnDeKeys28},
};

static CurveChannel sPlanet1TitleEnDeGlyph06[5] = {
    {1, 0, sPlanet1TitleEnDeKeys30},
    {4, 51, sPlanet1TitleEnDeKeys31},
    {4, 51, sPlanet1TitleEnDeKeys32},
    {4, 51, sPlanet1TitleEnDeKeys34},
    {4, 51, sPlanet1TitleEnDeKeys33},
};

static CurveChannel sPlanet1TitleEnDeGlyph07[5] = {
    {1, 0, sPlanet1TitleEnDeKeys35},
    {4, 55, sPlanet1TitleEnDeKeys36},
    {4, 55, sPlanet1TitleEnDeKeys37},
    {4, 55, sPlanet1TitleEnDeKeys39},
    {4, 55, sPlanet1TitleEnDeKeys38},
};

static CurveChannel sPlanet1TitleEnDeGlyph08[5] = {
    {1, 0, sPlanet1TitleEnDeKeys40},
    {4, 59, sPlanet1TitleEnDeKeys41},
    {4, 59, sPlanet1TitleEnDeKeys42},
    {4, 59, sPlanet1TitleEnDeKeys44},
    {4, 59, sPlanet1TitleEnDeKeys43},
};

static CurveChannel sPlanet1TitleEnDeGlyph09[5] = {
    {1, 0, sPlanet1TitleEnDeKeys45},
    {4, 63, sPlanet1TitleEnDeKeys46},
    {4, 63, sPlanet1TitleEnDeKeys47},
    {4, 63, sPlanet1TitleEnDeKeys49},
    {4, 63, sPlanet1TitleEnDeKeys48},
};

static CurveChannel sPlanet1TitleEnDeGlyph10[5] = {
    {1, 0, sPlanet1TitleEnDeKeys50},
    {4, 19, sPlanet1TitleEnDeKeys51},
    {4, 19, sPlanet1TitleEnDeKeys52},
    {4, 19, sPlanet1TitleEnDeKeys54},
    {4, 19, sPlanet1TitleEnDeKeys53},
};

static CurveChannel sPlanet1TitleEnDeGlyph11[5] = {
    {1, 0, sPlanet1TitleEnDeKeys55},
    {4, 67, sPlanet1TitleEnDeKeys56},
    {4, 67, sPlanet1TitleEnDeKeys57},
    {4, 67, sPlanet1TitleEnDeKeys59},
    {4, 67, sPlanet1TitleEnDeKeys58},
};

static CurveChannel sPlanet1TitleEnDeGlyph12[5] = {
    {1, 0, sPlanet1TitleEnDeKeys60},
    {4, 71, sPlanet1TitleEnDeKeys61},
    {4, 71, sPlanet1TitleEnDeKeys62},
    {4, 71, sPlanet1TitleEnDeKeys64},
    {4, 71, sPlanet1TitleEnDeKeys63},
};

static CurveChannel sPlanet1TitleEnDeGlyph13[5] = {
    {1, 0, sPlanet1TitleEnDeKeys65},
    {4, 23, sPlanet1TitleEnDeKeys66},
    {4, 23, sPlanet1TitleEnDeKeys67},
    {4, 23, sPlanet1TitleEnDeKeys69},
    {4, 23, sPlanet1TitleEnDeKeys68},
};

static CurveKey sPlanet3TitleEnDeKeys00[1] = {
    {{-0.73f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29},
    {{-0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEnDeKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29},
    {{0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEnDeKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29},
    {{-0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEnDeKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29},
    {{0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEnDeKeys05[1] = {
    {{-0.54f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33},
    {{-0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEnDeKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33},
    {{0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEnDeKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33},
    {{-0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEnDeKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33},
    {{0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEnDeKeys10[1] = {
    {{-0.38f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37},
    {{-0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEnDeKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37},
    {{0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEnDeKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37},
    {{-0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEnDeKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37},
    {{0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEnDeKeys15[1] = {
    {{-0.1f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41},
    {{-0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEnDeKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41},
    {{0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEnDeKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41},
    {{-0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEnDeKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41},
    {{0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEnDeKeys20[1] = {
    {{0.09f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45},
    {{-0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEnDeKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45},
    {{0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEnDeKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45},
    {{-0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEnDeKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45},
    {{0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEnDeKeys25[1] = {
    {{0.3f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49},
    {{-0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEnDeKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49},
    {{0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEnDeKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49},
    {{-0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEnDeKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49},
    {{0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEnDeKeys30[1] = {
    {{0.5f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53},
    {{-0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEnDeKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53},
    {{0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEnDeKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53},
    {{-0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEnDeKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53},
    {{0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEnDeKeys35[1] = {
    {{0.68f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57},
    {{-0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEnDeKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57},
    {{0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEnDeKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57},
    {{-0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEnDeKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57},
    {{0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEnDeKeys40[1] = {
    {{0.81f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61},
    {{-0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEnDeKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61},
    {{0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEnDeKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61},
    {{-0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEnDeKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61},
    {{0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEnDeKeys45[1] = {
    {{0.96f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65},
    {{-0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEnDeKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65},
    {{0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEnDeKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65},
    {{-0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEnDeKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65},
    {{0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEnDeKeys50[1] = {
    {{-1.3f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17},
    {{-0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEnDeKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17},
    {{0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEnDeKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17},
    {{-0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEnDeKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17},
    {{0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEnDeKeys55[1] = {
    {{-1.13f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21},
    {{-0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEnDeKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21},
    {{0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEnDeKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21},
    {{-0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEnDeKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21},
    {{0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEnDeKeys60[1] = {
    {{1.13f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69},
    {{-0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEnDeKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69},
    {{0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEnDeKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69},
    {{-0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEnDeKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69},
    {{0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEnDeKeys65[1] = {
    {{1.3f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73},
    {{-0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEnDeKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73},
    {{0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEnDeKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73},
    {{-0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEnDeKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73},
    {{0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEnDeKeys70[1] = {
    {{-0.93f, 0.6f}},
};

static CurveKey sPlanet3TitleEnDeKeys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25},
    {{-0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleEnDeKeys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25},
    {{0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleEnDeKeys73[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25},
    {{-0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleEnDeKeys74[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25},
    {{0.11f, -0.14f}, 27, 1},
};

static CurveChannel sPlanet3TitleEnDeGlyph00[5] = {
    {1, 0, sPlanet3TitleEnDeKeys00},
    {4, 31, sPlanet3TitleEnDeKeys01},
    {4, 31, sPlanet3TitleEnDeKeys02},
    {4, 31, sPlanet3TitleEnDeKeys04},
    {4, 31, sPlanet3TitleEnDeKeys03},
};

static CurveChannel sPlanet3TitleEnDeGlyph01[5] = {
    {1, 0, sPlanet3TitleEnDeKeys05},
    {4, 35, sPlanet3TitleEnDeKeys06},
    {4, 35, sPlanet3TitleEnDeKeys07},
    {4, 35, sPlanet3TitleEnDeKeys09},
    {4, 35, sPlanet3TitleEnDeKeys08},
};

static CurveChannel sPlanet3TitleEnDeGlyph02[5] = {
    {1, 0, sPlanet3TitleEnDeKeys10},
    {4, 39, sPlanet3TitleEnDeKeys11},
    {4, 39, sPlanet3TitleEnDeKeys12},
    {4, 39, sPlanet3TitleEnDeKeys14},
    {4, 39, sPlanet3TitleEnDeKeys13},
};

static CurveChannel sPlanet3TitleEnDeGlyph03[5] = {
    {1, 0, sPlanet3TitleEnDeKeys15},
    {4, 43, sPlanet3TitleEnDeKeys16},
    {4, 43, sPlanet3TitleEnDeKeys17},
    {4, 43, sPlanet3TitleEnDeKeys19},
    {4, 43, sPlanet3TitleEnDeKeys18},
};

static CurveChannel sPlanet3TitleEnDeGlyph04[5] = {
    {1, 0, sPlanet3TitleEnDeKeys20},
    {4, 47, sPlanet3TitleEnDeKeys21},
    {4, 47, sPlanet3TitleEnDeKeys22},
    {4, 47, sPlanet3TitleEnDeKeys24},
    {4, 47, sPlanet3TitleEnDeKeys23},
};

static CurveChannel sPlanet3TitleEnDeGlyph05[5] = {
    {1, 0, sPlanet3TitleEnDeKeys25},
    {4, 51, sPlanet3TitleEnDeKeys26},
    {4, 51, sPlanet3TitleEnDeKeys27},
    {4, 51, sPlanet3TitleEnDeKeys29},
    {4, 51, sPlanet3TitleEnDeKeys28},
};

static CurveChannel sPlanet3TitleEnDeGlyph06[5] = {
    {1, 0, sPlanet3TitleEnDeKeys30},
    {4, 55, sPlanet3TitleEnDeKeys31},
    {4, 55, sPlanet3TitleEnDeKeys32},
    {4, 55, sPlanet3TitleEnDeKeys34},
    {4, 55, sPlanet3TitleEnDeKeys33},
};

static CurveChannel sPlanet3TitleEnDeGlyph07[5] = {
    {1, 0, sPlanet3TitleEnDeKeys35},
    {4, 59, sPlanet3TitleEnDeKeys36},
    {4, 59, sPlanet3TitleEnDeKeys37},
    {4, 59, sPlanet3TitleEnDeKeys39},
    {4, 59, sPlanet3TitleEnDeKeys38},
};

static CurveChannel sPlanet3TitleEnDeGlyph08[5] = {
    {1, 0, sPlanet3TitleEnDeKeys40},
    {4, 63, sPlanet3TitleEnDeKeys41},
    {4, 63, sPlanet3TitleEnDeKeys42},
    {4, 63, sPlanet3TitleEnDeKeys44},
    {4, 63, sPlanet3TitleEnDeKeys43},
};

static CurveChannel sPlanet3TitleEnDeGlyph09[5] = {
    {1, 0, sPlanet3TitleEnDeKeys45},
    {4, 67, sPlanet3TitleEnDeKeys46},
    {4, 67, sPlanet3TitleEnDeKeys47},
    {4, 67, sPlanet3TitleEnDeKeys49},
    {4, 67, sPlanet3TitleEnDeKeys48},
};

static CurveChannel sPlanet3TitleEnDeGlyph10[5] = {
    {1, 0, sPlanet3TitleEnDeKeys50},
    {4, 19, sPlanet3TitleEnDeKeys51},
    {4, 19, sPlanet3TitleEnDeKeys52},
    {4, 19, sPlanet3TitleEnDeKeys54},
    {4, 19, sPlanet3TitleEnDeKeys53},
};

static CurveChannel sPlanet3TitleEnDeGlyph11[5] = {
    {1, 0, sPlanet3TitleEnDeKeys55},
    {4, 23, sPlanet3TitleEnDeKeys56},
    {4, 23, sPlanet3TitleEnDeKeys57},
    {4, 23, sPlanet3TitleEnDeKeys59},
    {4, 23, sPlanet3TitleEnDeKeys58},
};

static CurveChannel sPlanet3TitleEnDeGlyph12[5] = {
    {1, 0, sPlanet3TitleEnDeKeys60},
    {4, 71, sPlanet3TitleEnDeKeys61},
    {4, 71, sPlanet3TitleEnDeKeys62},
    {4, 71, sPlanet3TitleEnDeKeys64},
    {4, 71, sPlanet3TitleEnDeKeys63},
};

static CurveChannel sPlanet3TitleEnDeGlyph13[5] = {
    {1, 0, sPlanet3TitleEnDeKeys65},
    {4, 75, sPlanet3TitleEnDeKeys66},
    {4, 75, sPlanet3TitleEnDeKeys67},
    {4, 75, sPlanet3TitleEnDeKeys69},
    {4, 75, sPlanet3TitleEnDeKeys68},
};

static CurveChannel sPlanet3TitleEnDeGlyph14[5] = {
    {1, 0, sPlanet3TitleEnDeKeys70},
    {4, 27, sPlanet3TitleEnDeKeys71},
    {4, 27, sPlanet3TitleEnDeKeys72},
    {4, 27, sPlanet3TitleEnDeKeys74},
    {4, 27, sPlanet3TitleEnDeKeys73},
};

static CurveKey sPlanet4TitleKeys00[1] = {
    {{-1.035f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleKeys05[1] = {
    {{-0.775f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleKeys10[1] = {
    {{-0.52f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleKeys15[1] = {
    {{-0.27f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleKeys20[1] = {
    {{0.01f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleKeys25[1] = {
    {{0.25f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleKeys30[1] = {
    {{0.5f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleKeys35[1] = {
    {{0.77f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleKeys40[1] = {
    {{1.035f, 0.6f}},
};

static CurveKey sPlanet4TitleKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, 0.4f}, 49},
    {{-0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet4TitleKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, 0.4f}, 49},
    {{0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet4TitleKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, -0.4f}, 49},
    {{-0.14f, -0.14f}, 51, 1},
};

static CurveKey sPlanet4TitleKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, -0.4f}, 49},
    {{0.14f, -0.14f}, 51, 1},
};

static CurveChannel sPlanet4TitleGlyph00[5] = {
    {1, 0, sPlanet4TitleKeys00},
    {4, 19, sPlanet4TitleKeys01},
    {4, 19, sPlanet4TitleKeys02},
    {4, 19, sPlanet4TitleKeys04},
    {4, 19, sPlanet4TitleKeys03},
};

static CurveChannel sPlanet4TitleGlyph01[5] = {
    {1, 0, sPlanet4TitleKeys05},
    {4, 23, sPlanet4TitleKeys06},
    {4, 23, sPlanet4TitleKeys07},
    {4, 23, sPlanet4TitleKeys09},
    {4, 23, sPlanet4TitleKeys08},
};

static CurveChannel sPlanet4TitleGlyph02[5] = {
    {1, 0, sPlanet4TitleKeys10},
    {4, 27, sPlanet4TitleKeys11},
    {4, 27, sPlanet4TitleKeys12},
    {4, 27, sPlanet4TitleKeys14},
    {4, 27, sPlanet4TitleKeys13},
};

static CurveChannel sPlanet4TitleGlyph03[5] = {
    {1, 0, sPlanet4TitleKeys15},
    {4, 31, sPlanet4TitleKeys16},
    {4, 31, sPlanet4TitleKeys17},
    {4, 31, sPlanet4TitleKeys19},
    {4, 31, sPlanet4TitleKeys18},
};

static CurveChannel sPlanet4TitleGlyph04[5] = {
    {1, 0, sPlanet4TitleKeys20},
    {4, 35, sPlanet4TitleKeys21},
    {4, 35, sPlanet4TitleKeys22},
    {4, 35, sPlanet4TitleKeys24},
    {4, 35, sPlanet4TitleKeys23},
};

static CurveChannel sPlanet4TitleGlyph05[5] = {
    {1, 0, sPlanet4TitleKeys25},
    {4, 39, sPlanet4TitleKeys26},
    {4, 39, sPlanet4TitleKeys27},
    {4, 39, sPlanet4TitleKeys29},
    {4, 39, sPlanet4TitleKeys28},
};

static CurveChannel sPlanet4TitleGlyph06[5] = {
    {1, 0, sPlanet4TitleKeys30},
    {4, 43, sPlanet4TitleKeys31},
    {4, 43, sPlanet4TitleKeys32},
    {4, 43, sPlanet4TitleKeys34},
    {4, 43, sPlanet4TitleKeys33},
};

static CurveChannel sPlanet4TitleGlyph07[5] = {
    {1, 0, sPlanet4TitleKeys35},
    {4, 47, sPlanet4TitleKeys36},
    {4, 47, sPlanet4TitleKeys37},
    {4, 47, sPlanet4TitleKeys39},
    {4, 47, sPlanet4TitleKeys38},
};

static CurveChannel sPlanet4TitleGlyph08[5] = {
    {1, 0, sPlanet4TitleKeys40},
    {4, 51, sPlanet4TitleKeys41},
    {4, 51, sPlanet4TitleKeys42},
    {4, 51, sPlanet4TitleKeys44},
    {4, 51, sPlanet4TitleKeys43},
};

static CurveKey sPlanet2TitleEnDeKeys00[1] = {
    {{-0.865f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25},
    {{-0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleEnDeKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25},
    {{0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleEnDeKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25},
    {{-0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleEnDeKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25},
    {{0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleEnDeKeys05[1] = {
    {{-0.665f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29},
    {{-0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEnDeKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29},
    {{0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEnDeKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29},
    {{-0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEnDeKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29},
    {{0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEnDeKeys10[1] = {
    {{-0.475f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33},
    {{-0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEnDeKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33},
    {{0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEnDeKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33},
    {{-0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEnDeKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33},
    {{0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEnDeKeys15[1] = {
    {{-0.31f, 0.6f, -0.02f}},
};

static CurveKey sPlanet2TitleEnDeKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37},
    {{-0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEnDeKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37},
    {{0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEnDeKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37},
    {{-0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEnDeKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37},
    {{0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEnDeKeys20[1] = {
    {{-0.055f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41},
    {{-0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEnDeKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41},
    {{0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEnDeKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41},
    {{-0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEnDeKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41},
    {{0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEnDeKeys25[1] = {
    {{0.11f, 0.6f, -0.01f}},
};

static CurveKey sPlanet2TitleEnDeKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45},
    {{-0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEnDeKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45},
    {{0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEnDeKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45},
    {{-0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEnDeKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45},
    {{0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEnDeKeys30[1] = {
    {{0.295f, 0.6f, -0.015f}},
};

static CurveKey sPlanet2TitleEnDeKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49},
    {{-0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEnDeKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49},
    {{0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEnDeKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49},
    {{-0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEnDeKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49},
    {{0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEnDeKeys35[1] = {
    {{0.485f, 0.6f, -0.03f}},
};

static CurveKey sPlanet2TitleEnDeKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53},
    {{-0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEnDeKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53},
    {{0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEnDeKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53},
    {{-0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEnDeKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53},
    {{0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEnDeKeys40[1] = {
    {{0.665f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57},
    {{-0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEnDeKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57},
    {{0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEnDeKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57},
    {{-0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEnDeKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57},
    {{0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEnDeKeys45[1] = {
    {{0.85f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61},
    {{-0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEnDeKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61},
    {{0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEnDeKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61},
    {{-0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEnDeKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61},
    {{0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEnDeKeys50[1] = {
    {{-1.24f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17},
    {{-0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEnDeKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17},
    {{0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEnDeKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17},
    {{-0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEnDeKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17},
    {{0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEnDeKeys55[1] = {
    {{1.045f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65},
    {{-0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEnDeKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65},
    {{0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEnDeKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65},
    {{-0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEnDeKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65},
    {{0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEnDeKeys60[1] = {
    {{1.24f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69},
    {{-0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEnDeKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69},
    {{0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEnDeKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69},
    {{-0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEnDeKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69},
    {{0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEnDeKeys65[1] = {
    {{-1.06f, 0.6f}},
};

static CurveKey sPlanet2TitleEnDeKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21},
    {{-0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleEnDeKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21},
    {{0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleEnDeKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21},
    {{-0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleEnDeKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21},
    {{0.11f, -0.14f}, 23, 1},
};

static CurveChannel sPlanet2TitleEnDeGlyph00[5] = {
    {1, 0, sPlanet2TitleEnDeKeys00},
    {4, 27, sPlanet2TitleEnDeKeys01},
    {4, 27, sPlanet2TitleEnDeKeys02},
    {4, 27, sPlanet2TitleEnDeKeys04},
    {4, 27, sPlanet2TitleEnDeKeys03},
};

static CurveChannel sPlanet2TitleEnDeGlyph01[5] = {
    {1, 0, sPlanet2TitleEnDeKeys05},
    {4, 31, sPlanet2TitleEnDeKeys06},
    {4, 31, sPlanet2TitleEnDeKeys07},
    {4, 31, sPlanet2TitleEnDeKeys09},
    {4, 31, sPlanet2TitleEnDeKeys08},
};

static CurveChannel sPlanet2TitleEnDeGlyph02[5] = {
    {1, 0, sPlanet2TitleEnDeKeys10},
    {4, 35, sPlanet2TitleEnDeKeys11},
    {4, 35, sPlanet2TitleEnDeKeys12},
    {4, 35, sPlanet2TitleEnDeKeys14},
    {4, 35, sPlanet2TitleEnDeKeys13},
};

static CurveChannel sPlanet2TitleEnDeGlyph03[5] = {
    {1, 0, sPlanet2TitleEnDeKeys15},
    {4, 39, sPlanet2TitleEnDeKeys16},
    {4, 39, sPlanet2TitleEnDeKeys17},
    {4, 39, sPlanet2TitleEnDeKeys19},
    {4, 39, sPlanet2TitleEnDeKeys18},
};

static CurveChannel sPlanet2TitleEnDeGlyph04[5] = {
    {1, 0, sPlanet2TitleEnDeKeys20},
    {4, 43, sPlanet2TitleEnDeKeys21},
    {4, 43, sPlanet2TitleEnDeKeys22},
    {4, 43, sPlanet2TitleEnDeKeys24},
    {4, 43, sPlanet2TitleEnDeKeys23},
};

static CurveChannel sPlanet2TitleEnDeGlyph05[5] = {
    {1, 0, sPlanet2TitleEnDeKeys25},
    {4, 47, sPlanet2TitleEnDeKeys26},
    {4, 47, sPlanet2TitleEnDeKeys27},
    {4, 47, sPlanet2TitleEnDeKeys29},
    {4, 47, sPlanet2TitleEnDeKeys28},
};

static CurveChannel sPlanet2TitleEnDeGlyph06[5] = {
    {1, 0, sPlanet2TitleEnDeKeys30},
    {4, 51, sPlanet2TitleEnDeKeys31},
    {4, 51, sPlanet2TitleEnDeKeys32},
    {4, 51, sPlanet2TitleEnDeKeys34},
    {4, 51, sPlanet2TitleEnDeKeys33},
};

static CurveChannel sPlanet2TitleEnDeGlyph07[5] = {
    {1, 0, sPlanet2TitleEnDeKeys35},
    {4, 55, sPlanet2TitleEnDeKeys36},
    {4, 55, sPlanet2TitleEnDeKeys37},
    {4, 55, sPlanet2TitleEnDeKeys39},
    {4, 55, sPlanet2TitleEnDeKeys38},
};

static CurveChannel sPlanet2TitleEnDeGlyph08[5] = {
    {1, 0, sPlanet2TitleEnDeKeys40},
    {4, 59, sPlanet2TitleEnDeKeys41},
    {4, 59, sPlanet2TitleEnDeKeys42},
    {4, 59, sPlanet2TitleEnDeKeys44},
    {4, 59, sPlanet2TitleEnDeKeys43},
};

static CurveChannel sPlanet2TitleEnDeGlyph09[5] = {
    {1, 0, sPlanet2TitleEnDeKeys45},
    {4, 63, sPlanet2TitleEnDeKeys46},
    {4, 63, sPlanet2TitleEnDeKeys47},
    {4, 63, sPlanet2TitleEnDeKeys49},
    {4, 63, sPlanet2TitleEnDeKeys48},
};

static CurveChannel sPlanet2TitleEnDeGlyph10[5] = {
    {1, 0, sPlanet2TitleEnDeKeys50},
    {4, 19, sPlanet2TitleEnDeKeys51},
    {4, 19, sPlanet2TitleEnDeKeys52},
    {4, 19, sPlanet2TitleEnDeKeys54},
    {4, 19, sPlanet2TitleEnDeKeys53},
};

static CurveChannel sPlanet2TitleEnDeGlyph11[5] = {
    {1, 0, sPlanet2TitleEnDeKeys55},
    {4, 67, sPlanet2TitleEnDeKeys56},
    {4, 67, sPlanet2TitleEnDeKeys57},
    {4, 67, sPlanet2TitleEnDeKeys59},
    {4, 67, sPlanet2TitleEnDeKeys58},
};

static CurveChannel sPlanet2TitleEnDeGlyph12[5] = {
    {1, 0, sPlanet2TitleEnDeKeys60},
    {4, 71, sPlanet2TitleEnDeKeys61},
    {4, 71, sPlanet2TitleEnDeKeys62},
    {4, 71, sPlanet2TitleEnDeKeys64},
    {4, 71, sPlanet2TitleEnDeKeys63},
};

static CurveChannel sPlanet2TitleEnDeGlyph13[5] = {
    {1, 0, sPlanet2TitleEnDeKeys65},
    {4, 23, sPlanet2TitleEnDeKeys66},
    {4, 23, sPlanet2TitleEnDeKeys67},
    {4, 23, sPlanet2TitleEnDeKeys69},
    {4, 23, sPlanet2TitleEnDeKeys68},
};

static CurveKey sPlanet1TitleEsKeys00[1] = {
    {{-0.73f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29},
    {{-0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEsKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29},
    {{0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEsKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29},
    {{-0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEsKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29},
    {{0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleEsKeys05[1] = {
    {{-0.54f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33},
    {{-0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEsKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33},
    {{0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEsKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33},
    {{-0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEsKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33},
    {{0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleEsKeys10[1] = {
    {{-0.38f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37},
    {{-0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEsKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37},
    {{0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEsKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37},
    {{-0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEsKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37},
    {{0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleEsKeys15[1] = {
    {{-0.215f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41},
    {{-0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEsKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41},
    {{0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEsKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41},
    {{-0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEsKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41},
    {{0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleEsKeys20[1] = {
    {{0.015f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45},
    {{-0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEsKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45},
    {{0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEsKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45},
    {{-0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEsKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45},
    {{0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleEsKeys25[1] = {
    {{0.21f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49},
    {{-0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEsKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49},
    {{0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEsKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49},
    {{-0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEsKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49},
    {{0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleEsKeys30[1] = {
    {{0.39f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53},
    {{-0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEsKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53},
    {{0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEsKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53},
    {{-0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEsKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53},
    {{0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleEsKeys35[1] = {
    {{0.565f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57},
    {{-0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEsKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57},
    {{0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEsKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57},
    {{-0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEsKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57},
    {{0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleEsKeys40[1] = {
    {{0.725f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61},
    {{-0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEsKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61},
    {{0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEsKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61},
    {{-0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEsKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61},
    {{0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleEsKeys45[1] = {
    {{0.905f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65},
    {{-0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEsKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65},
    {{0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEsKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65},
    {{-0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEsKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65},
    {{0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleEsKeys50[1] = {
    {{-1.3f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17},
    {{-0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEsKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17},
    {{0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEsKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17},
    {{-0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEsKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17},
    {{0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleEsKeys55[1] = {
    {{-1.13f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21},
    {{-0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleEsKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21},
    {{0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleEsKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21},
    {{-0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleEsKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21},
    {{0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleEsKeys60[1] = {
    {{1.1f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69},
    {{-0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEsKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69},
    {{0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEsKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69},
    {{-0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEsKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69},
    {{0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleEsKeys65[1] = {
    {{1.3f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73},
    {{-0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleEsKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73},
    {{0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleEsKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73},
    {{-0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleEsKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73},
    {{0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleEsKeys70[1] = {
    {{-0.93f, 0.6f}},
};

static CurveKey sPlanet1TitleEsKeys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25},
    {{-0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleEsKeys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25},
    {{0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleEsKeys73[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25},
    {{-0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleEsKeys74[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25},
    {{0.11f, -0.14f}, 27, 1},
};

static CurveChannel sPlanet1TitleEsGlyph00[5] = {
    {1, 0, sPlanet1TitleEsKeys00},
    {4, 31, sPlanet1TitleEsKeys01},
    {4, 31, sPlanet1TitleEsKeys02},
    {4, 31, sPlanet1TitleEsKeys04},
    {4, 31, sPlanet1TitleEsKeys03},
};

static CurveChannel sPlanet1TitleEsGlyph01[5] = {
    {1, 0, sPlanet1TitleEsKeys05},
    {4, 35, sPlanet1TitleEsKeys06},
    {4, 35, sPlanet1TitleEsKeys07},
    {4, 35, sPlanet1TitleEsKeys09},
    {4, 35, sPlanet1TitleEsKeys08},
};

static CurveChannel sPlanet1TitleEsGlyph02[5] = {
    {1, 0, sPlanet1TitleEsKeys10},
    {4, 39, sPlanet1TitleEsKeys11},
    {4, 39, sPlanet1TitleEsKeys12},
    {4, 39, sPlanet1TitleEsKeys14},
    {4, 39, sPlanet1TitleEsKeys13},
};

static CurveChannel sPlanet1TitleEsGlyph03[5] = {
    {1, 0, sPlanet1TitleEsKeys15},
    {4, 43, sPlanet1TitleEsKeys16},
    {4, 43, sPlanet1TitleEsKeys17},
    {4, 43, sPlanet1TitleEsKeys19},
    {4, 43, sPlanet1TitleEsKeys18},
};

static CurveChannel sPlanet1TitleEsGlyph04[5] = {
    {1, 0, sPlanet1TitleEsKeys20},
    {4, 47, sPlanet1TitleEsKeys21},
    {4, 47, sPlanet1TitleEsKeys22},
    {4, 47, sPlanet1TitleEsKeys24},
    {4, 47, sPlanet1TitleEsKeys23},
};

static CurveChannel sPlanet1TitleEsGlyph05[5] = {
    {1, 0, sPlanet1TitleEsKeys25},
    {4, 51, sPlanet1TitleEsKeys26},
    {4, 51, sPlanet1TitleEsKeys27},
    {4, 51, sPlanet1TitleEsKeys29},
    {4, 51, sPlanet1TitleEsKeys28},
};

static CurveChannel sPlanet1TitleEsGlyph06[5] = {
    {1, 0, sPlanet1TitleEsKeys30},
    {4, 55, sPlanet1TitleEsKeys31},
    {4, 55, sPlanet1TitleEsKeys32},
    {4, 55, sPlanet1TitleEsKeys34},
    {4, 55, sPlanet1TitleEsKeys33},
};

static CurveChannel sPlanet1TitleEsGlyph07[5] = {
    {1, 0, sPlanet1TitleEsKeys35},
    {4, 59, sPlanet1TitleEsKeys36},
    {4, 59, sPlanet1TitleEsKeys37},
    {4, 59, sPlanet1TitleEsKeys39},
    {4, 59, sPlanet1TitleEsKeys38},
};

static CurveChannel sPlanet1TitleEsGlyph08[5] = {
    {1, 0, sPlanet1TitleEsKeys40},
    {4, 63, sPlanet1TitleEsKeys41},
    {4, 63, sPlanet1TitleEsKeys42},
    {4, 63, sPlanet1TitleEsKeys44},
    {4, 63, sPlanet1TitleEsKeys43},
};

static CurveChannel sPlanet1TitleEsGlyph09[5] = {
    {1, 0, sPlanet1TitleEsKeys45},
    {4, 67, sPlanet1TitleEsKeys46},
    {4, 67, sPlanet1TitleEsKeys47},
    {4, 67, sPlanet1TitleEsKeys49},
    {4, 67, sPlanet1TitleEsKeys48},
};

static CurveChannel sPlanet1TitleEsGlyph10[5] = {
    {1, 0, sPlanet1TitleEsKeys50},
    {4, 19, sPlanet1TitleEsKeys51},
    {4, 19, sPlanet1TitleEsKeys52},
    {4, 19, sPlanet1TitleEsKeys54},
    {4, 19, sPlanet1TitleEsKeys53},
};

static CurveChannel sPlanet1TitleEsGlyph11[5] = {
    {1, 0, sPlanet1TitleEsKeys55},
    {4, 23, sPlanet1TitleEsKeys56},
    {4, 23, sPlanet1TitleEsKeys57},
    {4, 23, sPlanet1TitleEsKeys59},
    {4, 23, sPlanet1TitleEsKeys58},
};

static CurveChannel sPlanet1TitleEsGlyph12[5] = {
    {1, 0, sPlanet1TitleEsKeys60},
    {4, 71, sPlanet1TitleEsKeys61},
    {4, 71, sPlanet1TitleEsKeys62},
    {4, 71, sPlanet1TitleEsKeys64},
    {4, 71, sPlanet1TitleEsKeys63},
};

static CurveChannel sPlanet1TitleEsGlyph13[5] = {
    {1, 0, sPlanet1TitleEsKeys65},
    {4, 75, sPlanet1TitleEsKeys66},
    {4, 75, sPlanet1TitleEsKeys67},
    {4, 75, sPlanet1TitleEsKeys69},
    {4, 75, sPlanet1TitleEsKeys68},
};

static CurveChannel sPlanet1TitleEsGlyph14[5] = {
    {1, 0, sPlanet1TitleEsKeys70},
    {4, 27, sPlanet1TitleEsKeys71},
    {4, 27, sPlanet1TitleEsKeys72},
    {4, 27, sPlanet1TitleEsKeys74},
    {4, 27, sPlanet1TitleEsKeys73},
};

static CurveKey sPlanet3TitleEsKeys00[1] = {
    {{-0.745f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.3f, 0.4f}, 29},
    {{-0.1f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEsKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.3f, 0.4f}, 29},
    {{0.1f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEsKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.3f, -0.4f}, 29},
    {{-0.1f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEsKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.3f, -0.4f}, 29},
    {{0.1f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleEsKeys05[1] = {
    {{-0.57f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.3f, 0.4f}, 33},
    {{-0.1f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEsKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.3f, 0.4f}, 33},
    {{0.1f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEsKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.3f, -0.4f}, 33},
    {{-0.1f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEsKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.3f, -0.4f}, 33},
    {{0.1f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleEsKeys10[1] = {
    {{-0.415f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.3f, 0.4f}, 37},
    {{-0.1f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEsKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, 0.4f}, 37},
    {{0.1f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEsKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.3f, -0.4f}, 37},
    {{-0.1f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEsKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, -0.4f}, 37},
    {{0.1f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleEsKeys15[1] = {
    {{-0.265f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, 0.4f}, 41},
    {{-0.1f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEsKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, 0.4f}, 41},
    {{0.1f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEsKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, -0.4f}, 41},
    {{-0.1f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEsKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, -0.4f}, 41},
    {{0.1f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleEsKeys20[1] = {
    {{-0.01f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, 0.4f}, 45},
    {{-0.1f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEsKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, 0.4f}, 45},
    {{0.1f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEsKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, -0.4f}, 45},
    {{-0.1f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEsKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, -0.4f}, 45},
    {{0.1f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleEsKeys25[1] = {
    {{0.165f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, 0.4f}, 49},
    {{-0.1f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEsKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, 0.4f}, 49},
    {{0.1f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEsKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, -0.4f}, 49},
    {{-0.1f, -0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEsKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, -0.4f}, 49},
    {{0.1f, -0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleEsKeys30[1] = {
    {{0.35f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, 0.4f}, 53},
    {{-0.1f, 0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEsKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, 0.4f}, 53},
    {{0.1f, 0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEsKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, -0.4f}, 53},
    {{-0.1f, -0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEsKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, -0.4f}, 53},
    {{0.1f, -0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleEsKeys35[1] = {
    {{0.53f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, 0.4f}, 57},
    {{-0.1f, 0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEsKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, 0.4f}, 57},
    {{0.1f, 0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEsKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, -0.4f}, 57},
    {{-0.1f, -0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEsKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, -0.4f}, 57},
    {{0.1f, -0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleEsKeys40[1] = {
    {{0.695f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, 0.4f}, 61},
    {{-0.1f, 0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEsKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, 0.4f}, 61},
    {{0.1f, 0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEsKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, -0.4f}, 61},
    {{-0.1f, -0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEsKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, -0.4f}, 61},
    {{0.1f, -0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleEsKeys45[1] = {
    {{0.81f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, 0.4f}, 65},
    {{-0.1f, 0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEsKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, 0.4f}, 65},
    {{0.1f, 0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEsKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, -0.4f}, 65},
    {{-0.1f, -0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEsKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, -0.4f}, 65},
    {{0.1f, -0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleEsKeys50[1] = {
    {{-1.27f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, 0.4f}, 17},
    {{-0.1f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEsKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, 0.4f}, 17},
    {{0.1f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEsKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, -0.4f}, 17},
    {{-0.1f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEsKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, -0.4f}, 17},
    {{0.1f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleEsKeys55[1] = {
    {{-1.11f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, 0.4f}, 21},
    {{-0.1f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEsKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, 0.4f}, 21},
    {{0.1f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEsKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, -0.4f}, 21},
    {{-0.1f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEsKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, -0.4f}, 21},
    {{0.1f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleEsKeys60[1] = {
    {{0.95f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, 0.4f}, 69},
    {{-0.1f, 0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEsKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, 0.4f}, 69},
    {{0.1f, 0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEsKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, -0.4f}, 69},
    {{-0.1f, -0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEsKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, -0.4f}, 69},
    {{0.1f, -0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleEsKeys65[1] = {
    {{1.11f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, 0.4f}, 73},
    {{-0.1f, 0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEsKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, 0.4f}, 73},
    {{0.1f, 0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEsKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, -0.4f}, 73},
    {{-0.1f, -0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEsKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, -0.4f}, 73},
    {{0.1f, -0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleEsKeys70[1] = {
    {{-0.93f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.3f, 0.4f}, 25},
    {{-0.1f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleEsKeys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.3f, 0.4f}, 25},
    {{0.1f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleEsKeys73[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.3f, -0.4f}, 25},
    {{-0.1f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleEsKeys74[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.3f, -0.4f}, 25},
    {{0.1f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleEsKeys75[1] = {
    {{1.27f, 0.6f}},
};

static CurveKey sPlanet3TitleEsKeys76[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, 0.4f}, 77},
    {{-0.1f, 0.14f}, 79, 1},
};

static CurveKey sPlanet3TitleEsKeys77[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, 0.4f}, 77},
    {{0.1f, 0.14f}, 79, 1},
};

static CurveKey sPlanet3TitleEsKeys78[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, -0.4f}, 77},
    {{-0.1f, -0.14f}, 79, 1},
};

static CurveKey sPlanet3TitleEsKeys79[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, -0.4f}, 77},
    {{0.1f, -0.14f}, 79, 1},
};

static CurveChannel sPlanet3TitleEsGlyph00[5] = {
    {1, 0, sPlanet3TitleEsKeys00},
    {4, 31, sPlanet3TitleEsKeys01},
    {4, 31, sPlanet3TitleEsKeys02},
    {4, 31, sPlanet3TitleEsKeys04},
    {4, 31, sPlanet3TitleEsKeys03},
};

static CurveChannel sPlanet3TitleEsGlyph01[5] = {
    {1, 0, sPlanet3TitleEsKeys05},
    {4, 35, sPlanet3TitleEsKeys06},
    {4, 35, sPlanet3TitleEsKeys07},
    {4, 35, sPlanet3TitleEsKeys09},
    {4, 35, sPlanet3TitleEsKeys08},
};

static CurveChannel sPlanet3TitleEsGlyph02[5] = {
    {1, 0, sPlanet3TitleEsKeys10},
    {4, 39, sPlanet3TitleEsKeys11},
    {4, 39, sPlanet3TitleEsKeys12},
    {4, 39, sPlanet3TitleEsKeys14},
    {4, 39, sPlanet3TitleEsKeys13},
};

static CurveChannel sPlanet3TitleEsGlyph03[5] = {
    {1, 0, sPlanet3TitleEsKeys15},
    {4, 43, sPlanet3TitleEsKeys16},
    {4, 43, sPlanet3TitleEsKeys17},
    {4, 43, sPlanet3TitleEsKeys19},
    {4, 43, sPlanet3TitleEsKeys18},
};

static CurveChannel sPlanet3TitleEsGlyph04[5] = {
    {1, 0, sPlanet3TitleEsKeys20},
    {4, 47, sPlanet3TitleEsKeys21},
    {4, 47, sPlanet3TitleEsKeys22},
    {4, 47, sPlanet3TitleEsKeys24},
    {4, 47, sPlanet3TitleEsKeys23},
};

static CurveChannel sPlanet3TitleEsGlyph05[5] = {
    {1, 0, sPlanet3TitleEsKeys25},
    {4, 51, sPlanet3TitleEsKeys26},
    {4, 51, sPlanet3TitleEsKeys27},
    {4, 51, sPlanet3TitleEsKeys29},
    {4, 51, sPlanet3TitleEsKeys28},
};

static CurveChannel sPlanet3TitleEsGlyph06[5] = {
    {1, 0, sPlanet3TitleEsKeys30},
    {4, 55, sPlanet3TitleEsKeys31},
    {4, 55, sPlanet3TitleEsKeys32},
    {4, 55, sPlanet3TitleEsKeys34},
    {4, 55, sPlanet3TitleEsKeys33},
};

static CurveChannel sPlanet3TitleEsGlyph07[5] = {
    {1, 0, sPlanet3TitleEsKeys35},
    {4, 59, sPlanet3TitleEsKeys36},
    {4, 59, sPlanet3TitleEsKeys37},
    {4, 59, sPlanet3TitleEsKeys39},
    {4, 59, sPlanet3TitleEsKeys38},
};

static CurveChannel sPlanet3TitleEsGlyph08[5] = {
    {1, 0, sPlanet3TitleEsKeys40},
    {4, 63, sPlanet3TitleEsKeys41},
    {4, 63, sPlanet3TitleEsKeys42},
    {4, 63, sPlanet3TitleEsKeys44},
    {4, 63, sPlanet3TitleEsKeys43},
};

static CurveChannel sPlanet3TitleEsGlyph09[5] = {
    {1, 0, sPlanet3TitleEsKeys45},
    {4, 67, sPlanet3TitleEsKeys46},
    {4, 67, sPlanet3TitleEsKeys47},
    {4, 67, sPlanet3TitleEsKeys49},
    {4, 67, sPlanet3TitleEsKeys48},
};

static CurveChannel sPlanet3TitleEsGlyph10[5] = {
    {1, 0, sPlanet3TitleEsKeys50},
    {4, 19, sPlanet3TitleEsKeys51},
    {4, 19, sPlanet3TitleEsKeys52},
    {4, 19, sPlanet3TitleEsKeys54},
    {4, 19, sPlanet3TitleEsKeys53},
};

static CurveChannel sPlanet3TitleEsGlyph11[5] = {
    {1, 0, sPlanet3TitleEsKeys55},
    {4, 23, sPlanet3TitleEsKeys56},
    {4, 23, sPlanet3TitleEsKeys57},
    {4, 23, sPlanet3TitleEsKeys59},
    {4, 23, sPlanet3TitleEsKeys58},
};

static CurveChannel sPlanet3TitleEsGlyph12[5] = {
    {1, 0, sPlanet3TitleEsKeys60},
    {4, 71, sPlanet3TitleEsKeys61},
    {4, 71, sPlanet3TitleEsKeys62},
    {4, 71, sPlanet3TitleEsKeys64},
    {4, 71, sPlanet3TitleEsKeys63},
};

static CurveChannel sPlanet3TitleEsGlyph13[5] = {
    {1, 0, sPlanet3TitleEsKeys65},
    {4, 75, sPlanet3TitleEsKeys66},
    {4, 75, sPlanet3TitleEsKeys67},
    {4, 75, sPlanet3TitleEsKeys69},
    {4, 75, sPlanet3TitleEsKeys68},
};

static CurveChannel sPlanet3TitleEsGlyph14[5] = {
    {1, 0, sPlanet3TitleEsKeys70},
    {4, 27, sPlanet3TitleEsKeys71},
    {4, 27, sPlanet3TitleEsKeys72},
    {4, 27, sPlanet3TitleEsKeys74},
    {4, 27, sPlanet3TitleEsKeys73},
};

static CurveChannel sPlanet3TitleEsGlyph15[5] = {
    {1, 0, sPlanet3TitleEsKeys75},
    {4, 79, sPlanet3TitleEsKeys76},
    {4, 79, sPlanet3TitleEsKeys77},
    {4, 79, sPlanet3TitleEsKeys79},
    {4, 79, sPlanet3TitleEsKeys78},
};

static CurveKey sPlanet2TitleEsKeys00[1] = {
    {{-0.73f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29},
    {{-0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEsKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29},
    {{0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEsKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29},
    {{-0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEsKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29},
    {{0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleEsKeys05[1] = {
    {{-0.54f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33},
    {{-0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEsKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33},
    {{0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEsKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33},
    {{-0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEsKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33},
    {{0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleEsKeys10[1] = {
    {{-0.38f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37},
    {{-0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEsKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37},
    {{0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEsKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37},
    {{-0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEsKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37},
    {{0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleEsKeys15[1] = {
    {{-0.215f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41},
    {{-0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEsKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41},
    {{0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEsKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41},
    {{-0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEsKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41},
    {{0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleEsKeys20[1] = {
    {{0.015f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45},
    {{-0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEsKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45},
    {{0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEsKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45},
    {{-0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEsKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45},
    {{0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleEsKeys25[1] = {
    {{0.18f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49},
    {{-0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEsKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49},
    {{0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEsKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49},
    {{-0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEsKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49},
    {{0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleEsKeys30[1] = {
    {{0.36f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53},
    {{-0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEsKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53},
    {{0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEsKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53},
    {{-0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEsKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53},
    {{0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleEsKeys35[1] = {
    {{0.545f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57},
    {{-0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEsKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57},
    {{0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEsKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57},
    {{-0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEsKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57},
    {{0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleEsKeys40[1] = {
    {{0.725f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61},
    {{-0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEsKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61},
    {{0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEsKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61},
    {{-0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEsKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61},
    {{0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleEsKeys45[1] = {
    {{0.905f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65},
    {{-0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEsKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65},
    {{0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEsKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65},
    {{-0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEsKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65},
    {{0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleEsKeys50[1] = {
    {{-1.3f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17},
    {{-0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEsKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17},
    {{0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEsKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17},
    {{-0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEsKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17},
    {{0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleEsKeys55[1] = {
    {{-1.13f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21},
    {{-0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleEsKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21},
    {{0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleEsKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21},
    {{-0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleEsKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21},
    {{0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleEsKeys60[1] = {
    {{1.1f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69},
    {{-0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEsKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69},
    {{0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEsKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69},
    {{-0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEsKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69},
    {{0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleEsKeys65[1] = {
    {{1.3f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73},
    {{-0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleEsKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73},
    {{0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleEsKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73},
    {{-0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleEsKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73},
    {{0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleEsKeys70[1] = {
    {{-0.93f, 0.6f}},
};

static CurveKey sPlanet2TitleEsKeys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25},
    {{-0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleEsKeys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25},
    {{0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleEsKeys73[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25},
    {{-0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleEsKeys74[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25},
    {{0.11f, -0.14f}, 27, 1},
};

static CurveChannel sPlanet2TitleEsGlyph00[5] = {
    {1, 0, sPlanet2TitleEsKeys00},
    {4, 31, sPlanet2TitleEsKeys01},
    {4, 31, sPlanet2TitleEsKeys02},
    {4, 31, sPlanet2TitleEsKeys04},
    {4, 31, sPlanet2TitleEsKeys03},
};

static CurveChannel sPlanet2TitleEsGlyph01[5] = {
    {1, 0, sPlanet2TitleEsKeys05},
    {4, 35, sPlanet2TitleEsKeys06},
    {4, 35, sPlanet2TitleEsKeys07},
    {4, 35, sPlanet2TitleEsKeys09},
    {4, 35, sPlanet2TitleEsKeys08},
};

static CurveChannel sPlanet2TitleEsGlyph02[5] = {
    {1, 0, sPlanet2TitleEsKeys10},
    {4, 39, sPlanet2TitleEsKeys11},
    {4, 39, sPlanet2TitleEsKeys12},
    {4, 39, sPlanet2TitleEsKeys14},
    {4, 39, sPlanet2TitleEsKeys13},
};

static CurveChannel sPlanet2TitleEsGlyph03[5] = {
    {1, 0, sPlanet2TitleEsKeys15},
    {4, 43, sPlanet2TitleEsKeys16},
    {4, 43, sPlanet2TitleEsKeys17},
    {4, 43, sPlanet2TitleEsKeys19},
    {4, 43, sPlanet2TitleEsKeys18},
};

static CurveChannel sPlanet2TitleEsGlyph04[5] = {
    {1, 0, sPlanet2TitleEsKeys20},
    {4, 47, sPlanet2TitleEsKeys21},
    {4, 47, sPlanet2TitleEsKeys22},
    {4, 47, sPlanet2TitleEsKeys24},
    {4, 47, sPlanet2TitleEsKeys23},
};

static CurveChannel sPlanet2TitleEsGlyph05[5] = {
    {1, 0, sPlanet2TitleEsKeys25},
    {4, 51, sPlanet2TitleEsKeys26},
    {4, 51, sPlanet2TitleEsKeys27},
    {4, 51, sPlanet2TitleEsKeys29},
    {4, 51, sPlanet2TitleEsKeys28},
};

static CurveChannel sPlanet2TitleEsGlyph06[5] = {
    {1, 0, sPlanet2TitleEsKeys30},
    {4, 55, sPlanet2TitleEsKeys31},
    {4, 55, sPlanet2TitleEsKeys32},
    {4, 55, sPlanet2TitleEsKeys34},
    {4, 55, sPlanet2TitleEsKeys33},
};

static CurveChannel sPlanet2TitleEsGlyph07[5] = {
    {1, 0, sPlanet2TitleEsKeys35},
    {4, 59, sPlanet2TitleEsKeys36},
    {4, 59, sPlanet2TitleEsKeys37},
    {4, 59, sPlanet2TitleEsKeys39},
    {4, 59, sPlanet2TitleEsKeys38},
};

static CurveChannel sPlanet2TitleEsGlyph08[5] = {
    {1, 0, sPlanet2TitleEsKeys40},
    {4, 63, sPlanet2TitleEsKeys41},
    {4, 63, sPlanet2TitleEsKeys42},
    {4, 63, sPlanet2TitleEsKeys44},
    {4, 63, sPlanet2TitleEsKeys43},
};

static CurveChannel sPlanet2TitleEsGlyph09[5] = {
    {1, 0, sPlanet2TitleEsKeys45},
    {4, 67, sPlanet2TitleEsKeys46},
    {4, 67, sPlanet2TitleEsKeys47},
    {4, 67, sPlanet2TitleEsKeys49},
    {4, 67, sPlanet2TitleEsKeys48},
};

static CurveChannel sPlanet2TitleEsGlyph10[5] = {
    {1, 0, sPlanet2TitleEsKeys50},
    {4, 19, sPlanet2TitleEsKeys51},
    {4, 19, sPlanet2TitleEsKeys52},
    {4, 19, sPlanet2TitleEsKeys54},
    {4, 19, sPlanet2TitleEsKeys53},
};

static CurveChannel sPlanet2TitleEsGlyph11[5] = {
    {1, 0, sPlanet2TitleEsKeys55},
    {4, 23, sPlanet2TitleEsKeys56},
    {4, 23, sPlanet2TitleEsKeys57},
    {4, 23, sPlanet2TitleEsKeys59},
    {4, 23, sPlanet2TitleEsKeys58},
};

static CurveChannel sPlanet2TitleEsGlyph12[5] = {
    {1, 0, sPlanet2TitleEsKeys60},
    {4, 71, sPlanet2TitleEsKeys61},
    {4, 71, sPlanet2TitleEsKeys62},
    {4, 71, sPlanet2TitleEsKeys64},
    {4, 71, sPlanet2TitleEsKeys63},
};

static CurveChannel sPlanet2TitleEsGlyph13[5] = {
    {1, 0, sPlanet2TitleEsKeys65},
    {4, 75, sPlanet2TitleEsKeys66},
    {4, 75, sPlanet2TitleEsKeys67},
    {4, 75, sPlanet2TitleEsKeys69},
    {4, 75, sPlanet2TitleEsKeys68},
};

static CurveChannel sPlanet2TitleEsGlyph14[5] = {
    {1, 0, sPlanet2TitleEsKeys70},
    {4, 27, sPlanet2TitleEsKeys71},
    {4, 27, sPlanet2TitleEsKeys72},
    {4, 27, sPlanet2TitleEsKeys74},
    {4, 27, sPlanet2TitleEsKeys73},
};

static CurveKey sPlanet1TitleFrKeys00[1] = {
    {{-0.92f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleFrKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleFrKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleFrKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleFrKeys05[1] = {
    {{-0.65f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleFrKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleFrKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleFrKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleFrKeys10[1] = {
    {{-0.39f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleFrKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleFrKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleFrKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleFrKeys15[1] = {
    {{-0.14f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleFrKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleFrKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleFrKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleFrKeys20[1] = {
    {{0.1f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleFrKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleFrKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleFrKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleFrKeys25[1] = {
    {{0.355f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleFrKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleFrKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleFrKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleFrKeys30[1] = {
    {{0.63f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleFrKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleFrKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleFrKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleFrKeys35[1] = {
    {{0.9f, 0.6f}},
};

static CurveKey sPlanet1TitleFrKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleFrKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleFrKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleFrKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveChannel sPlanet1TitleFrGlyph00[5] = {
    {1, 0, sPlanet1TitleFrKeys00},
    {4, 19, sPlanet1TitleFrKeys01},
    {4, 19, sPlanet1TitleFrKeys02},
    {4, 19, sPlanet1TitleFrKeys04},
    {4, 19, sPlanet1TitleFrKeys03},
};

static CurveChannel sPlanet1TitleFrGlyph01[5] = {
    {1, 0, sPlanet1TitleFrKeys05},
    {4, 23, sPlanet1TitleFrKeys06},
    {4, 23, sPlanet1TitleFrKeys07},
    {4, 23, sPlanet1TitleFrKeys09},
    {4, 23, sPlanet1TitleFrKeys08},
};

static CurveChannel sPlanet1TitleFrGlyph02[5] = {
    {1, 0, sPlanet1TitleFrKeys10},
    {4, 27, sPlanet1TitleFrKeys11},
    {4, 27, sPlanet1TitleFrKeys12},
    {4, 27, sPlanet1TitleFrKeys14},
    {4, 27, sPlanet1TitleFrKeys13},
};

static CurveChannel sPlanet1TitleFrGlyph03[5] = {
    {1, 0, sPlanet1TitleFrKeys15},
    {4, 31, sPlanet1TitleFrKeys16},
    {4, 31, sPlanet1TitleFrKeys17},
    {4, 31, sPlanet1TitleFrKeys19},
    {4, 31, sPlanet1TitleFrKeys18},
};

static CurveChannel sPlanet1TitleFrGlyph04[5] = {
    {1, 0, sPlanet1TitleFrKeys20},
    {4, 35, sPlanet1TitleFrKeys21},
    {4, 35, sPlanet1TitleFrKeys22},
    {4, 35, sPlanet1TitleFrKeys24},
    {4, 35, sPlanet1TitleFrKeys23},
};

static CurveChannel sPlanet1TitleFrGlyph05[5] = {
    {1, 0, sPlanet1TitleFrKeys25},
    {4, 39, sPlanet1TitleFrKeys26},
    {4, 39, sPlanet1TitleFrKeys27},
    {4, 39, sPlanet1TitleFrKeys29},
    {4, 39, sPlanet1TitleFrKeys28},
};

static CurveChannel sPlanet1TitleFrGlyph06[5] = {
    {1, 0, sPlanet1TitleFrKeys30},
    {4, 43, sPlanet1TitleFrKeys31},
    {4, 43, sPlanet1TitleFrKeys32},
    {4, 43, sPlanet1TitleFrKeys34},
    {4, 43, sPlanet1TitleFrKeys33},
};

static CurveChannel sPlanet1TitleFrGlyph07[5] = {
    {1, 0, sPlanet1TitleFrKeys35},
    {4, 47, sPlanet1TitleFrKeys36},
    {4, 47, sPlanet1TitleFrKeys37},
    {4, 47, sPlanet1TitleFrKeys39},
    {4, 47, sPlanet1TitleFrKeys38},
};

static CurveKey sPlanet3TitleFrKeys00[1] = {
    {{-0.96f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleFrKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleFrKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleFrKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleFrKeys05[1] = {
    {{-0.7f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleFrKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleFrKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleFrKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleFrKeys10[1] = {
    {{-0.42f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleFrKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleFrKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleFrKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleFrKeys15[1] = {
    {{-0.16f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleFrKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleFrKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleFrKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleFrKeys20[1] = {
    {{0.085f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleFrKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleFrKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleFrKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleFrKeys25[1] = {
    {{0.265f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleFrKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleFrKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleFrKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleFrKeys30[1] = {
    {{0.48f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleFrKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleFrKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleFrKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleFrKeys35[1] = {
    {{0.72f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleFrKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleFrKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleFrKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleFrKeys40[1] = {
    {{0.96f, 0.6f}},
};

static CurveKey sPlanet3TitleFrKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, 0.4f}, 49},
    {{-0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleFrKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, 0.4f}, 49},
    {{0.14f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleFrKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, -0.4f}, 49},
    {{-0.14f, -0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleFrKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, -0.4f}, 49},
    {{0.14f, -0.14f}, 51, 1},
};

static CurveChannel sPlanet3TitleFrGlyph00[5] = {
    {1, 0, sPlanet3TitleFrKeys00},
    {4, 19, sPlanet3TitleFrKeys01},
    {4, 19, sPlanet3TitleFrKeys02},
    {4, 19, sPlanet3TitleFrKeys04},
    {4, 19, sPlanet3TitleFrKeys03},
};

static CurveChannel sPlanet3TitleFrGlyph01[5] = {
    {1, 0, sPlanet3TitleFrKeys05},
    {4, 23, sPlanet3TitleFrKeys06},
    {4, 23, sPlanet3TitleFrKeys07},
    {4, 23, sPlanet3TitleFrKeys09},
    {4, 23, sPlanet3TitleFrKeys08},
};

static CurveChannel sPlanet3TitleFrGlyph02[5] = {
    {1, 0, sPlanet3TitleFrKeys10},
    {4, 27, sPlanet3TitleFrKeys11},
    {4, 27, sPlanet3TitleFrKeys12},
    {4, 27, sPlanet3TitleFrKeys14},
    {4, 27, sPlanet3TitleFrKeys13},
};

static CurveChannel sPlanet3TitleFrGlyph03[5] = {
    {1, 0, sPlanet3TitleFrKeys15},
    {4, 31, sPlanet3TitleFrKeys16},
    {4, 31, sPlanet3TitleFrKeys17},
    {4, 31, sPlanet3TitleFrKeys19},
    {4, 31, sPlanet3TitleFrKeys18},
};

static CurveChannel sPlanet3TitleFrGlyph04[5] = {
    {1, 0, sPlanet3TitleFrKeys20},
    {4, 35, sPlanet3TitleFrKeys21},
    {4, 35, sPlanet3TitleFrKeys22},
    {4, 35, sPlanet3TitleFrKeys24},
    {4, 35, sPlanet3TitleFrKeys23},
};

static CurveChannel sPlanet3TitleFrGlyph05[5] = {
    {1, 0, sPlanet3TitleFrKeys25},
    {4, 39, sPlanet3TitleFrKeys26},
    {4, 39, sPlanet3TitleFrKeys27},
    {4, 39, sPlanet3TitleFrKeys29},
    {4, 39, sPlanet3TitleFrKeys28},
};

static CurveChannel sPlanet3TitleFrGlyph06[5] = {
    {1, 0, sPlanet3TitleFrKeys30},
    {4, 43, sPlanet3TitleFrKeys31},
    {4, 43, sPlanet3TitleFrKeys32},
    {4, 43, sPlanet3TitleFrKeys34},
    {4, 43, sPlanet3TitleFrKeys33},
};

static CurveChannel sPlanet3TitleFrGlyph07[5] = {
    {1, 0, sPlanet3TitleFrKeys35},
    {4, 47, sPlanet3TitleFrKeys36},
    {4, 47, sPlanet3TitleFrKeys37},
    {4, 47, sPlanet3TitleFrKeys39},
    {4, 47, sPlanet3TitleFrKeys38},
};

static CurveChannel sPlanet3TitleFrGlyph08[5] = {
    {1, 0, sPlanet3TitleFrKeys40},
    {4, 51, sPlanet3TitleFrKeys41},
    {4, 51, sPlanet3TitleFrKeys42},
    {4, 51, sPlanet3TitleFrKeys44},
    {4, 51, sPlanet3TitleFrKeys43},
};

static CurveKey sPlanet2TitleFrKeys00[1] = {
    {{-0.91f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleFrKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleFrKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleFrKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleFrKeys05[1] = {
    {{-0.675f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleFrKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleFrKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleFrKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleFrKeys10[1] = {
    {{-0.42f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleFrKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleFrKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleFrKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleFrKeys15[1] = {
    {{-0.15f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleFrKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleFrKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleFrKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleFrKeys20[1] = {
    {{0.11f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleFrKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleFrKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleFrKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleFrKeys25[1] = {
    {{0.365f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleFrKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleFrKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleFrKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleFrKeys30[1] = {
    {{0.64f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleFrKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleFrKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleFrKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleFrKeys35[1] = {
    {{0.91f, 0.6f}},
};

static CurveKey sPlanet2TitleFrKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleFrKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleFrKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleFrKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveChannel sPlanet2TitleFrGlyph00[5] = {
    {1, 0, sPlanet2TitleFrKeys00},
    {4, 19, sPlanet2TitleFrKeys01},
    {4, 19, sPlanet2TitleFrKeys02},
    {4, 19, sPlanet2TitleFrKeys04},
    {4, 19, sPlanet2TitleFrKeys03},
};

static CurveChannel sPlanet2TitleFrGlyph01[5] = {
    {1, 0, sPlanet2TitleFrKeys05},
    {4, 23, sPlanet2TitleFrKeys06},
    {4, 23, sPlanet2TitleFrKeys07},
    {4, 23, sPlanet2TitleFrKeys09},
    {4, 23, sPlanet2TitleFrKeys08},
};

static CurveChannel sPlanet2TitleFrGlyph02[5] = {
    {1, 0, sPlanet2TitleFrKeys10},
    {4, 27, sPlanet2TitleFrKeys11},
    {4, 27, sPlanet2TitleFrKeys12},
    {4, 27, sPlanet2TitleFrKeys14},
    {4, 27, sPlanet2TitleFrKeys13},
};

static CurveChannel sPlanet2TitleFrGlyph03[5] = {
    {1, 0, sPlanet2TitleFrKeys15},
    {4, 31, sPlanet2TitleFrKeys16},
    {4, 31, sPlanet2TitleFrKeys17},
    {4, 31, sPlanet2TitleFrKeys19},
    {4, 31, sPlanet2TitleFrKeys18},
};

static CurveChannel sPlanet2TitleFrGlyph04[5] = {
    {1, 0, sPlanet2TitleFrKeys20},
    {4, 35, sPlanet2TitleFrKeys21},
    {4, 35, sPlanet2TitleFrKeys22},
    {4, 35, sPlanet2TitleFrKeys24},
    {4, 35, sPlanet2TitleFrKeys23},
};

static CurveChannel sPlanet2TitleFrGlyph05[5] = {
    {1, 0, sPlanet2TitleFrKeys25},
    {4, 39, sPlanet2TitleFrKeys26},
    {4, 39, sPlanet2TitleFrKeys27},
    {4, 39, sPlanet2TitleFrKeys29},
    {4, 39, sPlanet2TitleFrKeys28},
};

static CurveChannel sPlanet2TitleFrGlyph06[5] = {
    {1, 0, sPlanet2TitleFrKeys30},
    {4, 43, sPlanet2TitleFrKeys31},
    {4, 43, sPlanet2TitleFrKeys32},
    {4, 43, sPlanet2TitleFrKeys34},
    {4, 43, sPlanet2TitleFrKeys33},
};

static CurveChannel sPlanet2TitleFrGlyph07[5] = {
    {1, 0, sPlanet2TitleFrKeys35},
    {4, 47, sPlanet2TitleFrKeys36},
    {4, 47, sPlanet2TitleFrKeys37},
    {4, 47, sPlanet2TitleFrKeys39},
    {4, 47, sPlanet2TitleFrKeys38},
};

static CurveKey sPlanet1TitleItKeys00[1] = {
    {{-0.77f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29},
    {{-0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleItKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29},
    {{0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleItKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29},
    {{-0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleItKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29},
    {{0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet1TitleItKeys05[1] = {
    {{-0.58f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33},
    {{-0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleItKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33},
    {{0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleItKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33},
    {{-0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleItKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33},
    {{0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet1TitleItKeys10[1] = {
    {{-0.42f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37},
    {{-0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleItKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37},
    {{0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleItKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37},
    {{-0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleItKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37},
    {{0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet1TitleItKeys15[1] = {
    {{-0.255f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41},
    {{-0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleItKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41},
    {{0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleItKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41},
    {{-0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleItKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41},
    {{0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet1TitleItKeys20[1] = {
    {{-0.025f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45},
    {{-0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleItKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45},
    {{0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleItKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45},
    {{-0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleItKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45},
    {{0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet1TitleItKeys25[1] = {
    {{0.17f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49},
    {{-0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleItKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49},
    {{0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleItKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49},
    {{-0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleItKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49},
    {{0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet1TitleItKeys30[1] = {
    {{0.35f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53},
    {{-0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleItKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53},
    {{0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleItKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53},
    {{-0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleItKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53},
    {{0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet1TitleItKeys35[1] = {
    {{0.525f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57},
    {{-0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleItKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57},
    {{0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleItKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57},
    {{-0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleItKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57},
    {{0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet1TitleItKeys40[1] = {
    {{0.685f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61},
    {{-0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleItKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61},
    {{0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleItKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61},
    {{-0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleItKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61},
    {{0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet1TitleItKeys45[1] = {
    {{0.865f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65},
    {{-0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleItKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65},
    {{0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleItKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65},
    {{-0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleItKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65},
    {{0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet1TitleItKeys50[1] = {
    {{-1.26f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17},
    {{-0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleItKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17},
    {{0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleItKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17},
    {{-0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleItKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17},
    {{0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet1TitleItKeys55[1] = {
    {{-1.11f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21},
    {{-0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleItKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21},
    {{0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleItKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21},
    {{-0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleItKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21},
    {{0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet1TitleItKeys60[1] = {
    {{1.06f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69},
    {{-0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleItKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69},
    {{0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleItKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69},
    {{-0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleItKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69},
    {{0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet1TitleItKeys65[2] = {
    {{1.3f, 0.6f}},
    {{1.26f, 0.6f}, 90},
};

static CurveKey sPlanet1TitleItKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73},
    {{-0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleItKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73},
    {{0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleItKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73},
    {{-0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleItKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73},
    {{0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet1TitleItKeys70[1] = {
    {{-0.96f, 0.6f}},
};

static CurveKey sPlanet1TitleItKeys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25},
    {{-0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleItKeys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25},
    {{0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleItKeys73[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25},
    {{-0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet1TitleItKeys74[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25},
    {{0.11f, -0.14f}, 27, 1},
};

static CurveChannel sPlanet1TitleItGlyph00[5] = {
    {1, 0, sPlanet1TitleItKeys00},
    {4, 31, sPlanet1TitleItKeys01},
    {4, 31, sPlanet1TitleItKeys02},
    {4, 31, sPlanet1TitleItKeys04},
    {4, 31, sPlanet1TitleItKeys03},
};

static CurveChannel sPlanet1TitleItGlyph01[5] = {
    {1, 0, sPlanet1TitleItKeys05},
    {4, 35, sPlanet1TitleItKeys06},
    {4, 35, sPlanet1TitleItKeys07},
    {4, 35, sPlanet1TitleItKeys09},
    {4, 35, sPlanet1TitleItKeys08},
};

static CurveChannel sPlanet1TitleItGlyph02[5] = {
    {1, 0, sPlanet1TitleItKeys10},
    {4, 39, sPlanet1TitleItKeys11},
    {4, 39, sPlanet1TitleItKeys12},
    {4, 39, sPlanet1TitleItKeys14},
    {4, 39, sPlanet1TitleItKeys13},
};

static CurveChannel sPlanet1TitleItGlyph03[5] = {
    {1, 0, sPlanet1TitleItKeys15},
    {4, 43, sPlanet1TitleItKeys16},
    {4, 43, sPlanet1TitleItKeys17},
    {4, 43, sPlanet1TitleItKeys19},
    {4, 43, sPlanet1TitleItKeys18},
};

static CurveChannel sPlanet1TitleItGlyph04[5] = {
    {1, 0, sPlanet1TitleItKeys20},
    {4, 47, sPlanet1TitleItKeys21},
    {4, 47, sPlanet1TitleItKeys22},
    {4, 47, sPlanet1TitleItKeys24},
    {4, 47, sPlanet1TitleItKeys23},
};

static CurveChannel sPlanet1TitleItGlyph05[5] = {
    {1, 0, sPlanet1TitleItKeys25},
    {4, 51, sPlanet1TitleItKeys26},
    {4, 51, sPlanet1TitleItKeys27},
    {4, 51, sPlanet1TitleItKeys29},
    {4, 51, sPlanet1TitleItKeys28},
};

static CurveChannel sPlanet1TitleItGlyph06[5] = {
    {1, 0, sPlanet1TitleItKeys30},
    {4, 55, sPlanet1TitleItKeys31},
    {4, 55, sPlanet1TitleItKeys32},
    {4, 55, sPlanet1TitleItKeys34},
    {4, 55, sPlanet1TitleItKeys33},
};

static CurveChannel sPlanet1TitleItGlyph07[5] = {
    {1, 0, sPlanet1TitleItKeys35},
    {4, 59, sPlanet1TitleItKeys36},
    {4, 59, sPlanet1TitleItKeys37},
    {4, 59, sPlanet1TitleItKeys39},
    {4, 59, sPlanet1TitleItKeys38},
};

static CurveChannel sPlanet1TitleItGlyph08[5] = {
    {1, 0, sPlanet1TitleItKeys40},
    {4, 63, sPlanet1TitleItKeys41},
    {4, 63, sPlanet1TitleItKeys42},
    {4, 63, sPlanet1TitleItKeys44},
    {4, 63, sPlanet1TitleItKeys43},
};

static CurveChannel sPlanet1TitleItGlyph09[5] = {
    {1, 0, sPlanet1TitleItKeys45},
    {4, 67, sPlanet1TitleItKeys46},
    {4, 67, sPlanet1TitleItKeys47},
    {4, 67, sPlanet1TitleItKeys49},
    {4, 67, sPlanet1TitleItKeys48},
};

static CurveChannel sPlanet1TitleItGlyph10[5] = {
    {1, 0, sPlanet1TitleItKeys50},
    {4, 19, sPlanet1TitleItKeys51},
    {4, 19, sPlanet1TitleItKeys52},
    {4, 19, sPlanet1TitleItKeys54},
    {4, 19, sPlanet1TitleItKeys53},
};

static CurveChannel sPlanet1TitleItGlyph11[5] = {
    {1, 0, sPlanet1TitleItKeys55},
    {4, 23, sPlanet1TitleItKeys56},
    {4, 23, sPlanet1TitleItKeys57},
    {4, 23, sPlanet1TitleItKeys59},
    {4, 23, sPlanet1TitleItKeys58},
};

static CurveChannel sPlanet1TitleItGlyph12[5] = {
    {1, 0, sPlanet1TitleItKeys60},
    {4, 71, sPlanet1TitleItKeys61},
    {4, 71, sPlanet1TitleItKeys62},
    {4, 71, sPlanet1TitleItKeys64},
    {4, 71, sPlanet1TitleItKeys63},
};

static CurveChannel sPlanet1TitleItGlyph13[5] = {
    {2, 90, sPlanet1TitleItKeys65},
    {4, 75, sPlanet1TitleItKeys66},
    {4, 75, sPlanet1TitleItKeys67},
    {4, 75, sPlanet1TitleItKeys69},
    {4, 75, sPlanet1TitleItKeys68},
};

static CurveChannel sPlanet1TitleItGlyph14[5] = {
    {1, 0, sPlanet1TitleItKeys70},
    {4, 27, sPlanet1TitleItKeys71},
    {4, 27, sPlanet1TitleItKeys72},
    {4, 27, sPlanet1TitleItKeys74},
    {4, 27, sPlanet1TitleItKeys73},
};

static CurveKey sPlanet2TitleItKeys00[1] = {
    {{-0.77f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29},
    {{-0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleItKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29},
    {{0.11f, 0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleItKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29},
    {{-0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleItKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29},
    {{0.11f, -0.14f}, 31, 1},
};

static CurveKey sPlanet2TitleItKeys05[1] = {
    {{-0.58f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33},
    {{-0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleItKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33},
    {{0.11f, 0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleItKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33},
    {{-0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleItKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33},
    {{0.11f, -0.14f}, 35, 1},
};

static CurveKey sPlanet2TitleItKeys10[1] = {
    {{-0.42f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37},
    {{-0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleItKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37},
    {{0.11f, 0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleItKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37},
    {{-0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleItKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37},
    {{0.11f, -0.14f}, 39, 1},
};

static CurveKey sPlanet2TitleItKeys15[1] = {
    {{-0.255f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41},
    {{-0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleItKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41},
    {{0.11f, 0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleItKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41},
    {{-0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleItKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41},
    {{0.11f, -0.14f}, 43, 1},
};

static CurveKey sPlanet2TitleItKeys20[1] = {
    {{-0.025f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45},
    {{-0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleItKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45},
    {{0.11f, 0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleItKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45},
    {{-0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleItKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45},
    {{0.11f, -0.14f}, 47, 1},
};

static CurveKey sPlanet2TitleItKeys25[1] = {
    {{0.14f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49},
    {{-0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleItKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49},
    {{0.11f, 0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleItKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49},
    {{-0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleItKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49},
    {{0.11f, -0.14f}, 51, 1},
};

static CurveKey sPlanet2TitleItKeys30[1] = {
    {{0.32f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53},
    {{-0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleItKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53},
    {{0.11f, 0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleItKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53},
    {{-0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleItKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53},
    {{0.11f, -0.14f}, 55, 1},
};

static CurveKey sPlanet2TitleItKeys35[1] = {
    {{0.505f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57},
    {{-0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleItKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57},
    {{0.11f, 0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleItKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57},
    {{-0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleItKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57},
    {{0.11f, -0.14f}, 59, 1},
};

static CurveKey sPlanet2TitleItKeys40[1] = {
    {{0.685f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61},
    {{-0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleItKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61},
    {{0.11f, 0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleItKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61},
    {{-0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleItKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61},
    {{0.11f, -0.14f}, 63, 1},
};

static CurveKey sPlanet2TitleItKeys45[1] = {
    {{0.865f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65},
    {{-0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleItKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65},
    {{0.11f, 0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleItKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65},
    {{-0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleItKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65},
    {{0.11f, -0.14f}, 67, 1},
};

static CurveKey sPlanet2TitleItKeys50[1] = {
    {{-1.26f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17},
    {{-0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleItKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17},
    {{0.11f, 0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleItKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17},
    {{-0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleItKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17},
    {{0.11f, -0.14f}, 19, 1},
};

static CurveKey sPlanet2TitleItKeys55[1] = {
    {{-1.11f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21},
    {{-0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleItKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21},
    {{0.11f, 0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleItKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21},
    {{-0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleItKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21},
    {{0.11f, -0.14f}, 23, 1},
};

static CurveKey sPlanet2TitleItKeys60[1] = {
    {{1.06f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69},
    {{-0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleItKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69},
    {{0.11f, 0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleItKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69},
    {{-0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleItKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69},
    {{0.11f, -0.14f}, 71, 1},
};

static CurveKey sPlanet2TitleItKeys65[2] = {
    {{1.3f, 0.6f}},
    {{1.26f, 0.6f}, 90},
};

static CurveKey sPlanet2TitleItKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73},
    {{-0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleItKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73},
    {{0.11f, 0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleItKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73},
    {{-0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleItKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73},
    {{0.11f, -0.14f}, 75, 1},
};

static CurveKey sPlanet2TitleItKeys70[1] = {
    {{-0.96f, 0.6f}},
};

static CurveKey sPlanet2TitleItKeys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25},
    {{-0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleItKeys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25},
    {{0.11f, 0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleItKeys73[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25},
    {{-0.11f, -0.14f}, 27, 1},
};

static CurveKey sPlanet2TitleItKeys74[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25},
    {{0.11f, -0.14f}, 27, 1},
};

static CurveChannel sPlanet2TitleItGlyph00[5] = {
    {1, 0, sPlanet2TitleItKeys00},
    {4, 31, sPlanet2TitleItKeys01},
    {4, 31, sPlanet2TitleItKeys02},
    {4, 31, sPlanet2TitleItKeys04},
    {4, 31, sPlanet2TitleItKeys03},
};

static CurveChannel sPlanet2TitleItGlyph01[5] = {
    {1, 0, sPlanet2TitleItKeys05},
    {4, 35, sPlanet2TitleItKeys06},
    {4, 35, sPlanet2TitleItKeys07},
    {4, 35, sPlanet2TitleItKeys09},
    {4, 35, sPlanet2TitleItKeys08},
};

static CurveChannel sPlanet2TitleItGlyph02[5] = {
    {1, 0, sPlanet2TitleItKeys10},
    {4, 39, sPlanet2TitleItKeys11},
    {4, 39, sPlanet2TitleItKeys12},
    {4, 39, sPlanet2TitleItKeys14},
    {4, 39, sPlanet2TitleItKeys13},
};

static CurveChannel sPlanet2TitleItGlyph03[5] = {
    {1, 0, sPlanet2TitleItKeys15},
    {4, 43, sPlanet2TitleItKeys16},
    {4, 43, sPlanet2TitleItKeys17},
    {4, 43, sPlanet2TitleItKeys19},
    {4, 43, sPlanet2TitleItKeys18},
};

static CurveChannel sPlanet2TitleItGlyph04[5] = {
    {1, 0, sPlanet2TitleItKeys20},
    {4, 47, sPlanet2TitleItKeys21},
    {4, 47, sPlanet2TitleItKeys22},
    {4, 47, sPlanet2TitleItKeys24},
    {4, 47, sPlanet2TitleItKeys23},
};

static CurveChannel sPlanet2TitleItGlyph05[5] = {
    {1, 0, sPlanet2TitleItKeys25},
    {4, 51, sPlanet2TitleItKeys26},
    {4, 51, sPlanet2TitleItKeys27},
    {4, 51, sPlanet2TitleItKeys29},
    {4, 51, sPlanet2TitleItKeys28},
};

static CurveChannel sPlanet2TitleItGlyph06[5] = {
    {1, 0, sPlanet2TitleItKeys30},
    {4, 55, sPlanet2TitleItKeys31},
    {4, 55, sPlanet2TitleItKeys32},
    {4, 55, sPlanet2TitleItKeys34},
    {4, 55, sPlanet2TitleItKeys33},
};

static CurveChannel sPlanet2TitleItGlyph07[5] = {
    {1, 0, sPlanet2TitleItKeys35},
    {4, 59, sPlanet2TitleItKeys36},
    {4, 59, sPlanet2TitleItKeys37},
    {4, 59, sPlanet2TitleItKeys39},
    {4, 59, sPlanet2TitleItKeys38},
};

static CurveChannel sPlanet2TitleItGlyph08[5] = {
    {1, 0, sPlanet2TitleItKeys40},
    {4, 63, sPlanet2TitleItKeys41},
    {4, 63, sPlanet2TitleItKeys42},
    {4, 63, sPlanet2TitleItKeys44},
    {4, 63, sPlanet2TitleItKeys43},
};

static CurveChannel sPlanet2TitleItGlyph09[5] = {
    {1, 0, sPlanet2TitleItKeys45},
    {4, 67, sPlanet2TitleItKeys46},
    {4, 67, sPlanet2TitleItKeys47},
    {4, 67, sPlanet2TitleItKeys49},
    {4, 67, sPlanet2TitleItKeys48},
};

static CurveChannel sPlanet2TitleItGlyph10[5] = {
    {1, 0, sPlanet2TitleItKeys50},
    {4, 19, sPlanet2TitleItKeys51},
    {4, 19, sPlanet2TitleItKeys52},
    {4, 19, sPlanet2TitleItKeys54},
    {4, 19, sPlanet2TitleItKeys53},
};

static CurveChannel sPlanet2TitleItGlyph11[5] = {
    {1, 0, sPlanet2TitleItKeys55},
    {4, 23, sPlanet2TitleItKeys56},
    {4, 23, sPlanet2TitleItKeys57},
    {4, 23, sPlanet2TitleItKeys59},
    {4, 23, sPlanet2TitleItKeys58},
};

static CurveChannel sPlanet2TitleItGlyph12[5] = {
    {1, 0, sPlanet2TitleItKeys60},
    {4, 71, sPlanet2TitleItKeys61},
    {4, 71, sPlanet2TitleItKeys62},
    {4, 71, sPlanet2TitleItKeys64},
    {4, 71, sPlanet2TitleItKeys63},
};

static CurveChannel sPlanet2TitleItGlyph13[5] = {
    {2, 90, sPlanet2TitleItKeys65},
    {4, 75, sPlanet2TitleItKeys66},
    {4, 75, sPlanet2TitleItKeys67},
    {4, 75, sPlanet2TitleItKeys69},
    {4, 75, sPlanet2TitleItKeys68},
};

static CurveChannel sPlanet2TitleItGlyph14[5] = {
    {1, 0, sPlanet2TitleItKeys70},
    {4, 27, sPlanet2TitleItKeys71},
    {4, 27, sPlanet2TitleItKeys72},
    {4, 27, sPlanet2TitleItKeys74},
    {4, 27, sPlanet2TitleItKeys73},
};

static CurveKey sPlanet3TitleItKeys00[1] = {
    {{-0.895f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.3f, 0.4f}, 25},
    {{-0.085f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleItKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.3f, 0.4f}, 25},
    {{0.085f, 0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleItKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.3f, -0.4f}, 25},
    {{-0.085f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleItKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.3f, -0.4f}, 25},
    {{0.085f, -0.14f}, 27, 1},
};

static CurveKey sPlanet3TitleItKeys05[1] = {
    {{-0.75f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.3f, 0.4f}, 29},
    {{-0.085f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleItKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.3f, 0.4f}, 29},
    {{0.09f, 0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleItKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.3f, -0.4f}, 29},
    {{-0.085f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleItKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.3f, -0.4f}, 29},
    {{0.09f, -0.14f}, 31, 1},
};

static CurveKey sPlanet3TitleItKeys10[1] = {
    {{-0.615f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.3f, 0.4f}, 33},
    {{-0.085f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleItKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.3f, 0.4f}, 33},
    {{0.085f, 0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleItKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.3f, -0.4f}, 33},
    {{-0.085f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleItKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.3f, -0.4f}, 33},
    {{0.085f, -0.14f}, 35, 1},
};

static CurveKey sPlanet3TitleItKeys15[1] = {
    {{-0.49f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.3f, 0.4f}, 37},
    {{-0.085f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleItKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, 0.4f}, 37},
    {{0.085f, 0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleItKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.3f, -0.4f}, 37},
    {{-0.085f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleItKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, -0.4f}, 37},
    {{0.085f, -0.14f}, 39, 1},
};

static CurveKey sPlanet3TitleItKeys20[1] = {
    {{-0.26f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, 0.4f}, 41},
    {{-0.085f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleItKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, 0.4f}, 41},
    {{0.085f, 0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleItKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, -0.4f}, 41},
    {{-0.085f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleItKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, -0.4f}, 41},
    {{0.085f, -0.14f}, 43, 1},
};

static CurveKey sPlanet3TitleItKeys25[1] = {
    {{-0.11f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, 0.4f}, 45},
    {{-0.09f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleItKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, 0.4f}, 45},
    {{0.09f, 0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleItKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, -0.4f}, 45},
    {{-0.09f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleItKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, -0.4f}, 45},
    {{0.09f, -0.14f}, 47, 1},
};

static CurveKey sPlanet3TitleItKeys30[1] = {
    {{0.015f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, 0.4f}, 49},
    {{-0.085f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleItKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, 0.4f}, 49},
    {{0.085f, 0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleItKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, -0.4f}, 49},
    {{-0.085f, -0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleItKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, -0.4f}, 49},
    {{0.085f, -0.14f}, 51, 1},
};

static CurveKey sPlanet3TitleItKeys35[1] = {
    {{0.16f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, 0.4f}, 53},
    {{-0.085f, 0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleItKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, 0.4f}, 53},
    {{0.085f, 0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleItKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, -0.4f}, 53},
    {{-0.085f, -0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleItKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, -0.4f}, 53},
    {{0.085f, -0.14f}, 55, 1},
};

static CurveKey sPlanet3TitleItKeys40[1] = {
    {{0.325f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys41[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, 0.4f}, 57},
    {{-0.085f, 0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleItKeys42[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, 0.4f}, 57},
    {{0.085f, 0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleItKeys43[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, -0.4f}, 57},
    {{-0.085f, -0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleItKeys44[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, -0.4f}, 57},
    {{0.085f, -0.14f}, 59, 1},
};

static CurveKey sPlanet3TitleItKeys45[1] = {
    {{0.485f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys46[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, 0.4f}, 61},
    {{-0.085f, 0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleItKeys47[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, 0.4f}, 61},
    {{0.09f, 0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleItKeys48[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, -0.4f}, 61},
    {{-0.085f, -0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleItKeys49[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, -0.4f}, 61},
    {{0.09f, -0.14f}, 63, 1},
};

static CurveKey sPlanet3TitleItKeys50[1] = {
    {{-1.28f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys51[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{-0.3f, 0.4f}, 13},
    {{-0.085f, 0.14f}, 15, 1},
};

static CurveKey sPlanet3TitleItKeys52[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{0.3f, 0.4f}, 13},
    {{0.085f, 0.14f}, 15, 1},
};

static CurveKey sPlanet3TitleItKeys53[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{-0.3f, -0.4f}, 13},
    {{-0.085f, -0.14f}, 15, 1},
};

static CurveKey sPlanet3TitleItKeys54[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{0.3f, -0.4f}, 13},
    {{0.085f, -0.14f}, 15, 1},
};

static CurveKey sPlanet3TitleItKeys55[1] = {
    {{-1.17f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys56[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, 0.4f}, 17},
    {{-0.085f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleItKeys57[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, 0.4f}, 17},
    {{0.085f, 0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleItKeys58[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, -0.4f}, 17},
    {{-0.085f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleItKeys59[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, -0.4f}, 17},
    {{0.085f, -0.14f}, 19, 1},
};

static CurveKey sPlanet3TitleItKeys60[1] = {
    {{0.6f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys61[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, 0.4f}, 65},
    {{-0.085f, 0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleItKeys62[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, 0.4f}, 65},
    {{0.085f, 0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleItKeys63[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, -0.4f}, 65},
    {{-0.09f, -0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleItKeys64[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, -0.4f}, 65},
    {{0.085f, -0.14f}, 67, 1},
};

static CurveKey sPlanet3TitleItKeys65[1] = {
    {{0.725f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys66[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, 0.4f}, 69},
    {{-0.085f, 0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleItKeys67[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, 0.4f}, 69},
    {{0.085f, 0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleItKeys68[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, -0.4f}, 69},
    {{-0.085f, -0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleItKeys69[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, -0.4f}, 69},
    {{0.085f, -0.14f}, 71, 1},
};

static CurveKey sPlanet3TitleItKeys70[1] = {
    {{-1.045f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys71[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, 0.4f}, 21},
    {{-0.085f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleItKeys72[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, 0.4f}, 21},
    {{0.085f, 0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleItKeys73[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, -0.4f}, 21},
    {{-0.085f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleItKeys74[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, -0.4f}, 21},
    {{0.085f, -0.14f}, 23, 1},
};

static CurveKey sPlanet3TitleItKeys75[1] = {
    {{0.88f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys76[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, 0.4f}, 73},
    {{-0.085f, 0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleItKeys77[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, 0.4f}, 73},
    {{0.085f, 0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleItKeys78[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, -0.4f}, 73},
    {{-0.085f, -0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleItKeys79[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, -0.4f}, 73},
    {{0.085f, -0.14f}, 75, 1},
};

static CurveKey sPlanet3TitleItKeys80[1] = {
    {{1.026f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys81[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, 0.4f}, 77},
    {{-0.085f, 0.14f}, 79, 1},
};

static CurveKey sPlanet3TitleItKeys82[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, 0.4f}, 77},
    {{0.09f, 0.14f}, 79, 1},
};

static CurveKey sPlanet3TitleItKeys83[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, -0.4f}, 77},
    {{-0.085f, -0.14f}, 79, 1},
};

static CurveKey sPlanet3TitleItKeys84[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, -0.4f}, 77},
    {{0.09f, -0.14f}, 79, 1},
};

static CurveKey sPlanet3TitleItKeys85[1] = {
    {{1.14f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys86[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{-0.3f, 0.4f}, 81},
    {{-0.085f, 0.14f}, 83, 1},
};

static CurveKey sPlanet3TitleItKeys87[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{0.3f, 0.4f}, 81},
    {{0.085f, 0.14f}, 83, 1},
};

static CurveKey sPlanet3TitleItKeys88[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{-0.3f, -0.4f}, 81},
    {{-0.085f, -0.14f}, 83, 1},
};

static CurveKey sPlanet3TitleItKeys89[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{0.3f, -0.4f}, 81},
    {{0.085f, -0.14f}, 83, 1},
};

static CurveKey sPlanet3TitleItKeys90[1] = {
    {{1.26f, 0.6f}},
};

static CurveKey sPlanet3TitleItKeys91[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{-0.3f, 0.4f}, 85},
    {{-0.085f, 0.14f}, 87, 1},
};

static CurveKey sPlanet3TitleItKeys92[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{0.3f, 0.4f}, 85},
    {{0.085f, 0.14f}, 87, 1},
};

static CurveKey sPlanet3TitleItKeys93[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{-0.3f, -0.4f}, 85},
    {{-0.085f, -0.14f}, 87, 1},
};

static CurveKey sPlanet3TitleItKeys94[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{0.3f, -0.4f}, 85},
    {{0.085f, -0.14f}, 87, 1},
};

static CurveChannel sPlanet3TitleItGlyph00[5] = {
    {1, 0, sPlanet3TitleItKeys00},
    {4, 27, sPlanet3TitleItKeys01},
    {4, 27, sPlanet3TitleItKeys02},
    {4, 27, sPlanet3TitleItKeys04},
    {4, 27, sPlanet3TitleItKeys03},
};

static CurveChannel sPlanet3TitleItGlyph01[5] = {
    {1, 0, sPlanet3TitleItKeys05},
    {4, 31, sPlanet3TitleItKeys06},
    {4, 31, sPlanet3TitleItKeys07},
    {4, 31, sPlanet3TitleItKeys09},
    {4, 31, sPlanet3TitleItKeys08},
};

static CurveChannel sPlanet3TitleItGlyph02[5] = {
    {1, 0, sPlanet3TitleItKeys10},
    {4, 35, sPlanet3TitleItKeys11},
    {4, 35, sPlanet3TitleItKeys12},
    {4, 35, sPlanet3TitleItKeys14},
    {4, 35, sPlanet3TitleItKeys13},
};

static CurveChannel sPlanet3TitleItGlyph03[5] = {
    {1, 0, sPlanet3TitleItKeys15},
    {4, 39, sPlanet3TitleItKeys16},
    {4, 39, sPlanet3TitleItKeys17},
    {4, 39, sPlanet3TitleItKeys19},
    {4, 39, sPlanet3TitleItKeys18},
};

static CurveChannel sPlanet3TitleItGlyph04[5] = {
    {1, 0, sPlanet3TitleItKeys20},
    {4, 43, sPlanet3TitleItKeys21},
    {4, 43, sPlanet3TitleItKeys22},
    {4, 43, sPlanet3TitleItKeys24},
    {4, 43, sPlanet3TitleItKeys23},
};

static CurveChannel sPlanet3TitleItGlyph05[5] = {
    {1, 0, sPlanet3TitleItKeys25},
    {4, 47, sPlanet3TitleItKeys26},
    {4, 47, sPlanet3TitleItKeys27},
    {4, 47, sPlanet3TitleItKeys29},
    {4, 47, sPlanet3TitleItKeys28},
};

static CurveChannel sPlanet3TitleItGlyph06[5] = {
    {1, 0, sPlanet3TitleItKeys30},
    {4, 51, sPlanet3TitleItKeys31},
    {4, 51, sPlanet3TitleItKeys32},
    {4, 51, sPlanet3TitleItKeys34},
    {4, 51, sPlanet3TitleItKeys33},
};

static CurveChannel sPlanet3TitleItGlyph07[5] = {
    {1, 0, sPlanet3TitleItKeys35},
    {4, 55, sPlanet3TitleItKeys36},
    {4, 55, sPlanet3TitleItKeys37},
    {4, 55, sPlanet3TitleItKeys39},
    {4, 55, sPlanet3TitleItKeys38},
};

static CurveChannel sPlanet3TitleItGlyph08[5] = {
    {1, 0, sPlanet3TitleItKeys40},
    {4, 59, sPlanet3TitleItKeys41},
    {4, 59, sPlanet3TitleItKeys42},
    {4, 59, sPlanet3TitleItKeys44},
    {4, 59, sPlanet3TitleItKeys43},
};

static CurveChannel sPlanet3TitleItGlyph09[5] = {
    {1, 0, sPlanet3TitleItKeys45},
    {4, 63, sPlanet3TitleItKeys46},
    {4, 63, sPlanet3TitleItKeys47},
    {4, 63, sPlanet3TitleItKeys49},
    {4, 63, sPlanet3TitleItKeys48},
};

static CurveChannel sPlanet3TitleItGlyph10[5] = {
    {1, 0, sPlanet3TitleItKeys50},
    {4, 15, sPlanet3TitleItKeys51},
    {4, 15, sPlanet3TitleItKeys52},
    {4, 15, sPlanet3TitleItKeys54},
    {4, 15, sPlanet3TitleItKeys53},
};

static CurveChannel sPlanet3TitleItGlyph11[5] = {
    {1, 0, sPlanet3TitleItKeys55},
    {4, 19, sPlanet3TitleItKeys56},
    {4, 19, sPlanet3TitleItKeys57},
    {4, 19, sPlanet3TitleItKeys59},
    {4, 19, sPlanet3TitleItKeys58},
};

static CurveChannel sPlanet3TitleItGlyph12[5] = {
    {1, 0, sPlanet3TitleItKeys60},
    {4, 67, sPlanet3TitleItKeys61},
    {4, 67, sPlanet3TitleItKeys62},
    {4, 67, sPlanet3TitleItKeys64},
    {4, 67, sPlanet3TitleItKeys63},
};

static CurveChannel sPlanet3TitleItGlyph13[5] = {
    {1, 0, sPlanet3TitleItKeys65},
    {4, 71, sPlanet3TitleItKeys66},
    {4, 71, sPlanet3TitleItKeys67},
    {4, 71, sPlanet3TitleItKeys69},
    {4, 71, sPlanet3TitleItKeys68},
};

static CurveChannel sPlanet3TitleItGlyph14[5] = {
    {1, 0, sPlanet3TitleItKeys70},
    {4, 23, sPlanet3TitleItKeys71},
    {4, 23, sPlanet3TitleItKeys72},
    {4, 23, sPlanet3TitleItKeys74},
    {4, 23, sPlanet3TitleItKeys73},
};

static CurveChannel sPlanet3TitleItGlyph15[5] = {
    {1, 0, sPlanet3TitleItKeys75},
    {4, 75, sPlanet3TitleItKeys76},
    {4, 75, sPlanet3TitleItKeys77},
    {4, 75, sPlanet3TitleItKeys79},
    {4, 75, sPlanet3TitleItKeys78},
};

static CurveChannel sPlanet3TitleItGlyph16[5] = {
    {1, 0, sPlanet3TitleItKeys80},
    {4, 79, sPlanet3TitleItKeys81},
    {4, 79, sPlanet3TitleItKeys82},
    {4, 79, sPlanet3TitleItKeys84},
    {4, 79, sPlanet3TitleItKeys83},
};

static CurveChannel sPlanet3TitleItGlyph17[5] = {
    {1, 0, sPlanet3TitleItKeys85},
    {4, 83, sPlanet3TitleItKeys86},
    {4, 83, sPlanet3TitleItKeys87},
    {4, 83, sPlanet3TitleItKeys89},
    {4, 83, sPlanet3TitleItKeys88},
};

static CurveChannel sPlanet3TitleItGlyph18[5] = {
    {1, 0, sPlanet3TitleItKeys90},
    {4, 87, sPlanet3TitleItKeys91},
    {4, 87, sPlanet3TitleItKeys92},
    {4, 87, sPlanet3TitleItKeys94},
    {4, 87, sPlanet3TitleItKeys93},
};

static CurveKey sPlanet4TitleItKeys00[1] = {
    {{-0.855f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17},
    {{-0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleItKeys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17},
    {{0.14f, 0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleItKeys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17},
    {{-0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleItKeys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17},
    {{0.14f, -0.14f}, 19, 1},
};

static CurveKey sPlanet4TitleItKeys05[1] = {
    {{-0.685f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21},
    {{-0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleItKeys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21},
    {{0.14f, 0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleItKeys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21},
    {{-0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleItKeys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21},
    {{0.14f, -0.14f}, 23, 1},
};

static CurveKey sPlanet4TitleItKeys10[1] = {
    {{-0.445f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25},
    {{-0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleItKeys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25},
    {{0.14f, 0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleItKeys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25},
    {{-0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleItKeys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25},
    {{0.14f, -0.14f}, 27, 1},
};

static CurveKey sPlanet4TitleItKeys15[1] = {
    {{-0.185f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29},
    {{-0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleItKeys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29},
    {{0.14f, 0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleItKeys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29},
    {{-0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleItKeys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29},
    {{0.14f, -0.14f}, 31, 1},
};

static CurveKey sPlanet4TitleItKeys20[1] = {
    {{0.05f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33},
    {{-0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleItKeys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33},
    {{0.14f, 0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleItKeys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33},
    {{-0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleItKeys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33},
    {{0.14f, -0.14f}, 35, 1},
};

static CurveKey sPlanet4TitleItKeys25[1] = {
    {{0.275f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37},
    {{-0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleItKeys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37},
    {{0.14f, 0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleItKeys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37},
    {{-0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleItKeys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37},
    {{0.14f, -0.14f}, 39, 1},
};

static CurveKey sPlanet4TitleItKeys30[1] = {
    {{0.525f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41},
    {{-0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleItKeys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41},
    {{0.14f, 0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleItKeys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41},
    {{-0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleItKeys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41},
    {{0.14f, -0.14f}, 43, 1},
};

static CurveKey sPlanet4TitleItKeys35[1] = {
    {{0.775f, 0.6f}},
};

static CurveKey sPlanet4TitleItKeys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45},
    {{-0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleItKeys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45},
    {{0.14f, 0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleItKeys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45},
    {{-0.14f, -0.14f}, 47, 1},
};

static CurveKey sPlanet4TitleItKeys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45},
    {{0.14f, -0.14f}, 47, 1},
};

static CurveChannel sPlanet4TitleItGlyph00[5] = {
    {1, 0, sPlanet4TitleItKeys00},
    {4, 19, sPlanet4TitleItKeys01},
    {4, 19, sPlanet4TitleItKeys02},
    {4, 19, sPlanet4TitleItKeys04},
    {4, 19, sPlanet4TitleItKeys03},
};

static CurveChannel sPlanet4TitleItGlyph01[5] = {
    {1, 0, sPlanet4TitleItKeys05},
    {4, 23, sPlanet4TitleItKeys06},
    {4, 23, sPlanet4TitleItKeys07},
    {4, 23, sPlanet4TitleItKeys09},
    {4, 23, sPlanet4TitleItKeys08},
};

static CurveChannel sPlanet4TitleItGlyph02[5] = {
    {1, 0, sPlanet4TitleItKeys10},
    {4, 27, sPlanet4TitleItKeys11},
    {4, 27, sPlanet4TitleItKeys12},
    {4, 27, sPlanet4TitleItKeys14},
    {4, 27, sPlanet4TitleItKeys13},
};

static CurveChannel sPlanet4TitleItGlyph03[5] = {
    {1, 0, sPlanet4TitleItKeys15},
    {4, 31, sPlanet4TitleItKeys16},
    {4, 31, sPlanet4TitleItKeys17},
    {4, 31, sPlanet4TitleItKeys19},
    {4, 31, sPlanet4TitleItKeys18},
};

static CurveChannel sPlanet4TitleItGlyph04[5] = {
    {1, 0, sPlanet4TitleItKeys20},
    {4, 35, sPlanet4TitleItKeys21},
    {4, 35, sPlanet4TitleItKeys22},
    {4, 35, sPlanet4TitleItKeys24},
    {4, 35, sPlanet4TitleItKeys23},
};

static CurveChannel sPlanet4TitleItGlyph05[5] = {
    {1, 0, sPlanet4TitleItKeys25},
    {4, 39, sPlanet4TitleItKeys26},
    {4, 39, sPlanet4TitleItKeys27},
    {4, 39, sPlanet4TitleItKeys29},
    {4, 39, sPlanet4TitleItKeys28},
};

static CurveChannel sPlanet4TitleItGlyph06[5] = {
    {1, 0, sPlanet4TitleItKeys30},
    {4, 43, sPlanet4TitleItKeys31},
    {4, 43, sPlanet4TitleItKeys32},
    {4, 43, sPlanet4TitleItKeys34},
    {4, 43, sPlanet4TitleItKeys33},
};

static CurveChannel sPlanet4TitleItGlyph07[5] = {
    {1, 0, sPlanet4TitleItKeys35},
    {4, 47, sPlanet4TitleItKeys36},
    {4, 47, sPlanet4TitleItKeys37},
    {4, 47, sPlanet4TitleItKeys39},
    {4, 47, sPlanet4TitleItKeys38},
};

typedef struct {
    f32 x, y;
} BannerScale;

static inline void ResetTextBanner(TextBanner *banner) {
    memset(banner, 0, sizeof(TextBanner));
    banner->capacity = 25;
    banner->quadScale = 1.0f;
    banner->posScale = 1.0f;
}

static inline void SetTextBannerScales(TextBanner *banner, f32 posScale, f32 quadScale) {
    banner->posScale = posScale;
    banner->quadScale = quadScale;
}

/**
 * @note Address: 0x800A4AD8
 * @note Size: 0x58
 */
TextBanner *AllocTextBanner(void) {
    TextBanner *banner = Z_Malloc(sizeof(TextBanner));

    if (banner != NULL) {
        ResetTextBanner(banner);
    }
    return banner;
}

/**
 * @note Address: 0x800A4AB0
 * @note Size: 0x28
 */
void FreeTextBanner(TextBanner *banner) {
    if (banner != NULL) {
        Z_Free(banner);
    }
}

/**
 * @note Address: 0x800A2114
 * @note Size: 0x299C
 *
 * Rebuilds the banner as animation `anim` in the current language: resets
 * it, sets its scales and anchor and adds the animation's glyphs. `vs`
 * picks the versus wording of the course label. Any other `anim` just
 * records the number.
 */
void SetTextBannerAnim(TextBanner *banner, s32 anim, s32 vs) {
    BannerScale scales[6] = {
        {72.0f, 72.0f},
        {72.0f * 0.8f, 72.0f * 0.8f},
        {72.0f * 0.7f, 72.0f * 0.7f},
        {72.0f * 0.7f, 72.0f * 0.7f},
        {72.0f * 0.7f, 72.0f * 0.7f},
        {72.0f * 0.7f, 72.0f * 0.7f},
    };
    s32 language;

    language = GetLanguage();
    switch (anim) {
    case TEXT_BANNER_FROG_IN:
        ResetTextBanner(banner);
        switch (language) {
        case 0:
            AddTextBannerGlyph(banner, sFrogInJpGlyph03);
            AddTextBannerGlyph(banner, sFrogInJpGlyph01);
            AddTextBannerGlyph(banner, sFrogInJpGlyph05);
            AddTextBannerGlyph(banner, sFrogInJpGlyph02);
            AddTextBannerGlyph(banner, sFrogInJpGlyph00);
            AddTextBannerGlyph(banner, sFrogInJpGlyph04);
            break;
        case 1:
            AddTextBannerGlyph(banner, sFrogInEnGlyph03);
            AddTextBannerGlyph(banner, sFrogInEnGlyph01);
            AddTextBannerGlyph(banner, sFrogInEnGlyph05);
            AddTextBannerGlyph(banner, sFrogInEnGlyph02);
            AddTextBannerGlyph(banner, sFrogInEnGlyph00);
            AddTextBannerGlyph(banner, sFrogInEnGlyph04);
            AddTextBannerGlyph(banner, sFrogInEnGlyph06);
            AddTextBannerGlyph(banner, sFrogInEnGlyph07);
            break;
        case 2:
            AddTextBannerGlyph(banner, sFrogInEsGlyph07);
            AddTextBannerGlyph(banner, sFrogInEsGlyph03);
            AddTextBannerGlyph(banner, sFrogInEsGlyph01);
            AddTextBannerGlyph(banner, sFrogInEsGlyph05);
            AddTextBannerGlyph(banner, sFrogInEsGlyph02);
            AddTextBannerGlyph(banner, sFrogInEsGlyph00);
            AddTextBannerGlyph(banner, sFrogInEsGlyph04);
            AddTextBannerGlyph(banner, sFrogInEsGlyph06);
            AddTextBannerGlyph(banner, sFrogInEsGlyph08);
            AddTextBannerGlyph(banner, sFrogInEsGlyph09);
            AddTextBannerGlyph(banner, sFrogInEsGlyph10);
            break;
        case 3:
            AddTextBannerGlyph(banner, sFrogInFrGlyph01);
            AddTextBannerGlyph(banner, sFrogInFrGlyph03);
            AddTextBannerGlyph(banner, sFrogInFrGlyph02);
            AddTextBannerGlyph(banner, sFrogInFrGlyph00);
            break;
        case 4:
            AddTextBannerGlyph(banner, sFrogInDeGlyph03);
            AddTextBannerGlyph(banner, sFrogInDeGlyph01);
            AddTextBannerGlyph(banner, sFrogInDeGlyph05);
            AddTextBannerGlyph(banner, sFrogInDeGlyph02);
            AddTextBannerGlyph(banner, sFrogInDeGlyph00);
            AddTextBannerGlyph(banner, sFrogInDeGlyph04);
            AddTextBannerGlyph(banner, sFrogInDeGlyph06);
            AddTextBannerGlyph(banner, sFrogInDeGlyph07);
            AddTextBannerGlyph(banner, sFrogInDeGlyph08);
            break;
        case 5:
            AddTextBannerGlyph(banner, sFrogInItGlyph01);
            AddTextBannerGlyph(banner, sFrogInItGlyph03);
            AddTextBannerGlyph(banner, sFrogInItGlyph02);
            AddTextBannerGlyph(banner, sFrogInItGlyph00);
            break;
        }
        SetTextBannerScales(banner, scales[language].x, scales[language].y);
        banner->x = 320.0f;
        banner->y = 240.0f;
        break;
    case TEXT_BANNER_FROG_IN_ONE:
        ResetTextBanner(banner);
        switch (language) {
        case 0:
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph03);
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph01);
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph06);
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph02);
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph05);
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph00);
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph07);
            AddTextBannerGlyph(banner, sFrogInOneJpGlyph04);
            break;
        case 1:
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph03);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph01);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph06);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph02);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph05);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph07);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph04);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph00);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph08);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph09);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph10);
            AddTextBannerGlyph(banner, sFrogInOneEnGlyph11);
            break;
        case 2:
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph12);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph01);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph06);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph02);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph05);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph07);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph04);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph00);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph08);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph09);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph10);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph11);
            AddTextBannerGlyph(banner, sFrogInOneEsGlyph03);
            break;
        case 3:
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph03);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph01);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph06);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph02);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph05);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph07);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph04);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph00);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph08);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph09);
            AddTextBannerGlyph(banner, sFrogInOneFrGlyph10);
            break;
        case 4:
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph03);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph01);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph06);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph02);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph05);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph07);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph04);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph00);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph08);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph09);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph10);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph11);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph12);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph13);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph14);
            AddTextBannerGlyph(banner, sFrogInOneDeGlyph15);
            break;
        case 5:
            AddTextBannerGlyph(banner, sFrogInOneItGlyph02);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph00);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph04);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph01);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph05);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph03);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph06);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph07);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph08);
            AddTextBannerGlyph(banner, sFrogInOneItGlyph09);
            break;
        }
        SetTextBannerScales(banner, scales[language].x, scales[language].y);
        banner->x = 320.0f;
        banner->y = 240.0f;
        break;
    case TEXT_BANNER_GIVE_UP:
        ResetTextBanner(banner);
        switch (language) {
        case 0:
            AddTextBannerGlyph(banner, sGiveUpJpGlyph00);
            AddTextBannerGlyph(banner, sGiveUpJpGlyph01);
            AddTextBannerGlyph(banner, sGiveUpJpGlyph02);
            AddTextBannerGlyph(banner, sGiveUpJpGlyph03);
            AddTextBannerGlyph(banner, sGiveUpJpGlyph04);
            SetTextBannerScales(banner, 72.0f, 72.0f);
            banner->x = 320.0f;
            banner->y = 240.0f;
            break;
        case 1:
            AddTextBannerGlyph(banner, sGiveUpEnGlyph00);
            AddTextBannerGlyph(banner, sGiveUpEnGlyph01);
            AddTextBannerGlyph(banner, sGiveUpEnGlyph02);
            AddTextBannerGlyph(banner, sGiveUpEnGlyph03);
            AddTextBannerGlyph(banner, sGiveUpEnGlyph04);
            AddTextBannerGlyph(banner, sGiveUpEnGlyph05);
            SetTextBannerScales(banner, 72.0f, 72.0f);
            banner->x = 320.0f;
            banner->y = 240.0f;
            break;
        case 2:
            AddTextBannerGlyph(banner, sGiveUpEsGlyph00);
            AddTextBannerGlyph(banner, sGiveUpEsGlyph01);
            AddTextBannerGlyph(banner, sGiveUpEsGlyph02);
            AddTextBannerGlyph(banner, sGiveUpEsGlyph03);
            AddTextBannerGlyph(banner, sGiveUpEsGlyph04);
            AddTextBannerGlyph(banner, sGiveUpEsGlyph05);
            AddTextBannerGlyph(banner, sGiveUpEsGlyph06);
            AddTextBannerGlyph(banner, sGiveUpEsGlyph07);
            SetTextBannerScales(banner, 72.0f, 72.0f);
            banner->x = 320.0f;
            banner->y = 240.0f;
            break;
        case 3:
            AddTextBannerGlyph(banner, sGiveUpFrGlyph00);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph01);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph02);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph03);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph04);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph05);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph06);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph07);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph08);
            AddTextBannerGlyph(banner, sGiveUpFrGlyph09);
            SetTextBannerScales(banner, scales[language].x, scales[language].y);
            banner->x = 320.0f;
            banner->y = 240.0f;
            break;
        case 4:
            AddTextBannerGlyph(banner, sGiveUpDeGlyph00);
            AddTextBannerGlyph(banner, sGiveUpDeGlyph01);
            AddTextBannerGlyph(banner, sGiveUpDeGlyph02);
            AddTextBannerGlyph(banner, sGiveUpDeGlyph03);
            AddTextBannerGlyph(banner, sGiveUpDeGlyph04);
            AddTextBannerGlyph(banner, sGiveUpDeGlyph05);
            AddTextBannerGlyph(banner, sGiveUpDeGlyph06);
            AddTextBannerGlyph(banner, sGiveUpDeGlyph07);
            SetTextBannerScales(banner, scales[language].x, scales[language].y);
            banner->x = 320.0f;
            banner->y = 240.0f;
            break;
        case 5:
            AddTextBannerGlyph(banner, sGiveUpItGlyph00);
            AddTextBannerGlyph(banner, sGiveUpItGlyph01);
            AddTextBannerGlyph(banner, sGiveUpItGlyph02);
            AddTextBannerGlyph(banner, sGiveUpItGlyph03);
            AddTextBannerGlyph(banner, sGiveUpItGlyph04);
            AddTextBannerGlyph(banner, sGiveUpItGlyph05);
            AddTextBannerGlyph(banner, sGiveUpItGlyph06);
            AddTextBannerGlyph(banner, sGiveUpItGlyph07);
            SetTextBannerScales(banner, scales[language].x, scales[language].y);
            banner->x = 320.0f;
            banner->y = 240.0f;
            break;
        }
        break;
    case TEXT_BANNER_OB:
        switch (language) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
            ResetTextBanner(banner);
            AddTextBannerGlyph(banner, sObGlyph00);
            AddTextBannerGlyph(banner, sObGlyph01);
            SetTextBannerScales(banner, 128.0f, 112.0f);
            banner->x = 320.0f;
            banner->y = 240.0f;
            break;
        case 2:
            ResetTextBanner(banner);
            AddTextBannerGlyph(banner, sObEsGlyph00);
            SetTextBannerScales(banner, 128.0f, 112.0f);
            banner->x = 320.0f;
            banner->y = 290.0f;
            break;
        }
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        ResetTextBanner(banner);
        switch (language) {
        case 0:
            AddTextBannerGlyph(banner, sCourse2JpGlyph00);
            AddTextBannerGlyph(banner, sCourse2JpGlyph01);
            AddTextBannerGlyph(banner, sCourse2JpGlyph02);
            AddTextBannerGlyph(banner, sCourse2JpGlyph03);
            break;
        case 1:
            if (vs != 0) {
                AddTextBannerGlyph(banner, sCourseLabelEnVsGlyph06);
                AddTextBannerGlyph(banner, sCourseLabelEnVsGlyph05);
                AddTextBannerGlyph(banner, sCourseLabelEnVsGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelEnVsGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelEnVsGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelEnVsGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelEnVsGlyph03);
            } else {
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph03);
            }
            break;
        case 2:
            if (vs != 0) {
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph07);
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph06);
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph05);
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelEsVsGlyph03);
            } else {
                AddTextBannerGlyph(banner, sCourseLabelEsGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelEsGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelEsGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelEsGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelEsGlyph03);
            }
            break;
        case 3:
            if (vs != 0) {
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph08);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph07);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph06);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph05);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelFrVsGlyph03);
            } else {
                AddTextBannerGlyph(banner, sCourseLabelFrGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelFrGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelFrGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelFrGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelFrGlyph03);
            }
            break;
        case 4:
            if (vs != 0) {
                AddTextBannerGlyph(banner, sCourseLabelDeVsGlyph05);
                AddTextBannerGlyph(banner, sCourseLabelDeVsGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelDeVsGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelDeVsGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelDeVsGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelDeVsGlyph03);
            } else {
                AddTextBannerGlyph(banner, sCourseLabelDeGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelDeGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelDeGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelDeGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelDeGlyph03);
            }
            break;
        case 5:
            if (vs != 0) {
                AddTextBannerGlyph(banner, sCourseLabelItVsGlyph05);
                AddTextBannerGlyph(banner, sCourseLabelItVsGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelItVsGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelItVsGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelItVsGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelItVsGlyph03);
            } else {
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph04);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph00);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph01);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph02);
                AddTextBannerGlyph(banner, sCourseLabelEnItGlyph03);
            }
            break;
        }
        switch (anim) {
        case 10:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sCourse1JpGlyph00);
                AddTextBannerGlyph(banner, sCourse1JpGlyph01);
                AddTextBannerGlyph(banner, sCourse1JpGlyph02);
                AddTextBannerGlyph(banner, sCourse1JpGlyph03);
                AddTextBannerGlyph(banner, sCourse1JpGlyph04);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                AddTextBannerGlyph(banner, sCourse1Glyph01);
                AddTextBannerGlyph(banner, sCourse1Glyph00);
                AddTextBannerGlyph(banner, sCourse1Glyph02);
                AddTextBannerGlyph(banner, sCourse1Glyph03);
                AddTextBannerGlyph(banner, sCourse1Glyph04);
                AddTextBannerGlyph(banner, sCourse1Glyph05);
                AddTextBannerGlyph(banner, sCourse1Glyph06);
                AddTextBannerGlyph(banner, sCourse1Glyph07);
                AddTextBannerGlyph(banner, sCourse1Glyph08);
                AddTextBannerGlyph(banner, sCourse1Glyph09);
                break;
            }
            break;
        case 11:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sCourse2JpGlyph04);
                AddTextBannerGlyph(banner, sCourse2JpGlyph05);
                AddTextBannerGlyph(banner, sCourse2JpGlyph06);
                AddTextBannerGlyph(banner, sCourse2JpGlyph07);
                AddTextBannerGlyph(banner, sCourse2JpGlyph08);
                break;
            case 4:
            case 1:
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph01);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph00);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph02);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph03);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph04);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph05);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph06);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph07);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph08);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph09);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph10);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph11);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph12);
                AddTextBannerGlyph(banner, sCourse2EnDeGlyph13);
                break;
            case 2:
                AddTextBannerGlyph(banner, sCourse2EsGlyph01);
                AddTextBannerGlyph(banner, sCourse2EsGlyph00);
                AddTextBannerGlyph(banner, sCourse2EsGlyph02);
                AddTextBannerGlyph(banner, sCourse2EsGlyph03);
                AddTextBannerGlyph(banner, sCourse2EsGlyph04);
                AddTextBannerGlyph(banner, sCourse2EsGlyph05);
                AddTextBannerGlyph(banner, sCourse2EsGlyph06);
                AddTextBannerGlyph(banner, sCourse2EsGlyph07);
                AddTextBannerGlyph(banner, sCourse2EsGlyph08);
                AddTextBannerGlyph(banner, sCourse2EsGlyph09);
                AddTextBannerGlyph(banner, sCourse2EsGlyph10);
                AddTextBannerGlyph(banner, sCourse2EsGlyph11);
                AddTextBannerGlyph(banner, sCourse2EsGlyph12);
                AddTextBannerGlyph(banner, sCourse2EsGlyph13);
                AddTextBannerGlyph(banner, sCourse2EsGlyph14);
                break;
            case 3:
                AddTextBannerGlyph(banner, sCourse2FrGlyph00);
                AddTextBannerGlyph(banner, sCourse2FrGlyph01);
                AddTextBannerGlyph(banner, sCourse2FrGlyph02);
                AddTextBannerGlyph(banner, sCourse2FrGlyph03);
                AddTextBannerGlyph(banner, sCourse2FrGlyph04);
                AddTextBannerGlyph(banner, sCourse2FrGlyph05);
                AddTextBannerGlyph(banner, sCourse2FrGlyph06);
                AddTextBannerGlyph(banner, sCourse2FrGlyph07);
                break;
            case 5:
                AddTextBannerGlyph(banner, sCourse2ItGlyph01);
                AddTextBannerGlyph(banner, sCourse2ItGlyph00);
                AddTextBannerGlyph(banner, sCourse2ItGlyph02);
                AddTextBannerGlyph(banner, sCourse2ItGlyph03);
                AddTextBannerGlyph(banner, sCourse2ItGlyph04);
                AddTextBannerGlyph(banner, sCourse2ItGlyph05);
                AddTextBannerGlyph(banner, sCourse2ItGlyph06);
                AddTextBannerGlyph(banner, sCourse2ItGlyph07);
                AddTextBannerGlyph(banner, sCourse2ItGlyph08);
                AddTextBannerGlyph(banner, sCourse2ItGlyph09);
                AddTextBannerGlyph(banner, sCourse2ItGlyph10);
                AddTextBannerGlyph(banner, sCourse2ItGlyph11);
                AddTextBannerGlyph(banner, sCourse2ItGlyph12);
                AddTextBannerGlyph(banner, sCourse2ItGlyph13);
                AddTextBannerGlyph(banner, sCourse2ItGlyph14);
                break;
            }
            break;
        case 13:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sCourse4JpGlyph00);
                AddTextBannerGlyph(banner, sCourse4JpGlyph01);
                AddTextBannerGlyph(banner, sCourse4JpGlyph02);
                AddTextBannerGlyph(banner, sCourse4JpGlyph03);
                AddTextBannerGlyph(banner, sCourse4JpGlyph04);
                AddTextBannerGlyph(banner, sCourse4JpGlyph05);
                break;
            case 4:
            case 1:
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph01);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph00);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph02);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph03);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph04);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph05);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph06);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph07);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph08);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph09);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph10);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph11);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph12);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph13);
                AddTextBannerGlyph(banner, sCourse4EnDeGlyph14);
                break;
            case 2:
                AddTextBannerGlyph(banner, sCourse4EsGlyph01);
                AddTextBannerGlyph(banner, sCourse4EsGlyph00);
                AddTextBannerGlyph(banner, sCourse4EsGlyph02);
                AddTextBannerGlyph(banner, sCourse4EsGlyph03);
                AddTextBannerGlyph(banner, sCourse4EsGlyph04);
                AddTextBannerGlyph(banner, sCourse4EsGlyph05);
                AddTextBannerGlyph(banner, sCourse4EsGlyph06);
                AddTextBannerGlyph(banner, sCourse4EsGlyph07);
                AddTextBannerGlyph(banner, sCourse4EsGlyph15);
                AddTextBannerGlyph(banner, sCourse4EsGlyph08);
                AddTextBannerGlyph(banner, sCourse4EsGlyph09);
                AddTextBannerGlyph(banner, sCourse4EsGlyph10);
                AddTextBannerGlyph(banner, sCourse4EsGlyph11);
                AddTextBannerGlyph(banner, sCourse4EsGlyph12);
                AddTextBannerGlyph(banner, sCourse4EsGlyph13);
                AddTextBannerGlyph(banner, sCourse4EsGlyph14);
                break;
            case 3:
                AddTextBannerGlyph(banner, sCourse4FrGlyph01);
                AddTextBannerGlyph(banner, sCourse4FrGlyph00);
                AddTextBannerGlyph(banner, sCourse4FrGlyph02);
                AddTextBannerGlyph(banner, sCourse4FrGlyph03);
                AddTextBannerGlyph(banner, sCourse4FrGlyph04);
                AddTextBannerGlyph(banner, sCourse4FrGlyph05);
                AddTextBannerGlyph(banner, sCourse4FrGlyph06);
                AddTextBannerGlyph(banner, sCourse4FrGlyph07);
                AddTextBannerGlyph(banner, sCourse4FrGlyph08);
                break;
            case 5:
                AddTextBannerGlyph(banner, sCourse4ItGlyph01);
                AddTextBannerGlyph(banner, sCourse4ItGlyph00);
                AddTextBannerGlyph(banner, sCourse4ItGlyph02);
                AddTextBannerGlyph(banner, sCourse4ItGlyph03);
                AddTextBannerGlyph(banner, sCourse4ItGlyph04);
                AddTextBannerGlyph(banner, sCourse4ItGlyph05);
                AddTextBannerGlyph(banner, sCourse4ItGlyph06);
                AddTextBannerGlyph(banner, sCourse4ItGlyph07);
                AddTextBannerGlyph(banner, sCourse4ItGlyph15);
                AddTextBannerGlyph(banner, sCourse4ItGlyph08);
                AddTextBannerGlyph(banner, sCourse4ItGlyph09);
                AddTextBannerGlyph(banner, sCourse4ItGlyph10);
                AddTextBannerGlyph(banner, sCourse4ItGlyph11);
                AddTextBannerGlyph(banner, sCourse4ItGlyph12);
                AddTextBannerGlyph(banner, sCourse4ItGlyph13);
                AddTextBannerGlyph(banner, sCourse4ItGlyph14);
                AddTextBannerGlyph(banner, sCourse4ItGlyph16);
                AddTextBannerGlyph(banner, sCourse4ItGlyph17);
                AddTextBannerGlyph(banner, sCourse4ItGlyph18);
                break;
            }
            break;
        case 12:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sCourse3JpGlyph00);
                AddTextBannerGlyph(banner, sCourse3JpGlyph01);
                AddTextBannerGlyph(banner, sCourse3JpGlyph02);
                AddTextBannerGlyph(banner, sCourse3JpGlyph03);
                AddTextBannerGlyph(banner, sCourse3JpGlyph04);
                AddTextBannerGlyph(banner, sCourse3JpGlyph05);
                AddTextBannerGlyph(banner, sCourse3JpGlyph06);
                AddTextBannerGlyph(banner, sCourse3JpGlyph07);
                break;
            case 4:
            case 1:
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph01);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph00);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph02);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph03);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph04);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph05);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph06);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph07);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph08);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph09);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph10);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph11);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph12);
                AddTextBannerGlyph(banner, sCourse3EnDeGlyph13);
                break;
            case 2:
                AddTextBannerGlyph(banner, sCourse3EsGlyph01);
                AddTextBannerGlyph(banner, sCourse3EsGlyph00);
                AddTextBannerGlyph(banner, sCourse3EsGlyph02);
                AddTextBannerGlyph(banner, sCourse3EsGlyph03);
                AddTextBannerGlyph(banner, sCourse3EsGlyph04);
                AddTextBannerGlyph(banner, sCourse3EsGlyph05);
                AddTextBannerGlyph(banner, sCourse3EsGlyph06);
                AddTextBannerGlyph(banner, sCourse3EsGlyph07);
                AddTextBannerGlyph(banner, sCourse3EsGlyph08);
                AddTextBannerGlyph(banner, sCourse3EsGlyph09);
                AddTextBannerGlyph(banner, sCourse3EsGlyph10);
                AddTextBannerGlyph(banner, sCourse3EsGlyph11);
                AddTextBannerGlyph(banner, sCourse3EsGlyph12);
                AddTextBannerGlyph(banner, sCourse3EsGlyph13);
                AddTextBannerGlyph(banner, sCourse3EsGlyph14);
                break;
            case 3:
                AddTextBannerGlyph(banner, sCourse3FrGlyph00);
                AddTextBannerGlyph(banner, sCourse3FrGlyph01);
                AddTextBannerGlyph(banner, sCourse3FrGlyph02);
                AddTextBannerGlyph(banner, sCourse3FrGlyph03);
                AddTextBannerGlyph(banner, sCourse3FrGlyph04);
                AddTextBannerGlyph(banner, sCourse3FrGlyph05);
                AddTextBannerGlyph(banner, sCourse3FrGlyph06);
                AddTextBannerGlyph(banner, sCourse3FrGlyph07);
                break;
            case 5:
                AddTextBannerGlyph(banner, sCourse3ItGlyph09);
                AddTextBannerGlyph(banner, sCourse3ItGlyph08);
                AddTextBannerGlyph(banner, sCourse3ItGlyph10);
                AddTextBannerGlyph(banner, sCourse3ItGlyph11);
                AddTextBannerGlyph(banner, sCourse3ItGlyph12);
                AddTextBannerGlyph(banner, sCourse3ItGlyph13);
                AddTextBannerGlyph(banner, sCourse3ItGlyph14);
                AddTextBannerGlyph(banner, sCourse3ItGlyph00);
                AddTextBannerGlyph(banner, sCourse3ItGlyph01);
                AddTextBannerGlyph(banner, sCourse3ItGlyph02);
                AddTextBannerGlyph(banner, sCourse3ItGlyph03);
                AddTextBannerGlyph(banner, sCourse3ItGlyph04);
                AddTextBannerGlyph(banner, sCourse3ItGlyph05);
                AddTextBannerGlyph(banner, sCourse3ItGlyph06);
                AddTextBannerGlyph(banner, sCourse3ItGlyph07);
                break;
            }
            break;
        case 14:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sCourse5JpGlyph00);
                AddTextBannerGlyph(banner, sCourse5JpGlyph01);
                AddTextBannerGlyph(banner, sCourse5JpGlyph02);
                AddTextBannerGlyph(banner, sCourse5JpGlyph03);
                AddTextBannerGlyph(banner, sCourse5JpGlyph04);
                AddTextBannerGlyph(banner, sCourse5JpGlyph05);
                AddTextBannerGlyph(banner, sCourse5JpGlyph06);
                AddTextBannerGlyph(banner, sCourse5JpGlyph07);
                AddTextBannerGlyph(banner, sCourse5JpGlyph08);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                AddTextBannerGlyph(banner, sCourse5Glyph01);
                AddTextBannerGlyph(banner, sCourse5Glyph00);
                AddTextBannerGlyph(banner, sCourse5Glyph02);
                AddTextBannerGlyph(banner, sCourse5Glyph03);
                AddTextBannerGlyph(banner, sCourse5Glyph04);
                AddTextBannerGlyph(banner, sCourse5Glyph05);
                AddTextBannerGlyph(banner, sCourse5Glyph06);
                AddTextBannerGlyph(banner, sCourse5Glyph07);
                AddTextBannerGlyph(banner, sCourse5Glyph08);
                break;
            case 5:
                AddTextBannerGlyph(banner, sCourse5ItGlyph00);
                AddTextBannerGlyph(banner, sCourse5ItGlyph01);
                AddTextBannerGlyph(banner, sCourse5ItGlyph02);
                AddTextBannerGlyph(banner, sCourse5ItGlyph03);
                AddTextBannerGlyph(banner, sCourse5ItGlyph04);
                AddTextBannerGlyph(banner, sCourse5ItGlyph05);
                AddTextBannerGlyph(banner, sCourse5ItGlyph06);
                AddTextBannerGlyph(banner, sCourse5ItGlyph07);
                break;
            }
            break;
        }
        SetTextBannerScales(banner, 160.0f, 160.0f);
        banner->x = 320.0f;
        banner->y = 240.0f;
        break;
    case 15:
        ResetTextBanner(banner);
        AddTextBannerGlyph(banner, sResultsPlace15Glyph00);
        SetTextBannerScales(banner, 168.0f, 72.0f);
        banner->x = 0.0f;
        banner->y = 0.0f;
        break;
    case 16:
        ResetTextBanner(banner);
        AddTextBannerGlyph(banner, sResultsPlace16Glyph00);
        SetTextBannerScales(banner, 216.0f, 72.0f);
        banner->x = 0.0f;
        banner->y = 0.0f;
        break;
    case 17:
        ResetTextBanner(banner);
        AddTextBannerGlyph(banner, sResultsPlaceGlyph00);
        SetTextBannerScales(banner, 120.0f, 72.0f);
        banner->x = 0.0f;
        banner->y = 0.0f;
        break;
    case 18:
        ResetTextBanner(banner);
        AddTextBannerGlyph(banner, sResultsPlaceGlyph00);
        SetTextBannerScales(banner, 150.0f, 72.0f);
        banner->x = 0.0f;
        banner->y = 0.0f;
        break;
    case 19:
        ResetTextBanner(banner);
        AddTextBannerGlyph(banner, sResultsPlaceGlyph00);
        SetTextBannerScales(banner, 136.0f, 72.0f);
        banner->x = 0.0f;
        banner->y = 0.0f;
        break;
    case 20:
        ResetTextBanner(banner);
        AddTextBannerGlyph(banner, sResultsPlaceGlyph00);
        SetTextBannerScales(banner, 136.0f, 72.0f);
        banner->x = 0.0f;
        banner->y = 0.0f;
        break;
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
        ResetTextBanner(banner);
        switch (anim) {
        case 21:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sPlanet0TitleJpGlyph00);
                AddTextBannerGlyph(banner, sPlanet0TitleJpGlyph01);
                AddTextBannerGlyph(banner, sPlanet0TitleJpGlyph02);
                AddTextBannerGlyph(banner, sPlanet0TitleJpGlyph03);
                AddTextBannerGlyph(banner, sPlanet0TitleJpGlyph04);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph00);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph01);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph02);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph03);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph04);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph05);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph06);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph07);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph08);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph09);
                break;
            case 5:
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph00);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph01);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph02);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph03);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph04);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph05);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph06);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph07);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph08);
                AddTextBannerGlyph(banner, sPlanet0TitleGlyph09);
                break;
            }
            break;
        case 22:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sPlanet1TitleJpGlyph00);
                AddTextBannerGlyph(banner, sPlanet1TitleJpGlyph01);
                AddTextBannerGlyph(banner, sPlanet1TitleJpGlyph02);
                AddTextBannerGlyph(banner, sPlanet1TitleJpGlyph03);
                AddTextBannerGlyph(banner, sPlanet1TitleJpGlyph04);
                break;
            case 4:
            case 1:
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph10);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph13);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph00);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph01);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph02);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph03);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph04);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph05);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph06);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph07);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph08);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph09);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph11);
                AddTextBannerGlyph(banner, sPlanet1TitleEnDeGlyph12);
                break;
            case 2:
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph10);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph11);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph14);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph00);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph01);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph02);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph05);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph04);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph07);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph06);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph03);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph08);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph09);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph12);
                AddTextBannerGlyph(banner, sPlanet1TitleEsGlyph13);
                break;
            case 3:
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph00);
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph01);
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph02);
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph03);
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph04);
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph05);
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph06);
                AddTextBannerGlyph(banner, sPlanet1TitleFrGlyph07);
                break;
            case 5:
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph10);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph11);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph14);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph00);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph01);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph02);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph05);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph04);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph07);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph06);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph03);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph08);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph09);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph12);
                AddTextBannerGlyph(banner, sPlanet1TitleItGlyph13);
                break;
            }
            break;
        case 23:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph00);
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph01);
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph02);
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph03);
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph04);
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph05);
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph06);
                AddTextBannerGlyph(banner, sPlanet2TitleJpGlyph07);
                break;
            case 4:
            case 1:
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph10);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph13);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph00);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph01);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph02);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph03);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph04);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph05);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph06);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph07);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph08);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph09);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph11);
                AddTextBannerGlyph(banner, sPlanet2TitleEnDeGlyph12);
                break;
            case 2:
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph10);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph11);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph14);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph00);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph01);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph02);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph03);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph04);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph05);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph06);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph07);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph08);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph09);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph12);
                AddTextBannerGlyph(banner, sPlanet2TitleEsGlyph13);
                break;
            case 3:
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph00);
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph01);
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph02);
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph03);
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph04);
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph05);
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph06);
                AddTextBannerGlyph(banner, sPlanet2TitleFrGlyph07);
                break;
            case 5:
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph10);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph11);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph14);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph00);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph01);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph02);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph03);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph04);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph05);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph06);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph07);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph08);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph09);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph12);
                AddTextBannerGlyph(banner, sPlanet2TitleItGlyph13);
                break;
            }
            break;
        case 24:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sPlanet3TitleJpGlyph00);
                AddTextBannerGlyph(banner, sPlanet3TitleJpGlyph01);
                AddTextBannerGlyph(banner, sPlanet3TitleJpGlyph02);
                AddTextBannerGlyph(banner, sPlanet3TitleJpGlyph03);
                AddTextBannerGlyph(banner, sPlanet3TitleJpGlyph04);
                AddTextBannerGlyph(banner, sPlanet3TitleJpGlyph05);
                break;
            case 4:
            case 1:
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph10);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph11);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph14);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph00);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph01);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph02);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph03);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph04);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph05);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph06);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph07);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph08);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph09);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph12);
                AddTextBannerGlyph(banner, sPlanet3TitleEnDeGlyph13);
                break;
            case 2:
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph10);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph11);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph14);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph00);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph01);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph02);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph03);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph04);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph05);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph06);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph07);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph08);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph09);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph12);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph13);
                AddTextBannerGlyph(banner, sPlanet3TitleEsGlyph15);
                break;
            case 3:
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph00);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph01);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph02);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph03);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph04);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph05);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph06);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph07);
                AddTextBannerGlyph(banner, sPlanet3TitleFrGlyph08);
                break;
            case 5:
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph10);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph11);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph14);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph00);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph01);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph02);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph03);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph04);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph05);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph06);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph07);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph08);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph09);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph12);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph13);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph15);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph16);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph17);
                AddTextBannerGlyph(banner, sPlanet3TitleItGlyph18);
                break;
            }
            break;
        case 25:
            switch (language) {
            case 0:
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph00);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph01);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph02);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph03);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph04);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph05);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph06);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph07);
                AddTextBannerGlyph(banner, sPlanet4TitleJpGlyph08);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph00);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph01);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph02);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph03);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph04);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph05);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph06);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph07);
                AddTextBannerGlyph(banner, sPlanet4TitleGlyph08);
                break;
            case 5:
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph00);
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph01);
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph02);
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph03);
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph04);
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph05);
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph06);
                AddTextBannerGlyph(banner, sPlanet4TitleItGlyph07);
                break;
            }
            break;
        }
        SetTextBannerScales(banner, 160.0f, 160.0f);
        banner->x = 320.0f;
        banner->y = 240.0f;
        break;
    }
    banner->anim = anim;
}

/**
 * @note Address: 0x800A210C
 * @note Size: 0x8
 */
s32 GetTextBannerAnim(TextBanner *banner) {
    return banner->anim;
}

/**
 * @note Address: 0x800A20D8
 * @note Size: 0x34
 *
 * Appends a glyph (5 curve channels) while there is room.
 */
BOOL AddTextBannerGlyph(TextBanner *banner, CurveChannel *glyph) {
    u16 count = banner->count;
    u16 capacity = banner->capacity;

    if (count < capacity) {
        banner->count = count + 1;
        banner->glyphs[count] = glyph;
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x800A20CC
 * @note Size: 0xC
 */
void SetTextBannerAnchor(TextBanner *banner, f32 x, f32 y) {
    banner->x = x;
    banner->y = y;
}

/**
 * @note Address: 0x800A20B4
 * @note Size: 0x18
 *
 * Advances the banner's clock by `dt` seconds.
 */
void AdvanceTextBanner(TextBanner *banner, f32 dt) {
    if (banner != NULL) {
        KERO_TWEEN(&banner->elapsed);
        banner->elapsed += dt;
    }
}

/**
 * @note Address: 0x800A1F4C
 * @note Size: 0x168
 *
 * Writes each glyph's four corners at the current frame to `out`, 8 floats
 * a glyph, laid out as DrawTextBanner draws them: its position channel scaled
 * by posScale and offset by the anchor (y flipped), plus its corner channels
 * scaled by quadScale.
 */
void EvaluateTextBannerCorners(TextBanner *banner, f32 *out) {
    f32 frame = 30.0f * banner->elapsed;
    s32 i;

    for (i = 0; i < banner->count; i++) {
        f32 values[5][6];
        s32 c;

        for (c = 0; c < 5; c++) {
            EvaluateCurveChannel(&banner->glyphs[i][c], 6, values[c], frame);
        }
        values[0][0] = values[0][0] * banner->posScale + banner->x;
        values[0][1] = -values[0][1] * banner->posScale + banner->y;

        out[0] = banner->quadScale * values[1][0] + values[0][0];
        out[1] = -(banner->quadScale * values[1][1] - values[0][1]);
        out[2] = banner->quadScale * values[2][0] + values[0][0];
        out[3] = -(banner->quadScale * values[2][1] - values[0][1]);
        out[4] = banner->quadScale * values[3][0] + values[0][0];
        out[5] = -(banner->quadScale * values[3][1] - values[0][1]);
        out[6] = banner->quadScale * values[4][0] + values[0][0];
        out[7] = -(banner->quadScale * values[4][1] - values[0][1]);
        out += 8;
    }
}

/**
 * @note Address: 0x800A1E9C
 * @note Size: 0xB0
 *
 * TRUE once every channel of every glyph is past its last key (a NULL
 * banner counts as finished).
 */
s32 IsTextBannerFinished(TextBanner *banner) {
    if (banner != NULL) {
        s32 count = banner->count;
        s32 threshold = (30.0f * banner->elapsed);
        s32 i;

        for (i = 0; i < count; i++) {
            if (banner->glyphs[i][0].lastFrame > threshold) {
                return FALSE;
            }
            if (banner->glyphs[i][1].lastFrame > threshold) {
                return FALSE;
            }
            if (banner->glyphs[i][2].lastFrame > threshold) {
                return FALSE;
            }
            if (banner->glyphs[i][3].lastFrame > threshold) {
                return FALSE;
            }
            if (banner->glyphs[i][4].lastFrame > threshold) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/**
 * @note Address: 0x800A1E6C
 * @note Size: 0x30
 *
 * TRUE when the banner has an animation with glyphs.
 */
s32 IsTextBannerActive(TextBanner *banner) {
    if ((banner != NULL) && (banner->anim != 0) && (banner->count != 0)) {
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800A1BE0
 * @note Size: 0x28C
 *
 * Evaluates every glyph at the current frame - its position channel scaled
 * by posScale and offset by the anchor (y flipped), its four corner channels
 * scaled by quadScale - then draws `quadCount` of them as quads textured
 * from `texture` with `uvRects`.
 */
void DrawTextBanner(TextBanner *banner, TextureCacheEntry *texture, UvRect *uvRects, s32 quadCount, f32 depth) {
    f32 corners[50][8];
    f32 *quad;
    s32 i;

    EvaluateTextBannerCorners(banner, corners[0]);

    BindTexture(texture->boundIndex);
    SetPosTexVtxFormat();
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0U);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
    quad = corners[0];
    for (i = 0; i < quadCount; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvRects->u0, uvRects->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvRects->u1, uvRects->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvRects->u1, uvRects->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvRects->u0, uvRects->v1);
        quad += 8;
        uvRects++;
    }
    GXEnd();
}
