#include "types.h"
#include "arm9_aa.h"

extern void func_0228BCEC(void);
extern void sub_0204F25C(s32 a);
extern void sub_020d1450(u8 *, s32);
extern s32 func_0228BD4C(void);
extern void func_0228F164(u8 *, u8 *);
extern s32 func_0228F1E4(void);
extern void sub_0204ef08(s32, s32, s32);
extern void func_0228BBE0(s32, s32);
extern s32 sub_020cd158(s32);
extern void func_0228BC7C(s32, u8 *, u8 *);
extern void sub_0204e848(s32, s32);
extern void func_0228E830(s32);
extern void func_0228CB04(void);
extern u8 g_arm9_021391FC[];
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021393DC[];

void func_arm9_020D2184(u8 *o)
{
    switch (*(s32 *)(o + 0x1c)) {
    case 0x3008:
        func_0228BCEC();
        sub_0204F25C(2);
        sub_020d1450(o, 0x3009);
        return;
    case 0x3009:
        if (func_0228BD4C() != 0) {
            func_0228F164(g_arm9_021391FC + *(s32 *)(o + 0x2c) * 0x78, g_arm9_02135A50);
            sub_020d1450(o, 0x300a);
        }
        return;
    case 0x300a:
        if (func_0228F1E4() != 0) {
            sub_020d1450(o, 0x300b);
        }
        return;
    case 0x300b:
        sub_020d1450(o, 0x300c);
        return;
    case 0x300c:
        sub_0204ef08(2, -1, 0xf);
        func_0228BBE0(1, 1);
        func_0228BC7C(sub_020cd158(*(s32 *)(o + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
        sub_0204e848(0, 1);
        func_0228E830(*(s32 *)(o + 0x28));
        func_0228CB04();
        sub_020d1450(o, 0x3002);
        break;
        return;
    }
}
