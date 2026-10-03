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


/* Four single-key arrays (g_unusedCurveSet59Keys15, g_unusedCurveSet59Keys25, g_unusedCurveSet59Keys30,
   g_unusedCurveSet59Keys35) have a small values[2] (-0.01 to -0.03) with values[1] = 0.6;
   it is 0 in every other key.

   The three per-tier wrapper tables in this file (previously `struct {
   u8 b1[N]; struct { void* ptr0; u8 data1[4]; } entries[M]; void* pXXX; }`,
   the same shape sibling file sweep_data_8021B318.c's g_unusedCurveSet46 already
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
     often coincides - proven by g_unusedCurveSet58Keys05, a genuine single-record
     (0x2C) blob that still carries the same groupSize==4 tag as its
     4-record groupmates g_unusedCurveSet58Keys06/3EC/54C. It is a constant per-run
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

CurveKey g_unusedCurveSet58Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17, 0},
    {{0.14f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet58Keys05[1] = {
    {{-0.81f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21, 0},
    {{-0.14f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet58Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21, 0},
    {{0.14f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet58Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21, 0},
    {{-0.14f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet58Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21, 0},
    {{0.14f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet58Keys10[1] = {
    {{-0.615f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25, 0},
    {{-0.14f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet58Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25, 0},
    {{0.14f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet58Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25, 0},
    {{-0.14f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet58Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25, 0},
    {{0.14f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet58Keys15[1] = {
    {{-0.358f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29, 0},
    {{-0.14f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet58Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29, 0},
    {{0.14f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet58Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29, 0},
    {{-0.14f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet58Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29, 0},
    {{0.14f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet58Keys20[1] = {
    {{-0.115f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33, 0},
    {{-0.14f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet58Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33, 0},
    {{0.14f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet58Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33, 0},
    {{-0.14f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet58Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33, 0},
    {{0.14f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet58Keys25[1] = {
    {{0.115f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37, 0},
    {{-0.14f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet58Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37, 0},
    {{0.14f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet58Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37, 0},
    {{-0.14f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet58Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37, 0},
    {{0.14f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet58Keys30[1] = {
    {{0.355f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41, 0},
    {{-0.14f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet58Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41, 0},
    {{0.14f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet58Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41, 0},
    {{-0.14f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet58Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41, 0},
    {{0.14f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet58Keys35[1] = {
    {{0.6f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45, 0},
    {{-0.14f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet58Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45, 0},
    {{0.14f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet58Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45, 0},
    {{-0.14f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet58Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45, 0},
    {{0.14f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet58Keys40[1] = {
    {{0.79f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, 0.4f}, 49, 0},
    {{-0.14f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet58Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, 0.4f}, 49, 0},
    {{0.14f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet58Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, -0.4f}, 49, 0},
    {{-0.14f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet58Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, -0.4f}, 49, 0},
    {{0.14f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet58Keys45[1] = {
    {{1.0f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet58Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{-0.4f, 0.4f}, 54, 0},
    {{-0.14f, 0.14f}, 56, 1},
};

CurveKey g_unusedCurveSet58Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 52, 1},
    {{0.4f, 0.4f}, 54, 0},
    {{0.14f, 0.14f}, 56, 1},
};

CurveKey g_unusedCurveSet58Keys48[4] = {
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
} g_unusedCurveSet58 = {
    {
        {{0}, 0, 1},
        {{0}, 52, 1},
        {{0.4f, -0.4f}, 54, 0},
        {{0.14f, -0.14f}, 56, 1},
    },
    { 1, 0 },
    {
        { (void*)g_unusedCurveSet58Keys00, { 4, 19 } },
        { (void*)g_unusedCurveSet58Keys01, { 4, 19 } },
        { (void*)g_unusedCurveSet58Keys02, { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet58Keys03), { 4, 19 } },
        { (void*)g_unusedCurveSet58Keys04, { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys05), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet58Keys06), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet58Keys07), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet58Keys08), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet58Keys09), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys10), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet58Keys11), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet58Keys12), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet58Keys13), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet58Keys14), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys15), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet58Keys16), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet58Keys17), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet58Keys18), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet58Keys19), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys20), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet58Keys21), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet58Keys22), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet58Keys23), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet58Keys24), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys25), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet58Keys26), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet58Keys27), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet58Keys28), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet58Keys29), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys30), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet58Keys31), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet58Keys32), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet58Keys33), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet58Keys34), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys35), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet58Keys36), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet58Keys37), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet58Keys38), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet58Keys39), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys40), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet58Keys41), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet58Keys42), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet58Keys43), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet58Keys44), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet58Keys45), { 4, 56 } },
        { (void*)((u8*)g_unusedCurveSet58Keys46), { 4, 56 } },
        { (void*)((u8*)g_unusedCurveSet58Keys47), { 4, 56 } },
        { (void*)((u8*)&g_unusedCurveSet58), { 4, 56 } },
    },
    (void*)((u8*)g_unusedCurveSet58Keys48),
};

CurveKey g_unusedCurveSet59Keys00[1] = {
    {{-0.865f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25, 0},
    {{-0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet59Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25, 0},
    {{0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet59Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25, 0},
    {{-0.11f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet59Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25, 0},
    {{0.11f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet59Keys05[1] = {
    {{-0.665f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29, 0},
    {{-0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet59Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29, 0},
    {{0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet59Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29, 0},
    {{-0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet59Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29, 0},
    {{0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet59Keys10[1] = {
    {{-0.475f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33, 0},
    {{-0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet59Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33, 0},
    {{0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet59Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33, 0},
    {{-0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet59Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33, 0},
    {{0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet59Keys15[1] = {
    {{-0.31f, 0.6f, -0.02f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37, 0},
    {{-0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet59Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37, 0},
    {{0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet59Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37, 0},
    {{-0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet59Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37, 0},
    {{0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet59Keys20[1] = {
    {{-0.055f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41, 0},
    {{-0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet59Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41, 0},
    {{0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet59Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41, 0},
    {{-0.11f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet59Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41, 0},
    {{0.11f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet59Keys25[1] = {
    {{0.135f, 0.6f, -0.01f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45, 0},
    {{-0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet59Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45, 0},
    {{0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet59Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45, 0},
    {{-0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet59Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45, 0},
    {{0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet59Keys30[1] = {
    {{0.315f, 0.6f, -0.015f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49, 0},
    {{-0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet59Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49, 0},
    {{0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet59Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49, 0},
    {{-0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet59Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49, 0},
    {{0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet59Keys35[1] = {
    {{0.5f, 0.6f, -0.03f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53, 0},
    {{-0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet59Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53, 0},
    {{0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet59Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53, 0},
    {{-0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet59Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53, 0},
    {{0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet59Keys40[1] = {
    {{0.665f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57, 0},
    {{-0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet59Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57, 0},
    {{0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet59Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57, 0},
    {{-0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet59Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57, 0},
    {{0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet59Keys45[1] = {
    {{0.85f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61, 0},
    {{-0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet59Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61, 0},
    {{0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet59Keys49[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61, 0},
    {{-0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet59Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61, 0},
    {{0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet59Keys50[1] = {
    {{-1.24f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17, 0},
    {{-0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet59Keys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17, 0},
    {{0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet59Keys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17, 0},
    {{-0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet59Keys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17, 0},
    {{0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet59Keys55[1] = {
    {{1.045f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys56[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65, 0},
    {{-0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet59Keys57[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65, 0},
    {{0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet59Keys59[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65, 0},
    {{-0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet59Keys58[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65, 0},
    {{0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet59Keys60[1] = {
    {{1.24f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69, 0},
    {{-0.11f, 0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet59Keys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69, 0},
    {{0.11f, 0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet59Keys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69, 0},
    {{-0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet59Keys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69, 0},
    {{0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet59Keys65[1] = {
    {{-1.06f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet59Keys66[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21, 0},
    {{-0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet59Keys67[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21, 0},
    {{0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet59Keys68[4] = {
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
} g_unusedCurveSet59 = {
    {
        {{0}, 0, 1},
        {{0}, 19, 1},
        {{0.33f, -0.4f}, 21, 0},
        {{0.11f, -0.14f}, 23, 1},
    },
    { 1, 0 },
    {
        { (void*)((u8*)g_unusedCurveSet59Keys00), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet59Keys01), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet59Keys02), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet59Keys03), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet59Keys04), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys05), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet59Keys06), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet59Keys07), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet59Keys08), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet59Keys09), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys10), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet59Keys11), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet59Keys12), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet59Keys13), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet59Keys14), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys15), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet59Keys16), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet59Keys17), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet59Keys18), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet59Keys19), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys20), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet59Keys21), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet59Keys22), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet59Keys23), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet59Keys24), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys25), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet59Keys26), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet59Keys27), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet59Keys28), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet59Keys29), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys30), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet59Keys31), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet59Keys32), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet59Keys33), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet59Keys34), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys35), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet59Keys36), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet59Keys37), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet59Keys38), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet59Keys39), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys40), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet59Keys41), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet59Keys42), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet59Keys43), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet59Keys44), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys45), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet59Keys46), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet59Keys47), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet59Keys48), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet59Keys49), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys50), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet59Keys51), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet59Keys52), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet59Keys53), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet59Keys54), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys55), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet59Keys56), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet59Keys57), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet59Keys58), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet59Keys59), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys60), { 4, 71 } },
        { (void*)((u8*)g_unusedCurveSet59Keys61), { 4, 71 } },
        { (void*)((u8*)g_unusedCurveSet59Keys62), { 4, 71 } },
        { (void*)((u8*)g_unusedCurveSet59Keys63), { 4, 71 } },
        { (void*)((u8*)g_unusedCurveSet59Keys64), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet59Keys65), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet59Keys66), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet59Keys67), { 4, 23 } },
        { (void*)((u8*)&g_unusedCurveSet59), { 4, 23 } },
    },
    (void*)((u8*)g_unusedCurveSet59Keys68),
};

CurveKey g_unusedCurveSet60Keys00[1] = {
    {{-0.73f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29, 0},
    {{-0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet60Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29, 0},
    {{0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet60Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29, 0},
    {{-0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet60Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29, 0},
    {{0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet60Keys05[1] = {
    {{-0.54f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33, 0},
    {{-0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet60Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33, 0},
    {{0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet60Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33, 0},
    {{-0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet60Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33, 0},
    {{0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet60Keys10[1] = {
    {{-0.38f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37, 0},
    {{-0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet60Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37, 0},
    {{0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet60Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37, 0},
    {{-0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet60Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37, 0},
    {{0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet60Keys15[1] = {
    {{-0.1f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41, 0},
    {{-0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet60Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41, 0},
    {{0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet60Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41, 0},
    {{-0.11f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet60Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41, 0},
    {{0.11f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet60Keys20[1] = {
    {{0.09f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45, 0},
    {{-0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet60Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45, 0},
    {{0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet60Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45, 0},
    {{-0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet60Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45, 0},
    {{0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet60Keys25[1] = {
    {{0.3f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49, 0},
    {{-0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet60Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49, 0},
    {{0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet60Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49, 0},
    {{-0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet60Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49, 0},
    {{0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet60Keys30[1] = {
    {{0.5f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53, 0},
    {{-0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet60Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53, 0},
    {{0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet60Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53, 0},
    {{-0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet60Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53, 0},
    {{0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet60Keys35[1] = {
    {{0.68f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57, 0},
    {{-0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet60Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57, 0},
    {{0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet60Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57, 0},
    {{-0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet60Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57, 0},
    {{0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet60Keys40[1] = {
    {{0.81f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61, 0},
    {{-0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet60Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61, 0},
    {{0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet60Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61, 0},
    {{-0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet60Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61, 0},
    {{0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet60Keys45[1] = {
    {{0.96f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65, 0},
    {{-0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet60Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65, 0},
    {{0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet60Keys49[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65, 0},
    {{-0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet60Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65, 0},
    {{0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet60Keys50[1] = {
    {{-1.3f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17, 0},
    {{-0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet60Keys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17, 0},
    {{0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet60Keys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17, 0},
    {{-0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet60Keys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17, 0},
    {{0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet60Keys55[1] = {
    {{-1.13f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21, 0},
    {{-0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet60Keys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21, 0},
    {{0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet60Keys59[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21, 0},
    {{-0.11f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet60Keys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21, 0},
    {{0.11f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet60Keys60[1] = {
    {{1.13f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69, 0},
    {{-0.11f, 0.14f}, 71, 1},
};

/* Record 0 is also referenced mid-record (+0x11) by sweep_data_801733B0.c. */
CurveKey lbl_80231DF0[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69, 0},
    {{0.11f, 0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet60Keys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69, 0},
    {{-0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet60Keys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69, 0},
    {{0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet60Keys64[1] = {
    {{1.3f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys65[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73, 0},
    {{-0.11f, 0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet60Keys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73, 0},
    {{0.11f, 0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet60Keys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73, 0},
    {{-0.11f, -0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet60Keys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73, 0},
    {{0.11f, -0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet60Keys69[1] = {
    {{-0.93f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet60Keys70[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25, 0},
    {{-0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet60Keys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25, 0},
    {{0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet60Keys72[4] = {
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
} g_unusedCurveSet60 = {
    {
        {{0}, 0, 1},
        {{0}, 23, 1},
        {{0.33f, -0.4f}, 25, 0},
        {{0.11f, -0.14f}, 27, 1},
    },
    { 1, 0 },
    {
        { (void*)((u8*)g_unusedCurveSet60Keys00), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet60Keys01), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet60Keys02), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet60Keys03), { 4, 31 } },
        { (void*)((u8*)g_unusedCurveSet60Keys04), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys05), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet60Keys06), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet60Keys07), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet60Keys08), { 4, 35 } },
        { (void*)((u8*)g_unusedCurveSet60Keys09), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys10), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet60Keys11), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet60Keys12), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet60Keys13), { 4, 39 } },
        { (void*)((u8*)g_unusedCurveSet60Keys14), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys15), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet60Keys16), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet60Keys17), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet60Keys18), { 4, 43 } },
        { (void*)((u8*)g_unusedCurveSet60Keys19), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys20), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet60Keys21), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet60Keys22), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet60Keys23), { 4, 47 } },
        { (void*)((u8*)g_unusedCurveSet60Keys24), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys25), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet60Keys26), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet60Keys27), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet60Keys28), { 4, 51 } },
        { (void*)((u8*)g_unusedCurveSet60Keys29), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys30), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet60Keys31), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet60Keys32), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet60Keys33), { 4, 55 } },
        { (void*)((u8*)g_unusedCurveSet60Keys34), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys35), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet60Keys36), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet60Keys37), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet60Keys38), { 4, 59 } },
        { (void*)((u8*)g_unusedCurveSet60Keys39), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys40), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet60Keys41), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet60Keys42), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet60Keys43), { 4, 63 } },
        { (void*)((u8*)g_unusedCurveSet60Keys44), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys45), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet60Keys46), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet60Keys47), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet60Keys48), { 4, 67 } },
        { (void*)((u8*)g_unusedCurveSet60Keys49), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys50), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet60Keys51), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet60Keys52), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet60Keys53), { 4, 19 } },
        { (void*)((u8*)g_unusedCurveSet60Keys54), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys55), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet60Keys56), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet60Keys57), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet60Keys58), { 4, 23 } },
        { (void*)((u8*)g_unusedCurveSet60Keys59), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys60), { 4, 71 } },
        { (void*)((u8*)g_unusedCurveSet60Keys61), { 4, 71 } },
        { (void*)((u8*)lbl_80231DF0), { 4, 71 } },
        { (void*)((u8*)g_unusedCurveSet60Keys62), { 4, 71 } },
        { (void*)((u8*)g_unusedCurveSet60Keys63), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys64), { 4, 75 } },
        { (void*)((u8*)g_unusedCurveSet60Keys65), { 4, 75 } },
        { (void*)((u8*)g_unusedCurveSet60Keys66), { 4, 75 } },
        { (void*)((u8*)g_unusedCurveSet60Keys67), { 4, 75 } },
        { (void*)((u8*)g_unusedCurveSet60Keys68), { 1, 0 } },
        { (void*)((u8*)g_unusedCurveSet60Keys69), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet60Keys70), { 4, 27 } },
        { (void*)((u8*)g_unusedCurveSet60Keys71), { 4, 27 } },
        { (void*)((u8*)&g_unusedCurveSet60), { 4, 27 } },
    },
    (void*)((u8*)g_unusedCurveSet60Keys72),
};

CurveKey g_unusedCurveSet61Keys00[1] = {
    {{-1.035f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17, 0},
    {{-0.14f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet61Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17, 0},
    {{0.14f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet61Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17, 0},
    {{-0.14f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet61Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17, 0},
    {{0.14f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet61Keys05[1] = {
    {{-0.775f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21, 0},
    {{-0.14f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet61Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21, 0},
    {{0.14f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet61Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21, 0},
    {{-0.14f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet61Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21, 0},
    {{0.14f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet61Keys10[1] = {
    {{-0.52f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25, 0},
    {{-0.14f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet61Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25, 0},
    {{0.14f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet61Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25, 0},
    {{-0.14f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet61Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25, 0},
    {{0.14f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet61Keys15[1] = {
    {{-0.27f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29, 0},
    {{-0.14f, 0.14f}, 31, 1},
};
