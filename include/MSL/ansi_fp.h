#ifndef _MSL_ANSI_FP
#define _MSL_ANSI_FP

// MSL_C ansi_fp.h. The `decimal`/`decform` struct layouts are the exact types
// double2hex/float2str (src/MSL/printf.c) pass to __num2dec, and that call site's
// argument marshaling matches retail. The other 5 prototypes below (__ull2dec/
// __timesdec/__str2dec/__two_exp/__num2dec_internal) are forward declarations
// only: nothing currently landed in Kero calls them.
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
