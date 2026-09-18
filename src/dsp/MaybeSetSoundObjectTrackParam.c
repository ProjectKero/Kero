#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeSetSoundObjectTrackParam.h"
#include "game/MaybeActivateSoundObject.h"
#include "game/MaybeSetSoundObjectPosition.h"
#include "game/MaybeSetSoundObjectVolume.h"
#include "game/MaybeStartVoiceFade.h"

/* Same sound-object record layout as dsp/MaybeAllocateSoundObject.c/
 * dsp/MaybeDeactivateSoundObject.c's own header comments. All 4 functions
 * here share the exact same inlined "resolve a handle to its owning
 * record" search described in dsp/MaybeDeactivateSoundObject.c (duplicated
 * per-function in retail, confirmed via disasm - no shared `bl`): found
 * live (top bit of the resolved slot|flag value clear) -> the setter
 * writes its field(s) directly into the record; found only via the
 * "staged" path (top bit set) -> the write instead goes into the
 * record's own +0xED0-0xEDA "pending param" area (applied once the
 * record actually activates), also setting the matching pending-flag bit
 * in +0xEDA:
 *   0x10  pending position (+0xED0/+0xED4, s32 x/y)
 *   0x20  pending track param (+0xED8, s16)
 *   0x08  pending "deactivate"/mute-with-volume-args (also set by
 *         dsp/MaybeDeactivateSoundObject.c's own staged path; cleared by
 *         MaybeActivateSoundObject's staged path below)
 * +0x1504+slot*0x38 is the per-note-slot record dsp/MaybeAllocateSoundObject.c
 * already documents; MaybeSetSoundObjectTrackParam's 16 fixed absolute
 * offsets (+0x151A, +0x1552, ...) are that same per-slot record's own
 * +0x16 field for each of the 16 slots.
 */
extern void *lbl_8029C5A0;
extern void *lbl_8029C5A4;
extern u8 lbl_80271530[0x1868 * 16];

/**
 * @note Address: 0x80103D64
 * @note Size: 0xE4
 * @note Match: 98.33% (fuzzy)
 *
 * Sets SoundObject `handle`'s per-note-slot track param (all 16 slots'
 * own +0x16 field) to `param` if live, else stages it into +0xED8 (with
 * +0xEDA bit 0x20 marking the stage as pending). Unlike the other 3
 * setters in this file, retail's own disasm has NO "not found in either
 * list" guard here - a `handle` that doesn't resolve at all falls through
 * to the staged path the same as a genuinely-pending one (confirmed: no
 * addis+cmplwi-0xffff check before the top-bit test, present in every
 * other function in this cluster).
 *
 * NonMatching, 40/57 instructions match - every instruction/operand/
 * control-flow edge in the search loop matches retail one-for-one except
 * a register-allocation swap (retail keeps the search key in r6/node in
 * r7, this compile swaps them), same class of residual documented on
 * game/AcquireSoundChannel.c's own MaybeSetSoundChannelVolume.
 */
void MaybeSetSoundObjectTrackParam(s32 handle, s32 param) {
    void *node = lbl_8029C5A4;
    s32 result;

    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    result = -1;

found:
    if (!(result & 0x80000000)) {
        void *obj = &lbl_80271530[result * 0x1868];

        M2C_FIELD(obj, s16 *, 0x151A) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x1552) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x158A) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x15C2) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x15FA) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x1632) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x166A) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x16A2) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x16DA) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x1712) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x174A) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x1782) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x17BA) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x17F2) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x182A) = (s16) param;
        M2C_FIELD(obj, s16 *, 0x1862) = (s16) param;
    } else {
        void *obj = &lbl_80271530[(result & 0x7FFFFFFF) * 0x1868];

        M2C_FIELD(obj, u8 *, 0xEDA) = (u8) (M2C_FIELD(obj, u8 *, 0xEDA) | 0x20);
        M2C_FIELD(obj, s16 *, 0xED8) = (s16) param;
    }
}

