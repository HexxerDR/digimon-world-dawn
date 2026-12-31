#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_0201d9b0(char *, const char *, char *);

s32 func_arm9_0201DA04(char *dst, const char *fmt, ...)
{
    char *ap = (char *)(((u32)&fmt) & ~3) + 4;
    return sub_0201d9b0(dst, fmt, ap);
}
