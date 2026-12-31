#include "types.h"
#include "ov15_l.h"

s32 sub_0208245c(void);
void sub_0203e8ec(s32, s16);
void func_022036C8(void);
void sub_020664ac(void);
void sub_0207ac30(void);
void sub_02061c88(void);
void sub_02060524(void);
void func_02200C94(void);
void sub_0202de5c(void);
void sub_0204c158(void);
void sub_0202eb88(s32);
void sub_0204e848(s32, s32);
void sub_0204ef08(s32, s32, s32);
void sub_0204cd00(s32, s32, u16, s16, s16);
void sub_020d3598(s32, s32, s32, s32);
s32 sub_020d3618(void);
void sub_020823d8(u8 *);

void func_ov15_022A4D20(void) {
    u8 *p;
    s32 v;
    p = (u8 *)sub_0208245c();
    if (*(s32 *)(p + 0x20) > 0) {
        *(s32 *)(p + 0x20) = *(s32 *)(p + 0x20) - 1;
        return;
    }
    v = *(s32 *)(p + 0x1c);
    switch (v) {
    case 0:
        sub_0203e8ec(0xffff800d, *(s16 *)(p + 0x26));
        func_022036C8();
        sub_020664ac();
        sub_0207ac30();
        sub_02061c88();
        sub_02060524();
        func_02200C94();
        *(s32 *)(p + 0x1c) = *(s32 *)(p + 0x1c) + 1;
        return;
    case 1:
        sub_0202de5c();
        sub_0204c158();
        sub_0202eb88(2);
        sub_0204e848(0, 1);
        sub_0204ef08(2, -1, 0xf);
        sub_0204cd00(0, 0x100, 0, 0, 0x20);
        sub_0204cd00(0x900, 0x100, 0, 0, 0x20);
        *(s32 *)(p + 0x1c) = 500;
        return;
    case 500:
        sub_020d3598(1, 0, 0, -1);
        *(s32 *)(p + 0x1c) = *(s32 *)(p + 0x1c) + 1;
        return;
    case 501:
        if (sub_020d3618() == 1) {
            *(s32 *)(p + 0x1c) = 0x2710;
        }
        return;
    case 0x2710:
        sub_020823d8(p);
        return;
    default:
        return;
    }
}
