#include "types.h"

extern s32 sub_02233a40(s32);
extern void sub_02244d90(s32);
extern void sub_0222fda0(s32, s32, s32, s32);
extern s8 data_02253B1C;
extern s8 data_02253B18;
extern u8 data_02250054[];
extern u8 data_02250056[];
extern u8 data_02250058[];
extern u8 data_0225005A[];

extern s8 data_0224FFF4[][4][4];

void func_ov03_02241320(s32 a)
{
    s32 s;
    s32 k;
    s32 v;
    s32 r6;
    s32 r5;
    s32 r4;
    s32 r3;
    s32 off;

    s = data_02253B1C;
    k = sub_02233a40(1);
    v = data_0224FFF4[k][s][a];
    if (v == -1)
    {
        return;
    }
    if (v == 0)
    {
        data_02253B18 = (s8)s;
    }
    if (v == -2)
    {
        data_02253B1C = data_02253B18;
    }
    else
    {
        data_02253B1C = (s8)v;
    }
    sub_02244d90(8);
    sub_0222fda0(*(u16 *)(data_02250054 + sub_02233a40(1) * 32 + (data_02253B1C << 3)),
                 *(u16 *)(data_02250058 + sub_02233a40(1) * 32 + (data_02253B1C << 3)),
                 *(u16 *)(data_02250056 + sub_02233a40(1) * 32 + (data_02253B1C << 3)),
                 *(u16 *)(data_0225005A + sub_02233a40(1) * 32 + (data_02253B1C << 3)));
}
