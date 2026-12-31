#include "types.h"
#include "ov15_l.h"

s32 sub_02082478(s32);
u32 sub_02080abc(void);
void sub_0204bfa4(s32);
u8 sub_0202b8b0(s32);

extern u32 data_022A57A0;

void func_ov15_022A5638(s32 a, s32 b, s32 c) {
    u8 *p;
    u32 f;
    p = (u8 *)sub_02082478(data_022A57A0);
    f = sub_02080abc();
    if ((f & 2) != 0 && (*(u16 *)(p + 0x2c) & 8) == 0) {
        sub_0204bfa4(3);
        p[0x3c] = 0;
        return;
    }
    p[0x3c] = sub_0202b8b0(c);
}
