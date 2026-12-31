#include "types.h"
#include "ov13_m.h"

u8 *sub_0208245c(void);
void sub_0202a610(s32);
void sub_020344e4(void);
void func_022034D0(void);
void sub_0203ebc4(s32);

void func_ov13_022AA010(void)
{
    u8 *p = sub_0208245c();
    sub_0202a610(1);
    sub_0202a610(3);
    sub_020344e4();
    func_022034D0();
    sub_0203ebc4(p[0x26]);
}
