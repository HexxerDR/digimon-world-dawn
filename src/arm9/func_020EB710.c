#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020EB710;

extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202eb88(s32);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_020eb640(void);
extern void sub_02060440(s32);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cfd94(s32, s32);
extern s8 sub_0204ed50(s32, s32, s32);
extern u8 sub_0204f510(Cfg020EB710 *);
extern u8 g_arm9_02130820[];

void func_arm9_020EB710(u8 *o)
{
    Cfg020EB710 c;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(4);
    sub_0202eb88(5);
    *reg = *reg | 0x8000;
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020eb640();
    sub_02060440(0x100);
    *(s32 *)(o + 0x30) = sub_020cf314(g_arm9_02130820, 2, 0, 1);
    sub_020cfd94(*(s32 *)(o + 0x30), 0);
    sub_020cfd94(*(s32 *)(o + 0x30), 1);
    *(s8 *)(o + 0x34) = sub_0204ed50(0x9f, -1, 0xc);
    c.f0 = 0xd;
    c.f4 = 0x21;
    c.f8 = 8;
    c.fc = *(s8 *)(o + 0x34);
    c.f10 = 0x13;
    c.f14 = 2;
    c.f18 = 0xd;
    c.f1c = 0xa;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0x50;
    c.f26 = 0xffff;
    c.f28 = 0xffff;
    c.f2c = 0;
    *(u8 *)(o + 0x35) = sub_0204f510(&c);
    *(s32 *)(o + 0x38) = 0;
}
