#include "types.h"
#include "ov03_h.h"
extern void func_ov03_02240224(void);

s32 sub_0222f858(void);
void sub_0222f7e0(void);
void sub_02233b00(void *);

void func_ov03_02240244(void)
{
    if (sub_0222f858() != -2) {
        sub_0222f7e0();
        sub_02233b00((void *)func_ov03_02240224);
    }
}
