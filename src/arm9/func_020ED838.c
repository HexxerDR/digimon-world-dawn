#include "types.h"
extern u32 func_arm9_02030C20(s32);
extern void sub_020cd744(s32);
extern void sub_020309b4(s32);
extern s32 sub_02033b88(s32, s16);
extern void sub_0202e700(s32);
extern s32 sub_02030d14(s32);
extern s32 sub_02030d14_r(void);
extern void func_arm9_02030BB0(u32, s32);
void func_arm9_020ED838(s32 o)
{
    s32 *p = *(s32 **)(o + 0x44);
    u32 f = func_arm9_02030C20((s32)p);
    sub_020cd744(p[0]);
    sub_020309b4(p[0]);
    if ((f & 0x16) == 0) sub_02033b88(p[1], 100);
    if ((f & 6) != 0) {
        sub_0202e700(2);
        sub_02030d14_r();
        func_arm9_02030BB0(0, 4);
        return;
    }
    sub_02030d14(p[0]);
}
