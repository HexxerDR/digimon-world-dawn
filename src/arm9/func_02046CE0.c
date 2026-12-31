#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_02046D28[];
extern s32 func_arm9_0203E908(s32);

void func_arm9_02046CE0(u8 *a)
{
    u8 *p = sub_02082320(g_arm9_02046D28, 0x107);
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x68) = func_arm9_0203E908(-0x7fed);
    func_arm9_0203EC50(a);
}
