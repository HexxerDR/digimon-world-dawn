#include "types.h"
#include "ov03_h.h"

extern u8 data_02253AC8;
extern u8 data_022388C4[];
void sub_02233b00(void *);

void func_ov03_02238804(void)
{
    data_02253AC8++;
    if (data_02253AC8 < 0x78) {
        return;
    }
    sub_02233b00(data_022388C4);
}
