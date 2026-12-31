#include "types.h"
#include "ov15_l.h"

s32 sub_02082320(void *, s32);
s32 sub_020824b8(void);
void sub_0203e950(u8);
void func_ov15_022A4F5C(void);
void func_ov15_022A54F8(void);

extern u32 data_022A57A0;
extern s8 data_022A5740[];

void func_ov15_022A4EB4(u8 a, s32 idx, s32 x, s32 y) {
    u8 *p;
    s8 *e;
    if (data_022A57A0 != 0) {
        return;
    }
    e = data_022A5740 + (idx << 4);
    p = (u8 *)sub_02082320((void *)func_ov15_022A4F5C, 0x107);
    *(void **)(p + 0x10) = (void *)func_ov15_022A54F8;
    data_022A57A0 = sub_020824b8();
    if (x == -1) {
        x = e[0];
    }
    if (y == -1) {
        y = e[1];
    }
    *(u32 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x28) = x;
    *(u16 *)(p + 0x2a) = y;
    *(u16 *)(p + 0x2c) = idx;
    p[0x32] = a;
    if (a != 0xff) {
        sub_0203e950(a);
    }
}
