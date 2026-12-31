#include "types.h"
#include "arm9_j.h"

u8 *sub_0208245c(void);
s32 sub_02050c6c(void);
u8 *func_arm9_0203E7B4(u8);
void sub_0203ebc4(u8);
void func_arm9_020823D8(u8 *);

void func_arm9_020421BC(void)
{
    u8 *p;
    u8 *q;
    p = sub_0208245c();
    if (sub_02050c6c() != 0) {
        return;
    }
    q = func_arm9_0203E7B4((u8)*(s16 *)(p + 0x24));
    sub_0203ebc4((u8)*(u16 *)(q + 2));
    func_arm9_020823D8(p);
}
