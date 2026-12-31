#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} S_02235E20;

extern s32 sub_02000d40(s32, s32);
extern void sub_02244d90(s32);
extern void sub_0222fda0(s32, s32, s32, s32);
extern u8 data_02253A8C;
extern S_02235E20 data_0224FCBC[];

void func_ov03_02235E20(s32 a)
{
    if (a == 1) {
        data_02253A8C = (u8)sub_02000d40(data_02253A8C + 2, 3);
    } else {
        data_02253A8C = (u8)sub_02000d40(data_02253A8C + 1, 3);
    }
    sub_02244d90(8);
    sub_0222fda0(data_0224FCBC[data_02253A8C].a, data_0224FCBC[data_02253A8C].c,
                 data_0224FCBC[data_02253A8C].b, data_0224FCBC[data_02253A8C].d);
}
