#ifndef _CTYPE_H_
#define _CTYPE_H_

extern unsigned char __ctype_map[256];
extern unsigned char __lower_map[256];
extern unsigned char __upper_map[256];

#define __control_char 0x01
#define __motion_char  0x02
#define __space_char   0x04
#define __punctuation  0x08
#define __digit        0x10
#define __hex_digit    0x20
#define __lower_case   0x40
#define __upper_case   0x80

#define isdigit(c) ((int) (__ctype_map[(unsigned char) (c)] & __digit))
#define isupper(c) ((int) (__ctype_map[(unsigned char) (c)] & __upper_case))

int tolower(int __c);
int toupper(int __c);

#endif
