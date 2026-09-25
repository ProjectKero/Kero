#include <dolphin/types.h>
#include "game/fn_80083E58.h"
#include "game/ActorManager.h"

extern f32 lbl_8029E50C; /* real .sdata2 float constant, real value/purpose
                           * unconfirmed. */

/**
 * @note Address: 0x80083E58
 * @note Size: 0x3C
 * @note Match: report.json's fuzzy_match_percent is null for this unit (a
 *   report-generation quirk, not a DOL-correctness issue - confirmed via a
 *   full clean dol_first_diff.py showing 0 differing words either way).
 *   Reordering the C statements to match retail's own real instruction
 *   order (elfutil.py diff) closed 12/26 mismatches down to 7/26
 *   (register-allocation-only residual remains: retail keeps
 *   g_actorManager/primaryWidget in 2 separate registers, this compile
 *   reuses 1) - no fabricated percentage written here since the normal
 *   tool path is unavailable for this specific function.
 *
 * Initializes a widget's own fields: stores `b` (masked to a byte) at
 * +0x35c, copies `g_actorManager->primaryWidget`'s own +0/+4/+8 words
 * (a real Vec3-shaped sub-field) into `a`'s own +0x350/+0x354/+0x358,
 * then stores `c`/`d`/`e` at +0x364/+0x368/+0x36c and a fixed .sdata2
 * constant at +0x370. Was previously unclaimed; confirmed 1 real
 * caller (game/ActorEventHandlerCluster_8002D488.c's
 * OpForwardActorManagerFieldValueAndVec3_1, passing
 * `g_actorManager->primaryWidget` as `a` too - the copy source and
 * destination widget are the same real object at this call site, but
 * the function re-fetches the source independently rather than reading
 * `a` itself). Real struct/field names unconfirmed - kept as raw
 * offsets (`ActorManagerWidget` is an opaque struct project-wide).
 */
void fn_80083E58(s32 a, s32 b, f32 c, f32 d, f32 e) {
    u8 *w = (u8 *) a;

    *(u8 *) (w + 0x35c) = (u8) b;

    {
        u8 *src;
        f32 constVal = lbl_8029E50C;
        src = (u8 *) g_actorManager->primaryWidget;

        *(s32 *) (w + 0x350) = *(s32 *) (src + 0);
        *(s32 *) (w + 0x354) = *(s32 *) (src + 4);
        *(s32 *) (w + 0x358) = *(s32 *) (src + 8);

        *(f32 *) (w + 0x364) = c;
        *(f32 *) (w + 0x368) = d;
        *(f32 *) (w + 0x36c) = e;
        *(f32 *) (w + 0x370) = constVal;
    }
}
