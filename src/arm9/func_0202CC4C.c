#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 a, b, c, d;
} Q4;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1e[0xa];
    u16 h28;
    u8 pad2a[2];
    s16 h2c;
    s16 h2e;
    s16 h30;
    u8 pad32[2];
    s32 w34;
    u8 pad38[2];
    s16 h3a;
    s8 b3c;
    u8 pad3d;
    s8 b3e;
    u8 b3f;
    u8 b40;
    u8 b41;
    u8 pad42[10];
    s32 w4c;
    s8 b50;
    s8 b51;
    s8 b52;
    s8 b53;
    s8 b54;
    s8 b55;
    s8 b56;
    s8 b57;
    s8 b58;
    s8 b59;
} Obj0202CC4C;

typedef struct {
    s16 h0[2];
    u16 h4;
    u8 pad6[8];
    s16 h0e;
    s16 h10;
} Pal0202CC4C;

extern u32 g_02134A40[];
extern s32 func_arm9_020537C8(s32);
extern Obj0202CC4C *func_arm9_02082478(s32);
extern Pal0202CC4C *sub_0204fbdc(u8);
extern void sub_0204d030(s32);
extern void sub_0204d044(s32);
extern void sub_0204d7d4(s32, s32);
extern void sub_0204d7f8(s32, s32);
extern void sub_0202b404(s32);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_020517e8(u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, u16);
extern void sub_02050304(u8, s32, s32, s32);
extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern s32 sub_0202b93c(s32, s32, s32, s32, s32, s32);
extern void sub_0204ffe4(u8, s16, Q4, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_0202ca54(void);

void func_arm9_0202CC4C(s32 a, s32 b, u32 c)
{
    Obj0202CC4C *o;
    Pal0202CC4C *p;
    Q4 q;

    if (func_arm9_020537C8(1) == 0) {
        return;
    }
    o = func_arm9_02082478(g_02134A40[4]);
    p = sub_0204fbdc(o->b3f);
    o->h28 = o->h28 & ~0xc2;
    o->h28 = o->h28 | c;
    o->w4c = a;
    o->h30 = -1;
    if (b > -1) {
        o->h2c = b;
    }
    if (o->w34 != 0xffff) {
        if ((o->h28 & 4) != 0) {
            sub_0204d030(o->b3e);
            sub_0204d7d4(o->b3c * 16 + 15, 1);
        } else {
            sub_0204d044(o->b3e);
            sub_0204d7f8(o->b3c * 16 + 15, 1);
        }
        sub_0202b404(o->w34);
        o->w34 = 0xffff;
        o->b3e = -1;
        sub_0204fe74(o->b3f, o->b50, o->b51, o->b52, o->b53, p->h4);
    }
    sub_020517e8(o->b3f, o->b54, o->b55, o->b56, o->b57, o->w4c, 0, o->b3c, 3, 2, 0);
    sub_02050304(o->b3f, 0, 999, 999);
    if ((c & 2) == 0) {
        o->h2e = 2;
        o->w34 = sub_0202a7c4(7, o->h2c, sub_0202ca54);
        o->b40 = sub_0202b93c((p->h0e + o->b50) << 3, (p->h10 + o->b51) << 3, 0x60, 0x20, 0, o->w34);
        o->b41 = sub_0202b93c(((p->h0e + o->b50) << 3) + 0x70, (p->h10 + o->b51) << 3, 0x60, 0x20, 0, o->w34);
        q.a = 1;
        q.b = o->h2c * 5 + 11;
        q.c = 0x1a;
        q.d = 5;
        sub_0204ffe4(o->b3f, o->h3a, q, o->b50, o->b51);
        sub_0204ff40(o->b3f);
        sub_02050304(o->b3f, 0, ((p->h0e + 0x17) << 3) + 0x100, (p->h10 + 7) << 3);
        o->h1c = 500;
    } else if ((o->h28 & 0x40) != 0) {
        o->h1c = 700;
    } else {
        sub_02050304(o->b3f, 0, (p->h0e + o->b58) << 3, (p->h10 + o->b59) << 3);
        o->h1c = 600;
    }
}



