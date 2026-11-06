#ifndef _MSL_ANSI_FP
#define _MSL_ANSI_FP

// MSL_C ansi_fp.h: the decimal<-double (print) direction used by
// float2str/double2hex (src/MSL/printf.c). The game does not use the
// decimal->double direction (__equals_dec, __less_dec, __minus_dec, __dec2num).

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
