/* wcstombs: reshaped to match doldecomp/smstrikers-decomp's own
 * byte-exact (MatchingFor all 3 versions there) source:
 * src/PowerPC_EABI_Support/MSL/MSL_C/MSL_Common/mbstring.c
 * (temp[3] not temp[4], non-const `source`, `*source++` folded into the
 * wctomb() call argument, if/else instead of an early-break guard). This
 * closed the previously-documented "persists across merge/reorder/type
 * changes" plateau down from a wholesale mismatch to a real, narrow
 * residual: 8 raw_bytes_match diffs (was much larger), every one a
 * chars_written/result r30<->r31 register tie-break (`result +
 * chars_written` instead of `chars_written + result` in the bounds
 * check closed one more of these) - same not-further-closable class as
 * this project's other documented register-tie-break residuals.
 *
 * wctomb() itself was NOT touched here; its own previously-claimed
 * "true 100%" status in this project's configure.py comment was already
 * stale before this pass - raw_bytes_match shows 1 pooled-relocation-
 * name diff (`first_byte_mark`'s anonymous array literal), the same
 * accepted class as MSL/ansi_fp.c/frexp.c/ldexp.c/k_cos.c's pooled
 * constants. Not a real content difference; not chased further. */
#include <MSL/ansi_files.h>
#include <stdlib.h>
#include <string.h>

int wctomb(char* s, wchar_t wchar);

size_t wcstombs(char* s, const wchar_t* pwcs, size_t n)
{
    int chars_written = 0;
    int result;
    char temp[3];
    wchar_t* source;

    if (!s || !pwcs)
        return (0);

    source = (wchar_t*) pwcs;
    while (chars_written <= n) {
        if (!*source) {
            *(s + chars_written) = '\0';
            break;
        } else {
            result = wctomb(temp, *source++);
            if ((result + chars_written) <= n) {
                strncpy(s + chars_written, temp, result);
                chars_written += result;
            } else
                break;
        }
    }

    return chars_written;
}

#pragma dont_inline on
int wctomb(char* s, wchar_t wchar)
{
    int number_of_bytes;
    wchar_t wide_char;
    char* target_ptr;
    char first_byte_mark[4] = {0x00, 0x00, 0xc0, 0xe0};

    if (!s)
        return (0);

    wide_char = wchar;
    if (wide_char < 0x0080)
        number_of_bytes = 1;
    else if (wide_char < 0x0800)
        number_of_bytes = 2;
    else
        number_of_bytes = 3;

    target_ptr = s + number_of_bytes;

    switch (number_of_bytes) {
    case 3:
        *--target_ptr = (wide_char & 0x003f) | 0x80;
        wide_char >>= 6;
    case 2:
        *--target_ptr = (wide_char & 0x003f) | 0x80;
        wide_char >>= 6;
    case 1:
        *--target_ptr = wide_char | first_byte_mark[number_of_bytes];
    }

    return number_of_bytes;
}
#pragma dont_inline reset
