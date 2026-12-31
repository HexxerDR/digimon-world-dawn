#include "types.h"
#include "arm9_lib9.h"

extern void sub_020811ac(s32);
extern void sub_02081a34(void);
extern void sub_02082320(void (*)(void), s32);
extern s32 data_02126F94[];

void func_arm9_02081C98(s32 a)
{
    data_02126F94[1] = a;
    sub_020811ac(a);
    sub_02082320(sub_02081a34, 0xF00A);
}
