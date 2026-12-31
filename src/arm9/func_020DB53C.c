#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020110c0(void);
extern u32 sub_020db6a4(u8 *, s32);
extern u8 g_arm9_020DB5D8[];

u16 func_arm9_020DB53C(u16 a)
{
    s32 m = sub_020110c0();
    if (m == 0x8000) {
        sub_020da2f8(3);
        sub_020da294(9);
        return 3;
    }
    if (m == 0) {
        sub_020da2f8(0x16);
        sub_020da294(9);
        return 0x18;
    }
    while (!(m & (1 << (a - 1)))) {
        a = a + 1;
        if (a > 0x10) {
            return 0x18;
        }
    }
    return sub_020db6a4(g_arm9_020DB5D8, a);
}