/**
 * @note Address: 0x80103E48
 * @note Size: 0x108
 * @note Match: 93.80% (fuzzy)
 *
 * If SoundObject `handle` resolves to a record currently on the pending
 * list (state 2), unlinks it and moves it onto the active list (state 1)
 * - the exact reverse of MaybeDeactivateSoundObject's own active-to-
 * pending move. If it only resolves via the "staged" path (or doesn't
 * resolve at all - like MaybeSetSoundObjectTrackParam above, this
 * function's own disasm has no "not found" guard either), clears the
 * +0xEDA bit 0x08 "deactivate pending" flag instead (cancels a not-yet-
 * applied MaybeDeactivateSoundObject/MaybeSetSoundObjectVolume stage).
 *
 * NonMatching, 31/68 instructions match - search loop is a clean register
 * swap like MaybeSetSoundObjectTrackParam's own; the active-list unlink/
 * push block additionally has retail pre-computing the record's own +0x4/
 * +0x8 field addresses in a different order/register set than this
 * compile - tried reading every field fresh via M2C_FIELD with no cached
 * pointer locals (matching dsp/MoveSoundObjectToPendingList.c's own
 * proven style exactly), no further improvement. Not chased with a
 * permuter given this file's scope.
 */
void MaybeActivateSoundObject(s32 handle) {
    void *node = lbl_8029C5A4;
    s32 result;

    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    result = -1;

found:
    if (!(result & 0x80000000)) {
        void *obj = &lbl_80271530[result * 0x1868];

        if (M2C_FIELD(obj, u8 *, 0x8) == 2) {
            if (M2C_FIELD(obj, void **, 0x4) != NULL) {
                *M2C_FIELD(obj, void ***, 0x4) = M2C_FIELD(obj, void **, 0x0);
            } else {
                lbl_8029C5A0 = M2C_FIELD(obj, void **, 0x0);
            }
            if (M2C_FIELD(obj, void **, 0x0) != NULL) {
                M2C_FIELD(M2C_FIELD(obj, void **, 0x0), void ***, 0x4) = M2C_FIELD(obj, void ***, 0x4);
            }

            M2C_FIELD(obj, void **, 0x0) = lbl_8029C5A4;
            if (lbl_8029C5A4 != NULL) {
                M2C_FIELD(lbl_8029C5A4, void **, 0x4) = obj;
            }
            M2C_FIELD(obj, void ***, 0x4) = NULL;
            lbl_8029C5A4 = obj;
            M2C_FIELD(obj, u8 *, 0x8) = 1;
        }
    } else {
        void *obj = &lbl_80271530[(result & 0x7FFFFFFF) * 0x1868];

        M2C_FIELD(obj, u8 *, 0xEDA) = (u8) (M2C_FIELD(obj, u8 *, 0xEDA) & ~8);
    }
}

/**
 * @note Address: 0x80103F50
 * @note Size: 0xBC
 * @note Match: 97.87% (fuzzy)
 *
 * Sets SoundObject `handle`'s position (+0x11C/+0x120, x/y) if live, else
 * stages it into +0xED0/+0xED4 (with +0xEDA bit 0x10 marking the stage as
 * pending).
 *
 * NonMatching, 20/47 instructions match - same clean register-swap
 * residual as MaybeSetSoundObjectTrackParam's own search loop (retail:
 * r6/r7; this compile: r7/r6).
 */
void MaybeSetSoundObjectPosition(s32 handle, s32 x, s32 y) {
    void *node = lbl_8029C5A4;
    u32 result;

    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    result = 0xFFFFFFFFu;

found:
    if (result == 0xFFFFFFFFu) {
        return;
    }

    if (!(result & 0x80000000)) {
        void *obj = &lbl_80271530[result * 0x1868];

        M2C_FIELD(obj, s32 *, 0x11C) = x;
        M2C_FIELD(obj, s32 *, 0x120) = y;
    } else {
        void *obj = &lbl_80271530[(result & 0x7FFFFFFF) * 0x1868];

        M2C_FIELD(obj, u8 *, 0xEDA) = (u8) (M2C_FIELD(obj, u8 *, 0xEDA) | 0x10);
        M2C_FIELD(obj, s32 *, 0xED0) = x;
        M2C_FIELD(obj, s32 *, 0xED4) = y;
    }
}

