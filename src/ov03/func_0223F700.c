#include "types.h"
#include "ov03_h.h"

extern u8 data_02253B00;
extern u8 data_0223F7C0[];
void sub_02233b00(void *);

void func_ov03_0223F700(void)
{
    data_02253B00++;
    if (data_02253B00 < 0x78) {
        return;
    }
    sub_02233b00(data_0223F7C0);
}
