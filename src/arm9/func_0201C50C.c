#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_0201c47c(char *, u32, const char *, char *);

s32 func_arm9_0201C50C(char *dst, const char *fmt, ...)
{
    char *ap = (char *)(((u32)&fmt) & ~3) + 4;
    return sub_0201c47c(dst, -1, fmt, ap);
}
