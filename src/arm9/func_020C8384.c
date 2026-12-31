#include "types.h"

extern u32 sub_020c84ac(void *, s32);
extern void *sub_020c8448(void *, s32);

s32 func_arm9_020C8384(void *o, s32 base, u32 init, u32 *out)
{
    s32 total;
    s32 (*f)(void *, s32);
    u32 buf[2];
    s32 r;
    s32 x;
    s32 n;
    u8 *p;

    buf[0] = init;
    f = (s32 (*)(void *, s32)) * (u32 *)((u8 *)o + 4);
    total = 0;
    r = f(buf, base);
    if (r != 0) {
        do {
            if (r == 10) {
                break;
            }
            x = sub_020c84ac(o, r);
            if (x == 0xffff) {
                x = ((u16 *)*(u8 **)o)[1];
            }
            p = sub_020c8448(o, x);
            if (*(u16 *)((u8 *)o + 8) != 0) {
                n = (s8)p[0] + p[1];
            } else {
                n = (s8)p[2];
            }
            total += base + n;
            r = f(buf, base + n);
        } while (r != 0);
    }
    if (out != 0) {
        *out = (r == 10) ? buf[0] : 0;
    }
    if (total > 0) {
        total -= base;
    }
    return total;
}


