#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_0201c47c(char *, u32, const char *, char *);

s32 func_arm9_0201C4E4(char *dst, u32 n, const char *fmt, ...)
{
    char *ap = (char *)(((u32)&fmt) & ~3) + 4;
    return sub_0201c47c(dst, n, fmt, ap);
}
