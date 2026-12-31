#include "types.h"
#include "arm9_d.h"

extern u8 *sub_0208245c(void);
extern void sub_0202a610(s32);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern s32 sub_0204cf44(void);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_022036c8(void);
extern void sub_020664ac(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_020cb990(void);
extern void sub_020cc2bc(void);
extern void sub_020cc370(void);
extern void sub_020cc41c(void);
extern void func_022036F4(void);
extern void func_arm9_022034D0(void);
extern void func_arm9_020823D8(u8 *);
extern void sub_0203ebc4(u8);
extern u8 g_arm9_021F7C24[];

void func_arm9_020CB790(void)
{
    u8 *o = sub_0208245c();
    s32 v = *(s32 *)(o + 0x20);

    if (v > 0) {
        *(s32 *)(o + 0x20) = v - 1;
        return;
    }
    switch (*(s32 *)(o + 0x1c)) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        g_arm9_021F7C24[0] = 0;
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 1:
        if (sub_0204cf44() != 0) {
            return;
        }
        sub_0204c19c();
        sub_0204c1b4();
        sub_022036c8();
        sub_020664ac();
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 3:
        if (*(u16 *)(g_arm9_021F7C24 + 2) == 0) {
            sub_0202a610(6);
            sub_020cb990();
        } else if (*(u16 *)(g_arm9_021F7C24 + 2) == 1) {
            sub_020cc2bc();
        } else if (*(u16 *)(g_arm9_021F7C24 + 2) == 2) {
            sub_020cc370();
        } else if (*(u16 *)(g_arm9_021F7C24 + 2) == 3) {
            sub_020cc41c();
        }
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 4:
        if (g_arm9_021F7C24[0] != 0x40) {
            return;
        }
        sub_0202a610(1);
        sub_0202a610(3);
        sub_0202de40();
        sub_0202de5c();
        func_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 5:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_arm9_022034D0();
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 6:
        func_arm9_020823D8(o);
        g_arm9_021F7C24[0] = 0x80;
        *(u16 *)(g_arm9_021F7C24 + 2) = 0;
        if (o[0x64] == 0xff) {
            return;
        }
        sub_0203ebc4(o[0x64]);
        break;
    }
}
