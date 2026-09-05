#include <MSL/ansi_fp.h>
#include <ctype.h>
#include <dolphin/types.h>
#include <MSL/ansi_files.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

// float2str/round_decimal/double2hex (formerly their own file, MSL/
// float2str.c - deleted) live in this TU now, recombined with __pformatter
// and friends to reproduce retail's real single-TU printf.c. This closed
// both functions' previously-documented 4-byte gaps (see configure.py's
// Object() comment for this file for the full writeup of what was wrong
// and how it was fixed - a prior session's recombination attempt broke
// __pformatter's own match and was reverted; this one didn't, because
// function order matters for MWCC's string pooling and this file is
// authored in TRUE retail source order (double2hex, round_decimal,
// float2str, __pformatter, __FileWrite, __StringWrite, printf, vprintf,
// sprintf - confirmed against pikmin2's own printf.c line order 508/641/
// 699/925/1197/1206/1222/1240/1308), not the reversed "linked address
// order" convention this project's files are otherwise written in.

typedef struct {
    char* CharStr;
    unsigned long MaxCharCount;
    unsigned long CharsWritten;
} __OutStrCtrl;

/* real SDK types, verbatim (projectPiki/pikmin2 include/PowerPC_EABI_Support/MSL_C/MSL_Common/printf.c) -
 * same layout as the separately-landed MSL/parse_format.c's own local copy (must stay binary-compatible). */
enum justification_options { left_justification, right_justification, zero_fill };
enum sign_options { only_minus, sign_always, space_holder };
enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    long_double_argument,
    wchar_argument
};

typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;

extern const char* parse_format(const char* format_string, va_list* arg, print_format* format);
/* real Kero link order puts long2str/longlong2str in a different file
 * (contiguous with parse_format.c instead) - needed scope:global in
 * symbols.txt (were scope:local, matching pikmin2's `static`) since this
 * is now a genuine cross-file call, same _ADDRESS-suffix fix used
 * throughout this project. */
extern char* long2str(s32 num, char* buff, print_format format);
extern char* longlong2str(s64 num, char* pBuf, print_format fmt);
/* real declaration: <stdlib.h> (size_t return, not int - see that header's
 * own comment on wcstombs) */

int __pformatter(void* (*WriteProc)(void*, const char*, size_t), void* WriteProcArg, const char* format_str, va_list arg);

static void* __StringWrite(void* pCtrl, const char* pBuffer, size_t char_num);
void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num);

/**
 * @note Address: 0x800FB208
 * @note Size: 0x338
 *
 * True 100% (raw_bytes_match: IDENTICAL). Local variable declaration order
 * matters here for MWCC's -O4 register allocator: with `hex_precision`
 * declared first the compiler picked r6/r7/r8 for hex_precision/q/
 * working_byte where retail used r8/r6/r7 (same registers, same logic,
 * different assignment - purely cosmetic but still real bytes). Declaring
 * `q`/`working_byte` before `hex_precision` (as below) reproduces retail's
 * assignment exactly.
 */
