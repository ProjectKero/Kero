/* Real MSL C runtime qsort() - actually a heapsort, not a partition-based
 * quicksort - ported verbatim (structure, macro shape, and all) from
 * doldecomp/smstrikers-decomp's own byte-exact (MatchingFor all 3
 * versions there) source:
 * src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/qsort.c
 * This is fn_800FBF40, physically sandwiched between MSL/parse_format.c
 * and MSL/string.c in the address space (real MSL runtime code, not
 * game code - same pattern as MSL/uart_console_io.c's own placement
 * note), reached from game code via 2 confirmed comparators:
 * game/sweep/sweep_8003F12C.c's fn_8003F12C (`arg0[0] - arg1[0]`, called
 * with member_size 0x14) and game/sweep/sweep_800850D0.c's fn_800850D0
 * (`arg0[3] - arg1[3]`, called with member_size 0x24) - both found via
 * tools/elfutil.py's find_address_taken_refs address-taken scan (neither
 * comparator is ever `bl`-called directly, only their address is taken
 * and handed to this qsort() as the compare_members callback).
 *
 * An earlier pass (m2c-translated straight from the retail disassembly)
 * got the logic 100% correct but plateaued at 332/368 bytes on a real
 * control-flow-shape gap: it laid out the `l <= 1` swap-and-shrink case
 * as a duplicated block instead of retail's single shared swap
 * subroutine. Porting the real MSL source's `swap()` macro (shared
 * between the sift-down and extract-max phases, exactly as retail's
 * disassembly does) closes the gap - true 100% (raw_bytes_match
 * IDENTICAL). The one load-bearing detail: the swap macro's `p`/`q` must
 * stay plain (signed, per this project's own `-char signed` MSL cflag)
 * `char*` and `tmp` must stay `unsigned long` - using `u8*`/`u8` (or
 * `u32`) instead compiles fine but makes MWCC emit a spurious `extsb`
 * per swap iteration that retail doesn't have.
 */
#include <stdlib.h>

#define table_ptr(i) (((char *) table_base) + (member_size * ((i) - 1)))

#define swap(dst, src, cnt)                                        \
    do {                                                           \
        char *p;                                                   \
        char *q;                                                   \
        size_t n = cnt;                                            \
        unsigned long tmp;                                         \
                                                                     \
        for (p = (char *) src - 1, q = (char *) dst - 1, n++; --n;) { \
            tmp = *++q;                                            \
            *q = *++p;                                             \
            *p = tmp;                                              \
        }                                                          \
    } while (0)

void qsort(void *table_base, size_t num_members, size_t member_size, _compare_function compare_members) {
    size_t l, r, j;
    char *lp;
    char *rp;
    char *ip;
    char *jp;
    char *kp;

    if (num_members < 2) {
        return;
    }

    r = num_members;
    l = (r / 2) + 1;

    lp = table_ptr(l);
    rp = table_ptr(r);

    for (;;) {
        if (l > 1) {
            l--;
            lp -= member_size;
        } else {
            swap(lp, rp, member_size);

            if (--r == 1) {
                return;
            }

            rp -= member_size;
        }

        j = l;

        jp = table_ptr(j);

        while (j * 2 <= r) {
            j *= 2;

            ip = jp;
            jp = table_ptr(j);

            if (j < r) {
                kp = jp + member_size;

                if (compare_members(jp, kp) < 0) {
                    j++;
                    jp = kp;
                }
            }

            if (compare_members(ip, jp) < 0) {
                swap(ip, jp, member_size);
            } else {
                break;
            }
        }
    }
}
