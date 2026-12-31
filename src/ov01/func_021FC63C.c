#include "types.h"
#include "ov01_w.h"
extern void func_ov01_021FDB20(void);
extern void func_ov01_021FE0DC(void);

extern u8 DAT_0221A950[];
extern s16 DAT_022074C0[];

void sub_021fc2a8(void);
u8 *sub_02082320(u32, u32);
s16 sub_0204b8e4(u8 a, u32 b);
s16 sub_0204b90c(u8 a, u32 b);
void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
void sub_0207a7f0(s32, s32, s32, s32, s32, s32);

void func_ov01_021FC63C(s32 param_1, s32 param_2)
{
    u8 *p;

    sub_021fc2a8();
    if (param_1 != -1) {
        p = sub_02082320((u32)func_ov01_021FDB20, 0x122);
        *(u32 *)(p + 0x10) = 0;
        *(s16 *)(DAT_0221A950 + 2) = param_1;
        if (param_1 == 0) {
            *(s16 *)(DAT_0221A950 + 2) = 0x300;
        }
        DAT_022074C0[0] = sub_0204b8e4(4, *(s16 *)(DAT_0221A950 + 2));
        sub_0207a6a4(0, 0x130, 0xc0, 0xf, 0, 0x80);
        sub_0207a6a4(2, 0x130, 0xc0, 0xf, 0, 0x81);
        sub_0207a6a4(4, 0x130, 0xc0, 0xf, 0, 0x82);
    }
    if (param_2 != -1) {
        p = sub_02082320((u32)func_ov01_021FE0DC, 0x122);
        *(u32 *)(p + 0x10) = 0;
        *(s16 *)(DAT_0221A950 + 4) = param_2;
        if (param_2 == 0) {
            *(s16 *)(DAT_0221A950 + 4) = 0x300;
        }
        DAT_022074C0[1] = sub_0204b90c(4, *(s16 *)(DAT_0221A950 + 4));
        sub_0207a7f0(0, 0x130, 0xc0, 0xf, 0, 0x80);
        sub_0207a7f0(2, 0x130, 0xc0, 0xf, 0, 0x81);
        sub_0207a7f0(4, 0x130, 0xc0, 0xf, 0, 0x82);
    }
}
