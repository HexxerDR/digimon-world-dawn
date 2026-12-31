#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_02046280[];
extern void sub_0202e298(s32, s32);
extern u16 g_arm9_0214AFF8[];

void func_arm9_02046200(s32 a)
{
    u8 *p = sub_02082320(g_arm9_02046280, 0x127);
    *(u16 *)(p + 0x68) = 2;
    *(u16 *)(p + 0x6a) = func_arm9_02049800(a);
    *(u16 *)(p + 0x6e) = func_arm9_02049800(a);
    *(u16 *)(p + 0x6c) = func_arm9_02049800(a);
    *(void **)(p + 0x70) = (void *)sub_0202e298;
    sub_0202e298(*(u16 *)(p + 0x6a), *(s16 *)(p + 0x6e));
    g_arm9_0214AFF8[4] |= *(u16 *)(p + 0x68);
}


