#include "types.h"
#include "ov15_l.h"

s32 sub_02082478(s32);
void sub_0203e950(u8);
void sub_02049a70(void);

extern u32 data_022A57A0;

void func_ov15_022A56DC(u8 a, s32 b, s32 c, s32 d) {
    u8 *p;
    if (data_022A57A0 == 0) {
        return;
    }
    p = (u8 *)sub_02082478(data_022A57A0);
    *(u32 *)(p + 0x1c) = 500;
    *(u16 *)(p + 0x24) = b;
    *(u16 *)(p + 0x26) = c;
    *(u16 *)(p + 0x2e) = d;
    p[0x32] = a;
    if (a != 0xff) {
        sub_0203e950(a);
    }
    if (b == 5) {
        sub_02049a70();
    }
}
