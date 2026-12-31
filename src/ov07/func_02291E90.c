#include "types.h"
#include "ov07_u.h"

s32 func_0203D800(s16);
void func_0203DB84(s16, s32);
void func_0202C1A8(s32, s32, s32, s32, s32, u16);

void func_ov07_02291E90(u8 *p)
{
    s32 v = func_0203D800(*(s16 *)(p + 0x28));
    func_0203DB84(0, v);
    func_0202C1A8(0x61, 1, 8, 0xb, 0xd, 4);
}
