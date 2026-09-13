#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include "game/MaybeGetTrkDispatchWord.h"

/* OSReport is real SDK <dolphin/os.h>'s own variadic
 * `void OSReport(const char *fmt, ...)`, but this file's own real
 * compiled call (confirmed via disasm/raw_bytes_match: no `crclr cr1eq`
 * before the `bl`, unlike a normal variadic call site elsewhere in this
 * project) shows retail did NOT see that variadic prototype in scope
 * here - declared locally without the ellipsis to reproduce that exact
 * real non-variadic call convention. */
extern void OSReport(const char *fmt);

void usr_put_initialize(void) {
}

/* real getter/setter for MaybeIsTRKConnected (.bss:0x8026D270, see
 * trk.h's own comment) - ac-decomp's real names are GetTRKConnected/
 * SetTRKConnected, still Maybe-prefixed placeholders here
 * (game/SetTrkDispatchWord.c) pending a future rename pass. Not exposed
 * via a shared header for the setter, so declared locally. */
extern void MaybeSetTrkDispatchWord(s32 value);

/**
 * @note Address: 0x800F1D28
 * @note Size: 0x88
 *
 * Landed against ac-decomp's real source (usr_put.c) - appended, exactly
 * contiguous with usr_put_initialize above and with dispatch.c below.
 * Ported verbatim (matches trk.h's real `BOOL` return - confirmed via
 * disasm: r3 falls straight through into the epilogue from the loop
 * body's own last `connect_ = FALSE` store, no separate return-value
 * setup exists) - the seemingly-dead `connect_`/`!connect_` re-check
 * inside the loop is genuinely present in retail's compiled output, not
 * eliminated by -O4, so it's kept verbatim rather than simplified away.
 */
BOOL usr_puts_serial(const char *msg) {
    BOOL connect_ = FALSE;
    char c;
    char buf[2];

    while (!connect_ && (c = *msg++) != '\0') {
        s32 connect = MaybeGetTrkDispatchWord();

        buf[0] = c;
        buf[1] = '\0';

        MaybeSetTrkDispatchWord(FALSE);
        OSReport(buf);

        MaybeSetTrkDispatchWord(connect);
        connect_ = FALSE;
    }
    return connect_;
}
