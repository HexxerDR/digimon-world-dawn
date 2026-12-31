#ifndef _C_STRING_H
#define _C_STRING_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

size_t strlen(const char *str);
char *strcpy(char *dest, const char *src);
char *strncpy(char *dest, const char *src, size_t num);
char *strcat(char *dest, const char *src);
int strcmp(const char *str1, const char *str2);
int strncmp(const char *str1, const char *str2, size_t num);
char *strchr(const char *str, int chr);
void *memset(void *dest, int val, size_t n); /* added: the compiler builds a memset of a known small size in place only when string.h declares it (ROM 0201E8AC) */

#ifdef __cplusplus
}
#endif

#endif
