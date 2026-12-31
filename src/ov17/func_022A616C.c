#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
void sub_0204f99c(s32);
void sub_0204f208(s32);
void sub_0204f384(s16);
s32 sub_0204b934(u8, u16);
void sub_0203d524(s32);
void sub_0207ac0c(void);
void sub_02061c68(void);
void sub_020604e8(void);
void sub_021fd070(s32);
void sub_021fd194(void);
void sub_0202e450(void);
void sub_020823d8(s32);
extern s32 D_022A7E00[];

void func_ov17_022A616C(void)
{
    s32 r = sub_02082478(D_022A7E00[1]);
    sub_0204f99c(*(s32 *)(r + 0x28));
    sub_0204f99c(*(s32 *)(r + 0x2c));
    sub_0204f99c(*(s32 *)(r + 0x30));
    sub_0204f99c(*(s32 *)(r + 0x34));
    sub_0204f208(1);
    sub_0204f208(0);
    sub_0204f208(5);
    sub_0204f384(*(s16 *)(r + 0x22));
    sub_0203d524(sub_0204b934(3, (u16)*(s32 *)(r + 0x24)));
    sub_0207ac0c();
    sub_02061c68();
    sub_020604e8();
    sub_021fd070(0);
    sub_021fd194();
    sub_0202e450();
    sub_020823d8(r);
    D_022A7E00[1] = 0;
}
