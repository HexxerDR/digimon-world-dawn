#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_02021b4c(char *, u32, const char *, char *);

s32 func_arm9_02021B24(char *dst, u32 n, const char *fmt, ...)
{
    char *ap = (char *)(((u32)&fmt) & ~3) + 4;
    return sub_02021b4c(dst, n, fmt, ap);
}
