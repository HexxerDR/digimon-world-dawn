#include "types.h"

extern s32 sub_020588e8(void);
extern s32 func_arm9_02032AE4(void);
extern void sub_02058898(s32, s32, s32, s32);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_0203e8ec(s32, s16);
extern void sub_0203e950(u8);
extern void func_arm9_0203EC50(void *);

void func_arm9_02047D8C(u8 *p)
{
    sub_020588e8();
    sub_02058898(1, 0, 8, func_arm9_02032AE4() + 8);
    sub_02058854();
    sub_020588d4(8, 0);
    sub_0203e8ec(-0x7fee, 0x13);
    sub_0203e8ec(-0x7fe0, 0xe);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