char* double2hex(double num, char* buff, print_format format)
{
    char *p, *q;
    char working_byte;
    int hex_precision;
    double ld;
    short* sptr;
    short snum;
    int exp;
    print_format exp_format;
    decform form;
    decimal dec;

    p = buff;
    ld = num;
    sptr = (short*) &ld;

    if (format.precision > 509) {
        return 0;
    }

    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, num, &dec);

    if (*dec.sig.text == 'I') {
        if (*sptr & 0x8000) {
            p = buff - 5;
            if (format.conversion_char == 'A')
                strcpy(p, "-INF");
            else
                strcpy(p, "-inf");
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A')
                strcpy(p, "INF");
            else
                strcpy(p, "inf");
        }

        return p;
    } else if (*dec.sig.text == 'N') {
        if (*(char*) &num & 0x80) {
            p = buff - 5;
            if (format.conversion_char == 'A')
                strcpy(p, "-NAN");
            else
                strcpy(p, "-nan");
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A')
                strcpy(p, "NAN");
            else
                strcpy(p, "nan");
        }

        return p;
    }

    exp_format.justification_options = right_justification;
    exp_format.sign_options = sign_always;
    exp_format.precision_specified = 0;
    exp_format.alternate_form = 0;
    exp_format.argument_options = normal_argument;
    exp_format.field_width = 0;
    exp_format.precision = 1;
    exp_format.conversion_char = 'd';

    snum = (*sptr & 0x7ff0) >> 4;

    exp = snum - 0x3FF;

    p = long2str(exp, buff, exp_format);
    if (format.conversion_char == 'a')
        *--p = 'p';
    else
        *--p = 'P';

    q = (char*) &num;

    for (hex_precision = format.precision; hex_precision >= 1; hex_precision--) {
        working_byte = *(q + (hex_precision / 2) + 1);
        if (hex_precision % 2)
            working_byte = working_byte & 0x0f;
        else
            working_byte = (working_byte >> 4) & 0x0f;

        if (working_byte < 10) {
            working_byte += '0';
        } else {
            working_byte -= 10;

            if (format.conversion_char == 'a') {
                working_byte += 'a';
            } else {
                working_byte += 'A';
            }
        }

        *--p = working_byte;
    }

    if (format.precision || format.alternate_form) {
        *--p = '.';
    }

    *--p = '1';

    if (format.conversion_char == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }

    *--p = '0';

    if (*sptr & 0x8000) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

/**
 * @note Address: 0x800FB0DC
 * @note Size: 0x12C
 */
static void round_decimal(decimal* dec, int new_length)
{
    char c;
    char* p;
    int carry;

    if (new_length < 0) {
    return_zero:
        dec->exp = 0;
        dec->sig.length = 1;
        *dec->sig.text = '0';
        return;
    }

    if (new_length >= dec->sig.length) {
        return;
    }

    p = (char*) dec->sig.text + new_length + 1;
    c = *--p - '0';

    if (c == 5) {
        char* q = &((char*) dec->sig.text)[dec->sig.length];

        while (--q > p && *q == '0')
            ;
        carry = (q == p) ? p[-1] & 1 : 1;
    } else {
        carry = (c > 5);
    }

    while (new_length != 0) {
        c = *--p - '0' + carry;

        if ((carry = (c > 9)) != 0 || c == 0) {
            --new_length;
        } else {
            *p = c + '0';
            break;
        }
    }

    if (carry != 0) {
        dec->exp += 1;
        dec->sig.length = 1;
        *dec->sig.text = '1';
        return;
    } else if (new_length == 0) {
        goto return_zero;
    }

    dec->sig.length = new_length;
}

/**
 * @note Address: 0x800FA9F0
 * @note Size: 0x6EC
 *
 * Byte-identical except one relocation-name-only diff on the pooled 0.0
 * double constant used by `if (num < 0)` below (retail: a real cross-
 * referenceable address `lbl_8029F8C0`; our standalone-TU compile: its own
 * local anonymous `@N`-numbered .sdata2 pool entry holding the same value).
 * Same accepted, not-further-closable-from-C-source class already
 * documented for MSL/ansi_fp.c/frexp.c/ldexp.c's own pooled FP literals -
 * MWCC's per-TU anonymous constant-pool counter can't be steered from
 * source to land on an arbitrary retail address, and the real original
 * name was stripped from the retail binary so there's nothing to target
 * even in principle. Not chased further.
 */
