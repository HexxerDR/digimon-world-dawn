#include "types.h"
#include "arm9_d.h"

extern u8 *sub_02082478(s32);
extern s32 sub_020824b8(s32);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern void sub_0204c8ac(s32, s32, s32);
extern void sub_0206dfe0(s32, s32, s32);
extern u8 *sub_02032BA4(s32 a);
extern s32 g_arm9_02170ED8[];

void func_arm9_0205EA80(s32 a, s32 b, s32 c)
{
    u32 ch;
    u8 *o;

    o = sub_02082478(g_arm9_02170ED8[0]);
    sub_020824b8(c);
    ch = 0;
    sub_0208118c();
    sub_0208119c();
    if (a != -1 && *(s16 *)(o + 0x52) != a) {
        *(s16 *)(o + 0x52) = a;
        ch = 1;
    }
    if (ch != 1) {
        return;
    }
    sub_0204c8ac(0x37, 5, 0);
    sub_0204c8ac(*(s16 *)(o + 0x52) + 0x37, 1, 8);
    switch (*(s16 *)(o + 0x52)) {
    case 0:
        sub_0206dfe0(0, *(u16 *)(*(s32 *)(o + 0x34) + 0x22), *(s32 *)(*(s32 *)(o + 0x34) + 0x2c));
        break;
    case 1:
        sub_0206dfe0(0, *(u16 *)(*(s32 *)(o + 0x34) + 0x24), *(s32 *)(*(s32 *)(o + 0x34) + 0x30));
        break;
    case 2:
        sub_0206dfe0(0, *(u16 *)(*(s32 *)(o + 0x34) + 0x26), *(s32 *)(*(s32 *)(o + 0x34) + 0x34));
        break;
    case 3:
        sub_0206dfe0(0, *(u16 *)(*(s32 *)(o + 0x34) + 0x28), *(s32 *)(*(s32 *)(o + 0x34) + 0x38));
        break;
    case 4:
        sub_0206dfe0(0, *(u8 *)(sub_02032BA4(*(s32 *)(*(s32 *)(o + 0x34) + 4)) + 0x2c), -1);
        break;
    }
}
