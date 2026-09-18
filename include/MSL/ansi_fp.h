#ifndef _MSL_ANSI_FP
#define _MSL_ANSI_FP

// Ported from pikmin2's PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_fp.h. Note
// this is a DIFFERENT MSL cluster than the rest of src/MSL/ - per
// kero_pikmin2_sdk_match, Kero's own MSL/Runtime.PPCEABI.H links match
// ac-decomp/tww's compiled sizes, NOT pikmin2's (pikmin2 links an older/
// different MSL revision there, confirmed via multi-hundred-byte size
// divergences including __two_exp and __num2dec_internal, both declared
// below) - do not cite that memory as confirmation for this file. The
// `decimal`/`decform` struct layouts ARE independently verified: they're
// the exact types double2hex/float2str (src/MSL/printf.c, TRUE 100%) pass
// to __num2dec, and that call site's own real argument marshaling matches
// retail byte-for-byte. The other 5 prototypes below (__ull2dec/__timesdec/
// __str2dec/__two_exp/__num2dec_internal) are NOT independently verified -
// nothing currently landed in Kero calls them; treat them as speculative
// forward declarations only, and check ac-decomp/tww first (not pikmin2)
// once one of them is actually being decompiled.
// Only the subset actually linked into Kero's retail binary is declared here:
// __equals_dec/__less_dec/__minus_dec/__dec2num (the decimal->double direction,
// used by strtod/atof) have no address anywhere near this cluster in Kero's
// binary (auto_01_800F84C8_text.s runs straight from __count_trailing_zerol at
// 0x800F90DC into __flush_buffer at 0x800F90E0, with no room for them), so the
// retail link apparently never pulled that half of MSL_Common_Embedded/ansi_fp.c
// in - only the decimal<-double (print) direction used by float2str/double2hex.

#define SIGDIGLEN 36

typedef struct decimal {
    char sign;
    char unk1;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[SIGDIGLEN];
        unsigned char unk41;
    } sig;
} decimal;

typedef struct decform {
    char style;
    char unk1;
    short digits;
} decform;

void __ull2dec(decimal* result, unsigned long long val);
void __timesdec(decimal* result, const decimal* x, const decimal* y);
void __str2dec(decimal* d, const char* s, short exp);
void __two_exp(decimal* result, short exp);
void __num2dec_internal(decimal* d, double x);
void __num2dec(const decform* form, double x, decimal* d);

#endif
