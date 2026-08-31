#include <dolphin/types.h>
#include <MSL/ansi_files.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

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
extern char* double2hex(f64 num, char* buff, print_format format);
extern char* float2str(f64 num, char* buff, print_format format);
extern int wcstombs(char* dest, const wchar_t* src, size_t n);

int __pformatter(void* (*WriteProc)(void*, const char*, size_t), void* WriteProcArg, const char* format_str, va_list arg);

static void* __StringWrite(void* pCtrl, const char* pBuffer, size_t char_num);
void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num);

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

int vprintf(const char* format, va_list arg)
{
    int ret;

    if (fwide(stdout, -1) >= 0) {
        return -1;
    }

    ret = __pformatter(&__FileWrite, (void*) stdout, format, arg);
    return ret;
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

void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num)
{
    return (fwrite(pBuffer, 1, char_num, (FILE*) pFile) == char_num ? pFile : 0);
}

/* real SDK source, verbatim (projectPiki/pikmin2 MSL_C/MSL_Common/printf.c).
 * float2str/double2hex are NOT independently ported yet (they need the
 * whole ~835-line ansi_fp.c decimal-arithmetic library - __num2dec/
 * __ull2dec/__timesdec/__str2dec/__two_exp/__equals_dec/__less_dec/
 * __minus_dec/__dec2num - none of which exist in this project yet); this
 * links fine regardless since both already have real confirmed names in
 * symbols.txt and their address ranges are left unclaimed, so the linker
 * satisfies them from the retail passthrough. */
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

