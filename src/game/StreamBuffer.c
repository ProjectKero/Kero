#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/game.h"
#include "game/StreamBuffer.h"

/* Selects between ServiceStreamBuffer's sync (DVDReadPrio) and async
 * (DVDReadAsyncPrio) DVD read path - but INVERTED from what the name
 * suggests: confirmed via direct disasm of all 3 real call sites (this
 * file + 2 in game/fn_8012E88C.c) that retail takes the ASYNC path when
 * this flag is NONZERO and the SYNC path when it's zero. game/DvdReadMode.c
 * (SetAsyncDvdRead/SetDvdReadMode) was never cross-checked against this
 * disasm when written and may itself be using the wrong sense - not yet
 * re-investigated, out of scope here since both its own setters are pure
 * passthrough stores, agnostic to which polarity is "true". */
extern BOOL g_useSyncDvdRead;
extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

/* TRUE 100% (raw_bytes_match: IDENTICAL). Landed via 3 stacked real fixes
 * on top of the 2026-09-04 DVDReadAsyncPrio 6th-arg/offset-reuse fix:
 * (1) single-trailing-return restructure - retail funnels every non-error
 * exit through ONE shared tail (`mr r3, r30` + epilogue), not a separate
 * `return total;` at each early-out, so the early-outs became nested
 * `if (total < size) { ... if (remaining > 0) { ... } }` guards instead;
 * (2) a genuine logic gap - on a negative DVD status, retail returns the
 * raw status code directly (`if (status < 0) return status;`), not
 * `total`; the update-and-fold-into-total step only runs for status >= 0;
 * (3) g_useSyncDvdRead's branch polarity is inverted from its name (see
 * its own extern comment above) - fixed via `if (!g_useSyncDvdRead)`;
 * (4) the async status-polling loop's DVD_STATE_END check needed an
 * if/else shape (`if (status != DVD_STATE_END) { ...range-check... } else
 * { status = remaining; break; }`, not a leading `if (status ==
 * DVD_STATE_END) { ...; break; }`) to match retail's block layout, and the
 * `status < 0 || status >= 0xC` OR needed splitting into 2 separate `if`s
 * to close the final 2-word branch-polarity diff (register-tiebreak
 * playbook's positive-condition-nesting/OR-split lever). */
int ServiceStreamBuffer(StreamBuffer* self, void* dst, u32 size)
{
    int total = 0;
    int remaining;
    int avail;
    int status;

    if (self->cachedAvail != 0) {
        total = (self->cachedAvail < size) ? self->cachedAvail : size;
        memcpy(dst, self->cachedReadPtr, total);
        self->cachedReadPtr += total;
        dst = (u8*) dst + total;
        self->cachedAvail -= total;
    }

    if (total < size) {
        remaining = size - total;
        avail = self->limit - self->writePos;
        if (remaining > avail) {
            remaining = avail;
        }
        if (remaining > 0) {
            self->flag = 0;

            {
                u32 offset = self->writePos;

                if (!g_useSyncDvdRead) {
                    status = DVDReadPrio((DVDFileInfo *) self, dst, remaining, offset, 2);
                } else {
                    DVDReadAsyncPrio((DVDFileInfo *) self, dst, remaining, offset, NULL, 2);
                    for (;;) {
                        status = DVDGetCommandBlockStatus(&self->block);
                        if (status != DVD_STATE_END) {
                            if (status < 0) {
                                continue;
                            }
                            if (status >= 0xC) {
                                continue;
                            }
                        } else {
                            status = remaining;
                            break;
                        }
                        if (g_dvdStreamStatusCallback) {
                            g_dvdStreamStatusCallback(status);
                        }
                    }
                }
            }

            if (status < 0) {
                return status;
            }
            if (status > 0) {
                self->writePos += status;
                total += status;
            }
        }
    }
    return total;
}
