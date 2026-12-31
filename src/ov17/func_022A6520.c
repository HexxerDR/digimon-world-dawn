#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
s32 sub_020306dc(s16);
void sub_021fc7d0(u16, s16, s16, u16, s32, s32, s32, s32, s32);
void sub_021fd8f4(s32, s32, s32);
void sub_021fec18(s32, s32, s32);
void sub_021fdaa0(s32, s32, s32);
extern s32 D_022A7E00[];
extern u8 D_022A7C8C[];

void func_ov17_022A6520(s32 a, s32 c, s32 b)
{
    u8 *p; s32 v;
    sub_02082478(D_022A7E00[1]);
    p = D_022A7C8C + a * 0x18;
    v = sub_020306dc(((s16 *)p)[b * 4]);
    sub_021fc7d0((u16)v, *(s16 *)(p + b * 8 + 4), *(s16 *)(p + b * 8 + 6), (u16)(b + 3), b, 0, 0, 0, 0);
    sub_021fd8f4(b, 0x10, 0);
    if (c != 0) {
        sub_021fec18(b, 2, 0);
        sub_021fdaa0(b, 0, 0);
        return;
    }
    sub_021fec18(b, 3, 0);
    sub_021fdaa0(b, 1, 0);
}
