#include <MSL/ansi_fp.h>
#include <ctype.h>
#include <string.h>

// Ported from pikmin2's src/Dolphin/MSL_C/MSL_Common/printf.c (float2str,
// round_decimal, double2hex - Kero links the same Dolphin SDK MSL build, see
// kero_pikmin2_sdk_match memory).
//
// This is a separate compilation unit from MSL/printf.c even though pikmin2
// has all of these in one printf.c: recombining them into printf.c's own TU
// (to try to reproduce __pformatter's shared "" string-pool byte, see below)
// was tried and reverted - it broke __pformatter's own previously-true-100%
// match (adjacent-function -O4 codegen sensitivity, a recurring class of
// gap in this project) without actually fixing float2str/double2hex's own
// gap. Kept as its own file.
//
// float2str, round_decimal and double2hex ARE mutually contiguous in Kero's
// binary though: float2str (0x800FA9F0, size 0x6EC) ends exactly where the
// function previously tracked as fn_800FB0DC begins, which is exactly
// round_decimal's size (0x12C) and sits exactly where double2hex begins
// (0x800FB208) - confirmed the classic MSL layout (float2str, round_decimal,
// double2hex back to back) survived intact in Kero, just not yet identified.
// round_decimal is a direct dependency of float2str either way, so it has to
// be authored regardless of the address-contiguity argument.
//
// LAYOUT QUIRK (see ansi_fp.c for the full writeup): this project's linker
// ("-common off") emits each file's functions in the REVERSE of their source
// definition order - confirmed empirically. Retail order is float2str,
// round_decimal, double2hex, so this file defines them backwards:
// double2hex, round_decimal, float2str.
//
// MATCH STATUS (python build/elfutil.py diff, cross-checked with
// raw_bytes_match): round_decimal is byte-identical (0 real diffs).
// float2str and double2hex are each 4 bytes short (target 0x6EC/0x338, base
// 0x6E8/0x334) - one missing `addi r4, r4, 0x1` on their very first "inf"/
// "nan" string reference. Root cause: retail's shared string pool
// (@stringBase0_80163B70, confirmed via raw bytes from the retail rodata
// blob) starts with a leading NUL byte ("" at offset 0) before "-INF" at
// offset 1, because in the original single-TU printf.c, __pformatter's own
// `if (buff_ptr == NULL) buff_ptr = "";` (%s NULL case, see pikmin2's
// __pformatter) pools its "" into the SAME literal table float2str/
// double2hex's inf/nan strings share. Since __pformatter is still unclaimed/
// passthrough (not part of this task, see above), this file's isolated pool
// has no "" contributing that leading byte, so every string in it lands 1
// byte earlier than retail - the single real difference in both functions,
// confirmed via raw_bytes_match (every other reported mismatch is a
// cascading branch-target address shift from that one missing byte, not an
// independent bug). Landed NonMatching; float2str/double2hex stay on
// tools/pikmin2_worklist.txt per this project's convention for a real,
// understood, but unresolved-without-a-bigger-task gap.

// Local copy of parse_format's print_format/enums - pikmin2's real printf.c
// independently redeclares these too; they don't need to match parse_format.c's
// copy at the symbol level since enum constants and typedefs produce no
// linker symbols.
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

// long2str/longlong2str (0x800FB81C/0x800FB540) are real-named in symbols.txt
// but not yet independently ported (still on pikmin2_worklist.txt) - called
// here via extern, resolved against the retail passthrough bytes for that
// range, same pattern as float2str/double2hex previously relied on for
// __num2dec before this change.
extern char* long2str(int num, char* buff, print_format format);
extern char* strcpy(char* dst, const char* src);

/**
 * @note Address: 0x800FB208
 * @note Size: 0x338
 *
 * Retail has this `static` (symbols.txt: scope:local) since it's called
 * from __pformatter in the same original TU. Here it's a non-static global:
 * __pformatter is still unclaimed/passthrough in a different object, so
 * nothing in this TU calls double2hex - a `static` definition with no
 * in-TU caller and no address taken risks -O4 dead-stripping it outright.
 * Binding (static vs extern) isn't part of the instruction bytes, so this
 * doesn't affect matching.
 */
char* double2hex(double num, char* buff, print_format format)
{
    int hex_precision;
    char *p, *q;
    char working_byte;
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
 * Same non-static rationale as double2hex above.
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
