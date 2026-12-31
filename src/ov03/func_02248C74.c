#include "types.h"

extern s32 data_02253B88[];
extern u8 data_02248C2C[];

void sub_02248dd8(s32);
void sub_02248db8(void);
s32 sub_020134bc(u8 *, s32, u8 *);

s32 func_ov03_02248C74(void) {
    s32 r;
    u8 *base;
    s32 (*fn)(u8 *, u8 *);

    sub_02248dd8(3);
    base = (u8 *)data_02253B88[0];
    fn = *(s32 (**)(u8 *, u8 *))(base + 0x1000 + 0x3ac);
    r = fn(base + 0x13c0, base);
    base = (u8 *)data_02253B88[0];
    r = sub_020134bc(data_02248C2C, r, base + 0x13c0);
    if (r == 2) {
        return 1;
    }
    sub_02248db8();
    sub_02248dd8(9);
    return 0;
}
