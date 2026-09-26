#ifndef _GAME_APPLYSPAWNTEMPLATETOTASK
#define _GAME_APPLYSPAWNTEMPLATETOTASK

#include <dolphin/types.h>

/* The scheduler's generic task object - the body AllocTask returns
 * (game/AllocTask.c: GameHeapAlloc(count*stride + 0x110)). Only the fixed
 * 0x110-byte header is modeled here; the per-element data (count elements of
 * the caller's own stride, e.g. 0x70/0x5C) follows at +0x110 and varies per
 * call site, so it is not part of this struct. AllocTask's own documented
 * header writes are noted in the pads. Field offsets/types from
 * ApplySpawnTemplateToTask's retail disasm (100% match); roles unconfirmed,
 * names are offsets. */
typedef struct Task {
    void *owner;     /* +0x00 - the object that spawned the task (set by its creator) */
    u8  pad04[4];    /* +0x04 - fresh-object -1 sentinel (AllocTask) */
    u16 unk08;       /* +0x08 */
    u16 unk0A;       /* +0x0A */
    u16 unk0C;       /* +0x0C */
    u8  pad0E[2];    /* +0x0E - count (AllocTask) */
    u8  pad10[4];    /* +0x10 - tick callback (AllocTask) */
    u8  pad14[4];    /* +0x14 - userData (AllocTask) */
    u16 flags;       /* +0x18 */
    u8  pad1A[0x1A]; /* +0x1A - stride (AllocTask) */
    s32 unk34;       /* +0x34 */
    u8  pad38[4];    /* +0x38 */
    f32 unk3C;       /* +0x3C */
    f32 unk40;       /* +0x40 */
    u8  pad44[4];    /* +0x44 */
    f32 unk48;       /* +0x48 */
    f32 unk4C;       /* +0x4C */
    f32 unk50[4];    /* +0x50 */
    f32 unk60;       /* +0x60 */
    f32 unk64;       /* +0x64 */
    f32 unk68;       /* +0x68 */
    f32 unk6C;       /* +0x6C */
    f32 unk70;       /* +0x70 */
    u8  pad74[8];    /* +0x74 */
    u8  pad7C[8];    /* +0x7C - initVec dup f32 x3 at +0x7C/0x80/0x84 (AllocTask) */
    u8  pad84[4];    /* +0x84 */
    u8  pad88[8];    /* +0x88 - initVec copy f32 x3 at +0x88/0x8C/0x90 (AllocTask) */
    u8  pad90[4];    /* +0x90 */
    u8  pad94[0xC];  /* +0x94 */
    u8  padA0[0x40]; /* +0xA0 - Mtx44 identity (Mtx44Identity(body + 0xA0)) */
    f32 unkE0[4];    /* +0xE0 - right after the matrix */
    f32 unkF0[4];    /* +0xF0 */
    f32 unk100[4];   /* +0x100 */
} Task; /* 0x110 */

/* An object whose event script drives up to four tasks. */
typedef struct TaskOwner {
    u8 pad00[0x68];
    Task *tasks[4]; /* +0x68 */
} TaskOwner;

void ApplySpawnTemplateToTask(Task *task, void *tmpl);

#endif
