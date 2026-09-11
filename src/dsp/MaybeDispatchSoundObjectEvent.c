#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeStartVoiceFade.h"

/* lbl_80271530 is the fixed 16-slot (stride 0x1868) sound-object pool
 * array MaybeAllocateSoundObject.c allocates from and fn_80105FEC.c
 * walks - "handle" values here are the same generation-tagged index the
 * end of MaybeAllocateSoundObject computes (a 31-bit generation ID packed
 * with a high "deferred" bit); resolving one to a live pool slot means
 * walking BOTH the active list (lbl_8029C5A4) and a 2nd "pending
 * activation" list (lbl_8029C5A0), matching on the slot's own +0xC
 * generation field, real logic identical to the still-unclaimed
 * fn_80102C18 in this same cluster (not called here - retail's own
 * disasm has this exact search inlined 6 separate times in THIS
 * function, not a shared `bl`, so it's reproduced the same way below -
 * a real branch/logic-duplication case, same class as elsewhere in this
 * project). */
extern void *lbl_8029C5A0;
extern void *lbl_8029C5A4;
extern u8 lbl_80271530[0x1868 * 16];

extern void MaybeActivateSoundObjectSafe(s32 arg0);
extern void MaybeSetSoundObjectPositionSafe(s32 arg0, s32 arg1, s32 arg2);
extern void MaybeSetSoundObjectTrackParamSafe(s32 arg0, s32 arg1);
extern void MaybeSetSoundObjectVolumeSafe(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
/* The 4th argument is really the address of a small on-stack struct
 * (flags word + y + x + pan, matching this file's own sp8/spC/sp10/sp14
 * layout), not a bare s32* - m2c's own guess only saw the first word. */
typedef struct SoundEventExtraParams {
    s32 flags;
    s32 y;
    s32 x;
    u16 pan;
} SoundEventExtraParams;

extern s32 MaybeFindAndAllocateSoundObject(u16 arg0, u16 arg1, s32 arg2, SoundEventExtraParams *arg3, u8 arg4);
extern s32 fn_80114F6C(u16 arg0, u16 arg1, s32 arg2, SoundEventExtraParams *arg3, s32 arg4, u8 arg5);

/* Resolves a generation-tagged handle to its pool slot index (low 8 bits
 * of the matching slot's own +0x9 byte), preserving the handle's own
 * high "deferred" bit into bit 31 of the result (the same rlwimi trick
 * fn_80102C18 uses), or -1 if not found in either list. */
static s32 ResolveSoundHandleToSlot(void *listHead, s32 handle) {
    void *node = listHead;
    s32 key = handle & 0x7FFFFFFF;
    for (;;) {
        if (node == NULL) {
            return -1;
        }
        if ((u32) M2C_FIELD(node, s32 *, 0xC) == (u32) key) {
            return (M2C_FIELD(node, u8 *, 0x9) & ~0x80000000) | (handle & 0x80000000);
        }
        node = M2C_FIELD(node, void **, 0x0);
    }
}

static s32 ResolveSoundHandle(s32 handle) {
    s32 r = ResolveSoundHandleToSlot(lbl_8029C5A4, handle);
    if (r == -1) {
        return ResolveSoundHandleToSlot(lbl_8029C5A0, handle);
    }
    return r;
}

/* FOLLOW-UP (2026-09-10): the lbl_80271530 0x1868-byte slot record this
 * function (and its caller, dsp/fn_80104F48.c) touches via dozens of raw
 * M2C_FIELD offset casts (+0x0/+0x8/+0xC/+0xEB0..+0xEE0/+0x11C/+0x120/
 * the +0x151A-range pan table/...) is a real, if still-unnamed, struct -
 * a genuine SoundObjectSlot type with named fields (confirmed real
 * pointer field at +0xEDC while fixing a caller-side type mismatch, see
 * dsp/fn_80104F48.c's own comment) would be a much more faithful
 * representation than continuing to patch individual offset casts one
 * at a time. Not undertaken here - out of scope for a signature-only
 * fix - but worth a dedicated pass. */

/**
 * @note Address: 0x801041D8
 * @note Size: 0xB58
 *
 * First-time decompile via m2c + ground-truth disasm cross-check. Central
 * sound-object event queue/dispatch entry point - arg0 is an event
 * record (own fields: +0x0 target handle, +0x4 param16, +0x8 secondary
 * handle, +0xC param32a, +0x10 param32b, +0x14/+0x16 more param16/8s,
 * +0x18/+0x19/+0x1C/+0x20/+0x24 more param fields, +0x26 a bitmask
 * selecting which of the above are meaningful for this event), arg1 is
 * an out-parameter for the resolved/allocated handle, arg2 selects
 * "immediate" (nonzero) vs "deferred" dispatch mode.
 *
 * If arg0->unk26 bit 2 is set, this is a pure "queue for later" request:
 * copies the whole event record verbatim into the resolved pool slot's
 * own +0xEB4 staging area, marks it pending (+0xEE0=1, +0xEDC=arg1,
 * clears +0xEDA bit 2), writes the handle (with its deferred bit forced
 * on) to *arg1, and returns - no other side effects.
 *
 * Otherwise (arg2 controlling immediate-vs-deferred), it's a real
 * "start/retarget a note" event: resolves the target handle, and for a
 * volume/pan/pitch-bend-style event (arg0->unk26 bit 0/1/6) starts (or
 * queues, via 4 MaybeStartVoiceFade calls per real disasm - 2 explicit
 * per real vs deferred slot, not refactored into a shared helper here
 * either) a fade toward the new value across the slot's own 0x40-entry
 * fade-target table (+0xEB0..+0xEF0), or forwards to
 * MaybeSetSoundObjectVolumeSafe if arg1 is NULL (no handle tracking
 * wanted). If arg0->unk26 bit 1 is set instead (a "retarget existing
 * voice" event), re-resolves the handle, reactivates the slot (recycling
 * it onto the live list if it was only "allocated"), updates its own
 * position (+0x11C/+0x120) and pan-table (+0x151A.. 16 mirrored entries)
 * fields per the usual +0xEDA deferred-vs-live branch, and writes the
 * final handle to *arg1. Otherwise it's a real new-note allocation via
 * fn_80114F6C (arg2 nonzero, deferred slot pre-reserved) or
 * MaybeFindAndAllocateSoundObject (arg2 zero, immediate), both taking
 * the same (name, param16, param32, &flagsWord, param8) shape, and on
 * success (a real handle, not -1) optionally clears or re-sets the
 * position/pan fields depending on which path was taken.
 *
 * MaybeStartVoiceFade's real 5-argument signature (game/StartVoiceFadeSafe.c/
 * game/StartDoubleVoiceFadeSafe.c) is confirmed here too: the "d"
 * (4th) argument is a real small literal (0-3, one per fade-family:
 * volume/pan/pitch/generic) and the "e" (5th) argument - dropped
 * entirely from m2c's own guess at 3 of these 8 call sites - is the
 * SAME original un-masked handle value still live in its own register
 * from the earlier resolve step (confirmed via disasm: no intervening
 * write before the `bl`), not a fresh computed value. The
 * MaybeActivateSoundObjectSafe call's own single argument (confirmed via
 * game/SoundObjectSafeWrappers.c's real signature, void(s32)) is not
 * independently disasm-traced past "no register explicitly set at the
 * call site" - passed here as the same secondary handle (arg0->unk8)
 * used immediately afterward for the sibling MaybeSetSoundObjectVolumeSafe
 * call, a plausible but not disasm-confirmed guess.
 */
void MaybeDispatchSoundObjectEvent(void *arg0, s32 *arg1, s32 arg2) {
    s32 handle = M2C_FIELD(arg0, s32 *, 0x0);
    s32 slot = ResolveSoundHandle(handle);
    u8 flags = M2C_FIELD(arg0, u8 *, 0x26);

    if (flags & 4) {
        u8 *dst = &lbl_80271530[slot * 0x1868];
        M2C_FIELD(dst, s32 *, 0xEB4) = M2C_FIELD(arg0, s32 *, 0x0);
        M2C_FIELD(dst, s32 *, 0xEB8) = M2C_FIELD(arg0, s32 *, 0x4);
        M2C_FIELD(dst, s32 *, 0xEBC) = M2C_FIELD(arg0, s32 *, 0x8);
        M2C_FIELD(dst, s32 *, 0xEC0) = M2C_FIELD(arg0, s32 *, 0xC);
        M2C_FIELD(dst, s32 *, 0xEC4) = M2C_FIELD(arg0, s32 *, 0x10);
        M2C_FIELD(dst, s32 *, 0xEC8) = M2C_FIELD(arg0, s32 *, 0x14);
        M2C_FIELD(dst, s32 *, 0xECC) = M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(dst, s32 *, 0xED0) = M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(dst, s32 *, 0xED4) = M2C_FIELD(arg0, s32 *, 0x20);
        M2C_FIELD(dst, s32 *, 0xED8) = M2C_FIELD(arg0, s32 *, 0x24);
        M2C_FIELD(dst, u8 *, 0xEE0) = 1;
        M2C_FIELD(dst, s32 **, 0xEDC) = arg1;
        M2C_FIELD(dst, u8 *, 0xEDA) &= ~4;
        *arg1 = handle | 0x80000000;
        return;
    }

    if (arg2 != 0) {
        u16 level = M2C_FIELD(arg0, u16 *, 0x4);
        s32 which;

        if (level < 5) {
            level = 5;
        }

        which = (flags & 1) ? 2 : (flags & 0x40) ? 3 : 1;
        {
            s32 s = ResolveSoundHandle(handle);
            if (s != -1) {
                if (!(s & 0x80000000)) {
                    u8 *rec = &lbl_80271530[s * 0x1868];
                    s32 i;
                    MaybeStartVoiceFade(0, level, M2C_FIELD(rec, u8 *, 0xEB0), which, handle);
                    for (i = 0; i < 0x40; i++) {
                        if (M2C_FIELD(rec, u8 *, 0x324 + i) != rec[0xEB0 + i]) {
                            MaybeStartVoiceFade(0, level, 0, 0, -1);
                        }
                    }
                } else {
                    u8 *rec = &lbl_80271530[(s & 0x7FFFFFFF) * 0x1868];
                    if (which == 2) {
                        M2C_FIELD(rec, u8 *, 0xEDA) |= 8;
                    } else if (which == 3) {
                        M2C_FIELD(rec, u8 *, 0xEDA) |= 0x80;
                    }
                    if (which == 1) {
                        M2C_FIELD(rec, s32 *, 0xEDC) = 0;
                    } else {
                        M2C_FIELD(rec, s32 *, 0xECC) = 0;
                    }
                }
            }
        }
    } else if (flags & 1) {
        MaybeSetSoundObjectVolumeSafe(0, M2C_FIELD(arg0, u16 *, 0x4), handle, 2);
    } else if (flags & 0x40) {
        MaybeSetSoundObjectVolumeSafe(0, M2C_FIELD(arg0, u16 *, 0x4), handle, 3);
    } else {
        MaybeSetSoundObjectVolumeSafe(0, M2C_FIELD(arg0, u16 *, 0x4), handle, 1);
    }

    if (arg1 != NULL) {
        if (flags & 2) {
            s32 secHandle = M2C_FIELD(arg0, s32 *, 0x8);
            s32 s = ResolveSoundHandle(secHandle);
            if (s != -1) {
                if (arg2 != 0) {
                    s32 s2 = ResolveSoundHandle(secHandle);
                    if (!(s2 & 0x80000000)) {
                        u8 *rec = &lbl_80271530[s2 * 0x1868];
                        if (M2C_FIELD(rec, u8 *, 0x8) == 2) {
                            void **nn = M2C_FIELD(rec, void **, 0x4);
                            void **pp = M2C_FIELD(rec, void **, 0x0);
                            if (nn != NULL) {
                                *nn = M2C_FIELD(rec, void **, 0x0);
                            } else {
                                lbl_8029C5A0 = M2C_FIELD(rec, void **, 0x0);
                            }
                            if (pp != NULL) {
                                M2C_FIELD(pp, void **, 0x4) = M2C_FIELD(rec, void **, 0x4);
                            }
                            M2C_FIELD(rec, void **, 0x0) = lbl_8029C5A4;
                            if (lbl_8029C5A4 != NULL) {
                                M2C_FIELD(lbl_8029C5A4, void **, 0x4) = rec;
                            }
                            M2C_FIELD(rec, void **, 0x4) = NULL;
                            lbl_8029C5A4 = rec;
                            M2C_FIELD(rec, u8 *, 0x8) = 1;
                        }
                    } else {
                        u8 *rec = &lbl_80271530[(s2 & 0x7FFFFFFF) * 0x1868];
                        M2C_FIELD(rec, u8 *, 0xEDA) &= ~8;
                    }

                    {
                        s32 posHandle = M2C_FIELD(arg0, s32 *, 0x8);
                        u16 pan = M2C_FIELD(arg0, u16 *, 0xC);
                        u8 vol = M2C_FIELD(arg0, u8 *, 0x18);
                        s32 s3 = ResolveSoundHandle(posHandle);
                        if (s3 != -1) {
                            if (!(s3 & 0x80000000)) {
                                u8 *rec = &lbl_80271530[s3 * 0x1868];
                                s32 i;
                                MaybeStartVoiceFade(vol, pan, M2C_FIELD(rec, u8 *, 0xEB0), 0, posHandle);
                                for (i = 0; i < 0x40; i++) {
                                    if (M2C_FIELD(rec, u8 *, 0x324 + i) != rec[0xEB0 + i]) {
                                        MaybeStartVoiceFade(vol, pan, 0, 0, -1);
                                    }
                                }
                            } else {
                                u8 *rec = &lbl_80271530[(s3 & 0x7FFFFFFF) * 0x1868];
                                M2C_FIELD(rec, u8 *, 0xECC) = vol;
                            }
                        }
                    }

                    if (M2C_FIELD(arg0, u8 *, 0x26) & 0x10) {
                        s32 posH = M2C_FIELD(arg0, s32 *, 0x8);
                        s32 x = M2C_FIELD(arg0, s32 *, 0x20);
                        s32 y = M2C_FIELD(arg0, s32 *, 0x1C);
                        s32 s4 = ResolveSoundHandle(posH);
                        if (s4 != -1) {
                            if (!(s4 & 0x80000000)) {
                                u8 *rec = &lbl_80271530[s4 * 0x1868];
                                M2C_FIELD(rec, s32 *, 0x11C) = y;
                                M2C_FIELD(rec, s32 *, 0x120) = x;
                            } else {
                                u8 *rec = &lbl_80271530[(s4 & 0x7FFFFFFF) * 0x1868];
                                M2C_FIELD(rec, u8 *, 0xEDA) |= 0x10;
                                M2C_FIELD(rec, s32 *, 0xED0) = y;
                                M2C_FIELD(rec, s32 *, 0xED4) = x;
                            }
                        }
                    }
                    if (M2C_FIELD(arg0, u8 *, 0x26) & 0x20) {
                        s32 trackH = M2C_FIELD(arg0, s32 *, 0x8);
                        u16 param = M2C_FIELD(arg0, u16 *, 0x24);
                        s32 s5 = ResolveSoundHandle(trackH);
                        if (s5 != -1 && !(s5 & 0x80000000)) {
                            u8 *rec = &lbl_80271530[s5 * 0x1868];
                            s32 i;
                            for (i = 0; i < 16; i++) {
                                static const u16 kPanTableOffsets[16] = {
                                    0x151A, 0x1552, 0x158A, 0x15C2, 0x15FA, 0x1632, 0x166A, 0x16A2,
                                    0x16DA, 0x1712, 0x174A, 0x1782, 0x17BA, 0x17F2, 0x182A, 0x1862,
                                };
                                M2C_FIELD(rec, u16 *, kPanTableOffsets[i]) = param;
                            }
                        } else if (s5 != -1) {
                            u8 *rec = &lbl_80271530[(s5 & 0x7FFFFFFF) * 0x1868];
                            M2C_FIELD(rec, u8 *, 0xEDA) |= 0x20;
                            M2C_FIELD(rec, u16 *, 0xED8) = param;
                        }
                    }
                } else {
                    MaybeActivateSoundObjectSafe(M2C_FIELD(arg0, s32 *, 0x8));
                    MaybeSetSoundObjectVolumeSafe(M2C_FIELD(arg0, u8 *, 0x18), M2C_FIELD(arg0, u16 *, 0xC), M2C_FIELD(arg0, s32 *, 0x8), 0);
                    if (M2C_FIELD(arg0, u8 *, 0x26) & 0x10) {
                        MaybeSetSoundObjectPositionSafe(M2C_FIELD(arg0, s32 *, 0x8), M2C_FIELD(arg0, s32 *, 0x1C), M2C_FIELD(arg0, s32 *, 0x20));
                    }
                    if (M2C_FIELD(arg0, u8 *, 0x26) & 0x20) {
                        MaybeSetSoundObjectTrackParamSafe(M2C_FIELD(arg0, s32 *, 0x8), M2C_FIELD(arg0, u16 *, 0x24));
                    }
                }
                *arg1 = M2C_FIELD(arg0, s32 *, 0x8);
                return;
            }
            *arg1 = -1;
            return;
        }

        {
            SoundEventExtraParams extra;
            extra.flags = 4;

            if (M2C_FIELD(arg0, u8 *, 0x26) & 8) {
                extra.flags = 4 | 0x10;
            }
            if (M2C_FIELD(arg0, u8 *, 0x26) & 0x20) {
                extra.flags |= 2;
                extra.pan = M2C_FIELD(arg0, u16 *, 0x24);
            }
            if (M2C_FIELD(arg0, u8 *, 0x26) & 0x10) {
                extra.flags |= 1;
                extra.y = M2C_FIELD(arg0, s32 *, 0x1C);
                extra.x = M2C_FIELD(arg0, s32 *, 0x20);
            }

            if (arg2 != 0) {
                s32 result = fn_80114F6C(M2C_FIELD(arg0, u16 *, 0x14), M2C_FIELD(arg0, u16 *, 0x16),
                                          M2C_FIELD(arg0, s32 *, 0x10), &extra, 1, M2C_FIELD(arg0, u8 *, 0x19));
                *arg1 = result;
                if ((result != -1) && (M2C_FIELD(arg0, u8 *, 0x26) & 0x80)) {
                    s32 s = ResolveSoundHandle(*arg1);
                    if (s != -1) {
                        if (!(s & 0x80000000)) {
                            u8 *rec = &lbl_80271530[s * 0x1868];
                            M2C_FIELD(rec, s32 *, 0x11C) = 0;
                            M2C_FIELD(rec, s32 *, 0x120) = 0;
                            return;
                        }
                        {
                            u8 *rec = &lbl_80271530[(s & 0x7FFFFFFF) * 0x1868];
                            M2C_FIELD(rec, u8 *, 0xEDA) |= 0x10;
                            M2C_FIELD(rec, s32 *, 0xED0) = 0;
                            M2C_FIELD(rec, s32 *, 0xED4) = 0;
                        }
                    }
                }
            } else {
                s32 result = MaybeFindAndAllocateSoundObject(M2C_FIELD(arg0, u16 *, 0x14), M2C_FIELD(arg0, u16 *, 0x16),
                                                               M2C_FIELD(arg0, s32 *, 0x10), &extra, M2C_FIELD(arg0, u8 *, 0x19));
                *arg1 = result;
                if ((result != -1) && (M2C_FIELD(arg0, u8 *, 0x26) & 0x80)) {
                    MaybeSetSoundObjectPositionSafe(*arg1, 0, 0);
                }
            }
        }
    }
}
