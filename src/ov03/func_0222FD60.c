#include "types.h"
#include "ov03_h.h"

extern s32 *data_02253A30;
void sub_0224a62c(s32);

void func_ov03_0222FD60(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (data_02253A30[i] != 0) {
            sub_0224a62c(data_02253A30[i]);
            data_02253A30[i] = 0;
        }
    }
}
