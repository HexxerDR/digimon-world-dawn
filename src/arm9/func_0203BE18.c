#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s32 w14;
    s16 h18;
    s16 h1a;
} Cfg0203BE18;

extern u16 data_02101E44[];
extern u8 g_arm9_02135A00[];
extern void sub_02051BC4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);
extern void sub_0204a3d0(Cfg0203BE18 *);
extern void sub_0204a3a4(Cfg0203BE18 *);
extern s32 sub_0203df2c(s32);
extern void sub_0203DB84(s16, u8 *);
extern s32 sub_0203c5e8(s32);
extern void sub_02051330(u8 *);
extern s32 sub_02052a0c(u8 *, s32, u16, s32);
extern void sub_02052474(s32, s32, u8 *);

void func_arm9_0203BE18(u8 *o, s16 x, s16 y, s16 b, u16 p5, u16 p6)
{
    u16 tbl[6];
    Cfg0203BE18 c;
    u8 *q;
    s32 v;

    tbl[0] = data_02101E44[0];
    tbl[1] = data_02101E44[1];
    tbl[2] = data_02101E44[2];
    tbl[3] = data_02101E44[3];
    tbl[4] = data_02101E44[4];
    tbl[5] = data_02101E44[5];
    q = *(u8 **)(o + 0x1c);
    if (*(s16 *)(q + 0x66) != 0 && *(s16 *)(q + 0x68) != 0) {
        sub_02051BC4(q + 0x54);
        sub_0201A154(*(u8 **)(o + 0x1c) + 0x54, 0, 0x28);
    }
    c.b0 = b;
    c.h2 = 0;
    c.h4 = 0;
    c.h6 = x;
    c.h8 = y;
    c.ha = 0;
    c.hc = 0;
    c.he = 0x14;
    c.h10 = 2;
    c.w14 = 0;
    c.h18 = 0x20;
    c.h1a = 0x20;
    if ((p6 & 1) != 0) {
        sub_0204a3d0(&c);
    } else {
        sub_0204a3a4(&c);
    }
    v = sub_0203df2c(tbl[*(s16 *)(*(u8 **)(o + 0x20) + 8)]);
    sub_0203DB84(0, g_arm9_02135A00);
    v = sub_0203c5e8(v);
    q = *(u8 **)(o + 0x1c);
    *(s16 *)(q + 0x58) = b;
    *(s16 *)(q + 0x5e) = p5 + 1;
    *(s16 *)(q + 0x60) = 2;
    *(s16 *)(q + 0x66) = 0x14;
    *(s16 *)(q + 0x68) = 2;
    *(s32 *)(q + 0x70) = -1;
    *(s32 *)(q + 0x74) = -1;
    *(u32 *)(q + 0x54) = p6 | 0x84;
    sub_02051330(q + 0x54);
    sub_02052a0c(q + 0x54, v, 0, 0x270f);
    sub_02052474(x, y, q + 0x54);
}
