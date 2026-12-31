#include "types.h"
#include "ov15_l.h"

s32 sub_0208245c(void);
void sub_0204f25c(s32);
void sub_0203ebc4(u8);

void func_ov15_022A4D00(void) {
    u8 *p = (u8 *)sub_0208245c();
    sub_0204f25c(2);
    sub_0203ebc4(p[0x24]);
}
