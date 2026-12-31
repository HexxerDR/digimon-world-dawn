#include "types.h"

s32 sub_02093bb0(s32);
s32 sub_02083c74(void);
void sub_02095c5c(s32);
void sub_0208429c(void);
void sub_02083f04(void);
void sub_02083ca8(void);
void sub_02093b0c(s32);

s32 func_arm9_020955A0(void)
{
    u8 *p;
    u8 *q;
    u32 r5;

    p = (u8 *)sub_02093bb0(0x10);
    r5 = 9;
    switch (sub_02083c74()) {
    case 3:
        r5 = p[0xd0e];
        if ((((u32)p[0xd0c] << 24) >> 30) == 1) {
            q = p + (p[0xd13] << 2);
            q[0x444] = 0;
            r5 = 7;
            break;
        }
        if (r5 >= 3 && r5 <= 5) {
            sub_02095c5c(r5);
        }
        break;
    case 6:
        sub_0208429c();
        break;
    case 9:
        sub_02083f04();
        break;
    case 12:
        sub_02083ca8();
        sub_02093b0c(4);
        r5 = 0x11;
        break;
    case 11:
        sub_02093b0c(0);
        r5 = 0x11;
        break;
    }
    return r5;
}