/**
 * @note Address: 0x8010400C
 * @note Size: 0x1CC
 * @note Match: 68.77% (fuzzy)
 *
 * If SoundObject `handle` is live, forwards straight through to
 * MaybeStartVoiceFade(level, rate, obj->unkEB0, mode, handle) and then
 * re-checks all 64 of the record's own +0x324 per-channel-priority bytes
 * against its own +0xEB0 "base priority" value (dsp/MaybeAllocateSoundObject.c's
 * own fields), issuing an unconditional MaybeStartVoiceFade(level, rate,
 * obj->unk324[i], 0, -1) for each byte that doesn't match - forcing every
 * channel still carrying the object's OLD priority back to a neutral
 * state before the new one takes hold.
 *
 * If `handle` only resolves via the "staged" path, `mode & 0xF` instead
 * selects which pending field to stage into (case 4+ is a no-op):
 *   0 - +0xECC (s8 level) only
 *   1 - +0xEDC (s32) cleared to 0
 *   2 - +0xEDA bit 0x08 set, +0xECC = level
 *   3 - +0xEDA bit 0x80 set, +0xECC = level
 *
 * NonMatching, 38/122 instructions match - search loop is the same
 * register-swap class as this file's other 3 functions; the +0x324
 * mismatch-scan loop and the staged-path switch both additionally show
 * scheduling/materialization differences (this compile forming record-
 * relative addresses in a different order than retail) not chased
 * further. Found and fixed a real bug from the first m2c pass along the
 * way: the scan compares against a FIXED scalar +0xEB0 byte (confirmed
 * via disasm - that register is never incremented across the 64-iteration
 * loop, only the +0x324 side's pointer is), not a parallel +0xEB0[i]
 * range as first transcribed.
 */
void MaybeSetSoundObjectVolume(s32 level, s32 rate, s32 handle, s32 mode) {
    void *node = lbl_8029C5A4;
    u32 result;

    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) M2C_FIELD(node, u32 *, 0xC) == (u32) (handle & 0x7FFFFFFF)) {
            result = M2C_FIELD(node, u8 *, 0x9) | (handle & 0x80000000);
            goto found;
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
    result = 0xFFFFFFFFu;

found:
    if (result == 0xFFFFFFFFu) {
        return;
    }

    if (!(result & 0x80000000)) {
        void *obj = &lbl_80271530[result * 0x1868];
        s32 i;

        MaybeStartVoiceFade(level, rate, M2C_FIELD(obj, u8 *, 0xEB0), mode, handle);

        for (i = 0; i < 0x40; i++) {
            if (M2C_FIELD(obj, u8 *, 0x324 + i) != M2C_FIELD(obj, u8 *, 0xEB0)) {
                MaybeStartVoiceFade(level, rate, M2C_FIELD(obj, u8 *, 0x324 + i), 0, -1);
            }
        }
        return;
    }

    {
        void *obj = &lbl_80271530[(result & 0x7FFFFFFF) * 0x1868];

        switch (mode & 0xF) {
        case 0:
            M2C_FIELD(obj, s8 *, 0xECC) = (s8) level;
            break;
        case 1:
            M2C_FIELD(obj, s32 *, 0xEDC) = 0;
            break;
        case 2:
            M2C_FIELD(obj, u8 *, 0xEDA) = (u8) (M2C_FIELD(obj, u8 *, 0xEDA) | 8);
            M2C_FIELD(obj, s8 *, 0xECC) = (s8) level;
            break;
        case 3:
            M2C_FIELD(obj, u8 *, 0xEDA) = (u8) (M2C_FIELD(obj, u8 *, 0xEDA) | 0x80);
            M2C_FIELD(obj, s8 *, 0xECC) = (s8) level;
            break;
        }
    }
}
