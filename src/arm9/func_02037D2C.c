#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg02037D2C;

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    s16 h1e;
    u8 b20;
    u8 b21;
    s8 b22;
    s8 b23;
    u8 pad24[2];
    u8 b26;
    s8 b27;
    s32 w28;
} Obj02037D2C;

extern Obj02037D2C *sub_0208245c(void);
extern s8 sub_0204e8d4(s32, s32, u8);
extern s32 sub_0204f510(Cfg02037D2C *);
extern u8 *sub_0204fbdc(u8);
extern s32 sub_0202e4a0(s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_02037f5c(u8, s32, s32 *);
extern void sub_02038484(void);

void func_arm9_02037D2C(void)
{
    Obj02037D2C *o;
    Cfg02037D2C c;
    u8 *r;
    s32 id;
    s32 s;

    o = sub_0208245c();
    if (o->h1e != 0) {
        o->h1e = o->h1e - 1;
        return;
    }
    s = o->h1c;
    switch (s) {
    case 0:
        o->b27 = sub_0204e8d4(0xcc, -1, o->b20);
        c.f0 = 0;
        c.f4 = 0;
        c.f8 = 0;
        c.fc = o->b27;
        c.f10 = 0;
        c.f14 = 0;
        c.f18 = 0x20;
        c.f1c = 0x18;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0x120;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b26 = sub_0204f510(&c);
        r = sub_0204fbdc((u8)o->b26);
        r[0x2e] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x2f] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x30] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x31] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        r[0x32] = sub_0202e4a0(0x93, 999, 999, o->b21, 0, 0, 0, 0);
        o->w28 = -1;
        sub_02037f5c(o->b26, o->b22, &o->w28);
        o->h1c = 500;
        return;
    case 500:
        return;
    case 600:
        sub_02037f5c(o->b26, o->b23, &o->w28);
        o->b22 = o->b23;
        o->h1c = 500;
        return;
    case 10000:
        sub_02038484();
        return;
    }
}
