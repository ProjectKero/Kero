/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/sweep_data/sweep_data_8022B260.h"
#include "game/sweep_data/sweep_data_802331D0.h"

#pragma force_active on


/* Four single-key arrays (g_unusedCurveSet62Keys15, g_unusedCurveSet62Keys25, g_unusedCurveSet62Keys30,
   g_unusedCurveSet62Keys35) have a small nonzero values[2] (-0.01 to -0.03); it is 0
   in every other key.

   The 3 wrapper
   structs' `entries[]`/`b1` trailing 4-byte field is, like the sibling
   file's `RangeNodeMeta`, really two big-endian u16s - byte0 and byte2 are
   0x00 in literally every one of the 44+69+74=187 entries plus all 3
   inline `b1` headers checked in this file, never anything else. `kind`
   is observed as 1 (a lone/self-referencing entry) or 4 (one of a
   four-member run); `tag` is 0 for every kind=1 entry and otherwise
   matches the shared terminal `key` value of the four-member run it tags
   (verified for every group in this file). Every wrapper's own trailing
   `CurveKey* tailRanges` pointer targets the single
   immediately-preceding standalone 0xB0 blob in address order
   (g_unusedCurveSet61Keys43, g_unusedCurveSet62Keys68, g_unusedCurveSet63Keys72 respectively, for this
   file's 3 wrappers g_unusedCurveSet61/g_unusedCurveSet62/g_unusedCurveSet63) - confirmed
   for all 3 wrappers, matching the analogous finding already documented
   in sweep_data_801E3664.c. */

typedef struct {
    u16 kind; /* observed values: 1, 4 - see file header comment above */
    u16 tag;  /* observed values: 0, or the paired run's shared terminal key */
} RangeNodeMeta;

typedef struct {
    void* target; /* real cross-reference (dtk relocation): a CurveKey[]
                     leaf blob, or (confirmed 3 times in this file) the
                     wrapper struct's own address, self-referenced as its
                     own final entry */
    RangeNodeMeta meta;
} RangeNodeRef;

typedef struct {
    CurveKey ranges[4];
    RangeNodeMeta selfMeta;
} RangeGroupHead;

