#include "types.h"
#include "ov13_m.h"

u8 *sub_0208245c(void);
void sub_0201a154(u16 *, s32, s32);
void sub_020cc888(u16 *, s32);
void sub_020cb754(s32);
s32 sub_020cb970(void);
void sub_020823d8(u8 *);

void func_ov13_022A9EF4(void)
{
    u8 *p = sub_0208245c();
    s32 st;
    s32 t;
    u16 buf[8];

    t = *(s32 *)(p + 0x20);
    if (t > 0) {
        *(s32 *)(p + 0x20) = t - 1;
        return;
    }
    st = *(s32 *)(p + 0x1c);
    switch (st) {
    case 0:
        sub_0201a154(buf, 0xFFFF, 0xe);
        buf[0] = *(u16 *)(p + 0x2c);
        sub_020cc888(buf, 0);
        if (*(u16 *)(p + 0x2c) <= 0x55) {
            sub_020cb754(3);
        } else {
            sub_020cb754(2);
        }
        *(s32 *)(p + 0x1c) = 500;
        break;
    case 500:
        if (sub_020cb970() != 0) {
            *(s32 *)(p + 0x1c) = 0x2710;
        }
        break;
    case 0x2710:
        sub_020823d8(p);
        break;
    }
}
