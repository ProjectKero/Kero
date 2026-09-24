#include <MSL/ansi_fp.h>
#include <math.h>
#include <float.h>

// MSL_C ansi_fp.c (the ac-decomp/tww revision; pikmin2's is older). Only the
// decimal<-double (print) direction is linked into Kero - see
// include/MSL/ansi_fp.h.

/**
 * @note Address: 0x800F9070
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 */
static int __count_trailing_zerol(unsigned long x)
{
    int result = 0;
    int bits_not_checked = 32;
    int n = bits_not_checked / 2;
    int mask_size = n;
    unsigned long mask = (~0UL) >> (bits_not_checked - n);

    while (bits_not_checked) {
        if (!(x & mask)) {
            result += mask_size;
            x >>= mask_size;
            bits_not_checked -= mask_size;
        } else if (mask == 1) {
            break;
        }

        if (n > 1) {
            n /= 2;
        }

        if (mask > 1) {
            mask >>= n;
            mask_size -= n;
        }
    }
    return result;
}

/**
 * @note Address: N/A (folded into __num2dec_internal)
 */
static inline int __count_trailing_zero(double x)
{
    unsigned long* l = (unsigned long*) &x;

    if (l[1] != 0) {
        return __count_trailing_zerol(l[1]);
    }

    return (int) (32 + __count_trailing_zerol(l[0] | 0x00100000));
}

/**
 * @note Address: N/A (folded into __num2dec)
 */
static inline int __must_round(const decimal* d, int digits)
{
    unsigned char const* i = d->sig.text + digits;

    if (*i > 5) {
        return 1;
    }

    if (*i < 5) {
        return -1;
    }

    {
        unsigned char const* e = d->sig.text + d->sig.length;

        for (i++; i < e; i++) {
            if (*i != 0) {
                return 1;
            }
        }
    }

    if (d->sig.text[digits - 1] & 1) {
        return 1;
    }

    return -1;
}

/**
 * @note Address: N/A (folded into __num2dec)
 */
static inline void __dorounddecup(decimal* d, int digits)
{
    unsigned char* b = d->sig.text;
    unsigned char* i = b + digits - 1;

    while (1) {
        if (*i < 9) {
            *i += 1;
            break;
        }
        if (i == b) {
            *i = 1;
            d->exp++;
            break;
        }
        *i-- = 0;
    }
}

/**
 * @note Address: N/A (folded into __num2dec)
 */
static inline void __rounddec(decimal* d, int digits)
{
    if (digits > 0 && digits < d->sig.length) {
        int unkBool = __must_round(d, digits);
        d->sig.length = digits;

        if (unkBool >= 0) {
            __dorounddecup(d, digits);
        }
    }
}

/**
 * @note Address: 0x800F8F60
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 */
void __ull2dec(decimal* result, unsigned long long val)
{
    result->sign = 0;

    if (val == 0) {
        result->exp = 0;
        result->sig.length = 1;
        result->sig.text[0] = 0;
        return;
    }

    result->sig.length = 0;

    for (; val != 0; val /= 10) {
        result->sig.text[result->sig.length++] = (unsigned char) (val % 10);
    }

    {
        unsigned char* i = result->sig.text;
        unsigned char* j = result->sig.text + result->sig.length;

        for (; i < --j; ++i) {
            unsigned char t = *i;
            *i = *j;
            *j = t;
        }
    }

    result->exp = result->sig.length - 1;
}

/**
 * @note Address: 0x800F8CD4
 * @note Size: 0x28C
 * @note Match: 100% (fuzzy)
 */
void __timesdec(decimal* result, const decimal* x, const decimal* y)
{
    unsigned long accumulator = 0;
    unsigned char mantissa[SIGDIGLEN * 2];
    int i = x->sig.length + y->sig.length - 1;
    unsigned char* ip = mantissa + i + 1;
    unsigned char* ep = ip;

    result->sign = 0;

    for (; i > 0; i--) {
        int k = y->sig.length - 1;
        int j = i - k - 1;
        int l;
        int t;
        const unsigned char* jp;
        const unsigned char* kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }

        jp = x->sig.text + j;
        kp = y->sig.text + k;
        l = k + 1;
        t = x->sig.length - j;

        if (l > t)
            l = t;

        for (; l > 0; l--, jp++, kp--) {
            accumulator += *jp * *kp;
        }

        *--ip = (unsigned char) (accumulator % 10);
        accumulator /= 10;
    }

    result->exp = (short) (x->exp + y->exp);

    if (accumulator) {
        *--ip = (unsigned char) (accumulator);
        result->exp++;
    }

    for (i = 0; i < SIGDIGLEN && ip < ep; i++, ip++) {
        result->sig.text[i] = *ip;
    }
    result->sig.length = (unsigned char) (i);

    if (ip < ep && *ip >= 5) {
        if (*ip == 5) {
            unsigned char* jp = ip + 1;
            for (; jp < ep; jp++) {
                if (*jp != 0)
                    goto round;
            }
            if ((ip[-1] & 1) == 0)
                return;
        }
    round:
        __dorounddecup(result, result->sig.length);
    }
}

