#include "types.h"
#include "nitro_hwreg.h"

extern volatile u16 data_02130C20[];

void sub_01ff83c4(void);
void sub_01ff81b4(void);

void func_itcm_01FF84A4(void)
{
    s32 frame;
    while (data_02130C20[0] == 0) {
    }
    reg_OS_IME = 0;
    sub_01ff83c4();
    sub_01ff81b4();
}
