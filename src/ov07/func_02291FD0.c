#include "types.h"
#include "ov07_u.h"

void func_0204FE74(u8, s32, s16, s32, s32, s32);
void func_0204FF40(u8);
s32 func_0203D800(s16);
void sub_02051724(u8, s32, s16, s32, s32, s32, s32, s32, u16);

void func_ov07_02291FD0(s32 a0, s16 a1, u8 a2, s32 a3, s16 a4, u16 a5, s32 a6, u16 a7)
{
    func_0204FE74(a2, a3, a4, 8, 2, 0);
    if (a1 == 0xff) {
        func_0204FF40(a2);
        return;
    }
    sub_02051724(a2, a3, a4, 8, 2, func_0203D800(a1), a5 + 0x10001, 2, a7 | 0x80);
}
