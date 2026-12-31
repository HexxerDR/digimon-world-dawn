#ifndef _STDIO_H
#define _STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef struct _FILE FILE;
int printf(const char *, ...); int sprintf(char *, const char *, ...); int snprintf(char *, size_t, const char *, ...);
int vsprintf(char *, const char *, va_list); int vsnprintf(char *, size_t, const char *, va_list);
int sscanf(const char *, const char *, ...); int vprintf(const char *, va_list);
#define EOF (-1)
#define FILENAME_MAX 256
#define BUFSIZ 1024
#endif
