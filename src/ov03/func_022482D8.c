#include "types.h"

extern s32 sub_020110c0(void);
extern void sub_02248db8(s32);
extern void sub_02248dd8(s32);
extern s32 sub_022481d4(void *, s32);
extern u8 data_022481FC[];

u16 func_ov03_022482D8(u16 p)
{
    s32 r;

    r = sub_020110c0();
    if (r == 0x8000) {
        sub_02248db8(3);
        sub_02248dd8(9);
        return 3;
    }
    if (r == 0) {
        sub_02248db8(0x16);
        sub_02248dd8(9);
        return 0x18;
    }
    if (((1 << (p - 1)) & r) == 0) {
        do {
            p = (u16)(p + 1);
            if (p > 0x10) {
                return 0x18;
            }
        } while (((1 << (p - 1)) & r) == 0);
    }
    return (u16)sub_022481d4(data_022481FC, p);
}
