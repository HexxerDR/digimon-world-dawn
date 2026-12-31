#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
void sub_0204b99c(u8, u16);
void sub_0204f99c(s32);
void sub_0204f25c(s32);
void sub_0204f384(s16);
void sub_021fd070(s32);
void sub_021fd194(void);
void sub_020823d8(s32);
s32 sub_0202a610(s32);
void sub_0203d524(s32);
extern s32 D_022A7E00[];

void func_ov17_022A5AEC(void)
{
    s32 r;
    if (D_022A7E00[0] == 0) {
        return;
    }
    r = sub_02082478(D_022A7E00[0]);
    sub_0204b99c(3, (u16)*(s32 *)(r + 0x28));
    sub_0204f99c(*(s32 *)(r + 0x2c));
    sub_0204f99c(*(s32 *)(r + 0x30));
    sub_0204f99c(*(s32 *)(r + 0x34));
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(0);
    sub_0204f384(*(s16 *)(r + 0x38));
    sub_021fd070(0);
    sub_021fd194();
    sub_020823d8(r);
    sub_0203d524(sub_0202a610(1));
    D_022A7E00[0] = 0;
}
