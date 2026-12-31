#include "types.h"
#include "ov15_l.h"

s32 sub_02082478(s32);
s32 sub_0204fbdc(u8);
u32 sub_02080abc(void);
u8 sub_0202b8b0(s32);
void sub_0207c3c8(s16, u16, u16);

extern u32 data_022A57A0;
extern s8 data_022A5740[];

void func_ov15_022A5540(s32 unused, s32 b, s32 c) {
    u8 *obj;
    u8 *q;
    s8 *e;
    u32 t;
    obj = (u8 *)sub_02082478(data_022A57A0);
    q = (u8 *)sub_0204fbdc(obj[0x35]);
    e = data_022A5740 + (*(u16 *)(obj + 0x2c) << 4);
    t = sub_02080abc();
    if ((t & 2) != 0 && (*(u16 *)(obj + 0x2c) & 8) == 0) {
        obj[0x3c] = *(s8 *)(obj + 0x36) - 1;
    } else {
        obj[0x3c] = sub_0202b8b0(c);
    }
    *(s16 *)(obj + 0x42) = *(s16 *)(obj + 0x42) + ((((*(s16 *)(q + 0xe)) + e[6]) * 8 - *(s16 *)(obj + 0x42)) / 2);
    *(s16 *)(obj + 0x44) = *(s16 *)(obj + 0x44) + ((((*(s16 *)(q + 0x10)) + e[7] + b * 2) * 8 - *(s16 *)(obj + 0x44)) / 2);
    sub_0207c3c8(*(s16 *)(obj + 0x3e), *(u16 *)(obj + 0x42), *(u16 *)(obj + 0x44));
    if (*(s16 *)(obj + 0x40) == -1) {
        return;
    }
    sub_0207c3c8(*(s16 *)(obj + 0x40), (u16)(*(s16 *)(obj + 0x42) + (*(s16 *)(q + 0x12) << 3) - 0xe), *(u16 *)(obj + 0x44));
}
