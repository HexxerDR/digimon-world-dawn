#include "types.h"
#include "arm9_aa.h"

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
} Cfg;

typedef struct {
    s32 w[6];
} Blk6;

extern void sub_02049f5c(Blk6 *);
extern u32 sub_0207e2e4(s32, s32);
extern void sub_0204cba0(u16 a, u16 b, s32 c);
extern void sub_0204a3a4(Cfg *);
extern s32 (*g_arm9_0211B978[])(void);

void func_arm9_0207F84C(s32 *o, s32 idx, s32 p3, s32 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a, s16 e)
{
    Blk6 a = {0};
    Cfg c = {0};
    s32 t;
    u16 v;

    if (o == 0) {
        return;
    }
    t = o[4];
    if (t != 0) {
        a.w[1] = *(s32 *)(t + 0x14);
        a.w[2] = g_arm9_0211B978[idx]() + e * 0x20;
        *(s16 *)((u8 *)&a + 0x14) = *(s32 *)(t + 0x10);
        sub_02049f5c(&a);
    }
    t = o[3];
    if (t != 0) {
        v = sub_0207e2e4(o[0], t) >> 1;
        sub_0204cba0(p3 << 4, v, *(s32 *)(t + 0xc));
    }
    t = o[5];
    if (t != 0) {
        c.b0 = idx;
        c.h2 = e;
        c.h4 = p3;
        c.h6 = p4;
        c.h8 = a8;
        c.ha = aa;
        c.hc = ac;
        c.he = ae;
        c.h10 = a10;
        c.w14 = t + 0xc;
        c.h18 = a18;
        c.h1a = a1a;
        sub_0204a3a4(&c);
    }
}


