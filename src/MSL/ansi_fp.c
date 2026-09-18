#include <MSL/ansi_fp.h>
#include <math.h>
#include <float.h>

// Ported from pikmin2's src/Dolphin/MSL_C/MSL_Common_Embedded/ansi_fp.c
// (Kero links the same Dolphin SDK MSL build - see kero_pikmin2_sdk_match
// memory). Only the decimal<-double (print) direction is linked into Kero's
// retail binary - see the note in include/MSL/ansi_fp.h.
//
// Function <-> address mapping confirmed via m2c + disasm cross-reference
// against pikmin2's real source (call-graph shape, literal constants such as
// DBL_MANT_DIG=53 as `subfic r3, r3, 0x35`, and the __two_exp switch's string
// offsets matching pikmin2's per-case exponents):
//   __num2dec             0x800F84C8  size 0x1A4 (pikmin2: 0x1A4)
//   __num2dec_internal     0x800F866C  size 0x23C (pikmin2: 0x3B4, most of the
//                                                    delta is __count_trailing_zero
//                                                    folding in here instead of
//                                                    being its own call)
//   __two_exp              0x800F88A8  size 0x340 (pikmin2: 0x1784 - way smaller
//                                                    here thanks to "-str pool"
//                                                    sharing the digit strings'
//                                                    overlapping substrings)
//   __str2dec              0x800F8BE8  size 0xEC  (pikmin2: 0xF0)
//   __timesdec              0x800F8CD4  size 0x28C (pikmin2: 0x278)
//   __ull2dec               0x800F8F60  size 0x110 (pikmin2: 0x110)
//   __count_trailing_zerol  0x800F9070  size 0x70  (pikmin2: 0x70)
// __count_trailing_zero, __must_round, __dorounddecup and __rounddec have no
// address of their own - retail folds them into their caller(s), same as
// pikmin2 ("Address: N/A" in pikmin2's own comments for all four). "-inline
// deferred,auto" alone did NOT reproduce that here (they came out as real
// out-of-line statics even defined-before-use); marking them `static inline`
// explicitly does - matching src/MSL/alloc.c's own precedent for forcing
// inlining beyond what "auto" decides on its own.
//
// LAYOUT QUIRK: this project's linker ("-common off") emits each file's
// functions in the REVERSE of their source definition order (confirmed
// empirically - a first attempt at this file, written in the "obvious"
// num2dec-first order, built successfully but came out backwards). So this
// file is written in pikmin2's own bottom-up order (leaf helpers first,
// __num2dec last) - the reverse of that is exactly __num2dec,
// __num2dec_internal, __two_exp, __str2dec, __timesdec, __ull2dec,
// __count_trailing_zerol, matching retail.
//
// MATCH STATUS (python build/elfutil.py diff, cross-checked with
// raw_bytes_match): __num2dec, __str2dec, __timesdec, __ull2dec and
// __count_trailing_zerol are byte-identical (0 real diffs). __num2dec_internal
// is 1 relocation-name diff only, same size as retail otherwise: its
// `if (x == 0)` loads a pooled 0.0 double (PPC has no float-immediate
// compare) that retail's linked DOL resolved to a specific shared symbol
// (lbl_8029F8B0, confirmed via raw bytes = 8 zero bytes) which this
// standalone-compiled object can't carry - tried `extern double
// lbl_8029F8B0;` (wrong: compiled as a genuine variable read, changed
// scheduling/operand order) and `static const double lbl_8029F8B0 = 0.0;`
// (MWCC still emits it as the same anonymous pooled literal, discarding the
// name); neither survives as a real fix from C source alone.
//
// __two_exp: was previously left at a real, unchased structural gap (stack
// frame 0x70 vs retail's 0xd0, plus a genuine `bl __timesdec` reordering in
// the odd-exponent tail) because a project-wide compiled-size sweep
// (tools/reference_size_sweep.py) later showed pikmin2's OWN __two_exp is
// 0x1784 bytes - a completely different, much larger implementation - while
// Kero/ac-decomp/tww all agree exactly at 0x340. Pikmin2 ships an older/
// different MSL runtime revision for this whole ansi_fp.c cluster
// specifically (confirmed real source, not a coincidence - see
// kero_msl_ac_decomp_is_real_reference memory), so pikmin2 was never a valid
// reference for __two_exp's real structure to begin with. Porting ac-decomp's
// / tww's real __two_exp (both identical to each other) fixed both remaining
// issues at once: real source declares a fresh `decimal temp2;` inside each
// `exp&1` branch instead of reusing `x2` (fixes the stack frame size and the
// call reordering - see the two `temp2` locals below). The odd-exponent tail
// is now raw_bytes_match IDENTICAL to retail (dtk report.json 100.0%,
// confirmed via elfutil.py diff/raw_bytes_match: 0 real diffs, only the
// standard accepted anonymous-relocation-naming class remains - see `dummy`
// below and the jump table's own `jumptable_8025A6D8` vs local `@N` name,
// same not-further-closable class as this file's __num2dec_internal 0.0
// literal and MSL/printf.c's float2str/MSL/printf_2.c's long2str/
// longlong2str).

