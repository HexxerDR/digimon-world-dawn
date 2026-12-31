#include "types.h"
#include "ov03_h.h"
extern void func_ov03_0223F96C(void);

s32 sub_022469e0(void);
void sub_02244d90(s32);
void sub_022469f4(void);
void sub_02233b00(void *);

void func_ov03_0223F998(void)
{
    if (sub_022469e0() == 0) {
        sub_02244d90(6);
        sub_022469f4();
        sub_02233b00((void *)func_ov03_0223F96C);
    }
}
