#include <MSL/ansi_files.h>
#include <string.h>

int wctomb(char* s, wchar_t wchar);

size_t wcstombs(char* s, const wchar_t* pwcs, size_t n)
{
    char temp[4];
    wchar_t w;
    int result;
    int chars_written = 0;
    const wchar_t* source;

    if (!s || !pwcs)
        return 0;

    source = pwcs;
    while (chars_written <= n) {
        w = *source;

        if (!w) {
            s[chars_written] = 0;
            break;
        }
        ++source;
        result = wctomb(temp, w);

        if (chars_written + result > n)
            break;

        strncpy(s + chars_written, temp, result);
        chars_written += result;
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
