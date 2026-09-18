#ifndef _STDDEF_H_
#define _STDDEF_H_

#ifndef _SIZE_T
#define _SIZE_T
typedef unsigned long size_t;
#endif

typedef long ptrdiff_t;

#define offsetof(type, member) ((size_t) &(((type *) 0)->member))

#ifndef NULL
#define NULL 0
#endif

#endif
