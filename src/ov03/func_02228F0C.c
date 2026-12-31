#include "types.h"

extern u8 data_02250308[];
extern u8 data_02251538[];

void func_02228010(void *a, void *b, s32 n);
s32 func_02227EB0(void *p);
s32 func_022281C8(void *a, s32 b, void *c, s32 d);
void func_02229738(s32 v);
s32 func_02227EC4(u16 v);
s32 func_02228EC4(s32 x, void *y);
u8 *func_0222A3F8(u32 c);
s32 func_022283E0(void *a, void *b, u32 c, s32 d, void *e, void *f, u32 g);
void sub_0222a3e4(u8 *t);
s32 func_02227F14(u16 v);
s32 func_0222972C(void);

s32 func_ov03_02228F0C(u8 *a)
{
    u8 *q = a + 0x18;
    s32 x4;
    u8 *tbl;
    u8 buf[8];
    s32 c1;
    s32 r;
    s32 res;
    s32 x;
    s32 ret;

    func_02228010(buf, a + 0x10, 8);
    c1 = func_02227EB0(data_02250308);
    r = func_022281C8(buf, 8, data_02250308, c1);
    if (r == -1) {
        func_02229738(2);
        return -100;
    }
    x = func_02227EC4(*(u16 *)(a + 6));
    res = func_02228EC4(x, buf);
    if (res != 0) {
        return res;
    }
    x = func_02227EC4(*(u16 *)(a + 6));
    if (x == 0x1000) {
        func_02228010(data_02251538, buf, 8);
    }
    if ((func_02227EC4(*(u16 *)(a + 0xc)) & 0xf) == 0) {
        return 0;
    }
    x4 = func_02227EC4(*(u16 *)q);
    tbl = func_0222A3F8(x4);
    if (tbl == 0) {
        func_02229738(2);
        return 100;
    }
    ret = func_022283E0(q + 4, tbl, x4, a[0xe], q + 2, data_02251538, 8);
    if (ret < 0) {
        sub_0222a3e4(tbl);
        if (func_0222972C() == 2) {
            return 100;
        }
        return 200;
    }
    func_02228010(q, tbl, x4);
    *(u16 *)(a + 0xa) = (u16)func_02227F14((u16)x4);
    sub_0222a3e4(tbl);
    return 0;
}
