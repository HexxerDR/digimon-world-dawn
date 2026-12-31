#include "types.h"
#include "arm9_d.h"

extern s16 func_arm9_02049800_b(s32);
extern void sub_0207ac54(u16);
extern void sub_0207ed64(s16 *, s16 *, s32, s32);
extern u16 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d320(u16, u16);
extern void sub_0207d260(u16, u16);

void func_arm9_02044048(u8 *p)
{
    s16 a[2];
    s16 b[2];
    u16 v0;
    u16 v3;
    u16 v4;
    u16 v5;
    s16 x;
    s16 y;

    v0 = func_arm9_02049800_b((s32)p);
    x = func_arm9_02049800_b((s32)p);
    y = func_arm9_02049800_b((s32)p);
    v3 = func_arm9_02049800_b((s32)p);
    v4 = func_arm9_02049800_b((s32)p);
    v5 = func_arm9_02049800_b((s32)p);
    if ((*(u16 *)p & 0x20) == 0) {
        if (*(u16 *)(p + 0x20) != 0xffff) {
            sub_0207ac54(*(u16 *)(p + 0x20));
        }
    }
    sub_0207ed64(&a[0], &b[0], 0, 0);
    if (x >= 10000 && x <= 12000) {
        x = (s16)((x - a[1]) - 11000);
    }
    if (y >= 10000 && y <= 12000) {
        y = (s16)((y - b[1]) - 11000);
    }
    *(u16 *)p = *(u16 *)p & ~0x20;
    *(u16 *)p = *(u16 *)p | 0x400;
    *(u16 *)(p + 0x20) = sub_0207a944(v0, x, y, v3, 0);
    if (v4 != 0xffff) {
        sub_0207d320(*(u16 *)(p + 0x20), v4);
    }
    if (v5 != 0xffff) {
        sub_0207d260(*(u16 *)(p + 0x20), v5);
    }
    *(u16 *)(p + 0x82) = 0;
    *(u16 *)(p + 0x84) = 0;
}
