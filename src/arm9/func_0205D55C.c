#include "types.h"
#include "arm9_cb.h"

extern void sub_02007528(void *, u8, s32);
extern void sub_02069768(s32, void *);

typedef struct {
    u8 f0;
    u8 pad1;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    s32 fc;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 pad18[10];
    u16 f22;
    u16 f24;
    s16 f26;
    u16 f28;
    u16 f2a;
    u8 f2c;
    u8 pad2d[3];
} Cfg;

void func_arm9_0205D55C(u8 *p)
{
    Cfg c;
    sub_02007528(&c, 0, 0x30);
    c.fc = *(s32 *)(p + 0x34);
    c.f0 = p[0x3c];
    c.f4 = 5;
    c.f2 = 1;
    c.f6 = 1;
    c.f8 = 1;
    c.f10 = 0;
    c.f16 = 0xe;
    c.f12 = 1;
    c.f14 = 2;
    c.f24 = 2;
    c.f26 = *(s16 *)(p + 0x62);
    c.f28 = 2;
    c.f2a = 1;
    c.f22 = 2;
    c.f2c = 1;
    sub_02069768(0, &c);
}
