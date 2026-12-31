#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253A7C;
extern u8 data_0224F7E4[];
extern u8 data_0224F804[];
extern u8 data_0224F806[];
extern s32 sub_0224b334(s32, s32);
extern s32 sub_022340ac(s32, s32);
extern s32 sub_0222facc(void);
extern void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_02233a78(void);
extern void sub_0224b178(s32, s32, s32, s32, s32, s32);
extern void sub_0224af54(s32);

void func_ov03_0222FAEC(s32 a, s32 b)
{
    s32 r4;
    s32 r6;
    s32 facc;
    s32 n;

    r4 = sub_0224b334(0, 0);
    r6 = sub_022340ac(data_02253A7C, b);
    facc = sub_0222facc();
    sub_0224b034(r4, *(u16 *)(data_0224F7E4 + 0), *(u16 *)(data_0224F7E4 + 2),
                 *(u16 *)(data_0224F7E4 + 4), *(u16 *)(data_0224F7E4 + 6), 2, facc, r6);
    r6 = sub_02233a78();
    n = sub_02233a78();
    sub_0224b178(r4, *(u16 *)(data_0224F804 + r6 * 4), *(u16 *)(data_0224F806 + n * 4), 2, 0x209, a);
    sub_0224af54(r4);
}
