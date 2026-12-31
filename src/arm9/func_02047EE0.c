#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 b4;
    s8 b5;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u16 pad12;
    s32 w14;
    s32 w18;
    s32 w1c;
} Sx;

void func_arm9_02047EE0(u8 *p)
{
    Sx s;
    s32 a[6];
    s32 x = func_arm9_02049800((s32)p);
    s32 y = func_arm9_02049800((s32)p);
    s32 z = func_arm9_02049800((s32)p);

    sub_0204c1b4();
    sub_0204a3fc(x, a);
    s.h2 = -1;
    s.b0 = y;
    s.b4 = z;
    s.b5 = (u32)sub_0207e2e4(a[0], a[3]) >> 4;
    s.h6 = 0;
    s.h8 = 0;
    s.ha = 0x20;
    s.hc = 0x20;
    s.he = 0;
    s.h10 = 0;
    s.w14 = a[3];
    s.w18 = a[4];
    s.w1c = a[5];
    sub_0204b158((void *)&s);
    *(s16 *)(p + y * 2 + 0x70) = s.h2;
    (p + y)[0x78] = z;
    (p + y)[0x7c] = s.b5;
}

