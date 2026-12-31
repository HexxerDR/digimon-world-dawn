#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_0208245c(void);
extern void sub_0207ad14(s32);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);

void func_arm9_020423D8(void)
{
    u8 *p;
    p = sub_0208245c();
    *(s16 *)(p + 0x26) = *(s16 *)(p + 0x26) - 1;
    if (*(s16 *)(p + 0x26) >= 1) {
        return;
    }
    sub_0207ad14(*(s16 *)(p + 0x28));
    if ((*(s16 *)(p + 0x2a) & 0x100) == 0) {
        u8 *q = func_arm9_0203E7B4((u8)*(s16 *)(p + 0x24));
        sub_0203ebc4(*(u16 *)(q + 2));
    }
    func_arm9_020823D8(p);
}
