#include "types.h"
#include "ov03_h.h"
extern void func_ov03_0223F820(void);

void sub_0224adec(s32, s32, s32, s32);
void sub_0224ba38(s32, s32);
void sub_02233b00(void *);

void func_ov03_0223F850(void)
{
    sub_0224adec(2, 0, 0x15, 8);
    sub_0224ba38(0, 0x15);
    sub_02233b00((void *)func_ov03_0223F820);
}
