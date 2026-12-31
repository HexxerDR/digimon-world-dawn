#include "types.h"
#include "ov03_h.h"
extern void func_ov03_0222F458(void);

extern u8 *data_022539E8;
void sub_0224cc74(s32, void *);

void func_ov03_0222F86C(void)
{
    data_022539E8[0x19] = 1;
    sub_0224cc74(*(s32 *)(data_022539E8 + 0xC), (void *)func_ov03_0222F458);
}
