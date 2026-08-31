#ifndef _MSL_ANSI_FP
#define _MSL_ANSI_FP

// Ported from pikmin2's PowerPC_EABI_Support/MSL_C/MSL_Common/ansi_fp.h
// (Kero links the same Dolphin SDK MSL build - see kero_pikmin2_sdk_match memory).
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
