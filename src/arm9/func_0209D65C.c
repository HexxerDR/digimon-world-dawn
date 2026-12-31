#include "types.h"

extern s32 sub_0209bb38(void);
extern void sub_0209cd40(void);
extern s32 sub_0209b888(void);
extern s32 sub_020b005c(void);
extern void sub_020b2950(void *, s32, s32);
extern s32 sub_0209cb68(void);
extern void sub_020b286c(void *, s32, void (*)(void), s32);
extern void sub_0209cd20(s32);
extern void sub_0209e71c(void);
extern void sub_0209e594(s32, s32);
extern void sub_0209e604(void);
extern void sub_0209f92c(void);
extern void sub_020a6c9c(s32);
extern void sub_020a86b0(void);
extern void sub_020ab900(void);
extern void sub_0209c828(void);
extern void sub_0209c6c0(void);
extern void sub_0209f7cc(void);
extern void sub_0209f6e8(void);
extern u8 *data_021F50D8;

void func_arm9_0209D65C(void)
{
    if (sub_0209bb38() != 0) {
        sub_0209cd40();
    }
    if (data_021F50D8 == 0) {
        return;
    }
    if (*(s32 *)(data_021F50D8 + 0x24) == 0) {
        return;
    }
    if (sub_0209b888() != 0) {
        return;
    }
    switch (*(s32 *)(data_021F50D8 + 0x24)) {
    case 1:
        switch (sub_020b005c()) {
        case 1:
            sub_020b2950(data_021F50D8 + 0x1c, *(s32 *)(data_021F50D8 + 0xa0), 0);
            if (sub_0209cb68() != 0) {
                return;
            }
            sub_020b286c(data_021F50D8 + 0x1c, 0, sub_0209c828, 0);
            if (sub_0209cb68() != 0) {
                return;
            }
            sub_020b286c(data_021F50D8 + 0x1c, 3, sub_0209c6c0, 0);
            if (sub_0209cb68() != 0) {
                return;
            }
            sub_020b286c(data_021F50D8 + 0x1c, 1, sub_0209f7cc, 0);
            if (sub_0209cb68() != 0) {
                return;
            }
            sub_020b286c(data_021F50D8 + 0x1c, 2, sub_0209f6e8, 0);
            if (sub_0209cb68() != 0) {
                return;
            }
            sub_0209cd20(2);
            sub_0209e71c();
            break;
        case 2:
            sub_0209e594(3, -20110);
            return;
        case 3:
            sub_0209e594(4, -20101);
            return;
        }
        break;
    case 2:
        sub_0209e604();
        break;
    case 3:
    case 4:
        sub_0209f92c();
        sub_020a6c9c(0);
        break;
    case 5:
        sub_020a6c9c(1);
        sub_0209f92c();
        break;
    case 6:
        sub_020a86b0();
        sub_0209f92c();
        if (((volatile u8 *)data_021F50D8)[0x369] == 2 || ((volatile u8 *)data_021F50D8)[0x369] == 3) {
            sub_020a6c9c(1);
        } else if (*(s32 *)data_021F50D8 != 0) {
            sub_020a6c9c(0);
        }
        break;
    }
    if (data_021F50D8[0x36c] != 1) {
        return;
    }
    if (*(s32 *)(data_021F50D8 + 0x364) != 0) {
        sub_020ab900();
        *(s32 *)(data_021F50D8 + 0x364) = 0;
    }
    data_021F50D8[0x36c] = 0;
}
