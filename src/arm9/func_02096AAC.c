#include "types.h"

extern s32 sub_02097484(s32);
extern s32 sub_0209744c(s32);
extern long long sub_02097508(s32);
extern void sub_020972b4(long long, u8 *);
extern void sub_020971a8(s32, s32, u8 *);

void func_arm9_02096AAC(u8 *p, s32 x)
{
    u8 buf[0x24];
    long long v;

    if (sub_02097484(x) == 3) {
        sub_0209744c(x);
        return;
    }
    if (sub_02097484(x) == 2) {
        v = sub_02097508(x);
        sub_020972b4(v, buf);
        return;
    }
    if (sub_02097484(x) != 1) {
        return;
    }
    sub_020971a8(x, *(s32 *)(p + 0x24), &buf[0xd]);
}