char* float2str(double num, char* buff, print_format format)
{
    decimal dec;
    decform form;
    char* p;
    char* q;
    int n, digits, sign;
    int int_digits, frac_digits;
    int radix_marker;

    radix_marker = '.';

    if (format.precision > 509) {
        return 0;
    }

    form.style = 0;
    form.digits = 0x20;
    __num2dec(&form, num, &dec);
    p = (char*) dec.sig.text + dec.sig.length;

    while (dec.sig.length > 1 && *--p == '0') {
        --dec.sig.length;
        ++dec.exp;
    }

    switch (*dec.sig.text) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (num < 0) {
            p = buff - 5;

            if (isupper(format.conversion_char)) {
                strcpy(p, "-INF");
            } else {
                strcpy(p, "-inf");
            }
        } else {
            p = buff - 4;
            if (isupper(format.conversion_char)) {
                strcpy(p, "INF");
            } else {
                strcpy(p, "inf");
            }
        }

        return p;

    case 'N':
        if (dec.sign) {
            p = buff - 5;

            if (isupper(format.conversion_char)) {
                strcpy(p, "-NAN");
            } else {
                strcpy(p, "-nan");
            }
        } else {
            p = buff - 4;
            if (isupper(format.conversion_char)) {
                strcpy(p, "NAN");
            } else {
                strcpy(p, "nan");
            }
        }

        return p;
    }

    dec.exp += dec.sig.length - 1;
    p = buff;
    *--p = 0;

    switch (format.conversion_char) {
    case 'g':
    case 'G':

        if (dec.sig.length > format.precision) {
            round_decimal(&dec, format.precision);
        }

        if (dec.exp < -4 || dec.exp >= format.precision) {
            if (format.alternate_form) {
                --format.precision;
            } else {
                format.precision = dec.sig.length - 1;
            }

            if (format.conversion_char == 'g') {
                format.conversion_char = 'e';
            } else {
                format.conversion_char = 'E';
            }

            goto e_format;
        }

        if (format.alternate_form) {
            format.precision -= dec.exp + 1;
        } else {
            if ((format.precision = dec.sig.length - (dec.exp + 1)) < 0) {
                format.precision = 0;
            }
        }

        goto f_format;

    case 'e':
    case 'E':
    e_format:

        if (dec.sig.length > format.precision + 1) {
            round_decimal(&dec, format.precision + 1);
        }

        n = dec.exp;
        sign = '+';

        if (n < 0) {
            n = -n;
            sign = '-';
        }

        for (digits = 0; n || digits < 2; ++digits) {
            *--p = n % 10 + '0';
            n /= 10;
        }

        *--p = sign;
        *--p = format.conversion_char;

        if (buff - p + format.precision > 509) {
            return 0;
        }

        if (dec.sig.length < format.precision + 1) {
            for (n = format.precision + 1 - dec.sig.length + 1; --n;) {
                *--p = '0';
            }
        }

        for (n = dec.sig.length, q = (char*) dec.sig.text + dec.sig.length; --n;) {
            *--p = *--q;
        }

        if (format.precision || format.alternate_form) {
            *--p = radix_marker;
        }

        *--p = *dec.sig.text;

        if (dec.sign)
            *--p = '-';
        else if (format.sign_options == sign_always)
            *--p = '+';
        else if (format.sign_options == space_holder)
            *--p = ' ';

        break;

    case 'f':
    case 'F':
    f_format:

        if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
            frac_digits = 0;

        if (frac_digits > format.precision) {
            round_decimal(&dec, dec.sig.length - (frac_digits - format.precision));

            if ((frac_digits = -dec.exp + dec.sig.length - 1) < 0)
                frac_digits = 0;
        }

        if ((int_digits = dec.exp + 1) < 0)
            int_digits = 0;

        if (int_digits + frac_digits > 509)
            return 0;

        q = (char*) dec.sig.text + dec.sig.length;

        for (digits = 0; digits < (format.precision - frac_digits); ++digits)
            *--p = '0';

        for (digits = 0; digits < frac_digits && digits < dec.sig.length; ++digits)
            *--p = *--q;

        for (; digits < frac_digits; ++digits)
            *--p = '0';

        if (format.precision || format.alternate_form)
            *--p = radix_marker;

        if (int_digits) {
            for (digits = 0; digits < int_digits - dec.sig.length; ++digits) {
                *--p = '0';
            }

            for (; digits < int_digits; ++digits) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }

        if (dec.sign) {
            *--p = '-';
        } else if (format.sign_options == sign_always) {
            *--p = '+';
        } else if (format.sign_options == space_holder) {
            *--p = ' ';
        }

        break;
    }

    return p;
}

