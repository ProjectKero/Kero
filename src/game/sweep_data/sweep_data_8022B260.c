/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/CurveKey.h"
#include "game/sweep_data/sweep_data_8021B318.h"
#include "game/sweep_data/sweep_data_8022B260.h"

#pragma force_active on


/* Four single-key arrays (g_textBannerCurves59Keys15, g_textBannerCurves59Keys25, g_textBannerCurves59Keys30,
   g_textBannerCurves59Keys35) have a small values[2] (-0.01 to -0.03) with values[1] = 0.6;
   it is 0 in every other key.

   The three per-tier wrapper tables in this file (previously `struct {
   u8 b1[N]; struct { void* ptr0; u8 data1[4]; } entries[M]; void* pXXX; }`,
   the same shape sibling file sweep_data_8021B318.c's g_textBannerCurves46 already
   established but left with generic field names) decode cleanly too:
   - `b1` is exactly 4 real CurveKey records (176 bytes) plus one
     more 4-byte tag in the exact same 2×u16 shape used everywhere in
     `entries[]` below (see next paragraph) - typed here as `records[4]`
     plus `selfTag`. Every one of the 3 wrappers' `selfTag` decodes to the
     identical {1, 0}; why a tag shaped like the "singleton" role (see
     below) is attached to `records` itself is not established - typed
     honestly, not guessed at.
   - `entries[]`'s trailing `u8 data1[4]` is a clean 2×u16 pair in every
     one of the 192 total entries across all 3 wrappers, confirmed by an
     exhaustive positional scan: entries repeat in fixed runs of exactly
     5 with zero exceptions - 4 consecutive entries sharing one identical
     {4, groupKey} tag, followed by exactly one {1, 0} "singleton" entry.
     `groupKey` is a real value, not arbitrary: for every run checked
     against a locally-defined (non-extern) member, it exactly matches
     that member's own real last-record `key`. `groupSize` (the leading
     4-or-1) is NOT that specific pointer's own record count, though it
     often coincides - proven by g_textBannerCurves58Keys05, a genuine single-record
     (0x2C) blob that still carries the same groupSize==4 tag as its
     4-record groupmates g_textBannerCurves58Keys06/3EC/54C. It is a constant per-run
     role marker instead, hence `SweepGroupTag { groupSize; groupKey; }`
     rather than a literal count. Each wrapper's trailing `void* pXXX`
     (renamed `finalGroupExtra`) supplies the missing 5th/singleton slot
     for the table's own final run, whose other 4 members are the table's
     own self-reference plus its 3 immediate predecessors - the same role
     every other run's singleton plays via an ordinary `entries[]` pair,
     just carried out of band because the wrapper's own last `entries[]`
     slot is already spent on the self-reference. */


typedef struct {
    u16 groupSize;   /* 4 for a tier's main run, 1 for its trailing singleton */
    u16 groupKey;    /* shared tier id, == that run's real last `key`; 0 for the singleton */
} SweepGroupTag;

typedef struct {
    void* ptr;
    SweepGroupTag tag;
} SweepGroupEntry;

