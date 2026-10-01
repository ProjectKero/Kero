#include <dolphin/types.h>
#include "game/RefreshCourseBasis.h"
#include "game/fn_800112CC.h"

/**
 * @note Address: 0x800112CC
 * @note Size: 0x14C
 * @note Match: 91.27% (fuzzy)
 *
 * The out-of-line copy of RefreshCourseBasis: rebuilds the course state's
 * frame from the actor's first three node points. Returns whether the
 * points were available.
 */
s32 fn_800112CC(void *actor, void *courseState) {
    return RefreshCourseBasis((Actor *) actor, (u8 *) courseState);
}
