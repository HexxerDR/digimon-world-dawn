#include "types.h"
#include "arm9_ha.h"

u8 *sub_020d90a0(void);
void *func_arm9_020DC3AC(void);
extern void sub_020075bc(u8 *, void *, s32);

void func_arm9_020D90C4(void)
{
    u8 *p = sub_020d90a0();
    u8 *q;

    if (p == NULL) {
        return;
    }
    q = (u8 *)func_arm9_020DC3AC();
    if (q == NULL) {
        return;
    }
    sub_020075bc(q, p + 0x40, 0x1c);
    *(s32 *)(p + 0x3c) = 1;
}
