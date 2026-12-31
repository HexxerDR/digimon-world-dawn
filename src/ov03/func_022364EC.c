#include "types.h"
extern void func_ov03_022362F4(void);

typedef struct { u16 lo : 10; u16 f : 2; u16 hi : 4; } HW;
extern u16 data_0224FC70[];
extern u8 data_0224FCBC[];
extern u8 data_0224FCC0[];
extern u8 data_0224FCBE[];
extern u8 data_0224FCC2[];
extern u8 data_02253A90;
extern u8 data_02253A8C;
extern s32 *data_02253A98;
extern void sub_02236350(void);
extern void sub_02230010(s32);
extern void sub_02244ec8(s32);
extern void sub_0222f9dc(s32, s32, s32);
extern s32 sub_0224a998(s32, s32);
extern void sub_0222fda0(s32, s32, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_022364EC(void)
{
    u32 *p;
    u32 w;
    s32 k;
    s32 r;

    data_02253A90 = 0;
    sub_02236350();
    sub_02230010(0x10);
    sub_02244ec8(3);
    sub_0222f9dc(0x39, -1, 0);
    r = sub_0224a998(0, 0x5b);
    data_02253A98 = (s32 *)r;
    p = (u32 *)r;
    w = *p;
    *p = (w & 0xfe00ff00) | (data_0224FC70[1] & 0xff) | ((data_0224FC70[0] & 0x1ff) << 16);
    ((HW *)((u8 *)data_02253A98 + 4))->f = 3;
    k = data_02253A8C << 3;
    sub_0222fda0(*(u16 *)(data_0224FCBC + k), *(u16 *)(data_0224FCC0 + k),
                 *(u16 *)(data_0224FCBE + k), *(u16 *)(data_0224FCC2 + k));
    sub_02233b00((void *)func_ov03_022362F4);
}
