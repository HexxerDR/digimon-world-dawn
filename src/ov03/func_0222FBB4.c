#include "types.h"

extern s32 sub_0224b334(s32, s32);
extern void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_022340ac(s32, s32);
extern s32 sub_0222facc(void);
extern void sub_0224af54(s32);
extern s32 data_02253A7C;
extern u16 data_0224F7DC[];

void func_ov03_0222FBB4(s32 p)
{
    s32 a;
    s32 b;
    s32 c;

    a = sub_0224b334(0, 0);
    b = sub_022340ac(data_02253A7C, p);
    c = sub_0222facc();
    sub_0224b034(a, data_0224F7DC[0], data_0224F7DC[1], data_0224F7DC[2],
                 data_0224F7DC[3], 2, c, b);
    sub_0224af54(a);
}