CurveKey g_unusedCurveSet61Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29, 0},
    {{0.14f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet61Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29, 0},
    {{-0.14f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet61Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29, 0},
    {{0.14f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet61Keys20[1] = {
    {{0.01f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33, 0},
    {{-0.14f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet61Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33, 0},
    {{0.14f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet61Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33, 0},
    {{-0.14f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet61Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33, 0},
    {{0.14f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet61Keys25[1] = {
    {{0.25f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37, 0},
    {{-0.14f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet61Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37, 0},
    {{0.14f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet61Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37, 0},
    {{-0.14f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet61Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37, 0},
    {{0.14f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet61Keys30[1] = {
    {{0.5f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41, 0},
    {{-0.14f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet61Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41, 0},
    {{0.14f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet61Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41, 0},
    {{-0.14f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet61Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41, 0},
    {{0.14f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet61Keys35[1] = {
    {{0.77f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45, 0},
    {{-0.14f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet61Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45, 0},
    {{0.14f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet61Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45, 0},
    {{-0.14f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet61Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, -0.4f}, 45, 0},
    {{0.14f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet61Keys40[1] = {
    {{1.035f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet61Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, 0.4f}, 49, 0},
    {{-0.14f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet61Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.4f, 0.4f}, 49, 0},
    {{0.14f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet61Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.4f, -0.4f}, 49, 0},
    {{-0.14f, -0.14f}, 51, 1},
};

struct {
    RangeGroupHead head;
    RangeNodeRef entries[44];
    CurveKey* tailRanges;
} g_unusedCurveSet61 = {
    {
        {
            {{0}, 0, 1},
            {{0}, 47, 1},
            {{0.4f, -0.4f}, 49, 0},
            {{0.14f, -0.14f}, 51, 1}
        },
        { 1, 0 },
    },
    {
        { (void*)(g_unusedCurveSet61Keys00), { 4, 19 } },
        { (void*)(g_unusedCurveSet61Keys01), { 4, 19 } },
        { (void*)(g_unusedCurveSet61Keys02), { 4, 19 } },
        { (void*)(g_unusedCurveSet61Keys03), { 4, 19 } },
        { (void*)(g_unusedCurveSet61Keys04), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys05), { 4, 23 } },
        { (void*)(g_unusedCurveSet61Keys06), { 4, 23 } },
        { (void*)(g_unusedCurveSet61Keys07), { 4, 23 } },
        { (void*)(g_unusedCurveSet61Keys08), { 4, 23 } },
        { (void*)(g_unusedCurveSet61Keys09), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys10), { 4, 27 } },
        { (void*)(g_unusedCurveSet61Keys11), { 4, 27 } },
        { (void*)(g_unusedCurveSet61Keys12), { 4, 27 } },
        { (void*)(g_unusedCurveSet61Keys13), { 4, 27 } },
        { (void*)(g_unusedCurveSet61Keys14), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys15), { 4, 31 } },
        { (void*)(g_unusedCurveSet61Keys16), { 4, 31 } },
        { (void*)(g_unusedCurveSet61Keys17), { 4, 31 } },
        { (void*)(g_unusedCurveSet61Keys18), { 4, 31 } },
        { (void*)(g_unusedCurveSet61Keys19), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys20), { 4, 35 } },
        { (void*)(g_unusedCurveSet61Keys21), { 4, 35 } },
        { (void*)(g_unusedCurveSet61Keys22), { 4, 35 } },
        { (void*)(g_unusedCurveSet61Keys23), { 4, 35 } },
        { (void*)(g_unusedCurveSet61Keys24), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys25), { 4, 39 } },
        { (void*)(g_unusedCurveSet61Keys26), { 4, 39 } },
        { (void*)(g_unusedCurveSet61Keys27), { 4, 39 } },
        { (void*)(g_unusedCurveSet61Keys28), { 4, 39 } },
        { (void*)(g_unusedCurveSet61Keys29), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys30), { 4, 43 } },
        { (void*)(g_unusedCurveSet61Keys31), { 4, 43 } },
        { (void*)(g_unusedCurveSet61Keys32), { 4, 43 } },
        { (void*)(g_unusedCurveSet61Keys33), { 4, 43 } },
        { (void*)(g_unusedCurveSet61Keys34), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys35), { 4, 47 } },
        { (void*)(g_unusedCurveSet61Keys36), { 4, 47 } },
        { (void*)(g_unusedCurveSet61Keys37), { 4, 47 } },
        { (void*)(g_unusedCurveSet61Keys38), { 4, 47 } },
        { (void*)(g_unusedCurveSet61Keys39), { 1, 0 } },
        { (void*)(g_unusedCurveSet61Keys40), { 4, 51 } },
        { (void*)(g_unusedCurveSet61Keys41), { 4, 51 } },
        { (void*)(g_unusedCurveSet61Keys42), { 4, 51 } },
        { (void*)(&g_unusedCurveSet61), { 4, 51 } },
    },
    g_unusedCurveSet61Keys43,
};

CurveKey g_unusedCurveSet62Keys00[1] = {
    {{-0.865f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25, 0},
    {{-0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet62Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25, 0},
    {{0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet62Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25, 0},
    {{-0.11f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet62Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, -0.4f}, 25, 0},
    {{0.11f, -0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet62Keys05[1] = {
    {{-0.665f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29, 0},
    {{-0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet62Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29, 0},
    {{0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet62Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29, 0},
    {{-0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet62Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29, 0},
    {{0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet62Keys10[1] = {
    {{-0.475f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33, 0},
    {{-0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet62Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33, 0},
    {{0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet62Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33, 0},
    {{-0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet62Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33, 0},
    {{0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet62Keys15[1] = {
    {{-0.31f, 0.6f, -0.02f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37, 0},
    {{-0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet62Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37, 0},
    {{0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet62Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37, 0},
    {{-0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet62Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37, 0},
    {{0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet62Keys20[1] = {
    {{-0.055f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41, 0},
    {{-0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet62Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41, 0},
    {{0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet62Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41, 0},
    {{-0.11f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet62Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41, 0},
    {{0.11f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet62Keys25[1] = {
    {{0.11f, 0.6f, -0.01f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45, 0},
    {{-0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet62Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45, 0},
    {{0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet62Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45, 0},
    {{-0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet62Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45, 0},
    {{0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet62Keys30[1] = {
    {{0.295f, 0.6f, -0.015f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49, 0},
    {{-0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet62Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49, 0},
    {{0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet62Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49, 0},
    {{-0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet62Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49, 0},
    {{0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet62Keys35[1] = {
    {{0.485f, 0.6f, -0.03f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53, 0},
    {{-0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet62Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53, 0},
    {{0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet62Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53, 0},
    {{-0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet62Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53, 0},
    {{0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet62Keys40[1] = {
    {{0.665f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57, 0},
    {{-0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet62Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57, 0},
    {{0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet62Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57, 0},
    {{-0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet62Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57, 0},
    {{0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet62Keys45[1] = {
    {{0.85f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61, 0},
    {{-0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet62Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61, 0},
    {{0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet62Keys49[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61, 0},
    {{-0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet62Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61, 0},
    {{0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet62Keys50[1] = {
    {{-1.24f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17, 0},
    {{-0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet62Keys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17, 0},
    {{0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet62Keys54[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17, 0},
    {{-0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet62Keys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17, 0},
    {{0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet62Keys55[1] = {
    {{1.045f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys56[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65, 0},
    {{-0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet62Keys57[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65, 0},
    {{0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet62Keys59[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65, 0},
    {{-0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet62Keys58[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65, 0},
    {{0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet62Keys60[1] = {
    {{1.24f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69, 0},
    {{-0.11f, 0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet62Keys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69, 0},
    {{0.11f, 0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet62Keys64[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69, 0},
    {{-0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet62Keys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69, 0},
    {{0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet62Keys65[1] = {
    {{-1.06f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet62Keys66[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21, 0},
    {{-0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet62Keys67[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21, 0},
    {{0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet62Keys68[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21, 0},
    {{-0.11f, -0.14f}, 23, 1},
};

struct {
    RangeGroupHead head;
    RangeNodeRef entries[69];
    CurveKey* tailRanges;
} g_unusedCurveSet62 = {
    {
        {
            {{0}, 0, 1},
            {{0}, 19, 1},
            {{0.33f, -0.4f}, 21, 0},
            {{0.11f, -0.14f}, 23, 1}
        },
        { 1, 0 },
    },
    {
        { (void*)(g_unusedCurveSet62Keys00), { 4, 27 } },
        { (void*)(g_unusedCurveSet62Keys01), { 4, 27 } },
        { (void*)(g_unusedCurveSet62Keys02), { 4, 27 } },
        { (void*)(g_unusedCurveSet62Keys03), { 4, 27 } },
        { (void*)(g_unusedCurveSet62Keys04), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys05), { 4, 31 } },
        { (void*)(g_unusedCurveSet62Keys06), { 4, 31 } },
        { (void*)(g_unusedCurveSet62Keys07), { 4, 31 } },
        { (void*)(g_unusedCurveSet62Keys08), { 4, 31 } },
        { (void*)(g_unusedCurveSet62Keys09), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys10), { 4, 35 } },
        { (void*)(g_unusedCurveSet62Keys11), { 4, 35 } },
        { (void*)(g_unusedCurveSet62Keys12), { 4, 35 } },
        { (void*)(g_unusedCurveSet62Keys13), { 4, 35 } },
        { (void*)(g_unusedCurveSet62Keys14), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys15), { 4, 39 } },
        { (void*)(g_unusedCurveSet62Keys16), { 4, 39 } },
        { (void*)(g_unusedCurveSet62Keys17), { 4, 39 } },
        { (void*)(g_unusedCurveSet62Keys18), { 4, 39 } },
        { (void*)(g_unusedCurveSet62Keys19), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys20), { 4, 43 } },
        { (void*)(g_unusedCurveSet62Keys21), { 4, 43 } },
        { (void*)(g_unusedCurveSet62Keys22), { 4, 43 } },
        { (void*)(g_unusedCurveSet62Keys23), { 4, 43 } },
        { (void*)(g_unusedCurveSet62Keys24), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys25), { 4, 47 } },
        { (void*)(g_unusedCurveSet62Keys26), { 4, 47 } },
        { (void*)(g_unusedCurveSet62Keys27), { 4, 47 } },
        { (void*)(g_unusedCurveSet62Keys28), { 4, 47 } },
        { (void*)(g_unusedCurveSet62Keys29), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys30), { 4, 51 } },
        { (void*)(g_unusedCurveSet62Keys31), { 4, 51 } },
        { (void*)(g_unusedCurveSet62Keys32), { 4, 51 } },
        { (void*)(g_unusedCurveSet62Keys33), { 4, 51 } },
        { (void*)(g_unusedCurveSet62Keys34), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys35), { 4, 55 } },
        { (void*)(g_unusedCurveSet62Keys36), { 4, 55 } },
        { (void*)(g_unusedCurveSet62Keys37), { 4, 55 } },
        { (void*)(g_unusedCurveSet62Keys38), { 4, 55 } },
        { (void*)(g_unusedCurveSet62Keys39), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys40), { 4, 59 } },
        { (void*)(g_unusedCurveSet62Keys41), { 4, 59 } },
        { (void*)(g_unusedCurveSet62Keys42), { 4, 59 } },
        { (void*)(g_unusedCurveSet62Keys43), { 4, 59 } },
        { (void*)(g_unusedCurveSet62Keys44), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys45), { 4, 63 } },
        { (void*)(g_unusedCurveSet62Keys46), { 4, 63 } },
        { (void*)(g_unusedCurveSet62Keys47), { 4, 63 } },
        { (void*)(g_unusedCurveSet62Keys48), { 4, 63 } },
        { (void*)(g_unusedCurveSet62Keys49), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys50), { 4, 19 } },
        { (void*)(g_unusedCurveSet62Keys51), { 4, 19 } },
        { (void*)(g_unusedCurveSet62Keys52), { 4, 19 } },
        { (void*)(g_unusedCurveSet62Keys53), { 4, 19 } },
        { (void*)(g_unusedCurveSet62Keys54), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys55), { 4, 67 } },
        { (void*)(g_unusedCurveSet62Keys56), { 4, 67 } },
        { (void*)(g_unusedCurveSet62Keys57), { 4, 67 } },
        { (void*)(g_unusedCurveSet62Keys58), { 4, 67 } },
        { (void*)(g_unusedCurveSet62Keys59), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys60), { 4, 71 } },
        { (void*)(g_unusedCurveSet62Keys61), { 4, 71 } },
        { (void*)(g_unusedCurveSet62Keys62), { 4, 71 } },
        { (void*)(g_unusedCurveSet62Keys63), { 4, 71 } },
        { (void*)(g_unusedCurveSet62Keys64), { 1, 0 } },
        { (void*)(g_unusedCurveSet62Keys65), { 4, 23 } },
        { (void*)(g_unusedCurveSet62Keys66), { 4, 23 } },
        { (void*)(g_unusedCurveSet62Keys67), { 4, 23 } },
        { (void*)(&g_unusedCurveSet62), { 4, 23 } },
    },
    g_unusedCurveSet62Keys68,
};

CurveKey g_unusedCurveSet63Keys00[1] = {
    {{-0.73f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, 0.4f}, 29, 0},
    {{-0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet63Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, 0.4f}, 29, 0},
    {{0.11f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet63Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.33f, -0.4f}, 29, 0},
    {{-0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet63Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.33f, -0.4f}, 29, 0},
    {{0.11f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet63Keys05[1] = {
    {{-0.54f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, 0.4f}, 33, 0},
    {{-0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet63Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, 0.4f}, 33, 0},
    {{0.11f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet63Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.33f, -0.4f}, 33, 0},
    {{-0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet63Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.33f, -0.4f}, 33, 0},
    {{0.11f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet63Keys10[1] = {
    {{-0.38f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, 0.4f}, 37, 0},
    {{-0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet63Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, 0.4f}, 37, 0},
    {{0.11f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet63Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.33f, -0.4f}, 37, 0},
    {{-0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet63Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.33f, -0.4f}, 37, 0},
    {{0.11f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet63Keys15[1] = {
    {{-0.215f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, 0.4f}, 41, 0},
    {{-0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet63Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, 0.4f}, 41, 0},
    {{0.11f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet63Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.33f, -0.4f}, 41, 0},
    {{-0.11f, -0.14f}, 43, 1},
};

/* Also referenced mid-record (+0x4F) by sweep_data_801733B0.c. */
CurveKey lbl_802379FC[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.33f, -0.4f}, 41, 0},
    {{0.11f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet63Keys19[1] = {
    {{0.015f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys20[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, 0.4f}, 45, 0},
    {{-0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet63Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, 0.4f}, 45, 0},
    {{0.11f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet63Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.33f, -0.4f}, 45, 0},
    {{-0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet63Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.33f, -0.4f}, 45, 0},
    {{0.11f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet63Keys24[1] = {
    {{0.21f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys25[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, 0.4f}, 49, 0},
    {{-0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet63Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, 0.4f}, 49, 0},
    {{0.11f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet63Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.33f, -0.4f}, 49, 0},
    {{-0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet63Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.33f, -0.4f}, 49, 0},
    {{0.11f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet63Keys29[1] = {
    {{0.39f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys30[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, 0.4f}, 53, 0},
    {{-0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet63Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, 0.4f}, 53, 0},
    {{0.11f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet63Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.33f, -0.4f}, 53, 0},
    {{-0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet63Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.33f, -0.4f}, 53, 0},
    {{0.11f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet63Keys34[1] = {
    {{0.565f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys35[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, 0.4f}, 57, 0},
    {{-0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet63Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, 0.4f}, 57, 0},
    {{0.11f, 0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet63Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.33f, -0.4f}, 57, 0},
    {{-0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet63Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.33f, -0.4f}, 57, 0},
    {{0.11f, -0.14f}, 59, 1},
};

CurveKey g_unusedCurveSet63Keys39[1] = {
    {{0.725f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys40[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, 0.4f}, 61, 0},
    {{-0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet63Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, 0.4f}, 61, 0},
    {{0.11f, 0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet63Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.33f, -0.4f}, 61, 0},
    {{-0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet63Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.33f, -0.4f}, 61, 0},
    {{0.11f, -0.14f}, 63, 1},
};

CurveKey g_unusedCurveSet63Keys44[1] = {
    {{0.905f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys45[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, 0.4f}, 65, 0},
    {{-0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet63Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, 0.4f}, 65, 0},
    {{0.11f, 0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet63Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.33f, -0.4f}, 65, 0},
    {{-0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet63Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.33f, -0.4f}, 65, 0},
    {{0.11f, -0.14f}, 67, 1},
};

CurveKey g_unusedCurveSet63Keys49[1] = {
    {{-1.3f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys50[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, 0.4f}, 17, 0},
    {{-0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet63Keys51[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, 0.4f}, 17, 0},
    {{0.11f, 0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet63Keys53[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.33f, -0.4f}, 17, 0},
    {{-0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet63Keys52[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.33f, -0.4f}, 17, 0},
    {{0.11f, -0.14f}, 19, 1},
};

CurveKey g_unusedCurveSet63Keys54[1] = {
    {{-1.13f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys55[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, 0.4f}, 21, 0},
    {{-0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet63Keys56[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, 0.4f}, 21, 0},
    {{0.11f, 0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet63Keys58[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.33f, -0.4f}, 21, 0},
    {{-0.11f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet63Keys57[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.33f, -0.4f}, 21, 0},
    {{0.11f, -0.14f}, 23, 1},
};

CurveKey g_unusedCurveSet63Keys59[1] = {
    {{1.1f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys60[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, 0.4f}, 69, 0},
    {{-0.11f, 0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet63Keys61[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, 0.4f}, 69, 0},
    {{0.11f, 0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet63Keys63[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.33f, -0.4f}, 69, 0},
    {{-0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet63Keys62[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.33f, -0.4f}, 69, 0},
    {{0.11f, -0.14f}, 71, 1},
};

CurveKey g_unusedCurveSet63Keys64[1] = {
    {{1.3f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys65[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, 0.4f}, 73, 0},
    {{-0.11f, 0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet63Keys66[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, 0.4f}, 73, 0},
    {{0.11f, 0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet63Keys68[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.33f, -0.4f}, 73, 0},
    {{-0.11f, -0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet63Keys67[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.33f, -0.4f}, 73, 0},
    {{0.11f, -0.14f}, 75, 1},
};

CurveKey g_unusedCurveSet63Keys69[1] = {
    {{-0.93f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet63Keys70[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, 0.4f}, 25, 0},
    {{-0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet63Keys71[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.33f, 0.4f}, 25, 0},
    {{0.11f, 0.14f}, 27, 1},
};

CurveKey g_unusedCurveSet63Keys72[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.33f, -0.4f}, 25, 0},
    {{-0.11f, -0.14f}, 27, 1},
};

struct {
    RangeGroupHead head;
    RangeNodeRef entries[74];
    CurveKey* tailRanges;
} g_unusedCurveSet63 = {
    {
        {
            {{0}, 0, 1},
            {{0}, 23, 1},
            {{0.33f, -0.4f}, 25, 0},
            {{0.11f, -0.14f}, 27, 1}
        },
        { 1, 0 },
    },
    {
        { (void*)(g_unusedCurveSet63Keys00), { 4, 31 } },
        { (void*)(g_unusedCurveSet63Keys01), { 4, 31 } },
        { (void*)(g_unusedCurveSet63Keys02), { 4, 31 } },
        { (void*)(g_unusedCurveSet63Keys03), { 4, 31 } },
        { (void*)(g_unusedCurveSet63Keys04), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys05), { 4, 35 } },
        { (void*)(g_unusedCurveSet63Keys06), { 4, 35 } },
        { (void*)(g_unusedCurveSet63Keys07), { 4, 35 } },
        { (void*)(g_unusedCurveSet63Keys08), { 4, 35 } },
        { (void*)(g_unusedCurveSet63Keys09), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys10), { 4, 39 } },
        { (void*)(g_unusedCurveSet63Keys11), { 4, 39 } },
        { (void*)(g_unusedCurveSet63Keys12), { 4, 39 } },
        { (void*)(g_unusedCurveSet63Keys13), { 4, 39 } },
        { (void*)(g_unusedCurveSet63Keys14), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys15), { 4, 43 } },
        { (void*)(g_unusedCurveSet63Keys16), { 4, 43 } },
        { (void*)(g_unusedCurveSet63Keys17), { 4, 43 } },
        { (void*)(lbl_802379FC), { 4, 43 } },
        { (void*)(g_unusedCurveSet63Keys18), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys19), { 4, 47 } },
        { (void*)(g_unusedCurveSet63Keys20), { 4, 47 } },
        { (void*)(g_unusedCurveSet63Keys21), { 4, 47 } },
        { (void*)(g_unusedCurveSet63Keys22), { 4, 47 } },
        { (void*)(g_unusedCurveSet63Keys23), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys24), { 4, 51 } },
        { (void*)(g_unusedCurveSet63Keys25), { 4, 51 } },
        { (void*)(g_unusedCurveSet63Keys26), { 4, 51 } },
        { (void*)(g_unusedCurveSet63Keys27), { 4, 51 } },
        { (void*)(g_unusedCurveSet63Keys28), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys29), { 4, 55 } },
        { (void*)(g_unusedCurveSet63Keys30), { 4, 55 } },
        { (void*)(g_unusedCurveSet63Keys31), { 4, 55 } },
        { (void*)(g_unusedCurveSet63Keys32), { 4, 55 } },
        { (void*)(g_unusedCurveSet63Keys33), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys34), { 4, 59 } },
        { (void*)(g_unusedCurveSet63Keys35), { 4, 59 } },
        { (void*)(g_unusedCurveSet63Keys36), { 4, 59 } },
        { (void*)(g_unusedCurveSet63Keys37), { 4, 59 } },
        { (void*)(g_unusedCurveSet63Keys38), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys39), { 4, 63 } },
        { (void*)(g_unusedCurveSet63Keys40), { 4, 63 } },
        { (void*)(g_unusedCurveSet63Keys41), { 4, 63 } },
        { (void*)(g_unusedCurveSet63Keys42), { 4, 63 } },
        { (void*)(g_unusedCurveSet63Keys43), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys44), { 4, 67 } },
        { (void*)(g_unusedCurveSet63Keys45), { 4, 67 } },
        { (void*)(g_unusedCurveSet63Keys46), { 4, 67 } },
        { (void*)(g_unusedCurveSet63Keys47), { 4, 67 } },
        { (void*)(g_unusedCurveSet63Keys48), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys49), { 4, 19 } },
        { (void*)(g_unusedCurveSet63Keys50), { 4, 19 } },
        { (void*)(g_unusedCurveSet63Keys51), { 4, 19 } },
        { (void*)(g_unusedCurveSet63Keys52), { 4, 19 } },
        { (void*)(g_unusedCurveSet63Keys53), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys54), { 4, 23 } },
        { (void*)(g_unusedCurveSet63Keys55), { 4, 23 } },
        { (void*)(g_unusedCurveSet63Keys56), { 4, 23 } },
        { (void*)(g_unusedCurveSet63Keys57), { 4, 23 } },
        { (void*)(g_unusedCurveSet63Keys58), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys59), { 4, 71 } },
        { (void*)(g_unusedCurveSet63Keys60), { 4, 71 } },
        { (void*)(g_unusedCurveSet63Keys61), { 4, 71 } },
        { (void*)(g_unusedCurveSet63Keys62), { 4, 71 } },
        { (void*)(g_unusedCurveSet63Keys63), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys64), { 4, 75 } },
        { (void*)(g_unusedCurveSet63Keys65), { 4, 75 } },
        { (void*)(g_unusedCurveSet63Keys66), { 4, 75 } },
        { (void*)(g_unusedCurveSet63Keys67), { 4, 75 } },
        { (void*)(g_unusedCurveSet63Keys68), { 1, 0 } },
        { (void*)(g_unusedCurveSet63Keys69), { 4, 27 } },
        { (void*)(g_unusedCurveSet63Keys70), { 4, 27 } },
        { (void*)(g_unusedCurveSet63Keys71), { 4, 27 } },
        { (void*)(&g_unusedCurveSet63), { 4, 27 } },
    },
    g_unusedCurveSet63Keys72,
};

CurveKey g_unusedCurveSet64Keys00[1] = {
    {{-0.745f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet64Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.3f, 0.4f}, 29, 0},
    {{-0.1f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet64Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.3f, 0.4f}, 29, 0},
    {{0.1f, 0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet64Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.3f, -0.4f}, 29, 0},
    {{-0.1f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet64Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.3f, -0.4f}, 29, 0},
    {{0.1f, -0.14f}, 31, 1},
};

CurveKey g_unusedCurveSet64Keys05[1] = {
    {{-0.57f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet64Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.3f, 0.4f}, 33, 0},
    {{-0.1f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet64Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.3f, 0.4f}, 33, 0},
    {{0.1f, 0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet64Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.3f, -0.4f}, 33, 0},
    {{-0.1f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet64Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.3f, -0.4f}, 33, 0},
    {{0.1f, -0.14f}, 35, 1},
};

CurveKey g_unusedCurveSet64Keys10[1] = {
    {{-0.415f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet64Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.3f, 0.4f}, 37, 0},
    {{-0.1f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet64Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, 0.4f}, 37, 0},
    {{0.1f, 0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet64Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.3f, -0.4f}, 37, 0},
    {{-0.1f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet64Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, -0.4f}, 37, 0},
    {{0.1f, -0.14f}, 39, 1},
};

CurveKey g_unusedCurveSet64Keys15[1] = {
    {{-0.265f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet64Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, 0.4f}, 41, 0},
    {{-0.1f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet64Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, 0.4f}, 41, 0},
    {{0.1f, 0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet64Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, -0.4f}, 41, 0},
    {{-0.1f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet64Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, -0.4f}, 41, 0},
    {{0.1f, -0.14f}, 43, 1},
};

CurveKey g_unusedCurveSet64Keys20[1] = {
    {{-0.01f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet64Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, 0.4f}, 45, 0},
    {{-0.1f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet64Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, 0.4f}, 45, 0},
    {{0.1f, 0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet64Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, -0.4f}, 45, 0},
    {{-0.1f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet64Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, -0.4f}, 45, 0},
    {{0.1f, -0.14f}, 47, 1},
};

CurveKey g_unusedCurveSet64Keys25[1] = {
    {{0.165f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet64Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, 0.4f}, 49, 0},
    {{-0.1f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet64Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, 0.4f}, 49, 0},
    {{0.1f, 0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet64Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, -0.4f}, 49, 0},
    {{-0.1f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet64Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, -0.4f}, 49, 0},
    {{0.1f, -0.14f}, 51, 1},
};

CurveKey g_unusedCurveSet64Keys30[1] = {
    {{0.35f, 0.6f}, 0, 0},
};

CurveKey g_unusedCurveSet64Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, 0.4f}, 53, 0},
    {{-0.1f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet64Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, 0.4f}, 53, 0},
    {{0.1f, 0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet64Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, -0.4f}, 53, 0},
    {{-0.1f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet64Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, -0.4f}, 53, 0},
    {{0.1f, -0.14f}, 55, 1},
};

CurveKey g_unusedCurveSet64Keys35[1] = {
    {{0.53f, 0.6f}, 0, 0},
};
