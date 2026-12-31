#include "types.h"
#include "arm9_d.h"

extern u8 *func_arm9_02082478(s32);
extern u16 *sub_0204FBDC(u8);
extern void sub_0207ac54(u16);
extern void sub_0203d174(s32);
extern s32 sub_020438b4(s16);
extern s32 sub_0203c984(s32, s32, s32, s32, s32, s32, s32, u16);
extern u16 sub_0207a944(s32, s32, s32, u16, u16);
extern void sub_0207c034(u16, s16, s32);
extern void sub_0207D260(u16, u16);
extern void sub_0207d320(u16, u16);
extern s32 g_arm9_021699F0;

void func_arm9_0204367C(u8 *o)
{
    u8 *e = func_arm9_02082478(g_arm9_021699F0);
    u8 *t = (u8 *)sub_0204FBDC(o[0x32]);
    u16 v;

    if (*(s32 *)(e + 0x38) != 0) {
        sub_0207ac54(*(u16 *)(e + 0x32));
        sub_0203d174(*(s32 *)(e + 0x38));
        *(u16 *)(e + 0x32) = 0xffff;
        *(s32 *)(e + 0x38) = 0;
    }
    v = *(u16 *)(o + 0x28);
    if (v != 0xffff) {
        *(s32 *)(e + 0x38) = sub_0203c984(sub_020438b4((s16)v), (*(s16 *)(t + 0xe) + 3) * 8 - 8, *(s16 *)(t + 0x10) * 8, 0xd, 1, 0, 1, 0);
        *(u16 *)(e + 0x32) = sub_0207a944(0x15b, (*(s16 *)(t + 0xe) + 2) * 8 - 8, *(s16 *)(t + 0x10) * 8 - 2, 0xb, 0);
        sub_0207c034(*(u16 *)(e + 0x32), 2, -1);
        sub_0207D260(*(u16 *)(e + 0x32), 0);
        sub_0207d320(*(u16 *)(e + 0x32), 0x7e);
    }
}
