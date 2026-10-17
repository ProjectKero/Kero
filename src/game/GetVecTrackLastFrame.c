#include <dolphin/types.h>
#include "game/GetVecTrackLastFrame.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "doom/z_zone.h"

/**
 * @note Address: 0x80137FA0
 * @note Size: 0x84
 * @note Match: 100%
 *
 * Replaces the rotation track of `tracks` with `src` converted by
 * BuildTrackKeys, freeing the old keys; a NULL `src` leaves the track empty.
 */
void SetMotionRotTrack(MotionTracks *tracks, TrackFile *src) {
    if (tracks->rot.keys != NULL) {
        Z_Free(tracks->rot.keys);
    }

    if (src == NULL) {
        tracks->rot.type = 0;
        tracks->rot.keyCount = 0;
        tracks->rot.keys = NULL;
    } else {
        tracks->rot.keyCount = src->keyCount;
        tracks->rot.type = src->type;
        tracks->rot.keys = BuildTrackKeys(tracks->rot.keyCount, tracks->rot.type, src + 1);
    }
}

/**
 * @note Address: 0x80137F1C
 * @note Size: 0x84
 * @note Match: 100%
 *
 * Replaces the position track of `tracks` with `src` converted by
 * BuildTrackKeys, freeing the old keys; a NULL `src` leaves the track empty.
 */
void SetMotionPosTrack(MotionTracks *tracks, TrackFile *src) {
    if (tracks->pos.keys != NULL) {
        Z_Free(tracks->pos.keys);
    }

    if (src == NULL) {
        tracks->pos.type = 0;
        tracks->pos.keyCount = 0;
        tracks->pos.keys = NULL;
    } else {
        tracks->pos.keyCount = src->keyCount;
        tracks->pos.type = src->type;
        tracks->pos.keys = BuildTrackKeys(tracks->pos.keyCount, tracks->pos.type, src + 1);
    }
}

/**
 * @note Address: 0x80137EA4
 * @note Size: 0x78
 * @note Match: 100%
 *
 * The frame of the last key of the rotation track of `tracks`, or 0 for an
 * empty or unrecognized one. Types 4 and 5 have the same key layout, and retail
 * compiled them as two separate cases.
 */
u32 GetQuatTrackLastFrame(MotionTracks *tracks) {
    QuatTrack *track = &tracks->rot;
    if (track->keyCount != 0) {
        switch (track->type) {
        case 4:
            return ((QuatKey4 *) track->keys)[track->keyCount - 1].frame;
        case 5:
            return ((QuatKey4 *) track->keys)[track->keyCount - 1].frame;
        case 6:
            return ((QuatSplineKey *) track->keys)[track->keyCount - 1].frame;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80137E2C
 * @note Size: 0x78
 * @note Match: 100%
 *
 * The frame of the last key of a Vec track, or 0 for an empty or
 * unrecognized one.
 */
u32 GetVecTrackLastFrame(VecTrack *track) {
    if (track->keyCount != 0) {
        switch (track->type) {
        case 1:
            return ((VecKey1 *) track->keys)[track->keyCount - 1].frame;
        case 2:
            return ((VecKey2 *) track->keys)[track->keyCount - 1].frame;
        case 3:
            return ((VecKey3 *) track->keys)[track->keyCount - 1].frame;
        }
    }
    return 0;
}
