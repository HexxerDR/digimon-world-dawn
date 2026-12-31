#include "types.h"
#include "arm9_d.h"

extern void func_0228BCEC(void);
extern void sub_020d1450(u8 *, s32);
extern s32 func_0228BD4C(void);
extern u32 sub_02080aac(void);
extern void func_02292DE8(s32);
extern s32 sub_020cd158(s32);
extern s32 func_02292E38(void);
extern void func_0228BBE0(s32, s32);
extern void func_0228BC7C(s32, u8 *, u8 *);
extern void sub_0204e848(s32, s32);
extern void func_0228E830(s32);
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021393DC[];

void func_arm9_020D2488(u8 *o)
{
    switch (*(s32 *)(o + 0x1c)) {
    case 0x3014:
        func_0228BCEC();
        sub_020d1450(o, 0x3015);
        break;
    case 0x3015:
        if (func_0228BD4C() != 0) {
            if ((sub_02080aac() & 0x2000) != 0) {
                func_02292DE8(0);
            } else {
                func_02292DE8(sub_020cd158(*(s32 *)(o + 0x2c)));
            }
            sub_020d1450(o, 0x3016);
        }
        break;
    case 0x3016:
        if (func_02292E38() == 1) {
            sub_020d1450(o, 0x3017);
        }
        break;
    case 0x3017:
        sub_020d1450(o, 0x3018);
        break;
    case 0x3018:
        func_0228BBE0(1, 1);
        func_0228BC7C(sub_020cd158(*(s32 *)(o + 0x2c)), g_arm9_02135A50, g_arm9_021393DC);
        sub_0204e848(0, 1);
        func_0228E830(*(s32 *)(o + 0x28));
        sub_020d1450(o, 0x3002);
        break;
    }
}
