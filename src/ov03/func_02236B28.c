#include "types.h"
#include "ov03_h.h"
extern void func_ov03_02236A70(void);

void sub_02236aac(void);
void sub_0222fbb4(s32);
void sub_02233b00(void *);

void func_ov03_02236B28(void)
{
    sub_02236aac();
    sub_0222fbb4(0x1F);
    sub_02233b00((void *)func_ov03_02236A70);
}
