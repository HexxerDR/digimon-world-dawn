#include "types.h"
#include "ov03_h.h"
extern void func_ov03_0223AAD0(void);

s32 sub_02231d50(void);

void func_ov03_0223AAE8(void)
{
    if (sub_02231d50() != 0xFF) {
        sub_02233b00((void *)func_ov03_0223AAD0);
    }
}
