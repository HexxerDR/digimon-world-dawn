#include "types.h"

extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021393DC[];

void func_0228BCEC(void);
s32 func_0228BD4C(void);
s32 sub_020cd158(s32);
void sub_022935a0(void);
s32 sub_0229361c(void);
void sub_020d1450(u8 *, s32);
void func_0228BBE0(s32, s32);
void func_0228BC7C(s32, u8 *, u8 *);
void sub_0204e848(s32, s32);
void func_0228E830(s32);

void func_arm9_020D26B4(u8 *p)
{
    switch (*(s32 *)(p + 0x1c)) {
    case 0x301e:
        func_0228BCEC();
        sub_020d1450(p, 0x301f);
        return;
    case 0x301f:
        if (func_0228BD4C() == 0) {
            return;
        }
        sub_020cd158(*(s32 *)(p + 0x2c));
        sub_022935a0();
        sub_020d1450(p, 0x3020);
        return;
    case 0x3020:
        if (sub_0229361c() == 0) {
            return;
        }
        sub_020d1450(p, 0x3021);
        return;
    case 0x3021:
        sub_020d1450(p, 0x3022);
        return;
    case 0x3022:
        func_0228BBE0(1, 1);
        func_0228BC7C(sub_020cd158(*(s32 *)(p + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
        sub_0204e848(0, 1);
        func_0228E830(*(s32 *)(p + 0x28));
        sub_020d1450(p, 0x3002);
        return;
    }
}
