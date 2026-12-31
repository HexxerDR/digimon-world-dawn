#include "types.h"
#include "ov01_w.h"

u8 *sub_0208245c(void);
void sub_021ff184(void);
s32 sub_021ff1d0(void);

void func_ov01_021FF1A0(void)
{
    u8 *p = sub_0208245c();
    s32 r;
    if (*(u16 *)(p + 0x20) <= *(s16 *)(p + 0x22)) {
        sub_021ff184();
        return;
    }
    do {
        r = sub_021ff1d0();
    } while (r == 0);
}
