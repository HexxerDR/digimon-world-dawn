#include "types.h"
#include "arm9_d.h"


typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020CA41C;

typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    u8 b8;
    u8 b9;
    u8 pada[2];
    s8 bc;
    u8 bd;
    s8 be;
    u8 bf;
    s32 w10;
} Obj020CA41C;

typedef struct { s8 a; u8 b; } Pr020CA41C;

extern s8 sub_0204e95c(s32, s32, s8);
extern u8 sub_0204f510(Cfg020CA41C *);
extern void *func_arm9_0203D714(void *, s32);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cfd94(s32, s32);
extern u8 g_arm9_0211BDB4[];
extern u8 g_arm9_0212CDD0[] __attribute__((aligned(4)));

void func_arm9_020CA41C(Obj020CA41C *o)
{
    Cfg020CA41C a;
    Cfg020CA41C b;
    s32 i;
    s32 x;
    void *t;

    for (i = 0; i < 2; i++) {
        ((Pr020CA41C *)&o->bc)[i].b = 0xff;
        ((Pr020CA41C *)&o->bc)[i].a = -1;
    }
    o->w10 = -1;
    x = 0;
    o->bc = sub_0204e95c(0x10c, -1, 1);
    a.f0 = 1;
    a.f4 = 0;
    a.f8 = 0;
    a.fc = o->bc;
    a.f10 = 0;
    a.f14 = 0;
    a.f18 = 0x20;
    a.f1c = 0x18;
    a.f20 = 0;
    a.f22 = 0;
    a.f24 = 0x52;
    a.f26 = 0xffff;
    a.f28 = 0xffff;
    a.f2c = 0;
    o->bd = sub_0204f510(&a);
    t = func_arm9_0203D714(g_arm9_0211BDB4, 0);
    sub_02051724(o->bd, 0, 0x12, 0x20, 2, t, x, 2, 0x84);
    x += 0x40;
    t = func_arm9_0203D714(g_arm9_0211BDB4, 3);
    sub_02051724(o->bd, 7, 9, 9, 2, t, x, 2, 0x84);
    o->w10 = sub_020cf314(g_arm9_0212CDD0, 0xb, 0, 1);
    sub_020cfd94(o->w10, 2);
    o->be = -1;
    b.f0 = 5;
    b.f4 = 1;
    b.f8 = 6;
    b.fc = 0;
    b.f10 = 1;
    b.f14 = 6;
    b.f18 = 0xe;
    b.f1c = 2;
    b.f20 = 0;
    b.f22 = 0;
    b.f24 = 0x1c;
    b.f26 = 0xffff;
    b.f28 = 0xffff;
    b.f2c = 0;
    o->bf = sub_0204f510(&b);
    o->w0 = -1;
    o->b9 = 0;
    o->h4 = -1;
    o->h6 = -2;
}
