#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[2]; s8 b2; u8 pad3[5]; u16 f8; u8 padA[4]; s16 fe; s16 f10; } R02285A2C;
typedef struct { u8 pad0[0x2e]; u8 f2e; u8 pad2f[9]; s8 f38; } S02285A2C;
typedef struct { u8 pad0[0x1f]; s8 f1f; } P02285A2C;
typedef struct { u8 b0; u8 pad1; s16 h2; s16 h4; s16 h6; s32 w8; s16 hc; s16 he; s16 h10; s16 h12; s16 h14; s16 h16; s16 h18; s16 h1a; s16 h1c; s16 h1e; s16 h20; s16 h22; s16 h24; s16 h26; s16 h28; } B02285A2C;
extern R02285A2C *sub_0204fbdc(u8);
extern void sub_02068e00(s32);
extern void sub_02068ce0(s32);
extern void sub_02050304(u8, s32, s32, s32);
extern u32 sub_02030c20(s32);
extern void sub_0203d354(u16);
extern s32 sub_0203d40c(s32);
extern s32 sub_02069dc0(s32);
extern void sub_02051724(u8, s32, s16, s8, s32, s32, s32, u16, u16);
extern void sub_0203d3dc(void);
extern void sub_02068ecc(s32, s32);
extern void sub_020688c0(s32, void *);

void func_ov06_02285A2C(S02285A2C *o, s32 p)
{
    R02285A2C *rc = sub_0204fbdc(o->f2e);
    if (p == 0) {
        if (o->f38 != 0) {
            sub_02068e00(0);
            sub_02068ce0(0);
            o->f38 = 0;
        }
        sub_02050304(o->f2e, 0, 999, 999);
        return;
    }
    if ((sub_02030c20(p) & 0x10) != 0) {
        sub_02050304(o->f2e, 0, rc->fe * 8 + 0x80, rc->f10 * 8 + 0x18);
        if (o->f38 != 0) {
            sub_02068e00(0);
            sub_02068ce0(0);
            o->f38 = 0;
        }
        sub_0203d354(0x10);
        sub_02051724(o->f2e, 0x11, 5, 0xc, 0xc, sub_0203d40c(((P02285A2C *)p)->f1f), sub_02069dc0(1), 2, 0x80);
        sub_0203d3dc();
        return;
    }
    sub_02050304(o->f2e, 0, 999, 999);
    if (o->f38 != 0) {
        sub_02068ecc(0, p);
        return;
    }
    sub_02050304(o->f2e, 0, 999, 999);
    {
        B02285A2C b;
        b.b0 = o->f2e;
        b.h2 = 0x11;
        b.h4 = 3;
        b.w8 = p;
        b.hc = 6;
        b.he = 7;
        b.h12 = 8;
        b.h14 = 8;
        b.h16 = 0;
        b.h18 = 0;
        b.h1a = 0;
        b.h1c = 0;
        b.h1e = 0;
        b.h20 = 0;
        b.h22 = rc->b2;
        b.h24 = rc->f8 + sub_02069dc0(1);
        b.h26 = 2;
        b.h28 = 8;
        sub_020688c0(0, &b);
        o->f38 = 1;
    }
}
