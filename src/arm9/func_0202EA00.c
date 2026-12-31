#include "types.h"
extern s32 func_arm9_0202EAFC(s32);

extern u8 data_02139FC8[];
extern void sub_0204bfa4(s32);
extern void func_arm9_0202BD2C(s32 a, u8 *b);

void func_arm9_0202EA00(s32 a)
{
    if (a >= 0x296 && a <= 0x5b5 && func_arm9_0202EAFC(a) == 0) {
        sub_0204bfa4(0xb5);
    }
    if ((a >= 0xcb2 && a <= 0xcc6) || (a >= 0xcc7 && a <= 0xcdb)) {
        if (func_arm9_0202EAFC(a + 0x3f) != 0) {
            return;
        }
    }
    func_arm9_0202BD2C(a, data_02139FC8);
}

