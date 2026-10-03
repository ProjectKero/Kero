#include <dolphin/types.h>
#include "game/GetVecTrackLastFrame.h"
#include "game/GetQuatTrackLastFrame.h"
#include "game/fn_80138024.h"
#include "doom/z_zone.h"

/**
 * @note Address: 0x80137E2C
 * @note Size: 0x78
 *
 * The frame of the last key of a Vec track, or 0 for an empty or
 * unrecognized one.
 */
u32 GetVecTrackLastFrame(VecTrack *track) {
    u16 count = track->keyCount;

    if (count != 0) {
        switch (track->type) {
        case 1:
            return ((VecKey1 *) track->keys)[count - 1].frame;
        case 2:
            return ((VecKey2 *) track->keys)[count - 1].frame;
        case 3:
            return ((VecKey3 *) track->keys)[count - 1].frame;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80137EA4
 * @note Size: 0x78
 *
 * The frame of the last key of the rotation track of `tracks`, or 0 for an
 * empty or unrecognized one. Types 4 and 5 have the same key layout, and retail
 * compiled them as two separate cases.
 */
u32 GetQuatTrackLastFrame(MotionTracks *tracks) {
    QuatTrack *track = &tracks->rot;
    u16 count = track->keyCount;

    if (count != 0) {
        switch (track->type) {
        case 4:
            return ((QuatKey4 *) track->keys)[count - 1].frame;
        case 5:
            return ((QuatKey4 *) track->keys)[count - 1].frame;
        case 6:
            return ((QuatSplineKey *) track->keys)[count - 1].frame;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80137F1C
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * Given a record `a` (halfword fields at +0/+2, a word at +4), frees
 * `a`'s own +4 pointer if set (Z_Free). If `b` is NULL, clears
 * `a`'s own +0/+2/+4 fields to 0. Otherwise, copies `b`'s own +4 word
 * (truncated to a halfword) into `a`'s own +0, and `b`'s own +0 word
 * (truncated to a halfword) into `a`'s own +2, then calls
 * fn_80138024(a->0, a->2, b+8) (still fully unclaimed) and stores its
 * return value into `a`'s own +4 word. Was previously unclaimed,
 * address-contiguous right after this file's own GetQuatTrackLastFrame; sole
 * real caller at 0x80029500, itself still fully unclaimed. Real
 * struct/field names unconfirmed - kept as raw offsets.
 */
void fn_80137F1C(void *a, void *b) {
    u8 *aB = (u8 *) a;

    if (*(u32 *) (aB + 4) != 0) {
        Z_Free(*(void **) (aB + 4));
    }

    if (b == NULL) {
        *(u16 *) (aB + 2) = 0;
        *(u16 *) aB = 0;
        *(s32 *) (aB + 4) = 0;
    } else {
        u8 *bB = (u8 *) b;

        *(u16 *) aB = (u16) *(s32 *) (bB + 4);
        *(u16 *) (aB + 2) = (u16) *(s32 *) bB;

        *(void **) (aB + 4) = fn_80138024(*(u16 *) aB, *(u16 *) (aB + 2), bB + 8);
    }
}

/**
 * @note Address: 0x80137FA0
 * @note Size: 0x84
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-identical-shape twin of this file's own fn_80137F1C, but using
 * the record's own +8/+0xa/+0xc fields instead of +0/+2/+4. Was
 * previously unclaimed, address-contiguous right after fn_80137F1C;
 * sole real caller (game/OpSetInnerRecordCallbacksAndClearField0x8.c)
 * already used the pre-existing header's real 2-arg signature.
 */
void fn_80137FA0(void *a, void *b) {
    u8 *aB = (u8 *) a;

    if (*(u32 *) (aB + 0xc) != 0) {
        Z_Free(*(void **) (aB + 0xc));
    }

    if (b == NULL) {
        *(u16 *) (aB + 0xa) = 0;
        *(u16 *) (aB + 8) = 0;
        *(s32 *) (aB + 0xc) = 0;
    } else {
        u8 *bB = (u8 *) b;

        *(u16 *) (aB + 8) = (u16) *(s32 *) (bB + 4);
        *(u16 *) (aB + 0xa) = (u16) *(s32 *) bB;

        *(void **) (aB + 0xc) = fn_80138024(*(u16 *) (aB + 8), *(u16 *) (aB + 0xa), bB + 8);
    }
}
