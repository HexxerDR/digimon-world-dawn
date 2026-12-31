#include "types.h"

extern u8 *data_02251534;
extern u8 data_0225154C[];
extern s32 data_02251520[];
extern u8 data_02250308[];

typedef struct XS {
    u8 b0;
    u8 p1;
    s16 h2;
    s16 h4;
    u8 buf[0xa];
    u8 y0;
    u8 y1;
    u16 y2;
    s32 y4;
} XS;

s32 func_02228004(void *p, s32 v, s32 n);
s32 func_02227F14(u16 v);
s32 func_02227F2C(s32 w);
void func_022285C0(s32 mode, u8 *a, u8 *b, s16 *c, u16 *out, void *d);
void func_02228010(void *a, void *b, s32 n);
s32 func_022281C8(void *a, s32 b, void *c, s32 d);
void func_02229738(s32 v);
void func_02228560(u8 *out, s32 a, s32 b, s32 c, s8 d, s8 e, void *p);
s32 func_022284F8(void *a, void *b, s32 c, void *d);

s32 func_ov03_02228718(void *a0, u8 *out, s32 c)
{
    XS x;
    u8 *g;
    s32 r;

    x.b0 = 0;
    x.h2 = 0;
    x.h4 = 0;
    g = data_02251534;
    func_02228004(&x.y0, 0, 8);
    func_02228004(g, 0, 0x5dc);
    x.y0 = 2;
    x.y1 = 0;
    x.y2 = (u16)func_02227F14(4);
    x.y4 = *(s32 *)(data_0225154C + 8);
    x.y4 = func_02227F2C(x.y4);
    x.h2 = 8;
    func_022285C0(data_02251520[0], g + 0x18, (u8 *)&x.y0, &x.h2, (u16 *)&x.h4, &x);
    func_02228010(x.buf, out + 8, 8);
    r = func_022281C8(x.buf, 8, data_02250308, 6);
    if (r != 0) {
        func_02229738(2);
        return -1;
    }
    func_02228560(g, 0x2000, x.h2, x.h4, (s8)x.b0, 0x11, x.buf);
    x.h2 = (s16)(x.h2 + 0x18);
    func_022284F8(g, (void *)(s32)x.h2, 0, (void *)c);
    return 0;
}
