#include "types.h"

extern u8 *data_02253B68;
extern s32 sub_02006b84(void);
extern void sub_02006b98(s32);
extern void sub_020075bc(void *, void *, s32);

s32 func_ov03_02246E8C(s32 a)
{
    u16 buf[7];
    u8 *p;
    u32 mask;
    s32 r;

    r = sub_02006b84();
    mask = (u16)(1 << a);
    p = data_02253B68;
    if ((*(u16 *)(p + 2) & mask) == 0) {
        sub_02006b98(r);
        return 0;
    }
    sub_020075bc(data_02253B68, buf, 0xe);
    sub_02006b98(r);
    if (buf[2] & mask) {
        return 2;
    }
    if (buf[3] & mask) {
        return 3;
    }
    if (buf[4] & mask) {
        return 4;
    }
    if (buf[5] & mask) {
        return 5;
    }
    if (buf[6] & mask) {
        return 6;
    }
    return 1;
}
