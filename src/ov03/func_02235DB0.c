#include "types.h"
#include "ov03_h.h"
extern void func_ov03_02235AD4(void);

void sub_02235d14(void);
void sub_02230010(s32);
void sub_0222f9dc(s32, s32, s32);
void sub_02235b30(void);
void sub_02233b00(void *);

void func_ov03_02235DB0(void)
{
    sub_02235d14();
    sub_02230010(0x11);
    sub_0222f9dc(0x3a, -1, 0);
    sub_02235b30();
    sub_02233b00((void *)func_ov03_02235AD4);
}
