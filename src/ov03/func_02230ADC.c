#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u16 a;
    u16 b;
} S_02230ADC;

extern u32 *sub_0224a620(s32, s32);
extern void sub_0224a9d0(s32, s32, s32);
extern void sub_0224a358(s32, s32, s32);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern u8 *data_02253A3C;
extern S_02230ADC data_0224F954[];

void func_ov03_02230ADC(void)
{
    s32 v;
    s32 r4;
    u32 *q;
    v = (s8)data_02253A3C[0x121] - 0x2f;
    switch (v) {
    case 0:
        r4 = 0x42;
        break;
    case 1:
        r4 = 0x41;
        break;
    case 2:
        r4 = 0x43;
        break;
    case 3:
        r4 = 0x41;
        break;
    case 4:
    case 5:
        r4 = 0x45;
        break;
    default:
        r4 = 0x40;
        break;
    }
    q = sub_0224a620(*(s32 *)(data_02253A3C + 0x114), 0);
    sub_0224a9d0(0, r4, (s32)q);
    sub_0224a358(*(s32 *)(data_02253A3C + 0x114), -1, 2);
    sub_0224a3cc(*(s32 *)(data_02253A3C + 0x114), -1,
                 data_0224F954[(s8)data_02253A3C[0x121]].a,
                 data_0224F954[(s8)data_02253A3C[0x121]].b);
}
