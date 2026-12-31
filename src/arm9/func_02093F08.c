#include "types.h"

u32 sub_02093b38(void);
u32 sub_02095ecc(void);
s32 sub_02006b84(void);
u32 sub_02095df8(void);
void sub_02093b4c(s32);
void sub_02006b98(s32);
u32 sub_02094d90(void);
u32 sub_020955a0(void);
u32 sub_02096344(void);
u32 sub_02095130(void);
u32 sub_020939e0(void);
void sub_02093a80(void);

s32 func_arm9_02093F08(void)
{
    u32 st;
    s32 p;

    st = sub_02093b38();
    if (st == 1) {
        st = sub_02095ecc();
    } else if (st < 7) {
        p = sub_02006b84();
        st = sub_02095df8();
        sub_02093b4c(st);
        sub_02006b98(p);
    } else if (st < 9) {
        st = sub_02094d90();
    } else if (st < 0xa) {
        st = sub_020955a0();
    } else if (st < 0x10) {
        st = sub_02096344();
    } else if (st == 0x11) {
        st = sub_02095130();
    }
    sub_02093b4c(st);
    if (st == 0x10) {
        p = sub_020939e0();
        sub_02093a80();
        return p;
    }
    if (st != 0x12) {
        return 0;
    }
    sub_02093a80();
    return -1;
}
