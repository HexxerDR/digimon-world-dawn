#include "types.h"

extern u8 data_020947D4[];

s32 sub_02083c74(void);
s32 sub_02093bb0(s32);
void sub_02095504(s32);
s32 sub_02084650(s32 *, void *);
void sub_02093b0c(s32);

s32 func_arm9_02095ECC(void)
{
    s32 r4;
    u32 base;
    s32 buf[4];
    s32 r;

    r4 = sub_02083c74();
    base = sub_02093bb0(0x10);
    switch (r4) {
    case 1:
        buf[0] = *(u8 *)(base + 0xd0a);
        buf[1] = 0;
        buf[2] = 0;
        buf[3] = 0;
        sub_02095504(0);
        r = sub_02084650(buf, data_020947D4);
        if (r == 1 || r >= 4) {
            sub_02093b0c(1);
            return 0x11;
        }
        break;
    default:
        return 1;
    }
    return 2;
}

