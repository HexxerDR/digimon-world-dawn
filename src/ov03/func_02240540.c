#include "types.h"
#include "ov03_h.h"
extern void func_ov03_02240F1C(void);

s32 sub_022469c4(void);
void sub_0222f7e0(void);

void func_ov03_02240540(void)
{
    if (sub_022469c4() == 0) {
        sub_0222f7e0();
        sub_02233b00((void *)func_ov03_02240F1C);
    }
}
