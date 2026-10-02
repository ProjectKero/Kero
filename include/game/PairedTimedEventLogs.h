#ifndef _GAME_PAIREDTIMEDEVENTLOGS
#define _GAME_PAIREDTIMEDEVENTLOGS

#include <dolphin/types.h>
#include "game/Actor.h"

/* A log of (idA, idB, time) triples: each entry drives two actors at once
 * (TickActorCode2E replays log 0 onto its two actors). */
typedef struct PairedTimedEventLog {
    Actor *idsA[5];   /* 0x00 */
    Actor *idsB[5];   /* 0x14 */
    f32 times[5];  /* 0x28 */
} PairedTimedEventLog;

/* Appended to by the AppendPairedTimedEventCluster_8007764C functions,
 * cleared (except unk84) by ResetTimedEventLog. */
typedef struct PairedTimedEventLogs {
    PairedTimedEventLog log0;  /* 0x00 */
    s16 counts[2];             /* 0x3C */
    PairedTimedEventLog log1;  /* 0x40 */
    u32 unk7C;
    u32 unk80;
    u32 unk84;                 /* not cleared by ResetTimedEventLog */
} PairedTimedEventLogs;

extern PairedTimedEventLogs g_pairedTimedEventLogs;

#endif
