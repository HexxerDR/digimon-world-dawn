#include "types.h"

// name in pokediamond's asm: ov13_02230B30 (template input, shape 0.79, used as a guide)

s32 sub_02233a40(s32);
s32 sub_0224bdf8(void *);
void sub_0222f838(s32);
void sub_0222fda0(s32, s32, s32, s32);
s32 sub_0224bf18(s32);
s32 sub_0224bef4(s32);
void sub_02241320(s32);

extern u8 data_02250014[];
extern s8 data_02253B1C;
extern u8 data_02250054[];
extern u8 data_02250056[];
extern u8 data_02250058[];
extern u8 data_0225005A[];

void func_ov03_02241674(void)
{
    u32 i;
    s32 f6;
    s32 f5;
    s32 f4;
    s32 f3;
    u16 a2;
    u16 a3;

    for (i = 0; i < 4; i++) {
        if (sub_0224bdf8(data_02250014 + sub_02233a40(1) * 0x20 + i * 8)) {
            sub_0222f838(1);
            data_02253B1C = i;
            sub_0222fda0(*(u16 *)(data_02250054 + sub_02233a40(1) * 0x20 + data_02253B1C * 8),
                         *(u16 *)(data_02250058 + sub_02233a40(1) * 0x20 + data_02253B1C * 8),
                         *(u16 *)(data_02250056 + sub_02233a40(1) * 0x20 + data_02253B1C * 8),
                         *(u16 *)(data_0225005A + sub_02233a40(1) * 0x20 + data_02253B1C * 8));
            return;
        }
    }

    if (sub_0224bf18(1)) {
        sub_0222f838(1);
        return;
    }
    if (sub_0224bf18(2)) {
        sub_0222f838(0);
        return;
    }
    if (sub_0224bef4(0x40)) {
        sub_02241320(1);
        return;
    }
    if (sub_0224bef4(0x80)) {
        sub_02241320(3);
        return;
    }
    if (sub_0224bef4(0x20)) {
        sub_02241320(0);
        return;
    }
    if (sub_0224bef4(0x10)) {
        sub_02241320(2);
    }
}
