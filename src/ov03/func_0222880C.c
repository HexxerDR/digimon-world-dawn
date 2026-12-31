#include "types.h"

extern u8 *data_02251534;
extern u8 data_02251538[];
extern u8 data_02250308[];

typedef struct XS {
    u8 b0;
    u8 p1;
    s16 h2;
    s16 h4;
    u8 buf[0xa];
} XS;

s32 func_02228004(void *p, s32 v, s32 n);
u8 *func_0222A3F8(u32 c);
void func_02229738(s32 v);
void func_02228010(void *a, void *b, s32 n);
s32 func_0222861C(u8 *p);
void sub_0222a3e4(u8 *t);
s32 func_02227F14(u16 v);
void func_022285C0(s32 mode, u8 *a, u8 *b, s16 *c, u16 *out, void *d);
s32 func_022281C8(void *a, s32 b, void *c, s32 d);
void func_02228560(u8 *out, s32 a, s32 b, s32 c, s8 d, s8 e, void *p);
s32 func_022284F8(void *a, void *b, s32 c, void *d);

s32 func_ov03_0222880C(void *a0, u8 *b, s32 c)
{
    XS x;
    u8 *g;
    u8 *t;
    u8 *body;

    x.b0 = 0;
    x.h2 = 0;
    x.h4 = 0;
    g = data_02251534;
    func_02228004(g, 0, 0x5dc);
    t = func_0222A3F8(0x210);
    if (t == 0) {
        func_02229738(2);
        return -1;
    }
    func_02228004(t, 0, 0x210);
    body = g + 0x18;
    func_02228010(data_02251538, b, 8);
    func_02228010(x.buf, data_02251538, 8);
    x.h2 = (s16)func_0222861C(t + 4);
    if (x.h2 < 0) {
        func_02229738(3);
        if (t != 0) {
            sub_0222a3e4(t);
        }
        return -1;
    }
    t[0] = 0;
    *(u16 *)(t + 2) = (u16)func_02227F14((u16)x.h2);
    x.h2 = (s16)(x.h2 + 4);
    func_022285C0(0, body, t, &x.h2, (u16 *)&x.h4, &x);
    x.h4 = (s16)(x.h4 | 0x10);
    if (func_022281C8(x.buf, 8, data_02250308, 6) != 0) {
        func_02229738(2);
        if (t != 0) {
            sub_0222a3e4(t);
        }
        return -1;
    }
    func_02228560(g, 0x1000, x.h2, x.h4, (s8)x.b0, 0x11, x.buf);
    x.h2 = (s16)(x.h2 + 0x18);
    func_022284F8(g, (void *)(s32)x.h2, 0xff, (void *)c);
    if (t != 0) {
        sub_0222a3e4(t);
    }
    return 0;
}
