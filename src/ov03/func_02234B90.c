#include "types.h"

extern void sub_02244d90(s32);
extern void sub_0222fda0(s32, s32, s32, s32);
extern u8 data_02253A80;
extern u16 data_0224FC34[];
extern u16 data_0224FC38[];
extern u16 data_0224FC36[];
extern u16 data_0224FC3A[];

void func_ov03_02234B90(s32 p)
{
    s32 idx;

    if (p == 1) {
        return;
    }
    if (p == 3) {
        return;
    }
    data_02253A80 ^= 1;
    sub_02244d90(8);
    idx = data_02253A80;
    sub_0222fda0(data_0224FC34[idx * 4], data_0224FC38[idx * 4],
                 data_0224FC36[idx * 4], data_0224FC3A[idx * 4]);
}
