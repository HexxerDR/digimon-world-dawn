#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253AF4;
extern void sub_0223d8d0(void);

void func_ov03_0223C520(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 *p = data_02253AF4 + i;
        if (p[4] != 0) {
            p[4] = p[4] - 1;
            if ((data_02253AF4 + i)[4] == 0) {
                sub_0223d8d0();
            }
        }
    }
}
