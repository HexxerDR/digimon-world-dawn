#include "types.h"

s32 func_0222DEDC(u8 *p, u32 *a, u32 *b);
s32 func_0222DE88(u8 **pp, u8 *lim, u32 *o1, u32 *o2);

s32 func_ov03_0222DC18(u8 *p, s32 *out)
{
    u32 A;
    u32 B;
    u32 C;
    u32 D;
    u8 *cur;
    u8 *end;
    s32 v1;
    s32 v2;
    s32 flag;
    u16 hw;
    s32 ret;

    cur = (u8 *)func_0222DEDC(p, &A, &B);
    flag = 0;
    v1 = 0;
    v2 = 0;
    if (cur == 0) {
        return 0;
    }
    if (A != 1) {
        return 0;
    }

    end = cur + B;
    cur = cur + 8;
    ret = func_0222DE88(&cur, end, &C, &D);
    while (ret != 0) {
        switch (C) {
        case 1:
            hw = *(u16 *)ret;
            flag = (u16)(((hw >> 8) & 0xff) | ((hw << 8) & 0xff00));
            break;
        case 2:
            hw = *(u16 *)ret;
            v1 = (u16)(((hw >> 8) & 0xff) | ((hw << 8) & 0xff00));
            break;
        case 5:
            hw = *(u16 *)ret;
            v2 = (u16)(((hw >> 8) & 0xff) | ((hw << 8) & 0xff00));
            break;
        }
        ret = func_0222DE88(&cur, end, &C, &D);
    }

    if (flag != 1 || v1 != 1) {
        return 0;
    }
    if (v2 >= 1) {
        *out = 1;
    } else {
        *out = 0;
    }
    return 1;
}

