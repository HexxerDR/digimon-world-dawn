/* Functions of the compiler's runtime and of the C library. */
#ifndef SHARED_RUNTIME_H
#define SHARED_RUNTIME_H
#include "types.h"

/* ---- functions, by the file that defines them ---- */

/* hand-written assembly behind the C library */
float _fsqrt(float x);

/* lib/msl/mem.c */
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);

/* lib/msl/string.c */
u32 strlen(const void *str);
void *strcpy(void *dst, const void *src);
void *strncpy(void *dst, const void *src, u32 size);

/* lib/runtime/runtime_arm.c */
/* The compiler calls these itself for the arithmetic of float and for 64-bit divisions; here for the places that call them by hand, with the
 * bits of a float in an s32 */
s32 _fdiv(s32 a, s32 b);
s32 _ffix(s32 x); /* float to integer */
s32 _fflt(s32 x); /* integer to float */
s32 _fmul(s32 a, s32 b);
unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

/* lib/runtime/runtime_arm_div.c */
s32 _s32_div_f(s32 a, s32 b); /* a / b */

#endif
