#include "types.h"
#include "arm9_lib9.h"

extern s32 sub_02019bcc(void *, s32, s32, void *);

void *func_arm9_0201C2F4(void *ctx, void *buf, s32 n)
{
    s32 r = sub_02019bcc(buf, 1, n, ctx);
    if (n != r) {
        ctx = 0;
    }
    return ctx;
}
