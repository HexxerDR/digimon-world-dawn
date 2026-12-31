#include "types.h"
#include "arm9_d.h"

extern void func_0228BCEC(void);
extern void sub_020d1450(u8 *, s32);
extern s32 func_0228BD4C(void);
extern s32 sub_020cd158(s32);
extern void func_02289E34(s32, s32);
extern s32 func_02289E98(void);
extern void func_0228BBE0(s32, s32);
extern void func_0228BC7C(s32, u8 *, u8 *);
extern void sub_0204e848(s32, s32);
extern void func_0228E830(s32);
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021393DC[];

void func_arm9_020D259C(u8 *o)
{
    s32 f;

    switch (*(s32 *)(o + 0x1c)) {
    case 0x3019:
        func_0228BCEC();
        sub_020d1450(o, 0x301a);
        break;
    case 0x301a:
        if (func_0228BD4C() != 0) {
            if (*(s32 *)(o + 0x28) != 0x20002) {
                f = 1;
            } else {
                f = 0;
            }
            func_02289E34(sub_020cd158(*(s32 *)(o + 0x2c)), f);
            sub_020d1450(o, 0x301b);
        }
        break;
    case 0x301b:
        if (func_02289E98() == 1) {
            sub_020d1450(o, 0x301c);
        }
        break;
    case 0x301c:
        sub_020d1450(o, 0x301d);
        break;
    case 0x301d:
        func_0228BBE0(1, 1);
        func_0228BC7C(sub_020cd158(*(s32 *)(o + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
        sub_0204e848(0, 1);
        func_0228E830(*(s32 *)(o + 0x28));
        sub_020d1450(o, 0x3002);
        break;
    }
}
