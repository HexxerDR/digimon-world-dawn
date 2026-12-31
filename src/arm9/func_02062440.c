#include "types.h"
#include "arm9_d.h"

u8 *func_arm9_02062440(u8 *base, u32 idx, s16 *rem)
{
    u32 sum = 0;
    u32 i = 0;
    u8 *e = base + 10;
    u32 a;
    u32 k;
    u8 *p;
    u8 *q;

    for (;;) {
        a = *(u16 *)(e + 10);
        if (a == 0xfffe && *(u16 *)(e + 12) == 0xfffe) {
            return base + 10;
        }
        if (idx == i) {
            if (a == 0xffff && *(u16 *)(e + 12) == 0xffff) {
                return base + 10;
            }
            break;
        }
        if (a == 0xffff && *(u16 *)(e + 12) == 0xffff) {
            i = (u16)(i + 1);
        }
        e += 0xe;
    }
    k = 0;
    do {
        p = e + k * 0xe;
        sum = (u16)(sum + *(u16 *)(p + 12));
        if (*rem < (s32)sum) {
            return p;
        }
        k = (u16)(k + 1);
        q = e + k * 0xe;
    } while (!(*(s16 *)q == -1 && *(s16 *)(q + 2) == -1 && *(u16 *)(q + 10) == 0xffff && *(u16 *)(q + 12) == 0xffff));
    *rem = 0;
    return e;
}
