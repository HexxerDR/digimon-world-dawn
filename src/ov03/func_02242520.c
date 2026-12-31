#include "types.h"
#include "ov03_h.h"

extern u8 data_02253B30;
extern u8 data_022425E0[];
void sub_02233b00(void *);

void func_ov03_02242520(void)
{
    data_02253B30++;
    if (data_02253B30 < 0x78) {
        return;
    }
    sub_02233b00(data_022425E0);
}
