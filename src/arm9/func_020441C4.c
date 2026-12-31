#include "types.h"
#include "arm9_d.h"

extern s16 sub_02049800(u8 *);
extern void sub_0207ad14(u16);
extern void sub_0207edac(s16 *, s16 *, s32, s32);
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207d358(u16, u16);
extern void sub_0207d298(s32, u16);

void func_arm9_020441C4(u8 *p)
{
    s16 a[2];
    s16 b[2];
    u16 w;
    u16 c;
    u16 d;
    u16 e;
    s16 x;
    s16 y;

    w = sub_02049800(p);
    x = sub_02049800(p);
    y = sub_02049800(p);
    c = sub_02049800(p);
    d = sub_02049800(p);
    e = sub_02049800(p);
    if ((*(u16 *)p & 0x40) == 0) {
        if (*(u16 *)(p + 0x22) != 0xffff) {
            sub_0207ad14(*(u16 *)(p + 0x22));
        }
    }
    sub_0207edac(a, b, 0, 0);
    if (x >= 10000 && x <= 12000) {
        x = (s16)(x - a[1] - 11000);
    }
    if (y >= 10000 && y <= 12000) {
        y = (s16)(y - b[1] - 11000);
    }
    *(u16 *)p = *(u16 *)p & ~0x20;
    *(u16 *)(p + 0x22) = sub_0207aaa8(w, x, y, c, 0);
    if (d != 0xffff) {
        sub_0207d358(*(u16 *)(p + 0x22), d);
    }
    if (e != 0xffff) {
        sub_0207d298(*(u16 *)(p + 0x22), e);
    }
    *(u16 *)(p + 0x82) = 0;
    *(u16 *)(p + 0x84) = 0;
}
