#include "types.h"

s32 sub_020065c8(void);
unsigned long long sub_02006490(void);
u32 sub_02028cd8(unsigned long long, unsigned long long);
void sub_02019ad4(void *, void *, s32, s32);
extern u8 g_arm9_0212B3C4[];
extern u8 g_arm9_0212B3E4[];

/* newer-version template: current_time-style tick read (OS_GetTick shape); result is the callee's return */
s32 func_arm9_020B1C18(void)
{
    if (sub_020065c8() != 1) {
        sub_02019ad4(g_arm9_0212B3C4, g_arm9_0212B3E4, 0, 0x109);
    }
    return sub_02028cd8(sub_02006490() << 6, 0x82ea);
}
