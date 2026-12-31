#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02062338(s32);

void func_arm9_0204184C(s32 a)
{
    u16 x = func_arm9_02049800(a);
    u16 y = func_arm9_02049800(a);
    u8 *p = func_arm9_02062338(x);
    if (p != 0) {
        *(u16 *)(p + 0x84) = y;
        *(u16 *)(p + 0xcc) = y;
        if (*(u16 *)(p + 0x84) > 3) {
            *(u16 *)(p + 0x84) = 3;
            *(u16 *)(p + 0xcc) = 3;
        }
    }
}
