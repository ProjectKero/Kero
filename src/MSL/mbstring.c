/* wcstombs follows smstrikers-decomp's MSL mbstring.c. wctomb is defined
 * first because retail emits wcstombs first (this library inlines deferred,
 * which emits functions in reverse definition order). */
#include <MSL/ansi_files.h>
#include <stdlib.h>
#include <string.h>

int wctomb(char* s, wchar_t wchar);

#pragma dont_inline on
/**
 * @note Match: 100%
 */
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

/**
 * @note Match: 100%
 */
size_t wcstombs(char* s, const wchar_t* pwcs, size_t n)
{
    int chars_written = 0;
    int result;
    char temp[3];
    wchar_t* source;

    if (!s || !pwcs)
        return (0);

    source = (wchar_t*) pwcs;
    while (chars_written <= n) {
        if (!*source) {
            *(s + chars_written) = '\0';
            break;
        } else {
            /* The comma expression changes nothing but register allocation:
             * it gives retail's r30/r31 assignment for chars_written/result,
             * which no plain form of this statement reproduces. */
            result = (0, wctomb(temp, *source++));
            if ((chars_written + result) <= n) {
                strncpy(s + chars_written, temp, result);
                chars_written += result;
            } else
                break;
        }
    }

    return chars_written;
}
