#include "types.h"
#include "arm9_bb.h"

extern u8 *sub_0208245c(void);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern s32 sub_0204cf44(void);
extern void sub_022036c8(void);
extern void sub_020664ac(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_02039204(void);
extern s32 sub_02039210(void);
extern void sub_0203e50c(void);
extern void sub_022036f4(void);
extern void sub_0203e548(void);
extern void func_arm9_022034D0(void);
extern void sub_0203e8ec(s32, s16);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02045A94(void)
{
    u8 *o = sub_0208245c();

    if (*(s32 *)(o + 0x20) > 0) {
        *(s32 *)(o + 0x20) = *(s32 *)(o + 0x20) - 1;
        return;
    }
    switch (*(s32 *)(o + 0x1c)) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 1:
        if (sub_0204cf44() != 0) {
            return;
        }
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
        sub_02039204();
        *(s32 *)(o + 0x1c) = 300;
        break;
    case 300:
        if (sub_02039210() == 0) {
            *(s32 *)(o + 0x1c) = 10000;
        }
        break;
    case 10000:
        sub_0203e50c();
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 10001:
        sub_022036f4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        break;
    case 10002:
        if (sub_0204cf44() != 0) {
            return;
        }
        sub_0203e548();
        func_arm9_022034D0();
        sub_0203e8ec(0xffff8012, 1);
        func_arm9_020823D8(o);
        break;
    }
}
