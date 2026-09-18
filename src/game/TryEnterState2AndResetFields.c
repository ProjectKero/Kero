#include <dolphin/types.h>

/**
 * @note Address: 0x8007BA34
 * @note Size: 0x5C
 * @note Match: 100%
 *
 * If `a` is non-NULL, `a->0x68` is set, and `a->0x6c` is 1 or 4:
 * transitions `a->0x6c` to state 2, resets `a->0x90`/`a->0x94` to -1
 * and `a->0x98`/`a->0x9c` to 0, and returns 1. Returns 0 otherwise.
 * Sibling of fn_8007B960 (same file, referenced by
 * game/ReleaseGameHeapResourceEntry.c). Real struct/field names
 * unconfirmed; no caller found yet.
 *
 * TRUE 100% (raw_bytes_match, 0/23 diffs). Was 18/23 raw diffs (really
 * just one missing instruction shifting every later branch target by 4
 * bytes): retail re-reads `a->0x6c` fresh for the second (==4) check
 * instead of reusing the value already loaded for the first (==1)
 * check, but a plain second `base[0x6c]` re-read here kept getting
 * collapsed by MWCC's -O4 redundant-load elimination into the earlier
 * load - the same class of "compiler is smarter than retail" gap as
 * game/UnlinkTaskFromChannelList.c's own documented residual. Fixed by
 * qualifying just that one read as `volatile`, forcing the fresh
 * reload retail's own bytes show; this is a real code-generation fix
 * (the resulting instruction sequence is byte-identical to retail, not
 * a no-op perturbation) though the qualifier itself is a plausible but
 * UNCONFIRMED guess at retail's real source (`a->0x6c` may genuinely be
 * a state byte mutated from elsewhere - e.g. an interrupt or a second
 * caller - between these two checks; no such caller is independently
 * confirmed here).
 */
s32 TryEnterState2AndResetFields(void *a) {
    u8 *base = (u8 *) a;

    if (a == NULL) {
        goto fail;
    }
    if (*(s32 *) (base + 0x68) == 0) {
        goto fail;
    }
    if (base[0x6c] == 1) {
        goto success;
    }
    if (*(volatile u8 *) (base + 0x6c) != 4) {
        goto fail;
    }
success:
    base[0x6c] = 2;
    *(s32 *) (base + 0x98) = 0;
    *(s32 *) (base + 0x9c) = 0;
    *(s32 *) (base + 0x94) = -1;
    *(s32 *) (base + 0x90) = -1;
    return 1;
fail:
    return 0;
}
