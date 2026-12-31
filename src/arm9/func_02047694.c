#include "types.h"

typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    s8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg02047694;

extern s32 func_arm9_02049800(void);
extern void sub_0204e82c(s32, s32);
extern void sub_0204f384(s32);
extern void sub_0204f99c(s32);
extern s8 sub_0204e8d4(s32, s32, u8);
extern s32 sub_0204f510(Cfg02047694 *);
extern s8 g_arm9_0214AFF8[];

void func_arm9_02047694(void)
{
    Cfg02047694 c;
    s32 a;

    a = func_arm9_02049800();
    sub_0204e82c(1, 0);
    if (g_arm9_0214AFF8[0] != -1) {
        sub_0204f384(g_arm9_0214AFF8[0]);
    }
    if (g_arm9_0214AFF8[1] != -1) {
        sub_0204f99c(g_arm9_0214AFF8[1]);
    }
    g_arm9_0214AFF8[0] = sub_0204e8d4(a, -1, 9);
    c.f0 = 2;
    c.f4 = 0;
    c.f8 = 0x18;
    c.fc = g_arm9_0214AFF8[0];
    c.f10 = 0x20;
    c.f14 = 0;
    c.f18 = 0x20;
    c.f1c = 0x18;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0xffff;
    c.f26 = 0xffff;
    c.f28 = 0xffff;
    c.f2c = 0;
    g_arm9_0214AFF8[1] = sub_0204f510(&c);
}

