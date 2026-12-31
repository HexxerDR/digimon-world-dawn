#include "types.h"

extern u8 data_021F5A78[];

s32 sub_020b18e8(s32);
s32 sub_020b15fc(s32, u8 *, s32, s32, void *, void *);
void sub_020aa828(u8 *, u8 *, s32, void *);

void func_arm9_020ABB0C(u8 *p)
{
    u32 buf[2];
    s32 cnt;
    s32 idx;

    cnt = 8;
    if (*(s32 *)(p + 0xc4) == 0)
    {
        return;
    }
    if (sub_020b18e8(*(s32 *)p) == 0)
    {
        return;
    }
    for (;;)
    {
        idx = sub_020b15fc(*(s32 *)p, data_021F5A78, 0xff, 0, buf, &cnt);
        if (idx != -1)
        {
            data_021F5A78[idx] = 0;
            sub_020aa828(p, data_021F5A78, idx, buf);
        }
        if (sub_020b18e8(*(s32 *)p) == 0)
        {
            return;
        }
    }
}
