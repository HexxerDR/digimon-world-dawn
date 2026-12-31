#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;
extern s32 data_02253BCC;
extern s32 data_02253BC8;
extern void sub_02003a3c(s32);
extern void sub_02003b94(s32, s32);

void func_ov03_0224C2E4(void)
{
    u16 old = reg_OS_IME;
    reg_OS_IME = 0;
    sub_02003a3c(data_02253BCC);
    sub_02003b94(1, data_02253BC8);
}
