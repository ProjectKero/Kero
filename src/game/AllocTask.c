#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/Mtx44Identity.h"

extern void *lbl_8029C888;
extern f32 lbl_8029FDF8;

/**
 * @note Address: 0x80136270
 * @note Size: 0x198
 *
 * The scheduler's generic task allocator+registrar. `lbl_8029C888` is a
 * task-manager global: +0x40 holds the max slot count, and a
 * pointer-array of that many task-object slots starts right after at
 * +0x44. Scans that array for the first NULL (free) slot; if the
 * manager is uninitialized, has zero slots, or every slot is taken,
 * returns NULL without allocating anything.
 *
 * On finding a free slot, allocates a `count`-element, `stride`-byte-
 * stride body via GameHeapAlloc(count*stride + 0x110) and zeroes it,
 * then sets +0x4 = -1 (a fresh-object sentinel), +0x10 = `tick` (the
 * per-frame callback - see game/CreateFadeTask.c's own real call for a
 * confirmed real tick function), +0x14 = `userData`. If `initVec` is
 * non-NULL, its first 3 words are copied into the body at +0x88/0x8C/
 * 0x90 AND duplicated at +0x7C/0x80/0x84 (looks like a "current" +
 * "previous"/"target" pair for a 3-float value, e.g. a position -
 * exact role unconfirmed, only ever called with NULL so far). Always
 * stores `count` at +0xE and `stride` at +0x1A; only when `stride` is
 * EXACTLY 0x70 does it also default-initialize a `count`-element array
 * of floats (stride 0x70, based at +0x110 - i.e. right after the
 * header) to the constant lbl_8029FDF8 (retail does this with an
 * unrolled-by-8 loop; this is a plain loop here, a known first-pass
 * simplification, not yet byte-diffed). Finishes with
 * Mtx44Identity(body + 0xA0) (real name/signature confirmed - it
 * writes a 4x4 identity matrix, see game/Mtx44Identity.c) before
 * storing the body pointer (or
 * NULL, on allocation failure) into the claimed slot and returning
 * whatever ended up there. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_80136160_text.s). Called from
 * game/CreateFadeTask.c (now byte-exact against this function's real
 * name/signature). raw_bytes_match: 101/127 mismatches - logic
 * confirmed correct, but retail's real free-slot scan uses a
 * pointer-walking loop reading r3+0x44 directly while this plain
 * index-based C loop compiles to a different (also correct) addressing
 * shape, and the unrolled-by-8 array-fill loop isn't reproduced
 * (documented above as a known first-pass simplification).
 */
void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride) {
    void *manager = lbl_8029C888;
    s32 maxSlots;
    void **slots;
    s32 index;
    void *body = NULL;

    if (manager == NULL) {
        return NULL;
    }

    maxSlots = *(s32 *) ((u8 *) manager + 0x40);
    slots = (void **) ((u8 *) manager + 0x44);

    for (index = 0; index < maxSlots; index++) {
        if (slots[index] == NULL) {
            break;
        }
    }

    if (index >= maxSlots) {
        return NULL;
    }

    body = GameHeapAlloc(count * stride + 0x110);
    if (body != NULL) {
        memset(body, 0, count * stride + 0x110);
        *(s32 *) ((u8 *) body + 0x4) = -1;
        *(s32 (**)(void *, f32)) ((u8 *) body + 0x10) = tick;
        *(s32 *) ((u8 *) body + 0x14) = userData;

        if (initVec != NULL) {
            s32 *src = (s32 *) initVec;
            s32 *dst = (s32 *) ((u8 *) body + 0x88);

            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            *(s32 *) ((u8 *) body + 0x7C) = dst[0];
            *(s32 *) ((u8 *) body + 0x80) = dst[1];
            *(s32 *) ((u8 *) body + 0x84) = dst[2];
        }

        *(u16 *) ((u8 *) body + 0xE) = (u16) count;
        *(u16 *) ((u8 *) body + 0x1A) = (u16) stride;

        if (stride == 0x70) {
            s32 i;
            for (i = 0; i < count; i++) {
                *(f32 *) ((u8 *) body + 0x110 + i * 0x70) = lbl_8029FDF8;
            }
        }

        Mtx44Identity((f32 (*)[4]) ((u8 *) body + 0xA0));
    }
    slots[index] = body;

    return slots[index];
}