/**
 * @note Address: N/A (folded into __num2dec_internal)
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
 * @note Match: 91.18% (62/68 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant/string gap,
 * same accepted class as game/FloatSplitUtil.c - not source-fixable.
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
 * @note Match: 84.66% (138/163 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant/string gap,
 * same accepted class as game/FloatSplitUtil.c - not source-fixable.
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
 * @note Match: 84.75% (50/59 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant/string gap,
 * same accepted class as game/FloatSplitUtil.c - not source-fixable.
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
 * @note Match: 64.90% (135/208 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant/string/jump-
 * table gap, same accepted class as game/FloatSplitUtil.c - cascades
 * across ~30 near-identical per-digit case blocks (each repeats the same
 * jumptable_8025A6D8 vs anonymous-table and lbl_80163A90 vs
 * anonymous-string-pool naming difference), not source-fixable.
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

/**
 * @note Address: N/A - dead code, never called (real MSL_Common_Embedded
 * source only links the decimal<-double *print* direction into Kero's
 * retail binary - see include/MSL/ansi_fp.h; __dec2num and everything else
 * on the decimal->double *parse* side, including whatever real function
 * this string literal came from, was never linked in).
 *
 * Its literal string survives anyway: confirmed via raw retail .rodata
 * bytes at lbl_80163A90 (the shared string-constant pool __two_exp's own
 * switch above reads from) - the pool's very first entry is this exact
 * 36-digit "2^1024-ish" string (37 bytes incl. NUL), pushing every one of
 * __two_exp's own case strings 0x25 bytes later than they'd otherwise
 * land. This file's own emission order is the REVERSE of its source
 * order (see the LAYOUT QUIRK note at the top of this file) - so this
 * function has to be written here, immediately AFTER __two_exp in source,
 * for its string to land immediately BEFORE __two_exp's own case strings
 * once "-str pool" runs. tww's own ansi_fp.c keeps the identical dead
 * stub (named `dummy` there, same string+exponent) for the same reason -
 * "unused but needs to appear in stringbase"; ac-decomp's decompilation
 * of the same dead code calls it `__dec2num` instead. Kept here,
 * unreferenced, purely so "-str pool" reproduces retail's real layout.
 */
void dummy(decimal* result, short exp)
{
    __str2dec(result, "179769313486231580793729011405303420", 308);
}

/**
 * @note Address: 0x800F866C
 * @note Size: 0x23C
 * @note Match: 99.30% (142/143 instructions)
 *
 * NonMatching: honest anonymous-vs-named pooled-constant gap, same
 * accepted class as game/FloatSplitUtil.c - not source-fixable.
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
 * @note Match: 100%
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
