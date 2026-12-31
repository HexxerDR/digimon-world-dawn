#include "types.h"
#include "ov03_hb.h"

typedef volatile u16 vu16;

extern s32 sub_0224bb24(s32, s32);
extern void sub_02233a88(s32 *, s32);
extern u8 sub_02243e80(u8 *);
extern void sub_02239fbc(void);
extern void sub_0222fff0(void);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fc68(s32);
extern void sub_02239f10(void);
extern void sub_02239d8c(void);
extern s32 sub_0224b334(s32, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern void sub_02239298(void);
extern void sub_02238d8c(void);
extern void sub_02233b00(void *);
extern u8 *data_02253AD4;
extern u16 data_02253AD0;
extern u8 data_02253ACC;
extern u8 data_02238DE0[];
extern u8 data_02239D30[];

void func_ov03_0223A11C(void)
{
    s32 x;
    data_02253AD4 = (u8 *)sub_0224bb24(0x5c, 4);
    sub_02233a88(&x, 0);
    if (x == 0) {
        data_02253ACC = 0;
        data_02253AD0 = 0;
    }
    data_02253AD4[0x51] = sub_02243e80(data_02253AD4);
    sub_02239fbc();
    sub_0222fff0();
    sub_0222f9dc(0x34, -1, 0);
    sub_0222fc68(2);
    sub_02239f10();
    sub_02239d8c();
    *(s32 *)(data_02253AD4 + 0xc) = sub_0224b334(0, 0);
    *(s32 *)(data_02253AD4 + 0x3c) = sub_0224cd08(1, data_02238DE0, 0, 0x6e);
    sub_02239298();
    sub_02238d8c();
    sub_02233b00(data_02239D30);
}
