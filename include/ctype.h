#ifndef _CTYPE_H_
#define _CTYPE_H_

extern unsigned char __ctype_map[];

#define __digit 0x10
#define isdigit(c) ((int) (__ctype_map[(unsigned char) (c)] & __digit))

#endif