CurveKey g_textBannerCurves58Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17, 0},
    {{0.14f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves58Keys05[1] = {
    {{-0.81f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21, 0},
    {{-0.14f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves58Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21, 0},
    {{0.14f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves58Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21, 0},
    {{-0.14f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves58Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21, 0},
    {{0.14f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves58Keys10[1] = {
    {{-0.615f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25, 0},
    {{-0.14f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves58Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25, 0},
    {{0.14f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves58Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25, 0},
    {{-0.14f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves58Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25, 0},
    {{0.14f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves58Keys15[1] = {
    {{-0.358f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29, 0},
    {{-0.14f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves58Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29, 0},
    {{0.14f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves58Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29, 0},
    {{-0.14f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves58Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29, 0},
    {{0.14f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves58Keys20[1] = {
    {{-0.115f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33, 0},
    {{-0.14f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves58Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33, 0},
    {{0.14f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves58Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33, 0},
    {{-0.14f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves58Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33, 0},
    {{0.14f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves58Keys25[1] = {
    {{0.115f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37, 0},
    {{-0.14f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves58Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37, 0},
    {{0.14f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves58Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37, 0},
    {{-0.14f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves58Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37, 0},
    {{0.14f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves58Keys30[1] = {
    {{0.355f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41, 0},
    {{-0.14f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves58Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41, 0},
    {{0.14f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves58Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41, 0},
    {{-0.14f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves58Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41, 0},
    {{0.14f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves58Keys35[1] = {
    {{0.6f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45, 0},
    {{-0.14f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves58Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45, 0},
    {{0.14f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves58Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45, 0},
    {{-0.14f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves58Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45, 0},
    {{0.14f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves58Keys40[1] = {
    {{0.79f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, 0.4f}, 49, 0},
    {{-0.14f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves58Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, 0.4f}, 49, 0},
    {{0.14f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves58Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, -0.4f}, 49, 0},
    {{-0.14f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves58Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, -0.4f}, 49, 0},
    {{0.14f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves58Keys45[1] = {
    {{1.0f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves58Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{-0.4f, 0.4f}, 54, 0},
    {{-0.14f, 0.14f}, 56, 1},
};

CurveKey g_textBannerCurves58Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{0.4f, 0.4f}, 54, 0},
    {{0.14f, 0.14f}, 56, 1},
};

CurveKey g_textBannerCurves58Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{-0.4f, -0.4f}, 54, 0},
    {{-0.14f, -0.14f}, 56, 1},
};

struct {
    CurveKey records[4];
    SweepGroupTag selfTag;
    SweepGroupEntry entries[49];
    void* finalGroupExtra;
} g_textBannerCurves58 = {
    {
        {{0}, 0, 1},
        {{0}, 52, 1},
        {{0.4f, -0.4f}, 54, 0},
        {{0.14f, -0.14f}, 56, 1},
    },
    { 1, 0 },
    {
        { (void*)g_textBannerCurves58Keys00, { 4, 19 } },
        { (void*)g_textBannerCurves58Keys01, { 4, 19 } },
        { (void*)g_textBannerCurves58Keys02, { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves58Keys03), { 4, 19 } },
        { (void*)g_textBannerCurves58Keys04, { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys05), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves58Keys06), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves58Keys07), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves58Keys08), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves58Keys09), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys10), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves58Keys11), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves58Keys12), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves58Keys13), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves58Keys14), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys15), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves58Keys16), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves58Keys17), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves58Keys18), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves58Keys19), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys20), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves58Keys21), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves58Keys22), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves58Keys23), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves58Keys24), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys25), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves58Keys26), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves58Keys27), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves58Keys28), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves58Keys29), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys30), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves58Keys31), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves58Keys32), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves58Keys33), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves58Keys34), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys35), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves58Keys36), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves58Keys37), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves58Keys38), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves58Keys39), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys40), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves58Keys41), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves58Keys42), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves58Keys43), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves58Keys44), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves58Keys45), { 4, 56 } },
        { (void*)((u8*)g_textBannerCurves58Keys46), { 4, 56 } },
        { (void*)((u8*)g_textBannerCurves58Keys47), { 4, 56 } },
        { (void*)((u8*)&g_textBannerCurves58), { 4, 56 } },
    },
    (void*)((u8*)g_textBannerCurves58Keys48),
};

CurveKey g_textBannerCurves59Keys00[1] = {
    {{-0.865f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25, 0},
    {{-0.11f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves59Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25, 0},
    {{0.11f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves59Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25, 0},
    {{-0.11f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves59Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25, 0},
    {{0.11f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves59Keys05[1] = {
    {{-0.665f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29, 0},
    {{-0.11f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves59Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29, 0},
    {{0.11f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves59Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29, 0},
    {{-0.11f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves59Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29, 0},
    {{0.11f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves59Keys10[1] = {
    {{-0.475f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33, 0},
    {{-0.11f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves59Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33, 0},
    {{0.11f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves59Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33, 0},
    {{-0.11f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves59Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33, 0},
    {{0.11f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves59Keys15[1] = {
    {{-0.31f, 0.6f, -0.02f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37, 0},
    {{-0.11f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves59Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37, 0},
    {{0.11f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves59Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37, 0},
    {{-0.11f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves59Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37, 0},
    {{0.11f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves59Keys20[1] = {
    {{-0.055f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41, 0},
    {{-0.11f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves59Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41, 0},
    {{0.11f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves59Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41, 0},
    {{-0.11f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves59Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41, 0},
    {{0.11f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves59Keys25[1] = {
    {{0.135f, 0.6f, -0.01f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45, 0},
    {{-0.11f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves59Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45, 0},
    {{0.11f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves59Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45, 0},
    {{-0.11f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves59Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45, 0},
    {{0.11f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves59Keys30[1] = {
    {{0.315f, 0.6f, -0.015f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49, 0},
    {{-0.11f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves59Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49, 0},
    {{0.11f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves59Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49, 0},
    {{-0.11f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves59Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49, 0},
    {{0.11f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves59Keys35[1] = {
    {{0.5f, 0.6f, -0.03f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53, 0},
    {{-0.11f, 0.14f}, 55, 1},
};

CurveKey g_textBannerCurves59Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53, 0},
    {{0.11f, 0.14f}, 55, 1},
};

CurveKey g_textBannerCurves59Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53, 0},
    {{-0.11f, -0.14f}, 55, 1},
};

CurveKey g_textBannerCurves59Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53, 0},
    {{0.11f, -0.14f}, 55, 1},
};

CurveKey g_textBannerCurves59Keys40[1] = {
    {{0.665f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57, 0},
    {{-0.11f, 0.14f}, 59, 1},
};

CurveKey g_textBannerCurves59Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57, 0},
    {{0.11f, 0.14f}, 59, 1},
};

CurveKey g_textBannerCurves59Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57, 0},
    {{-0.11f, -0.14f}, 59, 1},
};

CurveKey g_textBannerCurves59Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57, 0},
    {{0.11f, -0.14f}, 59, 1},
};

CurveKey g_textBannerCurves59Keys45[1] = {
    {{0.85f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61, 0},
    {{-0.11f, 0.14f}, 63, 1},
};

CurveKey g_textBannerCurves59Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61, 0},
    {{0.11f, 0.14f}, 63, 1},
};

CurveKey g_textBannerCurves59Keys49[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61, 0},
    {{-0.11f, -0.14f}, 63, 1},
};

CurveKey g_textBannerCurves59Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61, 0},
    {{0.11f, -0.14f}, 63, 1},
};

CurveKey g_textBannerCurves59Keys50[1] = {
    {{-1.24f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17, 0},
    {{-0.11f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves59Keys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17, 0},
    {{0.11f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves59Keys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17, 0},
    {{-0.11f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves59Keys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17, 0},
    {{0.11f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves59Keys55[1] = {
    {{1.045f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys56[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65, 0},
    {{-0.11f, 0.14f}, 67, 1},
};

CurveKey g_textBannerCurves59Keys57[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65, 0},
    {{0.11f, 0.14f}, 67, 1},
};

CurveKey g_textBannerCurves59Keys59[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65, 0},
    {{-0.11f, -0.14f}, 67, 1},
};

CurveKey g_textBannerCurves59Keys58[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65, 0},
    {{0.11f, -0.14f}, 67, 1},
};

CurveKey g_textBannerCurves59Keys60[1] = {
    {{1.24f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69, 0},
    {{-0.11f, 0.14f}, 71, 1},
};

CurveKey g_textBannerCurves59Keys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69, 0},
    {{0.11f, 0.14f}, 71, 1},
};

CurveKey g_textBannerCurves59Keys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69, 0},
    {{-0.11f, -0.14f}, 71, 1},
};

CurveKey g_textBannerCurves59Keys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69, 0},
    {{0.11f, -0.14f}, 71, 1},
};

CurveKey g_textBannerCurves59Keys65[1] = {
    {{-1.06f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves59Keys66[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21, 0},
    {{-0.11f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves59Keys67[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21, 0},
    {{0.11f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves59Keys68[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21, 0},
    {{-0.11f, -0.14f}, 23, 1},
};

struct {
    CurveKey records[4];
    SweepGroupTag selfTag;
    SweepGroupEntry entries[69];
    void* finalGroupExtra;
} g_textBannerCurves59 = {
    {
        {{0}, 0, 1},
        {{0}, 19, 1},
        {{0.33f, -0.4f}, 21, 0},
        {{0.11f, -0.14f}, 23, 1},
    },
    { 1, 0 },
    {
        { (void*)((u8*)g_textBannerCurves59Keys00), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves59Keys01), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves59Keys02), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves59Keys03), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves59Keys04), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys05), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves59Keys06), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves59Keys07), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves59Keys08), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves59Keys09), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys10), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves59Keys11), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves59Keys12), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves59Keys13), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves59Keys14), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys15), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves59Keys16), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves59Keys17), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves59Keys18), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves59Keys19), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys20), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves59Keys21), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves59Keys22), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves59Keys23), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves59Keys24), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys25), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves59Keys26), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves59Keys27), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves59Keys28), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves59Keys29), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys30), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves59Keys31), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves59Keys32), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves59Keys33), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves59Keys34), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys35), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves59Keys36), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves59Keys37), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves59Keys38), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves59Keys39), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys40), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves59Keys41), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves59Keys42), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves59Keys43), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves59Keys44), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys45), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves59Keys46), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves59Keys47), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves59Keys48), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves59Keys49), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys50), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves59Keys51), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves59Keys52), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves59Keys53), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves59Keys54), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys55), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves59Keys56), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves59Keys57), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves59Keys58), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves59Keys59), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys60), { 4, 71 } },
        { (void*)((u8*)g_textBannerCurves59Keys61), { 4, 71 } },
        { (void*)((u8*)g_textBannerCurves59Keys62), { 4, 71 } },
        { (void*)((u8*)g_textBannerCurves59Keys63), { 4, 71 } },
        { (void*)((u8*)g_textBannerCurves59Keys64), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves59Keys65), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves59Keys66), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves59Keys67), { 4, 23 } },
        { (void*)((u8*)&g_textBannerCurves59), { 4, 23 } },
    },
    (void*)((u8*)g_textBannerCurves59Keys68),
};

