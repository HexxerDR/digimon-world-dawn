#include "types.h"
extern u8 data_027e0000[];

void sub_02080B84(void);

void func_arm9_020EE53C(void)
{
    u8 *base;

    sub_02080B84();
    base = (u8 *)data_027e0000;
    base = base + 0x3000;
    *(u32 *)(base + 0xFF8) |= 1;
}
