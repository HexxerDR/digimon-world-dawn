#ifndef _EXTRAS_H
#define _EXTRAS_H
#include <stddef.h>
#include <time.h>
char *strdup(const char *); int stricmp(const char *, const char *); int strnicmp(const char *, const char *, size_t);
int strcasecmp(const char *, const char *); int strncasecmp(const char *, const char *, size_t);
char *strlwr(char *); char *strupr(char *); char *itoa(int, char *, int); char *ltoa(long, char *, int);
#endif
