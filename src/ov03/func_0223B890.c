#include "types.h"
#include "ov03_h.h"
extern void func_ov03_0223B878(void);

s32 sub_02233458(void);

void func_ov03_0223B890(void)
{
    if (sub_02233458() != 0x1F) {
        sub_02233b00((void *)func_ov03_0223B878);
    }
}
