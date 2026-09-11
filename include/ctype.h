#ifndef _CTYPE_H_
#define _CTYPE_H_

extern unsigned char __ctype_map[];

#define __digit 0x10
#define __upper 0x80
#define isdigit(c) ((int) (__ctype_map[(unsigned char) (c)] & __digit))
// bit confirmed via float2str's disasm: `rlwinm. r0, r0, 0, 24, 24` isolates
// bit 24 of the loaded byte's home word, i.e. bit 7 (0x80) of the byte itself.
#define isupper(c) ((int) (__ctype_map[(unsigned char) (c)] & __upper))

int toupper(int __c);

#endif
