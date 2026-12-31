#include "types.h"
#include "arm9_d.h"

extern void sub_0202de40(void);
extern void sub_0202eb88(s32);
extern void sub_0204a3fc(s32, void *);
extern s16 sub_0204b184(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern s32 sub_020cf91c(s32, s32);
extern void sub_0207d47c(void);
extern void sub_020cc960(s32, s32, s32);
extern void sub_0202e268(s32, s32);
extern u8 g_arm9_0212FB80[];

void func_arm9_020E6E84(u8 *o)
{
    u8 b[24];
    u8 a[24];

    *(s32 *)(o + 0x1c) = 0;
    sub_0202de40();
    sub_0202eb88(0x11);
    sub_0204a3fc(0x110, a);
    *(s16 *)(o + 0x24) = sub_0204b184(a, 2, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
    sub_0204a3fc(0x111, b);
    *(s16 *)(o + 0x26) = sub_0204b184(b, 3, 0xffff, 6, 0, 0, 0x20, 6, 0, 0);
    *(s32 *)(o + 0x28) = -1;
    *(s32 *)(o + 0x28) = sub_020cf314(g_arm9_0212FB80, 0xe, 0, 0);
    if (sub_020cf91c(*(s32 *)(o + 0x28), 0) >= 0) {
        sub_0207d47c();
    }
    sub_020cc960(1, 0, 4);
    sub_0202e268(0, 0x32);
}
