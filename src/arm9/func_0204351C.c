#include "types.h"

extern s32 g_arm9_021699F0;
extern u8 *func_arm9_02082478(s32);
extern u8 *sub_0204fbdc(u8);
extern void sub_0207ac54(s32);
extern s32 sub_0207a944(s32, s32, s32, s32, s32);
extern void sub_0207d260(s32, s32);
extern void sub_0207d320(s32, s32);

void func_arm9_0204351C(u8 *p)
{
    u8 *a = func_arm9_02082478(g_arm9_021699F0);
    u8 *b = sub_0204fbdc(p[0x32]);

    if (*(u16 *)(a + 0x34) != 0xfff) {
        sub_0207ac54(*(u16 *)(a + 0x34));
        *(u16 *)(a + 0x34) = 0xffff;
    }
    if (*(u16 *)(p + 0x2a) == 0xffff) {
        return;
    }
    *(u16 *)(a + 0x34) = sub_0207a944(*(u16 *)(p + 0x2a), (*(s16 *)(b + 0xe) + 1) * 8,
                                      (*(s16 *)(b + 0x10) + 2) * 8, 0xc, 0);
    sub_0207d260(*(u16 *)(a + 0x34), 0);
    sub_0207d320(*(u16 *)(a + 0x34), 0);
}
