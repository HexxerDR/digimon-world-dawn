#ifndef _STDDEF_H
#define _STDDEF_H
typedef unsigned long size_t;
typedef long ptrdiff_t;
typedef unsigned short wchar_t;
#ifndef NULL
#define NULL 0
#endif
void __msl_assertion_failed(char const *, char const *, char const *, int);
#define offsetof(t, m) ((size_t)&(((t *)0)->m))
#endif