/**
 * @note Address: 0x800F8BE8
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 */
void __str2dec(decimal* d, const char* s, short exp)
{
    int i;

    d->exp = exp;
    d->sign = 0;

    for (i = 0; i < SIGDIGLEN && *s;) {
        d->sig.text[i++] = *s++ - '0';
    }
    d->sig.length = i;

    // NOTE: pikmin2's source has an extra `if (*s > 5) goto round;` line here
    // (between the "<5 return" and the trailing-digit scan) that Kero's
    // retail binary does not - confirmed by disassembling __str2dec directly
    // (build/GKREB2/obj/MSL/ansi_fp.o): after `bltlr` (*s<5 return), it falls
    // straight into `p = s+1` and the scan loop with no intervening branch,
    // and the final `(d->sig.text[i-1]&1)==0` check afterward is
    // unconditional (no *s==5 guard either). Functionally equivalent for any
    // real ASCII digit input (*s is always >5 whenever it isn't <5, since
    // digit characters start at 0x30) - the scan and parity check just also
    // run, harmlessly, in that case. Dropping the line reproduces retail
    // byte-for-byte.
    if (*s != 0) {
        if (*s < 5)
            return;

        {
            const char* p = s + 1;

            for (; *p != 0; p++) {
                if (*p != '0')
                    goto round;
            }

            if ((d->sig.text[i - 1] & 1) == 0)
                return;
        }
    round:
        __dorounddecup(d, d->sig.length);
    }
}

/**
 * @note Address: 0x800F88A8
 * @note Size: 0x340
 * @note Match: 100% (fuzzy)
 */
void __two_exp(decimal* result, short exp)
{
    switch (exp) {
    case -64:
        __str2dec(result, "542101086242752217003726400434970855712890625", -20);
        return;
    case -53:
        __str2dec(result, "11102230246251565404236316680908203125", -16);
        return;
    case -32:
        __str2dec(result, "23283064365386962890625", -10);
        return;
    case -16:
        __str2dec(result, "152587890625", -5);
        return;
    case -8:
        __str2dec(result, "390625", -3);
        return;
    case -7:
        __str2dec(result, "78125", -3);
        return;
    case -6:
        __str2dec(result, "15625", -2);
        return;
    case -5:
        __str2dec(result, "3125", -2);
        return;
    case -4:
        __str2dec(result, "625", -2);
        return;
    case -3:
        __str2dec(result, "125", -1);
        return;
    case -2:
        __str2dec(result, "25", -1);
        return;
    case -1:
        __str2dec(result, "5", -1);
        return;
    case 0:
        __str2dec(result, "1", 0);
        return;
    case 1:
        __str2dec(result, "2", 0);
        return;
    case 2:
        __str2dec(result, "4", 0);
        return;
    case 3:
        __str2dec(result, "8", 0);
        return;
    case 4:
        __str2dec(result, "16", 1);
        return;
    case 5:
        __str2dec(result, "32", 1);
        return;
    case 6:
        __str2dec(result, "64", 1);
        return;
    case 7:
        __str2dec(result, "128", 2);
        return;
    case 8:
        __str2dec(result, "256", 2);
        return;
    }

    {
        decimal x2, temp;

        __two_exp(&x2, exp / 2);
        __timesdec(result, &x2, &x2);

        if (exp & 1) {
            temp = *result;
            if (exp > 0) {
                decimal temp2;
                __str2dec(&temp2, "2", 0);
                __timesdec(result, &temp, &temp2);
            } else {
                decimal temp2;
                __str2dec(&temp2, "5", -1);
                __timesdec(result, &temp, &temp2);
            }
        }
    }
}

/* Dead (only the print direction is linked), but its string must sit first
 * in the "-str pool" string base ahead of __two_exp's case strings; tww keeps
 * the same stub. */
void dummy(decimal* result, short exp)
{
    __str2dec(result, "179769313486231580793729011405303420", 308);
}

/**
 * @note Address: 0x800F866C
 * @note Size: 0x23C
 * @note Match: 100% (fuzzy)
 */
void __num2dec_internal(decimal* d, double x)
{
    char sign = (char) (SIGNBIT(x) != 0);

    if (x == 0) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = 0;
        return;
    }

    if (!isfinite(x)) {
        d->sign = sign;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = fpclassify(x) == 1 ? 'N' : 'I';
        return;
    }

    if (sign != 0) {
        x = -x;
    }

    {
        int exp;
        double frac = frexp(x, &exp);
        // short, not int/s32 like pikmin2 - confirmed via disasm: retail has
        // a separate `extsh r29,r3` sign-extension after the subtract, which
        // int wouldn't need (kero_mwcc_typedef_register_alloc-class quirk).
        short num_bits_extract = DBL_MANT_DIG - __count_trailing_zero(frac);
        double integer;
        decimal int_d, pow2_d;

        __two_exp(&pow2_d, exp - num_bits_extract);
        frac = modf(ldexp(frac, num_bits_extract), &integer);
        __ull2dec(&int_d, (unsigned long long) integer);
        __timesdec(d, &int_d, &pow2_d);
        d->sign = sign;
    }
}

/**
 * @note Address: 0x800F84C8
 * @note Size: 0x1A4
 * @note Match: 100% (fuzzy)
 */
void __num2dec(const decform* form, double x, decimal* d)
{
    short digits = form->digits;
    int i;
    __num2dec_internal(d, x);

    if (d->sig.text[0] > 9) {
        return;
    }

    if (digits > SIGDIGLEN) {
        digits = SIGDIGLEN;
    }

    __rounddec(d, digits);

    while (d->sig.length < digits) {
        d->sig.text[d->sig.length++] = 0;
    }

    d->exp -= d->sig.length - 1;

    for (i = 0; i < d->sig.length; i++) {
        d->sig.text[i] += '0';
    }
}
