#include "types.h"

extern u8 *sub_0208245c(void);
extern s32 func_arm9_0202EAFC(s16);
extern void sub_0207ac54(s32);
extern u8 *func_arm9_0203E7B4(u8);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02042368(void)
{
    u8 *p = sub_0208245c();
    *(s16 *)(p + 0x26) -= 1;
    if (*(s16 *)(p + 0x26) >= 1 && func_arm9_0202EAFC(0xbbb) == 0) {
        return;
    }
    sub_0207ac54(*(s16 *)(p + 0x28));
    if ((*(s16 *)(p + 0x2a) & 0x100) == 0) {
        u8 *q = func_arm9_0203E7B4(*(s16 *)(p + 0x24));
        sub_0203ebc4(*(u16 *)(q + 2));
    }
    func_arm9_020823D8(p);
}
