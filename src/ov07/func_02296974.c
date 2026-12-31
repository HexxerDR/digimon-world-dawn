#include "types.h"
#include "ov07_u.h"

void func_0204FE74(u8, s32, s16, s32, s32, s32);
void func_0204FF40(u8);
s32 func_0203D800(s16);
void sub_02051724(u8, s32, s16, s32, s32, s32, s32, s32, u16);

void func_ov07_02296974(s16 a0, u8 a1, s32 a2, s16 a3, u16 a4, s32 a5, u16 a6)
{
    func_0204FE74(a1, a2, a3, 8, 2, 0);
    if (a0 == 0xff) {
        func_0204FF40(a1);
        return;
    }
    sub_02051724(a1, a2, a3, 8, 2, func_0203D800(a0), a4 + 0x10001, 2, a6 | 0x80);
}
