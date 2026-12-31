#include "types.h"

extern u8 data_02253A80;
extern u16 data_0224FC34[];
extern u16 data_0224FC38[];
extern u16 data_0224FC36[];
extern u16 data_0224FC3A[];
extern u8 data_02234FA8[];
extern void sub_02235004(void);
extern void sub_02230010(s32);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_02244ec8(s32);
extern void sub_0222fda0(s32, s32, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_022350F8(void)
{
    s32 k;
    sub_02235004();
    sub_02230010(0);
    sub_0222f9dc(0x2e, -1, 0);
    sub_02244ec8(4);
    k = data_02253A80 * 4;
    sub_0222fda0(data_0224FC34[k], data_0224FC38[k], data_0224FC36[k], data_0224FC3A[k]);
    sub_02233b00(data_02234FA8);
}