/* real SDK source, verbatim (projectPiki/pikmin2 MSL_C/MSL_Common/printf.c). */
int __pformatter(void* (*WriteProc)(void*, const char*, size_t), void* WriteProcArg, const char* format_str, va_list arg)
{
    int num_chars, chars_written, field_width;
    const char* format_ptr;
    const char* curr_format;
    print_format format;
    s32 long_num;
    s64 long_long_num;
    f64 long_double_num;
    char buff[512];
    char* buff_ptr;
    char* string_end;
    char fill_char = ' ';

    format_ptr = format_str;
    chars_written = 0;

    while (*format_ptr) {
        if (!(curr_format = strchr(format_ptr, '%'))) {
            num_chars = strlen(format_ptr);
            chars_written += num_chars;

            if (num_chars && !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
                return -1;
            }

            break;
        }

        num_chars = curr_format - format_ptr;
        chars_written += num_chars;

        if (num_chars && !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
            return -1;
        }

        format_ptr = curr_format;
        format_ptr = parse_format(format_ptr, (va_list*) arg, &format);

        switch (format.conversion_char) {
        case 'd':
        case 'i':
            if (format.argument_options == long_argument) {
                long_num = va_arg(arg, s32);
            } else if (format.argument_options == long_long_argument) {
                long_long_num = va_arg(arg, s64);
            } else {
                long_num = va_arg(arg, int);
            }

            if (format.argument_options == short_argument) {
                long_num = (s16) long_num;
            }

            if (format.argument_options == char_argument) {
                long_num = (s8) long_num;
            }

            if ((format.argument_options == long_long_argument)) {
                if (!(buff_ptr = longlong2str(long_long_num, buff + 512, format))) {
                    goto conversion_error;
                }
            } else {
                if (!(buff_ptr = long2str(long_num, buff + 512, format))) {
                    goto conversion_error;
                }
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (format.argument_options == long_argument) {
                long_num = va_arg(arg, u32);
            } else if (format.argument_options == long_long_argument) {
                long_long_num = va_arg(arg, s64);
            } else {
                long_num = va_arg(arg, u32);
            }

            if (format.argument_options == short_argument) {
                long_num = (u16) long_num;
            }

            if (format.argument_options == char_argument) {
                long_num = (u8) long_num;
            }

            if ((format.argument_options == long_long_argument)) {
                if (!(buff_ptr = longlong2str(long_long_num, buff + 512, format))) {
                    goto conversion_error;
                }
            } else {
                if (!(buff_ptr = long2str(long_num, buff + 512, format))) {
                    goto conversion_error;
                }
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (format.argument_options == long_double_argument) {
                long_double_num = va_arg(arg, f64);
            } else {
                long_double_num = va_arg(arg, f64);
            }

            if (!(buff_ptr = float2str(long_double_num, buff + 512, format))) {
                goto conversion_error;
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 'a':
        case 'A':
            if (format.argument_options == long_double_argument) {
                long_double_num = va_arg(arg, f64);
            } else {
                long_double_num = va_arg(arg, f64);
            }

            if (!(buff_ptr = double2hex(long_double_num, buff + 512, format))) {
                goto conversion_error;
            }

            num_chars = buff + 512 - 1 - buff_ptr;
            break;

        case 's':
            if (format.argument_options == wchar_argument) {
                wchar_t* wcs_ptr = va_arg(arg, wchar_t*);

                if (wcs_ptr == NULL) {
                    wcs_ptr = L"";
                }

                if ((num_chars = wcstombs(buff, wcs_ptr, sizeof(buff))) < 0) {
                    goto conversion_error;
                }

                buff_ptr = &buff[0];
            } else {
                buff_ptr = va_arg(arg, char*);
            }

            if (buff_ptr == NULL) {
                buff_ptr = "";
            }

            if (format.alternate_form) {
                num_chars = (u8) *buff_ptr++;

                if (format.precision_specified && num_chars > format.precision) {
                    num_chars = format.precision;
                }
            } else if (format.precision_specified) {
                num_chars = format.precision;

                if ((string_end = (char*) memchr((u8*) buff_ptr, 0, num_chars)) != 0) {
                    num_chars = string_end - buff_ptr;
                }
            } else {
                num_chars = strlen(buff_ptr);
            }

            break;

        case 'n':
            buff_ptr = va_arg(arg, char*);

            switch (format.argument_options) {
            case normal_argument:
                *(int*) buff_ptr = chars_written;
                break;
            case short_argument:
                *(s16*) buff_ptr = chars_written;
                break;
            case long_argument:
                *(s32*) buff_ptr = chars_written;
                break;
            case long_long_argument:
                *(s64*) buff_ptr = chars_written;
                break;
            }

            continue;

        case 'c':
            buff_ptr = buff;
            *buff_ptr = va_arg(arg, int);
            num_chars = 1;
            break;

        case '%':
            buff_ptr = buff;
            *buff_ptr = '%';
            num_chars = 1;
            break;

        case 0xFF:
        default:
        conversion_error:
            num_chars = strlen(curr_format);
            chars_written += num_chars;

            if (num_chars && !(*WriteProc)(WriteProcArg, curr_format, num_chars)) {
                return -1;
            }

            return chars_written;
            break;
        }

        field_width = num_chars;

        if (format.justification_options != left_justification) {
            fill_char = (format.justification_options == zero_fill) ? '0' : ' ';

            if (((*buff_ptr == '+') || (*buff_ptr == '-') || (*buff_ptr == ' ')) && (fill_char == '0')) {
                if ((*WriteProc)(WriteProcArg, buff_ptr, 1) == 0) {
                    return -1;
                }

                ++buff_ptr;
                num_chars--;
            }

            while (field_width < format.field_width) {
                if ((*WriteProc)(WriteProcArg, &fill_char, 1) == 0) {
                    return -1;
                }

                ++field_width;
            }
        }

        if (num_chars && !(*WriteProc)(WriteProcArg, buff_ptr, num_chars)) {
            return -1;
        }

        if (format.justification_options == left_justification) {
            while (field_width < format.field_width) {
                char blank = ' ';

                if ((*WriteProc)(WriteProcArg, &blank, 1) == 0) {
                    return -1;
                }

                ++field_width;
            }
        }

        chars_written += field_width;
    }

    return chars_written;
}

void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num)
{
    return (fwrite(pBuffer, 1, char_num, (FILE*) pFile) == char_num ? pFile : 0);
}

static void* __StringWrite(void* pCtrl, const char* pBuffer, size_t char_num)
{
    size_t chars;
    __OutStrCtrl* ctrl = (__OutStrCtrl*) pCtrl;

    chars = ((ctrl->CharsWritten + char_num) <= ctrl->MaxCharCount) ? char_num
                                                                     : ctrl->MaxCharCount - ctrl->CharsWritten;
    memcpy(ctrl->CharStr + ctrl->CharsWritten, pBuffer, chars);
    ctrl->CharsWritten += chars;
    return (void*) 1;
}

int printf(const char* format, ...)
{
    int res;
    va_list args;

    if (fwide(stdout, -1) >= 0) {
        return -1;
    }

    va_start(args, format);
    res = __pformatter(&__FileWrite, (void*) stdout, format, args);

    return res;
}

int vprintf(const char* format, va_list arg)
{
    int ret;

    if (fwide(stdout, -1) >= 0) {
        return -1;
    }

    ret = __pformatter(&__FileWrite, (void*) stdout, format, arg);
    return ret;
}

// NonMatching: one extra callee-saved register vs target (r25-r31 vs r26-r31);
// logic is correct and verified against real disassembly, register allocation
// pressure from this null-termination block doesn't collapse to match
int sprintf(const char* s, const char* format, ...)
{
    int end;
    __OutStrCtrl osc;
    va_list args;

    osc.CharStr = (char*) s;
    osc.MaxCharCount = 0x02000000;
    osc.CharsWritten = 0;

    va_start(args, format);
    end = __pformatter(&__StringWrite, &osc, format, args);

    if (s) {
        int idx = -2;
        if (end != -1) {
            idx = end;
        }
        ((char*) s)[idx] = 0;
    }

    return end;
}
