#include "types.h"
#include "arm9_j.h"

extern u16 g_arm9_0214C324;

void sub_0203D43C(void);
void sub_0203D390(s32);

void func_arm9_0203D354(s32 a)
{
    if ((g_arm9_0214C324 & 0x40) == 0) {
        sub_0203D43C();
        g_arm9_0214C324 = g_arm9_0214C324 | 0x40;
    }
    sub_0203D390(a);
}
