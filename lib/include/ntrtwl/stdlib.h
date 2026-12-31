#ifndef _STDLIB_H
#define _STDLIB_H
#include <stddef.h>
int atoi(const char *); long atol(const char *); long strtol(const char *, char **, int);
unsigned long strtoul(const char *, char **, int); double atof(const char *); double strtod(const char *, char **);
void *malloc(size_t); void free(void *); void *calloc(size_t, size_t); void *realloc(void *, size_t);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *)); int abs(int); long labs(long);
int rand(void); void srand(unsigned int); void abort(void); void exit(int);
void *bsearch(const void *, const void *, size_t, size_t, int (*)(const void *, const void *));
#define RAND_MAX 0x7fff
#endif
