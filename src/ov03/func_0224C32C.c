#include "types.h"
#include "nitro_hwreg.h"
extern void func_ov03_0224C2B4(void);

typedef volatile u32 vu32;
typedef volatile u16 vu16;

extern s32 data_02253BCC;
extern s32 data_02253BC8;
extern void sub_02003a3c(s32);
extern void sub_02003a04(s32);
extern s32 sub_02003b08(s32);
extern void sub_02003b94(s32, s32);
extern void sub_02003988(s32);
extern void sub_02006b70(s32);

void func_ov03_0224C32C(void)
{
    u16 old;

    data_02253BCC = reg_OS_IE;
    sub_02003a3c(0x00040018);
    sub_02003a04(1);
    data_02253BC8 = sub_02003b08(1);
    sub_02003b94(1, (u32)func_ov03_0224C2B4);
    sub_02003988(1);
    old = reg_OS_IME;
    reg_OS_IME = 1;
    sub_02006b70(1);
}