CurveKey g_textBannerCurves60Keys00[1] = {
    {{-0.73f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29, 0},
    {{-0.11f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves60Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29, 0},
    {{0.11f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves60Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29, 0},
    {{-0.11f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves60Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29, 0},
    {{0.11f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves60Keys05[1] = {
    {{-0.54f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33, 0},
    {{-0.11f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves60Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33, 0},
    {{0.11f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves60Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33, 0},
    {{-0.11f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves60Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33, 0},
    {{0.11f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves60Keys10[1] = {
    {{-0.38f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37, 0},
    {{-0.11f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves60Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37, 0},
    {{0.11f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves60Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37, 0},
    {{-0.11f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves60Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37, 0},
    {{0.11f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves60Keys15[1] = {
    {{-0.1f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41, 0},
    {{-0.11f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves60Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41, 0},
    {{0.11f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves60Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41, 0},
    {{-0.11f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves60Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41, 0},
    {{0.11f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves60Keys20[1] = {
    {{0.09f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45, 0},
    {{-0.11f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves60Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45, 0},
    {{0.11f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves60Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45, 0},
    {{-0.11f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves60Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45, 0},
    {{0.11f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves60Keys25[1] = {
    {{0.3f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49, 0},
    {{-0.11f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves60Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49, 0},
    {{0.11f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves60Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49, 0},
    {{-0.11f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves60Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49, 0},
    {{0.11f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves60Keys30[1] = {
    {{0.5f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53, 0},
    {{-0.11f, 0.14f}, 55, 1},
};

CurveKey g_textBannerCurves60Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53, 0},
    {{0.11f, 0.14f}, 55, 1},
};

CurveKey g_textBannerCurves60Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53, 0},
    {{-0.11f, -0.14f}, 55, 1},
};

CurveKey g_textBannerCurves60Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53, 0},
    {{0.11f, -0.14f}, 55, 1},
};

CurveKey g_textBannerCurves60Keys35[1] = {
    {{0.68f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57, 0},
    {{-0.11f, 0.14f}, 59, 1},
};

CurveKey g_textBannerCurves60Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57, 0},
    {{0.11f, 0.14f}, 59, 1},
};

CurveKey g_textBannerCurves60Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57, 0},
    {{-0.11f, -0.14f}, 59, 1},
};

CurveKey g_textBannerCurves60Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57, 0},
    {{0.11f, -0.14f}, 59, 1},
};

CurveKey g_textBannerCurves60Keys40[1] = {
    {{0.81f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61, 0},
    {{-0.11f, 0.14f}, 63, 1},
};

CurveKey g_textBannerCurves60Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61, 0},
    {{0.11f, 0.14f}, 63, 1},
};

CurveKey g_textBannerCurves60Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61, 0},
    {{-0.11f, -0.14f}, 63, 1},
};

CurveKey g_textBannerCurves60Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61, 0},
    {{0.11f, -0.14f}, 63, 1},
};

CurveKey g_textBannerCurves60Keys45[1] = {
    {{0.96f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65, 0},
    {{-0.11f, 0.14f}, 67, 1},
};

CurveKey g_textBannerCurves60Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65, 0},
    {{0.11f, 0.14f}, 67, 1},
};

CurveKey g_textBannerCurves60Keys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65, 0},
    {{-0.11f, -0.14f}, 67, 1},
};

CurveKey g_textBannerCurves60Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65, 0},
    {{0.11f, -0.14f}, 67, 1},
};

CurveKey g_textBannerCurves60Keys50[1] = {
    {{-1.3f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17, 0},
    {{-0.11f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves60Keys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17, 0},
    {{0.11f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves60Keys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17, 0},
    {{-0.11f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves60Keys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17, 0},
    {{0.11f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves60Keys55[1] = {
    {{-1.13f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21, 0},
    {{-0.11f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves60Keys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21, 0},
    {{0.11f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves60Keys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21, 0},
    {{-0.11f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves60Keys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21, 0},
    {{0.11f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves60Keys60[1] = {
    {{1.13f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69, 0},
    {{-0.11f, 0.14f}, 71, 1},
};

/* Record 0 is also referenced mid-record (+0x11) by sweep_data_801733B0.c. */
CurveKey g_textStringBlob_7011[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69, 0},
    {{0.11f, 0.14f}, 71, 1},
};

CurveKey g_textBannerCurves60Keys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69, 0},
    {{-0.11f, -0.14f}, 71, 1},
};

CurveKey g_textBannerCurves60Keys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69, 0},
    {{0.11f, -0.14f}, 71, 1},
};

CurveKey g_textBannerCurves60Keys64[1] = {
    {{1.3f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys65[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73, 0},
    {{-0.11f, 0.14f}, 75, 1},
};

CurveKey g_textBannerCurves60Keys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73, 0},
    {{0.11f, 0.14f}, 75, 1},
};

CurveKey g_textBannerCurves60Keys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73, 0},
    {{-0.11f, -0.14f}, 75, 1},
};

CurveKey g_textBannerCurves60Keys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73, 0},
    {{0.11f, -0.14f}, 75, 1},
};

CurveKey g_textBannerCurves60Keys69[1] = {
    {{-0.93f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves60Keys70[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25, 0},
    {{-0.11f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves60Keys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25, 0},
    {{0.11f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves60Keys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25, 0},
    {{-0.11f, -0.14f}, 27, 1},
};

struct {
    CurveKey records[4];
    SweepGroupTag selfTag;
    SweepGroupEntry entries[74];
    void* finalGroupExtra;
} g_textBannerCurves60 = {
    {
        {{0}, 0, 1},
        {{0}, 23, 1},
        {{0.33f, -0.4f}, 25, 0},
        {{0.11f, -0.14f}, 27, 1},
    },
    { 1, 0 },
    {
        { (void*)((u8*)g_textBannerCurves60Keys00), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves60Keys01), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves60Keys02), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves60Keys03), { 4, 31 } },
        { (void*)((u8*)g_textBannerCurves60Keys04), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys05), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves60Keys06), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves60Keys07), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves60Keys08), { 4, 35 } },
        { (void*)((u8*)g_textBannerCurves60Keys09), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys10), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves60Keys11), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves60Keys12), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves60Keys13), { 4, 39 } },
        { (void*)((u8*)g_textBannerCurves60Keys14), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys15), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves60Keys16), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves60Keys17), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves60Keys18), { 4, 43 } },
        { (void*)((u8*)g_textBannerCurves60Keys19), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys20), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves60Keys21), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves60Keys22), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves60Keys23), { 4, 47 } },
        { (void*)((u8*)g_textBannerCurves60Keys24), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys25), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves60Keys26), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves60Keys27), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves60Keys28), { 4, 51 } },
        { (void*)((u8*)g_textBannerCurves60Keys29), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys30), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves60Keys31), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves60Keys32), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves60Keys33), { 4, 55 } },
        { (void*)((u8*)g_textBannerCurves60Keys34), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys35), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves60Keys36), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves60Keys37), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves60Keys38), { 4, 59 } },
        { (void*)((u8*)g_textBannerCurves60Keys39), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys40), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves60Keys41), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves60Keys42), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves60Keys43), { 4, 63 } },
        { (void*)((u8*)g_textBannerCurves60Keys44), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys45), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves60Keys46), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves60Keys47), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves60Keys48), { 4, 67 } },
        { (void*)((u8*)g_textBannerCurves60Keys49), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys50), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves60Keys51), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves60Keys52), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves60Keys53), { 4, 19 } },
        { (void*)((u8*)g_textBannerCurves60Keys54), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys55), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves60Keys56), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves60Keys57), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves60Keys58), { 4, 23 } },
        { (void*)((u8*)g_textBannerCurves60Keys59), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys60), { 4, 71 } },
        { (void*)((u8*)g_textBannerCurves60Keys61), { 4, 71 } },
        { (void*)((u8*)g_textStringBlob_7011), { 4, 71 } },
        { (void*)((u8*)g_textBannerCurves60Keys62), { 4, 71 } },
        { (void*)((u8*)g_textBannerCurves60Keys63), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys64), { 4, 75 } },
        { (void*)((u8*)g_textBannerCurves60Keys65), { 4, 75 } },
        { (void*)((u8*)g_textBannerCurves60Keys66), { 4, 75 } },
        { (void*)((u8*)g_textBannerCurves60Keys67), { 4, 75 } },
        { (void*)((u8*)g_textBannerCurves60Keys68), { 1, 0 } },
        { (void*)((u8*)g_textBannerCurves60Keys69), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves60Keys70), { 4, 27 } },
        { (void*)((u8*)g_textBannerCurves60Keys71), { 4, 27 } },
        { (void*)((u8*)&g_textBannerCurves60), { 4, 27 } },
    },
    (void*)((u8*)g_textBannerCurves60Keys72),
};

CurveKey g_textBannerCurves61Keys00[1] = {
    {{-1.035f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves61Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17, 0},
    {{-0.14f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves61Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17, 0},
    {{0.14f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves61Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17, 0},
    {{-0.14f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves61Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17, 0},
    {{0.14f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves61Keys05[1] = {
    {{-0.775f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves61Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21, 0},
    {{-0.14f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves61Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21, 0},
    {{0.14f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves61Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21, 0},
    {{-0.14f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves61Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21, 0},
    {{0.14f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves61Keys10[1] = {
    {{-0.52f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves61Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25, 0},
    {{-0.14f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves61Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25, 0},
    {{0.14f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves61Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25, 0},
    {{-0.14f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves61Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25, 0},
    {{0.14f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves61Keys15[1] = {
    {{-0.27f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves61Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29, 0},
    {{-0.14f, 0.14f}, 31, 1},
};
