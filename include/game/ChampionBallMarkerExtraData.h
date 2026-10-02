#ifndef GAME_CHAMPIONBALLMARKEREXTRADATA_H
#define GAME_CHAMPIONBALLMARKEREXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

/* ChampionBallMarkerExtraData.phase */
#define BALL_MARKER_WAIT 0 /* waiting for the frog to stand at the marker */

/* Actor.extraData of a Champion mode ball marker (ACTOR_CODE_05, 0x60 bytes),
 * built by InitChampionBallMarker and driven by DispatchChampionBallMarker:
 * the marker (`marker`) throws the frog onto the landing spot (`landing`)
 * along a spline of effects. */
typedef struct ChampionBallMarkerExtraData {
    u8 pad00[0x18];
    struct Actor *trail;     /* 0x18: the child AllocChildActorWithShapeRecordBuffer made for the marker */
    struct Actor *target;    /* 0x1C: the frog it is carrying */
    u16 phase;               /* 0x20 */
    u8 pad22[2];
    f32 timer;               /* 0x24: seconds into the phase */
    Vec toLanding;           /* 0x28: from the frog to the landing spot */
    f32 flightTime;          /* 0x34: that distance over the buffer's distance scale */
    struct Actor *trailA;    /* 0x38: the history carriers for the marker... */
    struct Actor *trailB;    /* 0x3C: ...and for the landing */
    u16 flags;               /* 0x40 */
    u8 pad42[2];
    struct Actor *marker;    /* 0x44 */
    struct Actor *landing;   /* 0x48 */
    struct Actor *decalA;    /* 0x4C: the marker's decal, one color track */
    struct Actor *decalB;    /* 0x50: the second decal, a texture track */
    Vec aimPoint;            /* 0x54 */
} ChampionBallMarkerExtraData;

#endif
