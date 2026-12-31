#include "types.h"
#include "ov03_h.h"

extern u8 data_02253AA4;
extern u8 data_02237298[];
void sub_02233b00(void *);

void func_ov03_022371E4(void)
{
    data_02253AA4++;
    if (data_02253AA4 < 0x78) {
        return;
    }
    sub_02233b00(data_02237298);
}
