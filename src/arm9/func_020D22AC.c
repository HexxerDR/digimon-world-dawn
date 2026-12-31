#include "types.h"
#include "arm9_d.h"

extern void func_0228BCEC(void);
extern void sub_020d1450(u8 *, s32);
extern s32 func_0228BD4C(void);
extern void sub_0204e848(s32, s32);
extern void func_0228BBE0(s32, s32);
extern s32 sub_020cd158(s32);
extern void func_0228BC7C(s32, u8 *, u8 *);
extern void func_0228A2D4(s32, s32, s32);
extern void func_0228A3CC(s32, s32, u8 *, u8 *);
extern s32 sub_020cccd4(s32);
extern s32 func_0228BCDC(void);
extern s32 func_0228BD68(void);
extern void sub_0204bfa4(s32);
extern void func_0228A3A0(s32, s32);
extern s32 func_0228A384(void);
extern void func_0228E830(s32);
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021393DC[];

void func_arm9_020D22AC(u8 *o)
{
    s32 r;

    switch (*(s32 *)(o + 0x1c)) {
    case 0x300d:
        func_0228BCEC();
        sub_020d1450(o, 0x300e);
        return;
    case 0x300e:
        if (func_0228BD4C() != 0) {
            sub_0204e848(0, 1);
            func_0228BBE0(0x12, 3);
            func_0228BC7C(sub_020cd158(*(s32 *)(o + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
            sub_020d1450(o, 0x300f);
        }
        return;
    case 0x300f:
        func_0228A2D4(1, 1, 0);
        func_0228A3CC(0, sub_020cd158(*(s32 *)(o + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
        sub_020d1450(o, 0x3010);
        return;
    case 0x3010:
        if (sub_020cccd4(3) == 0) {
            r = func_0228BCDC();
            func_0228A3CC(r, sub_020cd158(*(s32 *)(o + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
        }
        if (func_0228BD68() == 3) {
            sub_0204bfa4(3);
            sub_020d1450(o, 0x3011);
        }
        return;
    case 0x3011:
        func_0228A3A0(1, 0);
        sub_020d1450(o, 0x3012);
        return;
    case 0x3012:
        func_0228BCEC();
        sub_020d1450(o, 0x3013);
        return;
    case 0x3013:
        if (func_0228A384() != 0) {
            if (func_0228BD4C() != 0) {
                func_0228BBE0(1, 1);
                func_0228BC7C(sub_020cd158(*(s32 *)(o + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
                sub_0204e848(0, 1);
                func_0228E830(*(s32 *)(o + 0x28));
                sub_020d1450(o, 0x3002);
            }
        }
        return;
    }
}
